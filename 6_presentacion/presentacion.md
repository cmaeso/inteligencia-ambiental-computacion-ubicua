---
marp: true
paginate: true
---

<!-- _paginate: false -->

# Automatización del llenado de una piscina doméstica

Control de nivel y registro de consumo

Carmen Maeso Soler · Miriam Kilani Kasbashi
Inteligencia Ambiental y Computación Ubicua

<!-- Presentación de 5 a 10 minutos. Cada diapositiva lleva debajo lo que puedes decir mientras está proyectada. -->

---

![bg right:40%](imagenes/piscina-llenado.png)

## El problema

El llenado se hace **a mano**: se abre una manguera y hay que acordarse de cerrarla.

- Se olvida con frecuencia y **la piscina se desborda**
- El resto del tiempo el nivel está **por debajo del correcto**
- **No hay ningún registro** del agua consumida

El agua se factura **por bloques**: el m³ que se desborda no cuesta el precio medio, cuesta el del **tramo más caro**.

<!-- El problema es doble: se desperdicia agua y, aun así, la piscina casi nunca está en su nivel. Y como nadie mide nada, no se puede saber cuánto se pierde ni si algo mejora. Lo de los bloques es importante: en Vera el primer tramo está a 0,99 € el metro cúbico y el tercero a 3,74; en Madrid el tramo alto sube otro 50 % en verano, que es justo cuando se llena la piscina. -->

---

![bg right:40%](imagenes/nivel-agua.png)

## Por qué importa el nivel

El agua debe mantenerse dentro de un margen estrecho:

- **Si baja** de la boca del skimmer, la bomba aspira aire y puede dañarse
- **Si sube** por encima, deja de recoger la suciedad de la superficie

<!-- No es una cuestión estética. El skimmer recoge la suciedad flotante y alimenta a la bomba. Fuera de rango, o no limpia o se estropea. -->

---

## Contexto

Trabajamos sobre **dos piscinas distintas**: una en **Almería** y otra en **Madrid**.

- Distinto tamaño, distinto entorno y distintos propietarios
- Una se llena **con manguera**; la otra, desde una **toma fija con tubería**
- En las dos el llenado es **manual** y nadie quiere manejar nada

La electroválvula se puede instalar en los dos casos. El sistema debe ser **simple y desatendido**, y servir para cualquiera de las dos.

<!-- Trabajar sobre dos instalaciones distintas nos obliga a no ajustar el sistema a una piscina concreta. La toma de Madrid es más compleja de intervenir, pero el punto de corte es el mismo: una electroválvula antes de la entrada de agua. -->

---

## Qué existe ya

| | Regulador comercial | Propuesta |
|---|---|---|
| Mantiene el nivel | Sí | Sí |
| Registra el consumo | No | **Sí** |
| Avisa de anomalías | No | **Sí** |
| Coste | 222,16 € | **~45 €** |

<!-- Los reguladores de nivel existen y funcionan, eso hay que reconocerlo. Pero son mecánicos: mantienen el nivel y nada más. No puedes saber cuánta agua gastas ni enterarte de que algo va mal. -->

---

<!-- _paginate: false -->

# Arquitectura

---

## El sistema

![w:1000](imagenes/arquitectura.svg)

En **azul** el circuito del agua, en **amarillo** la electrónica. La lógica reside en el microcontrolador: si se cae la red, **el llenado sigue funcionando**.

<!-- Seguir el recorrido del agua de izquierda a derecha: grifo, electroválvula, caudalímetro, manguera y piscina. Las líneas de puntos son señales, no agua. El flotador avisa de que falta agua, el microcontrolador decide y acciona el relé, y el caudalímetro cuenta los litros. La pasarela solo sirve para avisar y guardar el histórico: no interviene en la decisión de abrir. -->

---

## Esquema eléctrico

![w:860](imagenes/esquema-circuito.svg)

<!-- Lo importante es la línea de puntos: a la izquierda la señal, a 3,3 y 5 V, y a la derecha la potencia de la válvula. El relé está justo en medio y es lo que mantiene los dos lados separados. Por eso no se conecta la válvula directamente a la placa. -->

---

## Decisión: qué sensor de nivel

| Opción | Problema |
|---|---|
| Ultrasonidos | Soporte sobre el agua, cono de 75°, frágil en uso |
| Sonda de presión | 20–40 € y salida 4–20 mA |
| **Flotador en el skimmer** | **Ninguno relevante** |

El nivel solo **dispara** el llenado. Quien **mide** es el caudalímetro.

<!-- Partimos del ultrasonidos, pero el montaje es frágil en una piscina donde se baña gente. Como no hace falta precisión en el nivel, elegimos lo más robusto. -->

---

## Dónde va el flotador

![w:860](imagenes/skimmer-esquema.svg)

