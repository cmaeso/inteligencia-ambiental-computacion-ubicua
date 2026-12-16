// 02 - Prueba del relé, el LED y el zumbador
// Relé: IN a D0, VCC a 5V, GND a GND (sin la electroválvula conectada).
// LED + 220 ohm en D3. Zumbador activo en D4 (+ a D4, - a GND).
// Cada 2 s el relé cambia de estado: debe oírse el clic.

#include <Adafruit_TinyUSB.h>

const int PIN_RELE     = D0;
const int PIN_LED      = D3;
const int PIN_ZUMBADOR = D4;

// true si el jumper del módulo está en "High". Si el relé hace
// lo contrario de lo esperado, pon el jumper en "Low" y cambia esto a false.
const bool RELE_ACTIVO_ALTO = true;

bool activo = false;

void ponerRele(bool on) {
  digitalWrite(PIN_RELE, (on == RELE_ACTIVO_ALTO) ? HIGH : LOW);
}

void setup() {
  pinMode(PIN_RELE, OUTPUT);
  ponerRele(false);
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_ZUMBADOR, OUTPUT);
  Serial.begin(115200);
  while (!Serial && millis() < 3000) delay(10);
  Serial.println("Prueba de relé, LED y zumbador");
}

void loop() {
  activo = !activo;
  ponerRele(activo);
  digitalWrite(PIN_LED, activo);
  Serial.println(activo ? "relé ACTIVADO" : "relé en reposo");

  if (activo) {                       // pitido corto al activar
    digitalWrite(PIN_ZUMBADOR, HIGH);
    delay(150);
    digitalWrite(PIN_ZUMBADOR, LOW);
    delay(1850);
  } else {
    delay(2000);
  }
}
