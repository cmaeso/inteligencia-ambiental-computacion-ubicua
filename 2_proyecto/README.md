# Firmware y cliente

Código del nodo de llenado y del panel de control.

---

## Qué hay aquí

| Carpeta | Qué es |
|---|---|
| `01_test_flotador/` | Lectura del flotador y antirrebote |
| `02_test_rele_led_zumbador/` | Actuación sobre el relé e indicadores |
| `03_test_caudalimetro/` | Conteo de pulsos y calibración |
| `04_test_ble/` | Anuncio Bluetooth y envío de mensajes |
| `05_piscina_final/` | **Sistema completo**, con los parámetros en el código |
| `06_piscina_config/` | Sistema completo, con los parámetros en un **archivo de configuración** |
| `panel/` | Cliente de escritorio por Web Bluetooth |
| `config.txt` | Ejemplo del archivo de configuración que genera el sketch 06 |

Los cuatro primeros son pruebas por separado: sirvieron para validar cada pieza antes de juntarlas, y se conservan porque permiten aislar un fallo si algo deja de funcionar.

---

## Hardware

- Microcontrolador **Seeed XIAO nRF52840**
- Interruptor de flotador **ZP4510**
- Módulo de relé de 1 canal, bobina de 5 V
- Electroválvula 12 V CC normalmente cerrada, G1/2"
- Caudalímetro de efecto Hall, G3/4"
- LED con resistencia de 220 Ω y zumbador activo

### Conexiones

| Señal | Pin | Notas |
|---|---|---|
| Flotador | D1 y GND | Pull-up interna; el contacto cierra a GND |
| Relé, señal | D0 | Activo alto: HIGH abre la válvula |
| Relé, alimentación | 5V y GND | La bobina es de 5 V, no de 3,3 V |
| Caudalímetro, señal | D2 | Interrupción en flanco de bajada |
| Caudalímetro, alimentación | 5V y GND | Cables rojo y negro |
| LED | D3, con 220 Ω a GND | Pata larga hacia la resistencia |
| Zumbador | D4 y GND | |

Circuito de potencia, **separado del anterior**: fuente de 12 V al **COM** del relé, **NO** a un terminal de la válvula, y el otro terminal al negativo de la fuente. La válvula es una bobina, de modo que la polaridad es indiferente. **Las masas de los dos circuitos no se unen**: esa separación es la función del relé.

---

## Entorno

- Arduino IDE con el paquete de placas de Seeed para nRF52
- Placa: *Seeed XIAO nRF52840*
- Librerías: `Adafruit_TinyUSB` y `bluefruit`
- Monitor serie a **115200 baudios**

Dos incidencias documentadas:

**Colisión de nombres.** La variante de Seeed ya define `PIN_LED` como el LED interno de la placa, así que declarar una variable con ese nombre no compila. Aquí se llama `PIN_LUZ`.

**Cambio de puerto al subir.** La placa tiene dos identidades USB, una en modo aplicación y otra en bootloader, por lo que el número de puerto cambia al reiniciarse. Si el IDE da error de puerto: desconectar, volver a conectar y seleccionar el puerto otra vez.

---

## Configuración

El sketch **05** lleva los parámetros como constantes en el código: cambiarlos exige recompilar.

El sketch **06** los lee de un archivo `/config.txt` en la memoria interna de la placa. Si el archivo no existe, lo crea con los valores por defecto al arrancar.

### Comandos

Funcionan igual por el monitor serie y por Bluetooth:

| Entrada | Efecto |
|---|---|
| `e` | Informa del estado |
| `c` | Muestra la configuración actual *(solo en el 06)* |
| `clave = valor` | Cambia un parámetro y lo guarda *(solo en el 06)* |
| Cualquier otra tecla | Desbloquea si está BLOQUEADO |

Ejemplo:

```
T_MAX_LLENADO = 900000
```

El cambio se guarda en el archivo y sobrevive al reinicio.

### Parámetros

| Clave | Por defecto | Qué controla |
|---|---|---|
| `T_ANTIRREBOTE` | 200 ms | Tiempo que una lectura debe mantenerse estable |
| `T_CONFIRMACION` | 12 s | Ventana durante la que la señal debe sostenerse |
| `T_MAX_LLENADO` | 60 s | Duración máxima de un llenado |
| `T_REPOSO_SANO` | 30 s | Reposo que reinicia el contador de llenados |
| `T_SIN_CAUDAL` | 15 s | Válvula abierta sin que pase agua |
| `PULSOS_MIN_CAUDAL` | 20 | Pulsos mínimos para dar el caudal por bueno |
| `T_LATIDO` | 60 s | Intervalo entre mensajes de «sigo vivo» |
| `PULSOS_POR_LITRO` | 450 | **Calibrar**: depende del caudalímetro |
| `MAX_LLENADOS_SEGUIDOS` | 3 | Llenados encadenados tolerados |

Los valores de tiempo están reducidos para que el comportamiento sea observable en una demostración. En explotación, la confirmación y el llenado máximo serían de minutos.

### Opciones de compilación

Estas siguen en el código, porque dependen del montaje y no de la instalación:

| Opción | Efecto |
|---|---|
| `RELE_ACTIVO_ALTO` | `true` si el jumper del relé está en *High* |
| `USAR_CAUDALIMETRO` | `false` deshabilita el caudal y el bloqueo por falta de caudal |
| `USAR_ZUMBADOR` | `false` silencia la alarma |
| `SIMULAR_FLOTADOR` | `true` sustituye la lectura del pin por un nivel simulado |

> **Para probar la lógica en seco**, sin agua, hay que poner `USAR_CAUDALIMETRO = false`. Con el caudalímetro activado y sin circulación, el bloqueo por falta de caudal salta a los 15 s y nunca se llega al tiempo máximo de llenado.

---

## Calibrar el caudalímetro

1. Cargar `03_test_caudalimetro`.
2. Poner el contador a cero enviando cualquier tecla.
3. Hacer pasar un volumen conocido de agua.
4. `PULSOS_POR_LITRO` = pulsos totales ÷ litros.

El caudalímetro es una turbina y funciona por gravedad: basta vaciar una botella de volumen conocido, sin necesidad de presión de red. Conviene repetir tres veces y promediar.

---

## Estados

```
REPOSO ──► CONFIRMANDO ──► LLENANDO ──► REPOSO
              │                │
              ▼                ▼
      REPOSO (descartado)  BLOQUEADO
```

| Estado | LED |
|---|---|
| REPOSO | Destello corto cada 4 s |
| CONFIRMANDO | Parpadeo lento |
| LLENANDO | Fijo |
| BLOQUEADO | Parpadeo rápido, y el zumbador suena |

En BLOQUEADO la válvula queda cerrada y el sistema no reintenta por su cuenta.

Los tiempos se miden comparando `millis()` contra una marca temporal. **No se usa `delay()` en ningún punto**, de modo que el nodo sigue atendiendo el sensor, el puerto serie y el Bluetooth mientras cuenta.

---

## Nota sobre la lectura del sensor

Toda la lectura del nivel está encapsulada en `actualizarSensor()` y `faltaAgua()`. El resto del programa no accede al pin, de modo que cambiar de sensor no obliga a tocar la lógica de control.