Tapa registrable: **sin obra** y sin nada dentro del vaso. Es el primer filtro del sistema y no cuesta nada: es sólo dónde se coloca.

<!-- Esto es un filtro físico y gratis. El skimmer es una cámara comunicada con la piscina, así que marca el mismo nivel, pero el agua de dentro apenas se mueve cuando alguien se baña. Además la tapa se levanta a mano, así que no hace falta obra y el flotador no queda a la vista ni estorba. Y es la misma pieza en las dos piscinas, así que la instalación es idéntica en ambas. -->

---

## No nos creemos la primera lectura

Un bañista hace oscilar el nivel sin que el agua haya bajado.

| Filtro | Escala | Qué descarta |
|---|---|---|
| Ubicación en el skimmer | — | El oleaje general |
| Antirrebote | milisegundos | La vibración del contacto |
| Ventana de confirmación | minutos | Bañistas y viento |

<!-- Esto salió de mirar el registro del sensor en las primeras pruebas: la señal fluctuaba mucho, y ninguna fluctuación llegó a abrir la válvula. El filtro ya hacía su trabajo. -->

---

## Cómo se comporta

```
REPOSO ──► CONFIRMANDO ──► LLENANDO ──► REPOSO
              │                │
              ▼                ▼
      REPOSO (descartado)  BLOQUEADO
```

- Se abre **una sola vez** y se cierra al alcanzar el nivel
- Si el nivel no sube, el **tiempo máximo** bloquea el sistema
- Bloqueado no reintenta solo: **avisa y espera**

<!-- El llenado termina por nivel, no por tiempo. Y si varios llenados seguidos no resuelven nada, algo está averiado: insistir solo gastaría agua. -->

---

## El filtrado, en el código

```cpp
case CONFIRMANDO:
  abrirValvula(false);
  if (!faltaAgua()) {
    // La señal no se ha mantenido: era oleaje, no falta de agua
    cambiarEstado(REPOSO, "REPOSO (descartado)");
  } else if (ahora - tEstado >= T_CONFIRMACION) {
    cambiarEstado(LLENANDO, "LLENANDO");
  }
  break;
```

La válvula sigue cerrada mientras se confirma. Sin `delay()`: los tiempos se miden con `millis()` y el nodo sigue atendiendo todo.

<!-- Es el estado que implementa la decisión de la diapositiva anterior. Si la señal se cae antes de que pase la ventana, se descarta y no se abre nada. -->

---

## Comportamiento ante fallos

| Situación | Respuesta |
|---|---|
| Corte de corriente | Válvula normalmente cerrada: el agua se corta sola |
| Arranque del equipo | El pin arranca en bajo, el relé en reposo |
| Señal breve del flotador | Se descarta sin abrir |
| El nivel no sube al llenar | Corte por tiempo y bloqueo con aviso |
| Pérdida de conectividad | El llenado sigue: la lógica es local |

Barreras **independientes**: cada una actúa aunque fallen las demás.

---

<!-- _paginate: false -->

# El experimento

---

![bg right:45%](imagenes/banco-pruebas.jpg)

## Banco de pruebas

Recipiente con el flotador montado en la tapa.

- Por el **agujero** entra el agua de llenado
- Por la **pajita** se extrae agua: simula la evaporación

Permite repetir el ensayo en las mismas condiciones.

<!-- Es un banco de pruebas, no un apaño: se puede sacar siempre la misma cantidad de agua y repetir la medida. -->

---

![bg right:45%](imagenes/monitor-serie.png)

## Qué se observa

1. El flotador baja: **falta agua**
2. El sistema **confirma** durante unos segundos
3. Se abre el relé: **llenando**
4. Sube el nivel y **cierra**

Si la señal se interrumpe durante la confirmación, **el llenado se descarta**.

<!-- Enseñar sobre todo el descarte: interrumpir a propósito durante la confirmación y ver que no llega a abrir. Son los valores de demostración; en explotación la confirmación sería de minutos. -->

---

## Estado y siguientes pasos

**Funcionando** — detección de nivel, lógica de control, actuación sobre el relé, filtrado y bloqueo por avería

**Pendiente, hidráulica** — electroválvula y caudalímetro

**Pendiente, comunicaciones** — avisos e histórico, sobre una **Raspberry Pi** que hará de pasarela Bluetooth y de servidor local

**Línea futura** — detección de pérdidas a partir del consumo registrado

<!-- El microcontrolador lleva Bluetooth pero no WiFi, y de ahí la pasarela: traduce de Bluetooth a red y, como está siempre encendida, guarda además el histórico. Hoy esos eventos salen por el puerto serie, que es justo lo que se habéis visto en la demostración: la pasarela sólo cambia por dónde viajan. Cerrar aquí. -->