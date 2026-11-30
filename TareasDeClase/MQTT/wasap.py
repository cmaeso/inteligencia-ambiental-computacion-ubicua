# WhatsApp con MQTT
# Uso:  python wasap.py A     (o B, C, D)

import sys
import json
import paho.mqtt.client as mqtt

BROKER = "172.20.10.7"   

# Grupos y sus miembros
GRUPOS = {
    "ABC": ["A", "B", "C"],
    "CD":  ["C", "D"],
}

# ---- Quién soy ----
if len(sys.argv) != 2 or sys.argv[1].upper() not in ["A", "B", "C", "D"]:
    print("Uso: python wasap.py A   (o B, C, D)")
    sys.exit(1)

nombre = sys.argv[1].upper()
mis_grupos = [g for g, miembros in GRUPOS.items() if nombre in miembros]
topic_presencia = f"wasap/presencia/{nombre}"


# ---- Callbacks ----
def on_connect(client, userdata, flags, rc, *args):
    # Me suscribo a mis grupos y a la presencia de todos
    for g in mis_grupos:
        client.subscribe(f"wasap/{g}", qos=1)
    client.subscribe("wasap/presencia/+", qos=1)
    # Aviso de que estoy conectado (retenido)
    client.publish(topic_presencia, "conectado", qos=1, retain=True)


def on_message(client, userdata, msg):
    texto = msg.payload.decode()

    # Mensajes de presencia
    if msg.topic.startswith("wasap/presencia/"):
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
print("Escribe:  GRUPO mensaje   (ejemplo: ABC hola)   o 'salir'")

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
        client.publish(f"wasap/{grupo}", datos, qos=1)

except KeyboardInterrupt:
    pass

finally:
    # Salida ordenada: aviso de que me voy
    info = client.publish(topic_presencia, "desconectado", qos=1, retain=True)
    info.wait_for_publish(timeout=2)
    client.disconnect()
    client.loop_stop()
    print("Adiós")