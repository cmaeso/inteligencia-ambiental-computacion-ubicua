# WhatsApp con MQTT

## Qué hace

Es un sistema de mensajería tipo WhatsApp hecho con **MQTT**, con un broker **Mosquitto**. Hay 4 amigos (A, B, C y D) y 2 grupos:

| Grupo | Miembros |
|---|---|
| G1 | A, B, C |
| G2 | C, D |

Cada persona puede escribir en los grupos a los que pertenece, y solo recibe los mensajes de sus grupos. C está en los dos, así que recibe los mensajes de ambos. Se ejecutan **4 instancias** del mismo script, una por persona.

## (a) Topics

| Topic | Para qué sirve | Retención |
|---|---|---|
| `chat/G1` | mensajes del grupo G1 | No |
| `chat/G2` | mensajes del grupo G2 | No |
| `chat/presencia/<nombre>` | si cada persona está conectada o no | Sí |

- Cada cliente se suscribe **explícitamente** a los topics de sus grupos (no a `chat/+`, para no recibir grupos ajenos).
- Los mensajes van en JSON, por ejemplo: `{"de": "A", "texto": "hola"}`.

## (b) Cliente

El script `wasap.py` recibe por pantalla los mensajes de sus grupos y permite escribir en ellos con el formato `GRUPO mensaje`. Usa `loop_start()`, que procesa la red en un hilo en segundo plano, para poder leer el teclado con `input()` al mismo tiempo.

## (c) Mensajes para quien se conecta tarde

Cada persona usa un **`client_id` fijo** (`wasap-A`, `wasap-B`…), **sesión persistente** (`clean_session=False`) y **QoS 1** al suscribirse y al publicar. Así, el broker guarda los mensajes que llegan mientras alguien está desconectado y se los entrega al volver.

## (d) Quién está conectado

- Al conectarse, cada cliente registra un **testamento** (LWT): `chat/presencia/<nombre>` = `desconectado`, retenido. Si se cae sin avisar, el broker lo publica por él.
- Nada más conectarse, publica `conectado` en ese mismo topic, también **retenido**.
- Al salir con `salir` o Ctrl+C, publica `desconectado` antes de irse.
- Todos se suscriben a `chat/presencia/+`, y gracias a la retención ven al momento quién está conectado, aunque lleguen los últimos.

## Cómo ejecutarlo

1. Tener Mosquitto funcionando (`systemctl status mosquitto`).
2. En `wasap.py`, en `BROKER`: `localhost` si se ejecuta en la misma máquina que el broker; si no, la IP de la máquina del broker.
3. Abrir 4 terminales y ejecutar una instancia en cada una:

```
python3 wasap.py A
python3 wasap.py B
python3 wasap.py C
python3 wasap.py D
```

4. Escribir `GRUPO mensaje`, por ejemplo `G1 hola` o `G2 qué tal`. Para salir: `salir`.

## Captura de la ejecución

![Ejecución de las 4 instancias](captura.png)

En la captura se ve que:
- Lo que escribe A en G1 lo reciben B y C, pero no D.
- Lo que escribe D en G2 lo recibe solo C.
- C recibe los mensajes de los dos grupos.
- D no puede escribir en G1, porque no pertenece a él.
- Los avisos de quién se conecta y se desconecta, y que D recibe al volver los mensajes que le enviaron mientras estaba fuera.

## Código

```python
# WhatsApp con MQTT
# Uso:  python wasap.py A     (o B, C, D)

import sys
import json
import paho.mqtt.client as mqtt

BROKER = "localhost"   # "localhost" si se ejecuta en la Raspberry; si no, la IP de la Raspberry

# Grupos y sus miembros
GRUPOS = {
    "G1": ["A", "B", "C"],
    "G2": ["C", "D"],
}

# ---- Quién soy ----
if len(sys.argv) != 2 or sys.argv[1].upper() not in ["A", "B", "C", "D"]:
    print("Uso: python wasap.py A   (o B, C, D)")
    sys.exit(1)

nombre = sys.argv[1].upper()
mis_grupos = [g for g, miembros in GRUPOS.items() if nombre in miembros]
topic_presencia = f"chat/presencia/{nombre}"


# ---- Callbacks ----
def on_connect(client, userdata, flags, rc, *args):
    # Me suscribo a mis grupos y a la presencia de todos
    for g in mis_grupos:
        client.subscribe(f"chat/{g}", qos=1)
    client.subscribe("chat/presencia/+", qos=1)
    # Aviso de que estoy conectado (retenido)
    client.publish(topic_presencia, "conectado", qos=1, retain=True)


def on_message(client, userdata, msg):
    texto = msg.payload.decode()

    # Mensajes de presencia
    if msg.topic.startswith("chat/presencia/"):
        quien = msg.topic.split("/")[-1]
        if quien != nombre and texto:
            print(f"\n* {quien} está {texto}")
        return

    # Mensajes de los grupos
    grupo = msg.topic.split("/")[-1]
    datos = json.loads(texto)
    if datos["de"] != nombre:          # no muestro mis propios mensajes
        print(f"\n[{grupo}] {datos['de']}: {datos['texto']}")


# ---- Cliente MQTT (vale para paho-mqtt 1.x y 2.x) ----
try:
    client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2,
                         client_id=f"wasap-{nombre}", clean_session=False)
except AttributeError:
    client = mqtt.Client(client_id=f"wasap-{nombre}", clean_session=False)

client.on_connect = on_connect
client.on_message = on_message

# Testamento: si me caigo sin avisar, el broker publica "desconectado"
client.will_set(topic_presencia, "desconectado", qos=1, retain=True)

client.connect(BROKER, 1883, keepalive=30)
client.loop_start()   # la red va en un hilo aparte; así puedo usar input()


# ---- Escribir mensajes ----
print(f"Hola {nombre}. Tus grupos: {', '.join(mis_grupos)}")
print("Escribe:  GRUPO mensaje   (ejemplo: G1 hola)   o 'salir'")

try:
    while True:
        linea = input()
        if linea.strip().lower() == "salir":
            break

        partes = linea.split(" ", 1)
        if len(partes) < 2:
            print("Formato: GRUPO mensaje")
            continue

        grupo, texto = partes[0].upper(), partes[1]
        if grupo not in mis_grupos:
            print(f"No estás en el grupo {grupo}")
            continue

        datos = json.dumps({"de": nombre, "texto": texto})
        client.publish(f"chat/{grupo}", datos, qos=1)

except KeyboardInterrupt:
    pass

finally:
    # Salida ordenada: aviso de que me voy
    info = client.publish(topic_presencia, "desconectado", qos=1, retain=True)
    info.wait_for_publish(timeout=2)
    client.disconnect()
    client.loop_stop()
    print("Adiós")
```
