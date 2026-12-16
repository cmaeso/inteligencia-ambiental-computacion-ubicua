/*
  Llenado automático de piscina - XIAO nRF52840
  Versión con configuración en archivo.

  Igual que la 05, con una diferencia: los parámetros de instalación no están
  fijados en el código, sino en un archivo de la memoria interna de la placa.

  Al arrancar, el programa lee /config.txt. Si no existe, lo crea con los
  valores por defecto. Así, cambiar el tiempo máximo de llenado o los pulsos
  por litro ya no exige recompilar.

  Comandos, por el monitor serie o por Bluetooth:
    e                      informa del estado
    c                      muestra la configuración actual
    clave = valor          cambia un parámetro y lo guarda
    cualquier otra tecla   desbloquea si está BLOQUEADO
*/

#include <Adafruit_TinyUSB.h>
#include <bluefruit.h>
#include <InternalFileSystem.h>

using namespace Adafruit_LittleFS_Namespace;

const char* ARCHIVO_CONFIG = "/config.txt";

// --- Pines -----------------------------------------------------------------

const int PIN_VALVULA  = D0;
const int PIN_FLOTADOR = D1;
const int PIN_CAUDAL   = D2;
const int PIN_LUZ      = D3;   // ojo: PIN_LED ya lo define la librería de Seeed
const int PIN_ZUMBADOR = D4;

// --- Opciones --------------------------------------------------------------

const bool RELE_ACTIVO_ALTO  = true;
const bool USAR_CAUDALIMETRO = true;
const bool USAR_ZUMBADOR     = true;
const bool SIMULAR_FLOTADOR  = false;

// --- Parámetros configurables ----------------------------------------------
// Ya no son constantes: estos son los valores por defecto, y el archivo de
// configuración los sustituye al arrancar si existe.

unsigned long T_ANTIRREBOTE     = 200;
unsigned long T_CONFIRMACION    = 12000;
unsigned long T_MAX_LLENADO     = 60000;
unsigned long T_REPOSO_SANO     = 30000;
int           MAX_LLENADOS_SEGUIDOS = 3;
float         PULSOS_POR_LITRO  = 450.0;
unsigned long T_SIN_CAUDAL      = 15000;
unsigned long PULSOS_MIN_CAUDAL = 20;
unsigned long T_LATIDO          = 60000;

// --- Estado ----------------------------------------------------------------

enum Estado { REPOSO, CONFIRMANDO, LLENANDO, BLOQUEADO };
const char* NOMBRES[] = { "REPOSO", "CONFIRMANDO", "LLENANDO", "BLOQUEADO" };

Estado estado = REPOSO;
unsigned long tEstado = 0;
bool simulado = false;
int llenadosSeguidos = 0;
unsigned long tFinLlenado = 0;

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

void evento(const String& s) {
  if (Serial) Serial.println(s);
  if (Bluefruit.connected() && bleuart.notifyEnabled()) bleuart.println(s);
}

// --- Configuración ---------------------------------------------------------

// Cada parámetro, con su nombre y dónde vive. Para añadir uno nuevo basta
// con meterlo en esta tabla: el resto del código no cambia.
struct Parametro {
  const char*    nombre;
  unsigned long* entero;
  float*         decimal;
};

Parametro PARAMETROS[] = {
  { "T_ANTIRREBOTE",       &T_ANTIRREBOTE,     nullptr },
  { "T_CONFIRMACION",      &T_CONFIRMACION,    nullptr },
  { "T_MAX_LLENADO",       &T_MAX_LLENADO,     nullptr },
  { "T_REPOSO_SANO",       &T_REPOSO_SANO,     nullptr },
  { "T_SIN_CAUDAL",        &T_SIN_CAUDAL,      nullptr },
  { "PULSOS_MIN_CAUDAL",   &PULSOS_MIN_CAUDAL, nullptr },
  { "T_LATIDO",            &T_LATIDO,          nullptr },
  { "PULSOS_POR_LITRO",    nullptr,            &PULSOS_POR_LITRO },
};
const int N_PARAMETROS = sizeof(PARAMETROS) / sizeof(PARAMETROS[0]);

