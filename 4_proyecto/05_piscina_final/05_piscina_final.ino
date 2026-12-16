/*
  Llenado automático de piscina - XIAO nRF52840

  Pines:
    D0  relé (IN)               D3  LED (+ 220 ohm)
    D1  flotador (a GND)        D4  zumbador activo
    D2  caudalímetro (señal)

  Estados: REPOSO -> CONFIRMANDO -> LLENANDO -> REPOSO, y BLOQUEADO.
  La lógica es local: el Bluetooth solo avisa, nunca decide.

  Por el monitor serie y por Bluetooth (UART de Nordic):
    'e'        informa del estado
    otra tecla desbloquea si está BLOQUEADO
               (y alterna el nivel simulado si SIMULAR_FLOTADOR es true)
*/

#include <Adafruit_TinyUSB.h>
#include <bluefruit.h>

// --- Pines -----------------------------------------------------------------

const int PIN_VALVULA  = D0;   // relé: activo abre la electroválvula
const int PIN_FLOTADOR = D1;   // flotador de nivel mínimo
const int PIN_CAUDAL   = D2;   // caudalímetro (cable amarillo)
const int PIN_LED      = D3;
const int PIN_ZUMBADOR = D4;

// --- Opciones --------------------------------------------------------------

const bool RELE_ACTIVO_ALTO  = true;   // jumper del relé en "High"
const bool USAR_CAUDALIMETRO = true;   // false en el banco sin caudalímetro
const bool USAR_ZUMBADOR     = true;
const bool SIMULAR_FLOTADOR  = false;  // plan B: nivel simulado desde el teclado

// --- Tiempos y límites -----------------------------------------------------

// Valores de demostración. En explotación, confirmación y llenado máximo
// serían de minutos, no de segundos.
const unsigned long T_ANTIRREBOTE   = 200;     // ms para dar por buena una lectura
const unsigned long T_CONFIRMACION  = 12000;   // ms que debe mantenerse la señal
const unsigned long T_MAX_LLENADO   = 60000;   // ms máximos de un llenado
const unsigned long T_REPOSO_SANO   = 30000;   // ms en reposo que cuentan como normalidad
const int MAX_LLENADOS_SEGUIDOS     = 3;       // llenados encadenados tolerados

// Caudalímetro
const float PULSOS_POR_LITRO        = 450.0;   // CALIBRAR (ver sketch 03)
const unsigned long T_SIN_CAUDAL    = 15000;   // ms con la válvula abierta sin que pase agua
const unsigned long PULSOS_MIN_CAUDAL = 20;    // pulsos mínimos para dar por bueno el caudal

const unsigned long T_LATIDO        = 60000;   // ms entre mensajes de "sigo vivo"

// --- Estado ----------------------------------------------------------------

enum Estado { REPOSO, CONFIRMANDO, LLENANDO, BLOQUEADO };
const char* NOMBRES[] = { "REPOSO", "CONFIRMANDO", "LLENANDO", "BLOQUEADO" };

Estado estado = REPOSO;
unsigned long tEstado = 0;         // instante en que se entró en el estado

bool simulado = false;             // nivel simulado (plan B)

int llenadosSeguidos = 0;
unsigned long tFinLlenado = 0;     // instante en que terminó el último llenado

// --- Bluetooth -------------------------------------------------------------

BLEUart bleuart;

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

// Todo mensaje sale por el monitor serie y, si hay alguien conectado, por BLE.
void evento(const String& s) {
  if (Serial) Serial.println(s);
  if (Bluefruit.connected() && bleuart.notifyEnabled()) bleuart.println(s);
}

// --- Caudalímetro ----------------------------------------------------------

volatile unsigned long pulsos = 0;
unsigned long pulsosInicioLlenado = 0;

void contarPulso() { pulsos++; }

unsigned long leerPulsos() { return pulsos; }   // 32 bits: lectura atómica

float litrosTotales() { return leerPulsos() / PULSOS_POR_LITRO; }

// --- Sensor de nivel -------------------------------------------------------

bool lecturaCruda   = false;       // lo que dice el pin ahora mismo
bool lecturaEstable = false;       // lo que damos por bueno
unsigned long tCambio = 0;         // instante del último cambio en la cruda

// Antirrebote: el contacto del flotador vibra al conmutar, así que solo
// aceptamos una lectura cuando lleva un rato sin cambiar.
void actualizarSensor() {
  bool cruda = SIMULAR_FLOTADOR ? simulado
                                : (digitalRead(PIN_FLOTADOR) == LOW);

  if (cruda != lecturaCruda) {
    lecturaCruda = cruda;
    tCambio = millis();
  }

  if (millis() - tCambio >= T_ANTIRREBOTE && lecturaEstable != lecturaCruda) {
    lecturaEstable = lecturaCruda;
    evento(lecturaEstable ? "   sensor: falta agua" : "   sensor: nivel correcto");
  }
}

// Única función que consulta el nivel. El resto del programa no lee el pin.
bool faltaAgua() {
  return lecturaEstable;
}

// --- Actuador --------------------------------------------------------------

void abrirValvula(bool abrir) {
  digitalWrite(PIN_VALVULA, (abrir == RELE_ACTIVO_ALTO) ? HIGH : LOW);
}

// --- Utilidades ------------------------------------------------------------

void cambiarEstado(Estado nuevo, const char* texto) {
  estado = nuevo;
  tEstado = millis();
  evento(texto);
}

void bloquear(const char* motivo) {
  abrirValvula(false);
  cambiarEstado(BLOQUEADO, motivo);
}

