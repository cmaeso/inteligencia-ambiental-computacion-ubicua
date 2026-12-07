#include <Adafruit_TinyUSB.h>

// --- Configuración ---------------------------------------------------------

const int PIN_VALVULA      = D0;   // relé: HIGH abre, LOW cierra
const int PIN_FLOTADOR_MIN = D1;   // flotador de nivel mínimo

// Valores de demostración. En explotación, confirmación y llenado máximo
// serían de minutos, no de segundos.
const unsigned long T_ANTIRREBOTE   = 200;     // ms para dar por buena una lectura
const unsigned long T_CONFIRMACION  = 12000;   // ms que debe mantenerse la señal
const unsigned long T_MAX_LLENADO   = 60000;   // ms máximos de un llenado
const unsigned long T_REPOSO_SANO   = 30000;   // ms en reposo que indican normalidad
const int MAX_LLENADOS_SEGUIDOS     = 3;       // llenados encadenados tolerados

// --- Estado ----------------------------------------------------------------

enum Estado { REPOSO, CONFIRMANDO, LLENANDO, BLOQUEADO };

Estado estado = REPOSO;
unsigned long tEstado = 0;         // instante en que se entró en el estado

bool simulado = false;             // plan B: simulación desde el monitor serie

// --- Registro de ciclos (P2) ----------------------------------------------
// Cada llenado terminado se imprime como una línea CSV que empieza por
// "CICLO,". Esas líneas son el dataset real.

unsigned long numCiclo = 0;
unsigned long tFinAnterior = 0;    // fin del llenado anterior (0 = aún no hay)
unsigned int  descartesIntervalo = 0;  // señales descartadas por oleaje desde el último llenado

void registrarCiclo(bool bloqueado) {
  unsigned long ahora = millis();
  unsigned long inicio = tEstado;  // instante en que se abrió la válvula
  float segDesdeAnterior = tFinAnterior ? (inicio - tFinAnterior) / 1000.0 : -1;

  Serial.print("CICLO,");
  Serial.print(numCiclo++);           Serial.print(',');
  Serial.print(inicio / 1000.0, 1);   Serial.print(',');  // s desde el arranque
  Serial.print(segDesdeAnterior, 1);  Serial.print(',');  // -1 en el primer ciclo
  Serial.print((ahora - inicio) / 1000.0, 1); Serial.print(',');
  Serial.print(descartesIntervalo);   Serial.print(',');
  Serial.println(bloqueado ? 1 : 0);

  tFinAnterior = ahora;
  descartesIntervalo = 0;
}

// --- Sensor ----------------------------------------------------------------

bool lecturaCruda   = false;       // lo que dice el pin ahora mismo
bool lecturaEstable = false;       // lo que damos por bueno
unsigned long tCambio = 0;         // instante del último cambio en la cruda

// Antirrebote: el contacto del flotador vibra al conmutar, así que solo
// aceptamos una lectura cuando lleva un rato sin cambiar.
void actualizarSensor() {
  bool cruda = (digitalRead(PIN_FLOTADOR_MIN) == LOW);

  // Plan B, si el flotador falla: comenta la línea de arriba y descomenta esta
  // bool cruda = simulado;

  if (cruda != lecturaCruda) {
    lecturaCruda = cruda;
    tCambio = millis();
  }

  if (millis() - tCambio >= T_ANTIRREBOTE && lecturaEstable != lecturaCruda) {
    lecturaEstable = lecturaCruda;
    Serial.println(lecturaEstable ? "   sensor: falta agua"
                                  : "   sensor: nivel correcto");
  }
}

// Única función que consulta el nivel. El resto del programa no lee el pin.
bool faltaAgua() {
  return lecturaEstable;
}

// --- Actuador --------------------------------------------------------------

void abrirValvula(bool abrir) {
  digitalWrite(PIN_VALVULA, abrir ? HIGH : LOW);
}

// --- Utilidades ------------------------------------------------------------

void cambiarEstado(Estado nuevo, const char* nombre) {
  estado = nuevo;
  tEstado = millis();
  Serial.println(nombre);
}

// --- Programa --------------------------------------------------------------

void setup() {
  pinMode(PIN_VALVULA, OUTPUT);
  abrirValvula(false);                        // en reposo la válvula queda cerrada
  pinMode(PIN_FLOTADOR_MIN, INPUT_PULLUP);
  Serial.begin(115200);
  delay(2000);                                // da tiempo a abrir el monitor serie
  Serial.println("CICLO,id,inicio_s,seg_desde_anterior,duracion_s,descartes,bloqueado");
  cambiarEstado(REPOSO, "REPOSO");
}

void loop() {

  // Una tecla en el monitor serie: desbloquea si está bloqueado,
  // y si no, cambia el valor simulado del plan B.
  if (Serial.available()) {
    Serial.read();
    if (estado == BLOQUEADO) {
      cambiarEstado(REPOSO, "REPOSO (desbloqueado a mano)");
    } else {
      simulado = !simulado;
      Serial.println(simulado ? "   simulado: falta agua"
                              : "   simulado: nivel correcto");
    }
  }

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
        descartesIntervalo++;                  // P2
        cambiarEstado(REPOSO, "REPOSO (descartado)");
      } else if (ahora - tEstado >= T_CONFIRMACION) {
        cambiarEstado(LLENANDO, "LLENANDO");
      }
      break;

    case LLENANDO:
      abrirValvula(true);                      // se abre una vez y sigue abierta
      if (!faltaAgua()) {
        abrirValvula(false);
        registrarCiclo(false);                 // P2 (antes de cambiar de estado: usa tEstado)
        cambiarEstado(REPOSO, "REPOSO (nivel alcanzado)");
      } else if (ahora - tEstado >= T_MAX_LLENADO) {
        // Se ha llenado el tiempo máximo y el nivel no sube.
        // Algo va mal: sin suministro, grifo cerrado o fuga.
        abrirValvula(false);
        registrarCiclo(true);                  // P2
        cambiarEstado(BLOQUEADO, "BLOQUEADO: tiempo maximo superado");
      }
      break;

    case BLOQUEADO:
      abrirValvula(false);                     // no se reintenta solo
      break;
  }
}