String textoConfiguracion() {
  String s = "# Configuracion del nodo de llenado\n";
  s += "# Tiempos en milisegundos. Una linea por parametro.\n";
  for (int i = 0; i < N_PARAMETROS; i++) {
    s += String(PARAMETROS[i].nombre) + " = ";
    s += PARAMETROS[i].entero ? String(*PARAMETROS[i].entero)
                              : String(*PARAMETROS[i].decimal, 1);
    s += "\n";
  }
  s += "MAX_LLENADOS_SEGUIDOS = " + String(MAX_LLENADOS_SEGUIDOS) + "\n";
  return s;
}

// Aplica una linea 'clave = valor'. Devuelve false si la clave no existe.
bool aplicarLinea(String linea) {
  linea.trim();
  if (linea.length() == 0 || linea.startsWith("#")) return true;   // comentario

  int igual = linea.indexOf('=');
  if (igual < 0) return false;

  String clave = linea.substring(0, igual);  clave.trim();
  String valor = linea.substring(igual + 1); valor.trim();
  if (valor.length() == 0) return false;

  for (int i = 0; i < N_PARAMETROS; i++) {
    if (clave.equalsIgnoreCase(PARAMETROS[i].nombre)) {
      if (PARAMETROS[i].entero) *PARAMETROS[i].entero = (unsigned long) valor.toInt();
      else                      *PARAMETROS[i].decimal = valor.toFloat();
      return true;
    }
  }

  if (clave.equalsIgnoreCase("MAX_LLENADOS_SEGUIDOS")) {
    MAX_LLENADOS_SEGUIDOS = valor.toInt();
    return true;
  }
  return false;
}

void guardarConfiguracion() {
  InternalFS.remove(ARCHIVO_CONFIG);
  File f(InternalFS);
  if (f.open(ARCHIVO_CONFIG, FILE_O_WRITE)) {
    String t = textoConfiguracion();
    f.write((const uint8_t*) t.c_str(), t.length());
    f.close();
    evento("CONFIG guardada");
  } else {
    evento("CONFIG no se pudo guardar");
  }
}

void cargarConfiguracion() {
  InternalFS.begin();

  File f(InternalFS);
  if (!f.open(ARCHIVO_CONFIG, FILE_O_READ)) {
    // Primera vez: se crea el archivo con los valores por defecto
    guardarConfiguracion();
    return;
  }

  String linea = "";
  while (f.available()) {
    char c = (char) f.read();
    if (c == '\n') { aplicarLinea(linea); linea = ""; }
    else if (c != '\r') linea += c;
  }
  aplicarLinea(linea);
  f.close();
}

void mostrarConfiguracion() {
  evento("--- configuracion ---");
  for (int i = 0; i < N_PARAMETROS; i++) {
    String s = String("  ") + PARAMETROS[i].nombre + " = ";
    s += PARAMETROS[i].entero ? String(*PARAMETROS[i].entero)
                              : String(*PARAMETROS[i].decimal, 1);
    evento(s);
  }
  evento("  MAX_LLENADOS_SEGUIDOS = " + String(MAX_LLENADOS_SEGUIDOS));
}

// --- Caudalímetro ----------------------------------------------------------

volatile unsigned long pulsos = 0;
unsigned long pulsosInicioLlenado = 0;

void contarPulso() { pulsos++; }
unsigned long leerPulsos() { return pulsos; }
float litrosTotales() { return leerPulsos() / PULSOS_POR_LITRO; }

// --- Sensor de nivel -------------------------------------------------------

bool lecturaCruda = false, lecturaEstable = false;
unsigned long tCambio = 0;

void actualizarSensor() {
  bool cruda = SIMULAR_FLOTADOR ? simulado : (digitalRead(PIN_FLOTADOR) == LOW);

  if (cruda != lecturaCruda) { lecturaCruda = cruda; tCambio = millis(); }

  if (millis() - tCambio >= T_ANTIRREBOTE && lecturaEstable != lecturaCruda) {
    lecturaEstable = lecturaCruda;
    evento(lecturaEstable ? "   sensor: falta agua" : "   sensor: nivel correcto");
  }
}

bool faltaAgua() { return lecturaEstable; }

// --- Actuador --------------------------------------------------------------

void abrirValvula(bool abrir) {
  digitalWrite(PIN_VALVULA, (abrir == RELE_ACTIVO_ALTO) ? HIGH : LOW);
}

// --- Utilidades ------------------------------------------------------------

