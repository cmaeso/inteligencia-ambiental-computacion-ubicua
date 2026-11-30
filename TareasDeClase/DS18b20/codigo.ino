// Lectura del sensor de temperatura DS18B20 con una XIAO ESP32C6
// Protocolo 1-Wire con la librería OneWireNg (de Piotr Stolarz)
//
// Conexión (cara plana del sensor hacia nosotros):
//   pata izquierda (GND) -> GND de la XIAO
//   pata central   (DQ)  -> D2 de la XIAO
//   pata derecha   (VDD) -> 3V3 de la XIAO
//   resistencia de 4,7 kOhm entre DQ y 3V3 (pull-up del bus)

#include "OneWireNg_CurrentPlatform.h"
#include "drivers/DSTherm.h"
#include "utils/Placeholder.h"

#define OW_PIN D2   // pin de datos del bus 1-Wire

static Placeholder<OneWireNg_CurrentPlatform> ow;

// Prepara el bus 1-Wire en el pin de datos
void beginDs18b20() {
  new (&ow) OneWireNg_CurrentPlatform(OW_PIN, false);
}

// Lee la temperatura y la devuelve en grados centígrados (float)
float leerDs18b20() {
  DSTherm drv(ow);

  // 1. Ordena a todos los sensores del bus medir (comandos CCh + 44h)
  drv.convertTempAll(DSTherm::MAX_CONV_TIME, false);

  // 2. Lee el scratchpad del único sensor y comprueba el CRC
  static Placeholder<DSTherm::Scratchpad> scrpd;
  if (drv.readScratchpadSingle(scrpd) == OneWireNg::EC_SUCCESS) {
    // 3. El DS18B20 da la temperatura en dieciseisavos de grado
    return scrpd->getTemp2() / 16.0;
  }

  return NAN;   // no hay sensor o el CRC no es correcto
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
