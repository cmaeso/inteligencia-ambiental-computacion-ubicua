// Encoder: interfaz del programador de riego "splendid" con un encoder rotativo y su pulsador.
//  - Girar: ajusta un factor entre 0.5 y 2.0 que multiplica el agua que recomienda la API.
//  - Click: añade 5 litros en ese momento.
// Placa: XIAO ESP32C6 · Encoder IT31ENB · Librería: ai-esp32-rotary-encoder (Igor Antolic)
//
// Conexión:
//   Encoder lado de 3 patas: derecha (A) -> D4, centro -> GND, izquierda (B) -> D5
//   Encoder lado de 2 patas: una -> GND, la otra -> D6

#include "AiEsp32RotaryEncoder.h"
#include "Arduino.h"

#define ROTARY_ENCODER_A_PIN      D4
#define ROTARY_ENCODER_B_PIN      D5
#define ROTARY_ENCODER_BUTTON_PIN D6
#define ROTARY_ENCODER_VCC_PIN    -1   // el encoder no tiene VCC
#define ROTARY_ENCODER_STEPS      4    // probar 1, 2 o 4 según el encoder

AiEsp32RotaryEncoder rotaryEncoder = AiEsp32RotaryEncoder(
  ROTARY_ENCODER_A_PIN, ROTARY_ENCODER_B_PIN, ROTARY_ENCODER_BUTTON_PIN,
  ROTARY_ENCODER_VCC_PIN, ROTARY_ENCODER_STEPS,
  false);   // false = pines A y B en pull-up (por defecto la librería usa pull-down)

// Litros que recomienda la API (aquí, un valor simulado)
const float LITROS_API = 100.0;
const float LITROS_CLICK = 5.0;

float litrosExtra = 0;   // litros añadidos con el pulsador

void IRAM_ATTR readEncoderISR() {
  rotaryEncoder.readEncoder_ISR();
}

// El encoder trabaja con enteros: 5..20 equivale a un factor 0.5..2.0
float factorActual() {
  return rotaryEncoder.readEncoder() / 10.0;
}

void mostrar() {
  float factor = factorActual();
  float litros = LITROS_API * factor + litrosExtra;
  Serial.print("Factor: ");
  Serial.print(factor, 1);
  Serial.print("  |  API: ");
  Serial.print(LITROS_API, 0);
  Serial.print(" L x ");
  Serial.print(factor, 1);
  Serial.print("  +  extra: ");
  Serial.print(litrosExtra, 0);
  Serial.print(" L  =  TOTAL: ");
  Serial.print(litros, 1);
  Serial.println(" L");
}

void alPulsar() {
  static unsigned long ultimaPulsacion = 0;
  if (millis() - ultimaPulsacion < 500) return;   // antirrebote
  ultimaPulsacion = millis();

  litrosExtra += LITROS_CLICK;
  Serial.println(">> +5 litros");
  mostrar();
}

void setup() {
  Serial.begin(9600);

  // Pull-up interno: A y B quedan en alto y el encoder los lleva a GND al girar
  pinMode(ROTARY_ENCODER_A_PIN, INPUT_PULLUP);
  pinMode(ROTARY_ENCODER_B_PIN, INPUT_PULLUP);

  rotaryEncoder.begin();
  rotaryEncoder.setup(readEncoderISR);
  rotaryEncoder.setBoundaries(5, 20, false);   // 0.5 .. 2.0, sin dar la vuelta
  rotaryEncoder.disableAcceleration();         // de 0.1 en 0.1
  rotaryEncoder.setEncoderValue(10);           // empieza en factor 1.0

  mostrar();
}

void loop() {
  if (rotaryEncoder.encoderChanged()) {
    mostrar();
  }
  if (rotaryEncoder.isEncoderButtonClicked()) {
    alPulsar();
  }
  delay(50);
}
