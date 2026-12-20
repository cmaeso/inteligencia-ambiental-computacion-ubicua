---
marp: true
paginate: true
theme: piscina
---

<!-- _paginate: false -->

# Automatización del llenado de una piscina doméstica

Control de nivel y registro de consumo

Carmen Maeso Soler · Miriam Kilani Kasbashi
Inteligencia Ambiental y Computación Ubicua

---

![bg right:36%](imagenes/piscina-llenado.png)

## Nuestro problema

El llenado se hace **a mano**: se abre el grifo, se calcula a ojo y hay que volver a cerrar.

- Se olvida y **la piscina se desborda**
- El resto del tiempo el nivel está **por debajo**, y la bomba **aspira aire**
- Y **nadie sabe cuánta agua se ha ido**

<!-- El problema es doble: se desperdicia agua y, aun así, la piscina casi nunca está en su nivel. Y el nivel no es estético: el skimmer es la boca por la que la depuradora aspira; si el agua baja de ahí, la bomba traga aire. Y lo tercero es lo que menos se ve y más nos importa: como nadie mide nada, no se puede saber cuánto se pierde, ni si hay una fuga, ni si algo mejora. -->

---

## Contexto: cuánto cuesta ese olvido

El agua se factura **por tramos crecientes**. Una vivienda con piscina ya está en el tramo alto, así que **lo que se tira es lo más caro del recibo**: hasta **5,80 €/m³**.

| Un olvido de una noche | |
|---|---|
| 8 h con la toma abierta a 12 l/min | **5,8 m³** |
| A precio de tramo alto | **≈ 34 €** |
| Coste del sistema completo | **≈ 45 €** |

Y el consumo propio del sistema es **despreciable**: menos de 1 W en reposo.

> Evitando **dos olvidos**, el sistema **se paga en su primer verano**.

<p class="fuente">Tarifas: GALASA, Resolución de 19 de julio de 2024 (<em>BOJA</em> n.º 149) · Canal de Isabel II, Tarifas 2026 · Coste unitario medio: INE, 2026</p>

<!-- Aquí es donde el problema se convierte en números, y todos están citados en la memoria. Lo importante es el sistema de tramos: el agua no tiene un precio único, sube por escalones, y una vivienda con piscina ya consume en la parte alta. Eso significa que el agua desperdiciada no se paga al precio medio, sino al más caro: hasta cinco euros con ochenta el metro cúbico. Olvidar la toma abierta una noche son casi seis metros cúbicos, unos treinta y cuatro euros de una sentada. Y además empuja el resto del mes a tramos superiores, así que encarece también el agua que sí se ha usado. En Madrid es peor, porque el Canal de Isabel II aplica un recargo del cincuenta por ciento en verano, justo cuando hay que llenar. Frente a eso, el sistema cuesta cuarenta y cinco euros y gasta menos de un vatio. Con evitar dos olvidos ya está amortizado. -->

---

## Y lo que ya existe

