// 04 - Prueba de Bluetooth (servicio UART de Nordic)
// El XIAO se anuncia como "Piscina" y manda "ping N" cada 2 s.
// Pruébalo con la app nRF Connect o nRF Toolbox en el móvil, o con la
// Raspberry Pi. Lo que le envíes se muestra por el monitor serie.

#include <Adafruit_TinyUSB.h>
#include <bluefruit.h>

BLEUart bleuart;
unsigned long tUltimo = 0;
unsigned long n = 0;

void iniciarBLE() {
  Bluefruit.autoConnLed(false);
  Bluefruit.begin();
  Bluefruit.setTxPower(4);
  Bluefruit.setName("Piscina");
  bleuart.begin();

  Bluefruit.Advertising.addFlags(BLE_GAP_ADV_FLAGS_LE_ONLY_GENERAL_DISC_MODE);
  Bluefruit.Advertising.addTxPower();
  Bluefruit.Advertising.addService(bleuart);
  Bluefruit.ScanResponse.addName();
  Bluefruit.Advertising.restartOnDisconnect(true);
  Bluefruit.Advertising.setInterval(32, 244);
  Bluefruit.Advertising.setFastTimeout(30);
  Bluefruit.Advertising.start(0);
}

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) delay(10);
  iniciarBLE();
  Serial.println("Anunciando como 'Piscina'");
}

void loop() {
  while (bleuart.available()) {
    Serial.write(bleuart.read());
  }

  if (millis() - tUltimo >= 2000) {
    tUltimo = millis();
    n++;
    String s = "ping " + String(n);
    Serial.println(s);
    if (Bluefruit.connected() && bleuart.notifyEnabled()) bleuart.println(s);
  }
}
