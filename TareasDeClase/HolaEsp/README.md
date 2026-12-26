# HolaEsp: encender el LED del ESP desde el navegador

## Qué hace

La Raspberry Pi publica una pequeña API web con **bottle** que tiene dos direcciones:

- `http://IP_DE_LA_RASPBERRY:8080/on`
- `http://IP_DE_LA_RASPBERRY:8080/off`

Al abrir una de ellas en el navegador, la Raspberry envía la orden `on` u `off` al ESP por el **puerto serie (UART)**, y el ESP enciende o apaga su LED.

```
Navegador ──HTTP──► Raspberry (bottle) ──UART──► XIAO ESP32C6 ──► LED
```

## Montaje

![Montaje de la Raspberry y la XIAO](foto.jpg)

| Raspberry Pi | XIAO ESP32C6 |
|---|---|
| Pin 8 (TX) | D7 (RX) |
| Pin 6 (GND) | GND |

- Solo hacen falta **dos cables**, porque la comunicación va en un sentido: la Raspberry envía y el ESP recibe. El TX de la Raspberry va al RX del ESP, y el **GND tiene que ser común**.
- Se usa el **LED de usuario** de la propia XIAO (`LED_BUILTIN`), que se enciende con `LOW`.
- Los dos trabajan a **3,3 V**, así que se pueden unir directamente.
- Los dos programas usan la misma velocidad: **9600 baudios**.
- En la Raspberry hay que activar el puerto serie con `sudo raspi-config` → *Interface Options* → *Serial Port* (login shell: **No**; hardware: **Sí**).

## Cómo ejecutarlo

1. Subir [`esp_led/esp_led.ino`](esp_led/esp_led.ino) a la XIAO con Arduino IDE.
2. En la Raspberry:
   ```
   sudo apt install python3-bottle python3-serial
   python3 api.py
   ```
3. Abrir en el navegador `http://vc.local:8080/on` y `/off` (o con la IP de la Raspberry en lugar de `vc.local`).

## Código del ESP

```cpp
const int LED = LED_BUILTIN;   // LED "USER" de la placa (se enciende con LOW)

void setup() {
  Serial.begin(9600);                        // Monitor Serie por USB
  Serial1.begin(9600, SERIAL_8N1, D7, D6);   // UART hacia la Raspberry
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);                   // empieza apagado
}

void loop() {
  if (Serial1.available()) {
    String orden = Serial1.readStringUntil('\n');
    orden.trim();
    Serial.println("Recibido: " + orden);

    if (orden == "on") {
      digitalWrite(LED, LOW);                // encender
    } else if (orden == "off") {
      digitalWrite(LED, HIGH);               // apagar
    }
  }
}
```

## Código de la Raspberry

```python
from bottle import route, run
import serial

ser = serial.Serial('/dev/serial0', 9600, timeout=1)

def enviar(orden):
    ser.write((orden + "\n").encode('utf-8'))

@route('/on')
def encender():
    enviar("on")
    return 'LED encendido'

@route('/off')
def apagar():
    enviar("off")
    return 'LED apagado'

run(host='0.0.0.0', port=8080)
```

## Captura

![Navegador encendiendo el LED](captura.png)