| Solución | Precio | Mide | Avisa |
|---|---|---|---|
| Mecánico de skimmer | 21 – 82 € | No | No |
| Electrónico (CCEI, Modul'Eau) | 350 – 745 € | No | No |
| Conectado (Constance) | 454 – 769 € | **Estima** | Sí |
| **Este proyecto** | **≈ 45 €** | **Mide** | **Sí** |

El mecánico **deja el grifo siempre abierto**. El electrónico cierra, pero **cuesta como la piscina**. Y el conectado, el más caro de todos, **estima por tiempo en vez de medir**.

> Ninguno sirve para lo que queremos: **saber cuánta agua entra de verdad**.

<p class="fuente">Precios de catálogo consultados en diciembre de 2026 (ACIS / e.Dro, poolcomet, piscine-center). La ficha oficial de Constance indica «estimación del consumo de agua».</p>

<!-- Queremos ser precisas en qué nos diferenciamos, porque esto está resuelto comercialmente. El mecánico mantiene el nivel perfectamente por veintiún euros, pero para funcionar exige dejar la toma de agua abierta de forma permanente: no elimina el riesgo, lo traslada al flotador. El electrónico ya cierra el paso, pero se va a cientos de euros. Y el conectado es el más caro de los tres, por encima de los setecientos euros en catálogo, y aun así no mide: su propia ficha dice que estima el consumo, porque lo calcula multiplicando el tiempo que la válvula ha estado abierta. Para detectar fugas una estimación no vale, porque una fuga se detecta comparando el consumo real con el esperado. -->

---

## Por eso esta estructura

![w:1020](imagenes/arquitectura.svg)

El flotador **dispara**, el caudalímetro **mide**, el microcontrolador **decide**. La válvula es **normalmente cerrada**: sin corriente, no pasa agua.

<!-- De los problemas de la diapositiva anterior salen directamente nuestras tres decisiones. Primero: separar disparar de medir. El flotador solo dice si se ha cruzado un umbral, y quien cuenta los litros es el caudalímetro. Segundo: la válvula es normalmente cerrada, justo lo contrario del regulador mecánico; aquí el estado por defecto es cerrado. Y tercero: toda la lógica vive en el microcontrolador, no en la nube; si se cae la red, el sistema pierde el registro pero sigue manteniendo el nivel. El relé, por cierto, no es el actuador: es la interfaz de potencia que aísla el control, a tres voltios, de la válvula, a doce. -->

---

![bg right:40% fit](imagenes/skimmer-esquema.svg)

## Objetivo: que valga para cualquier piscina

No diseñamos **una instalación**: diseñamos un **prototipo adaptable**.

- **Va en el skimmer** — toda piscina tiene uno, marca el mismo nivel y se abre a mano: **sin obra**
- **La configuración vive fuera del código** — tiempos, umbrales y litros en un **archivo editable**
- Lo validamos en **banco de pruebas**, porque las particularidades de cada piscina son **parámetros, no código**

<!-- Aquí está el objetivo real del proyecto. Teníamos dos piscinas distintas, y eso en vez de ser un problema se convirtió en el requisito: lo que entregamos no es una instalación concreta, es algo que se adapta. Y se adapta por tres vías. El skimmer: es una cámara comunicada, así que marca el mismo nivel que la piscina pero con el agua en reposo, lo tiene cualquier piscina y la tapa se levanta a mano. La configuración: ningún usuario debería tocar código, así que los tiempos y los umbrales están en un archivo de texto que se edita aparte. Y por eso el banco de pruebas es suficiente: lo que cambia de una piscina a otra son los valores de ese archivo, no el programa. -->

---

## Lo difícil no es abrir el agua

```
REPOSO ──► CONFIRMANDO ──► LLENANDO ──► REPOSO
              │                │
              ▼                ▼
      REPOSO (descartado)  BLOQUEADO
```

Un bañista mueve el agua **sin que el nivel haya bajado**. Filtramos a **tres escalas**: el skimmer quita el oleaje, el antirrebote la vibración del contacto, y la ventana de confirmación los falsos avisos.

**Cierra por nivel, no por tiempo.**

<!-- Abrir una válvula es trivial. Lo difícil es saber cuándo, porque un flotador no distingue entre que falte agua y que el agua se mueva. Por eso filtramos a tres escalas, encadenadas: la ventana de confirmación nunca llega a ver la señal sucia porque el antirrebote ya la ha limpiado. Si la señal no se mantiene durante toda la ventana, se descarta el intento entero. Y fijaos en lo último: el llenado termina cuando el sensor dice que el nivel está bien, no cuando se acaba un temporizador. El tiempo solo sirve para detectar que algo va mal. -->

---

## La demostración

```
LLENANDO                      CONFIRMANDO
   sensor: nivel correcto        sensor: nivel correcto
LLENADO seg=8                 REPOSO (descartado)
REPOSO (nivel alcanzado)
```

A la izquierda, un llenado que **cierra por nivel**.
A la derecha, una señal que no se mantiene: **el sistema no abre**.

**[ VÍDEO DE LA DEMOSTRACIÓN ]**

<!-- Esta traza es de una sesión real. A la izquierda, fijaos en el orden: el sensor dice nivel correcto e inmediatamente después sale el llenado terminado. A la derecha está lo que más nos interesa, porque es el caso que ningún regulador comercial distingue: entra en confirmando, la señal se interrumpe y vuelve a reposo descartado, sin haber tocado el relé. Y aquí se lanza el vídeo. -->

---

## Comportamiento ante fallos

| Situación | Respuesta |
|---|---|
| Corte de corriente | Válvula normalmente cerrada: el agua se corta sola |
| Arranque del equipo | El pin arranca en bajo, el relé en reposo |
| Señal breve del flotador | Se descarta sin abrir |
| El nivel no sube al llenar | Corte por tiempo y bloqueo con aviso |
| Grifo cerrado o válvula atascada | Bloqueo por **falta de caudal** |
| Llenados repetidos sin efecto | Bloqueo por **llenados encadenados** |

Barreras **independientes**, y **bloqueado no reintenta solo**: avisa y espera.

<!-- Esta es, para nosotras, la diapositiva más importante, porque un sistema que mete agua sin vigilancia tiene que fallar hacia el lado seguro. Son barreras independientes: cada una actúa aunque fallen las demás, y la primera, la válvula cerrada, ni siquiera depende de que el software funcione. Y lo de abajo es una decisión deliberada: ante una avería, insistir solo gastaría más agua, así que el sistema se bloquea y avisa. Ningún regulador comercial de los que miramos sabe que está fallando. -->

---

## Comunicaciones

**Bluetooth**, servicio **UART de Nordic**. El nodo se anuncia como `Piscina` y publica **líneas de texto**:

```
LLENADO seg=8 litros=2.41 total=137.6
BLOQUEADO: sin caudal
```

Un cliente **Web Bluetooth** propio las lee y las presenta, **sin tocar el firmware**. Se puede consultar y desbloquear, pero **ningún comando abre la válvula**.

> **Siguiente paso:** una pasarela que guarde el histórico y avise de anomalías — la base del **detector de fugas** de la práctica 2.

<!-- Que los mensajes sean texto plano sobre un servicio estándar es lo que permite que cualquier cliente los entienda. Lo validamos primero con nRF Connect, una aplicación genérica, y después escribimos el nuestro sin cambiar una línea del nodo. Y lo de la válvula es seguridad: desde fuera se consulta y se desbloquea, pero la única forma de que entre agua es que el nodo lo decida con su propio sensor. Y con eso cerramos el círculo: medimos el caudal real para poder compararlo con el esperado, y ahí es donde aparecen las fugas. Eso es la práctica dos. Muchas gracias. -->
