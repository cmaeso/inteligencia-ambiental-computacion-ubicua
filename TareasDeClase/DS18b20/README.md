# Sensor de temperatura DS18B20

## Introducción

Utilizauna placa **XIAO ESP32C6** y el sensor **DS18B20**. El sensor usa el protocolo **1-Wire**: solo necesita un cable de datos, además de la alimentación y la masa. Para leerlo he usado la librería **OneWireNg** en Arduino IDE. La temperatura sale cada segundo en el Monitor Serie.

## Montaje

![Montaje del sensor DS18B20 con la XIAO ESP32C6](foto.jpg)

En la foto se ve el sensor en la protoboard, con la cara plana hacia delante, conectado a la XIAO con tres cables:

| Pata del sensor | Pin de la XIAO |
|---|---|
| Izquierda (GND) | GND |
| Centro (DQ, datos) | D2 |
| Derecha (VDD) | 3V3 |

También hay una **resistencia de 4,7 kΩ** entre la pata de datos (DQ) y 3V3. Es la resistencia de *pull-up*, que mantiene la línea de datos en alto cuando no se usa.

## Código

```cpp
#include "OneWireNg_CurrentPlatform.h"
#include "drivers/DSTherm.h"
#include "utils/Placeholder.h"

#define OW_PIN D2   // pin de datos del bus 1-Wire

static Placeholder<OneWireNg_CurrentPlatform> ow;

// Prepara el bus 1-Wire
void beginDs18b20() {
  new (&ow) OneWireNg_CurrentPlatform(OW_PIN, false);
}

// Lee la temperatura y la devuelve en grados
float leerDs18b20() {
  DSTherm drv(ow);
  drv.convertTempAll(DSTherm::MAX_CONV_TIME, false);  // el sensor mide

  static Placeholder<DSTherm::Scratchpad> scrpd;
  if (drv.readScratchpadSingle(scrpd) == OneWireNg::EC_SUCCESS) {
    return scrpd->getTemp2() / 16.0;  // viene en 1/16 de grado
  }
  return NAN;   // si no lee el sensor
}

void setup() {
  Serial.begin(9600);
  beginDs18b20();
}

void loop() {
  Serial.print("Temperatura: ");
  Serial.print(leerDs18b20());
  Serial.println(" C");
  delay(1000);
}
```
