# Panel de control

Cliente de escritorio para el nodo de llenado de piscina. Se conecta por **Bluetooth Low Energy**, recibe los eventos que emite el nodo y los presenta en pantalla.

Es un único archivo, `panel_piscina.html`. No necesita instalación ni servidor, y **no requiere ninguna modificación del firmware**.

---

## Qué hace falta

| | |
|---|---|
| Navegador | **Chrome** o **Edge**. En Firefox y Safari no funciona |
| Sistema | Windows, macOS, Linux o Android |
| Bluetooth | Encendido en el equipo |
| El nodo | Con el sketch `05_piscina_final` cargado y alimentado |

**En iPhone y iPad no funciona.** Safari no implementa Web Bluetooth, y en iOS todos los navegadores usan su mismo motor, así que Chrome en iPhone tampoco sirve.

---

## Cómo usarlo

**1. Cierra cualquier otro cliente conectado al nodo.**

Un periférico Bluetooth acepta **una sola conexión a la vez**. Si nRF Connect está conectado desde el móvil, o el panel abierto en otra pestaña, la nueva conexión no entra. Este es el fallo más frecuente con diferencia.

**2. Comprueba que el nodo está emitiendo.**

Enchúfalo y mira el LED: en reposo da un destello corto cada cuatro segundos. Si el LED no hace nada, el nodo no está ejecutando el programa.

**3. Abre `panel_piscina.html`** con doble clic. Debe abrirse en Chrome o en Edge.

**4. Pulsa el botón *Conectar*.**

Se abre la lista de dispositivos Bluetooth del navegador. Elige **Piscina** y acepta.

**5. Comprueba que ha conectado.**

El punto de arriba a la derecha se pone verde, aparece el nombre del dispositivo y en el registro sale la línea de conexión. El panel pide el estado automáticamente, así que en un segundo debería mostrar en qué estado está el nodo.

---

## Qué muestra

**El estado**, en grande y con color:

| Estado | Color | Significa |
|---|---|---|
| REPOSO | Verde | Válvula cerrada, nivel correcto |
| CONFIRMANDO | Ámbar | Señal de nivel bajo, comprobando que se mantiene |
| LLENANDO | Azul | Válvula abierta |
| BLOQUEADO | Rojo | Avería detectada, esperando intervención |

Debajo del estado aparece el motivo cuando lo hay: *descartado*, *nivel alcanzado*, *tiempo maximo superado*.

**Las cuatro cifras:**

- **Litros acumulados** — total medido desde que arrancó el nodo. Solo aparece si `USAR_CAUDALIMETRO` está activado.
- **Nivel en el skimmer** — bajo o correcto, según el flotador.
- **Último llenado** — litros y duración del último ciclo completado.
- **Último latido** — cuánto hace que el nodo dio señales de vida. El nodo emite un latido cada minuto; si este valor crece sin parar, la conexión se ha perdido.

**El registro de eventos**, con la hora de llegada de cada mensaje y coloreado según el tipo.

---

## Los dos botones

**Consultar estado** pide al nodo que informe de su situación actual. Útil al conectar o después de un rato sin actividad.

**Desbloquear** solo se activa cuando el sistema está en BLOQUEADO. Levanta el bloqueo y devuelve el nodo a reposo.

No hay ningún botón para abrir la válvula, **y es deliberado**. El protocolo del nodo no admite ese comando: la única forma de que entre agua es que el propio nodo lo decida a partir de su sensor. Así, ningún fallo del cliente ni ninguna conexión ajena pueden provocar un llenado.

---

## Si algo no va

**No aparece «Piscina» en la lista de dispositivos**

Casi siempre es que ya hay alguien conectado. Cierra nRF Connect en el móvil y cualquier otra pestaña con el panel abierto. Comprueba también que el nodo está encendido y que el Bluetooth del equipo está activo.

**Error de contexto seguro al pulsar Conectar**

Web Bluetooth exige un origen seguro, y según la versión del navegador abrir el archivo directamente no basta. Sírvelo desde localhost: abre una terminal en la carpeta del archivo y ejecuta

```bash
python -m http.server 8000
```

Después entra en `http://localhost:8000/panel_piscina.html`.

**Conecta pero no llega nada**

Mueve el flotador: si el nodo está en reposo y nada cambia, no tiene por qué emitir. En cualquier caso, cada minuto debe llegar un latido. Si ni eso llega, pulsa *Consultar estado*.

**No aparecen los litros**

El nodo solo los envía si `USAR_CAUDALIMETRO` está puesto a `true` en el sketch.

**Se desconecta solo**

Acércate al nodo. El alcance de BLE a través de paredes es corto. El panel reintenta y lo avisa en el registro.

---

## Cómo saber de quién es la culpa

Si el panel falla, **nRF Connect es la herramienta de diagnóstico**. Conecta con él al nodo y mira si llegan los mensajes:

- Si en nRF Connect **sí llegan** y en el panel no, el problema está en el panel o en el navegador.
- Si **no llegan en ninguno**, el problema está en el nodo.

Recuerda cerrar uno antes de abrir el otro.

---

## Cómo funciona por dentro

El nodo publica sus eventos como **líneas de texto** sobre el servicio UART de Nordic, un perfil estándar de BLE. El panel actúa como central: se conecta, se suscribe a las notificaciones de la característica TX y va interpretando cada línea para actualizar la pantalla.

Como las notificaciones BLE llegan troceadas y una línea puede partirse entre dos paquetes, el panel acumula lo que recibe y solo procesa los trozos terminados en salto de línea.

Que el formato sea texto plano sobre un servicio estándar es lo que permitió escribir este cliente sin tocar el firmware, y lo que permitiría escribir mañana otro distinto.