// Resumen de un llenado (o de un intento). Debe llamarse antes de cambiar de
// estado, mientras tEstado sigue marcando el inicio del llenado.
void informarLlenado(const char* etiqueta, unsigned long ahora) {
  String s = String(etiqueta) + " seg=" + String((ahora - tEstado) / 1000);
  if (USAR_CAUDALIMETRO) {
    s += " litros=" + String((leerPulsos() - pulsosInicioLlenado) / PULSOS_POR_LITRO, 2);
    s += " total=" + String(litrosTotales(), 1);
  }
  evento(s);
}

void enviarEstado(const char* etiqueta) {
  String s = String(etiqueta) + " " + NOMBRES[estado];
  s += faltaAgua() ? " nivel=bajo" : " nivel=ok";
  if (USAR_CAUDALIMETRO) s += " total=" + String(litrosTotales(), 1);
  evento(s);
}

// LED y zumbador según el estado. Sin delay(): solo miran el reloj.
void actualizarIndicadores(unsigned long ahora) {
  bool led = false;
  switch (estado) {
    case REPOSO:      led = (ahora % 4000) < 50;  break;   // destello de "vivo"
    case CONFIRMANDO: led = (ahora / 250) % 2;    break;   // parpadeo lento
    case LLENANDO:    led = true;                 break;   // fijo
    case BLOQUEADO:   led = (ahora / 100) % 2;    break;   // parpadeo rápido
  }
  digitalWrite(PIN_LED, led);

  bool pita = USAR_ZUMBADOR && estado == BLOQUEADO && (ahora % 5000) < 200;
  digitalWrite(PIN_ZUMBADOR, pita);
}

// Mismos comandos desde el monitor serie y desde Bluetooth.
void procesarComando(char c) {
  if (c == '\n' || c == '\r' || c == ' ') return;

  if (c == 'e' || c == 'E') {
    enviarEstado("ESTADO");
    return;
  }

  if (estado == BLOQUEADO) {
    llenadosSeguidos = 0;
    cambiarEstado(REPOSO, "REPOSO (desbloqueado a mano)");
    return;
  }

  if (SIMULAR_FLOTADOR) {
    simulado = !simulado;
    evento(simulado ? "   simulado: falta agua" : "   simulado: nivel correcto");
  }
}

// --- Programa --------------------------------------------------------------

void setup() {
  pinMode(PIN_VALVULA, OUTPUT);
  abrirValvula(false);                        // en reposo la válvula queda cerrada
  pinMode(PIN_LED, OUTPUT);
  pinMode(PIN_ZUMBADOR, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  digitalWrite(PIN_ZUMBADOR, LOW);

  pinMode(PIN_FLOTADOR, INPUT_PULLUP);

  if (USAR_CAUDALIMETRO) {
    pinMode(PIN_CAUDAL, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_CAUDAL), contarPulso, FALLING);
  }

  Serial.begin(115200);
  iniciarBLE();
  cambiarEstado(REPOSO, "REPOSO");
}

void loop() {
  while (Serial.available()) procesarComando((char)Serial.read());
  while (bleuart.available()) procesarComando((char)bleuart.read());

  actualizarSensor();

  unsigned long ahora = millis();

  switch (estado) {

    case REPOSO:
      abrirValvula(false);
      if (faltaAgua()) {
        cambiarEstado(CONFIRMANDO, "CONFIRMANDO");
      }
      break;

    case CONFIRMANDO:
      abrirValvula(false);
      if (!faltaAgua()) {
        // La señal no se ha mantenido: era oleaje, no falta de agua
        cambiarEstado(REPOSO, "REPOSO (descartado)");
      } else if (ahora - tEstado >= T_CONFIRMACION) {
        // Si lleva un buen rato en reposo, los llenados anteriores no cuentan
        if (ahora - tFinLlenado >= T_REPOSO_SANO) llenadosSeguidos = 0;
        llenadosSeguidos++;
        if (llenadosSeguidos > MAX_LLENADOS_SEGUIDOS) {
          bloquear("BLOQUEADO: demasiados llenados seguidos");
        } else {
          pulsosInicioLlenado = leerPulsos();
          cambiarEstado(LLENANDO, "LLENANDO");
        }
      }
      break;

    case LLENANDO:
      abrirValvula(true);                      // se abre y sigue abierta hasta el nivel
      if (!faltaAgua()) {
        abrirValvula(false);
        tFinLlenado = ahora;
        informarLlenado("LLENADO", ahora);
        cambiarEstado(REPOSO, "REPOSO (nivel alcanzado)");
      } else if (ahora - tEstado >= T_MAX_LLENADO) {
        // Se ha llenado el tiempo máximo y el nivel no sube.
        // Algo va mal: sin suministro, grifo cerrado o fuga.
        informarLlenado("LLENADO_INCOMPLETO", ahora);
        bloquear("BLOQUEADO: tiempo maximo superado");
      } else if (USAR_CAUDALIMETRO && ahora - tEstado >= T_SIN_CAUDAL &&
                 leerPulsos() - pulsosInicioLlenado < PULSOS_MIN_CAUDAL) {
        // Válvula abierta y no pasa agua: grifo cerrado o válvula atascada
        informarLlenado("LLENADO_INCOMPLETO", ahora);
        bloquear("BLOQUEADO: sin caudal");
      }
      break;

    case BLOQUEADO:
      abrirValvula(false);                     // no se reintenta solo
      break;
  }

  actualizarIndicadores(ahora);

  static unsigned long tLatido = 0;
  if (ahora - tLatido >= T_LATIDO) {
    tLatido = ahora;
    enviarEstado("LATIDO");
  }
}
