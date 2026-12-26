// HolaEsp: el ESP recibe "on" / "off" por el puerto serie y enciende o apaga su LED.
// Placa: XIAO ESP32C6
//
// Conexión con la Raspberry Pi (TX y RX cruzados, GND común):
//   Raspberry pin 8  (TX)  -> D7 (RX) de la XIAO
//   Raspberry pin 6  (GND) -> GND de la XIAO

const int LED = LED_BUILTIN;   // LED "USER" de la placa (en la XIAO se enciende con LOW)

void setup() {
  Serial.begin(9600);                        // Monitor Serie por USB
  Serial1.begin(9600, SERIAL_8N1, D7, D6);   // UART hacia la Raspberry: RX = D7, TX = D6
  pinMode(LED, OUTPUT);
  digitalWrite(LED, HIGH);                   // empieza apagado
  Serial.println("Esperando ordenes...");
}

void loop() {
  if (Serial1.available()) {
    String orden = Serial1.readStringUntil('\n');
    orden.trim();                            // quita espacios y saltos de línea
    Serial.println("Recibido: " + orden);

    if (orden == "on") {
      digitalWrite(LED, LOW);                // encender
    } else if (orden == "off") {
      digitalWrite(LED, HIGH);               // apagar
    }
  }
}
