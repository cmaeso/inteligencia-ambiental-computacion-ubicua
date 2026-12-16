// 01 - Prueba del flotador
// Cableado: un hilo a D1 y el otro a GND. Sin resistencias.
// Sirve para saber con qué posición del flotador se cierra el contacto.

#include <Adafruit_TinyUSB.h>

const int PIN_FLOTADOR = D1;

bool anterior = false;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) delay(10);
  pinMode(PIN_FLOTADOR, INPUT_PULLUP);
  anterior = (digitalRead(PIN_FLOTADOR) == LOW);
  Serial.println(anterior ? "contacto CERRADO (LOW)" : "contacto ABIERTO (HIGH)");
}

void loop() {
  bool cerrado = (digitalRead(PIN_FLOTADOR) == LOW);
  if (cerrado != anterior) {
    anterior = cerrado;
    Serial.println(cerrado ? "contacto CERRADO (LOW)" : "contacto ABIERTO (HIGH)");
  }
  delay(20);
}