void cambiarEstado(Estado nuevo, const char* texto) {
  estado = nuevo; tEstado = millis(); evento(texto);
}

void bloquear(const char* motivo) { abrirValvula(false); cambiarEstado(BLOQUEADO, motivo); }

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

void actualizarIndicadores(unsigned long ahora) {
  bool led = false;
  switch (estado) {
    case REPOSO:      led = (ahora % 4000) < 50; break;
    case CONFIRMANDO: led = (ahora / 250) % 2;   break;
    case LLENANDO:    led = true;                break;
    case BLOQUEADO:   led = (ahora / 100) % 2;   break;
  }
  digitalWrite(PIN_LUZ, led);
  digitalWrite(PIN_ZUMBADOR, USAR_ZUMBADOR && estado == BLOQUEADO && (ahora % 5000) < 200);
}

// --- Comandos --------------------------------------------------------------
// Se acumulan caracteres hasta el salto de linea. Una linea de un solo
// caracter es un comando corto; una que lleve '=' cambia un parametro.

String entrada = "";

void procesarLinea(String linea) {
  linea.trim();
  if (linea.length() == 0) return;

  if (linea.indexOf('=') >= 0) {
    if (aplicarLinea(linea)) { evento("CONFIG " + linea); guardarConfiguracion(); }
    else                       evento("CONFIG parametro desconocido");
    return;
  }

  if (linea.length() == 1) {
    char c = linea.charAt(0);

    if (c == 'e' || c == 'E') { enviarEstado("ESTADO");  return; }
    if (c == 'c' || c == 'C') { mostrarConfiguracion();  return; }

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
}

void recibirCaracter(char c) {
  if (c == '\n' || c == '\r') { procesarLinea(entrada); entrada = ""; }
  else if (entrada.length() < 80) entrada += c;
}

// --- Programa --------------------------------------------------------------

void setup() {
  pinMode(PIN_VALVULA, OUTPUT);
  abrirValvula(false);                       // lo primero: válvula cerrada
  pinMode(PIN_LUZ, OUTPUT);
  pinMode(PIN_ZUMBADOR, OUTPUT);
  digitalWrite(PIN_LUZ, LOW);
  digitalWrite(PIN_ZUMBADOR, LOW);
  pinMode(PIN_FLOTADOR, INPUT_PULLUP);

  if (USAR_CAUDALIMETRO) {
    pinMode(PIN_CAUDAL, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_CAUDAL), contarPulso, FALLING);
  }

  Serial.begin(115200);
  cargarConfiguracion();
  iniciarBLE();
  cambiarEstado(REPOSO, "REPOSO");
}

void loop() {
  while (Serial.available())   recibirCaracter((char) Serial.read());
  while (bleuart.available())  recibirCaracter((char) bleuart.read());

  actualizarSensor();
  unsigned long ahora = millis();

  switch (estado) {

    case REPOSO:
      abrirValvula(false);
      if (faltaAgua()) cambiarEstado(CONFIRMANDO, "CONFIRMANDO");
      break;

    case CONFIRMANDO:
      abrirValvula(false);
      if (!faltaAgua()) {
        cambiarEstado(REPOSO, "REPOSO (descartado)");
      } else if (ahora - tEstado >= T_CONFIRMACION) {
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
      abrirValvula(true);
      if (!faltaAgua()) {
        abrirValvula(false);
        tFinLlenado = ahora;
        informarLlenado("LLENADO", ahora);
        cambiarEstado(REPOSO, "REPOSO (nivel alcanzado)");
      } else if (ahora - tEstado >= T_MAX_LLENADO) {
        informarLlenado("LLENADO_INCOMPLETO", ahora);
        bloquear("BLOQUEADO: tiempo maximo superado");
      } else if (USAR_CAUDALIMETRO && ahora - tEstado >= T_SIN_CAUDAL &&
                 leerPulsos() - pulsosInicioLlenado < PULSOS_MIN_CAUDAL) {
        informarLlenado("LLENADO_INCOMPLETO", ahora);
        bloquear("BLOQUEADO: sin caudal");
      }
      break;

    case BLOQUEADO:
      abrirValvula(false);
      break;
  }

  actualizarIndicadores(ahora);

  static unsigned long tLatido = 0;
  if (ahora - tLatido >= T_LATIDO) { tLatido = ahora; enviarEstado("LATIDO"); }
}
