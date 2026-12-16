// 03 - Prueba y calibración del caudalímetro
// Cable rojo a 5V, negro a GND, amarillo a D2 (con 10 kΩ de D2 a 3V3).
//
// Sin agua: sopla por la tubería; la turbina gira y se cuentan pulsos.
// Calibración: llena un recipiente de volumen conocido (p. ej. 5 L) y mira
// los pulsos totales. PULSOS_POR_LITRO = pulsos totales / litros.
// Cualquier tecla en el monitor serie pone el contador a cero.

#include <Adafruit_TinyUSB.h>

const int PIN_CAUDAL = D2;

// Valor típico de un YF-S201 (F = 7,5 · caudal en L/min). El tuyo puede
// ser distinto: calibra y cambia este número.
const float PULSOS_POR_LITRO = 450.0;

volatile unsigned long pulsos = 0;
void contarPulso() { pulsos++; }

unsigned long tUltimo = 0;
unsigned long pulsosAntes = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial && millis() < 3000) delay(10);
  pinMode(PIN_CAUDAL, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_CAUDAL), contarPulso, FALLING);
  Serial.println("Caudalímetro listo. Una tecla = contador a cero");
}

void loop() {
  if (Serial.available()) {
    while (Serial.available()) Serial.read();
    pulsos = 0;
    pulsosAntes = 0;
    Serial.println("contador a cero");
  }

  if (millis() - tUltimo >= 1000) {
    tUltimo = millis();
    unsigned long p = pulsos;            // lectura de 32 bits: atómica en este micro
    unsigned long delta = p - pulsosAntes;
    pulsosAntes = p;

    float lMin   = delta * 60.0 / PULSOS_POR_LITRO;
    float litros = p / PULSOS_POR_LITRO;

    Serial.print("pulsos/s: ");   Serial.print(delta);
    Serial.print("  L/min: ");    Serial.print(lMin, 2);
    Serial.print("  pulsos totales: "); Serial.print(p);
    Serial.print("  litros: ");   Serial.println(litros, 2);
  }
}
