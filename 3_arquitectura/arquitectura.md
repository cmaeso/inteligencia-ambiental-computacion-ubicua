# Arquitectura del sistema

Automatización del llenado de una piscina doméstica: control de nivel y registro de consumo.

## 1. Objetivo

Mantener el nivel del agua dentro del rango correcto sin intervención humana, registrar el volumen aportado en cada llenado y notificar cualquier anomalía.

## 2. Componentes

| Pieza | Función | Precio |
|---|---|---|
| Microcontrolador XIAO nRF52840 | Lógica de control | ~10 € |
| Interruptor de flotador ZP4510 | Detecta el nivel mínimo | 8 € (pack de 5) |
| Electroválvula 12 V NC, 3/4" | Corta o permite el paso de agua | ~4 € |
| Módulo relé | Interfaz de potencia entre el microcontrolador y la válvula | ~2 € |
| Caudalímetro YF-B5 (G3/4", efecto Hall) | Mide el volumen aportado | ~4 € |
| Fuente 12 V | Alimentación de la válvula | ~5 € |
| Caja estanca y racores | Protección y conexionado | ~10 € |

**Coste total estimado: unos 45 €.** Un regulador de nivel comercial equivalente cuesta 222,16 € y no registra consumo ni emite avisos.

Si se opta por una electroválvula de riego de 24 V en corriente alterna, más robusta a la intemperie, el coste sube a unos 60 € por la válvula y su transformador.

## 3. Esquema

```mermaid
flowchart LR
    GRIFO["Grifo"] --> EV["Electrovalvula"]
    EV --> CAU["Caudalimetro"]
    CAU --> MAN["Manguera"]
    MAN --> PIS["Piscina"]
    FLO["Flotador"] -.-> MCU["Microcontrolador"]
    CAU -.-> MCU
    MCU -.-> REL["Rele"]
    REL -.->|12V| EV
    MCU -.->|Bluetooth| GW["Pasarela"]
    GW -.->|WiFi| AV["Aviso al movil"]
```

Línea continua: circuito hidráulico. Línea discontinua: señales.

## 4. Decisiones de diseño

### 4.1 La lógica reside en el microcontrolador

El microcontrolador decide por sí mismo cuándo abrir y cuándo cerrar. La red solo se emplea para avisar y registrar.

La alternativa sería que un servidor tomase las decisiones, pero eso haría que el mantenimiento del nivel dependiera de que la red funcione. Ante una caída de conectividad, el sistema pierde el registro, no la función principal.

### 4.2 Un flotador que dispara y un caudalímetro que mide

El flotador no indica cuándo parar, solo cuándo empezar. Su única función es detectar que el nivel ha bajado del mínimo. El caudalímetro contabiliza los litros aportados, que es el dato que el proyecto quiere registrar.

Esto permite elegir el sensor de nivel por robustez y no por precisión, y explica que se descartara el sensor de ultrasonidos: exigía un soporte fijo sobre la lámina de agua, con una distancia mínima de 25 cm y un cono de 75° despejado, poco viable en una piscina en uso.

### 4.3 Seguridad ante fallos por diseño

Barreras independientes entre sí, de modo que ninguna dependa de que las demás funcionen:

1. **La electroválvula es normalmente cerrada.** Sin corriente, el agua no pasa.
2. **La salida arranca en reposo.** Al encender el equipo, el relé queda desactivado y la válvula cerrada.
3. **Tiempo máximo de llenado.** Si el nivel no se alcanza, el sistema corta y se bloquea.
4. **Llenados encadenados** *(prevista, todavía no implementada)*. Si varios llenados seguidos no resuelven la falta de agua, el sistema se bloquea: insistir solo desperdiciaría agua.

En estado bloqueado el sistema no reintenta por su cuenta. Avisa y espera intervención humana.

### 4.4 Filtrado de la señal de nivel

Un flotador no distingue entre que falte agua y que el agua se mueva. El sistema aplica tres filtros a escalas de tiempo distintas:

| Filtro | Escala | Qué descarta |
|---|---|---|
| Ubicación en el skimmer | — | El oleaje general: el agua del skimmer está al mismo nivel pero en reposo |
| Antirrebote | milisegundos | La vibración del contacto al conmutar |
| Ventana de confirmación | minutos | Bañistas y viento: la señal debe mantenerse toda la ventana |

Si la señal se interrumpe durante la ventana de confirmación, el contador se reinicia y no se abre la válvula.

## 5. Secuencia de funcionamiento

1. El flotador, instalado en el skimmer, detecta que el nivel está por debajo del mínimo.
2. El microcontrolador confirma la señal durante la ventana establecida, descartando oscilaciones.
3. Si la señal se mantiene, activa el relé y la electroválvula abre el paso.
4. El caudalímetro contabiliza los litros durante el llenado.
5. Al recuperarse el nivel, el microcontrolador cierra la válvula.
6. El evento queda registrado con fecha, duración y litros aportados.

Si se supera el tiempo máximo sin recuperar el nivel, el sistema cierra y pasa a estado bloqueado.

## 6. Comunicaciones

El microcontrolador empleado dispone de Bluetooth pero no de WiFi, por lo que no puede alcanzar Internet por sí mismo.

Se prevé una **pasarela**: una Raspberry Pi en la vivienda que reciba los datos por Bluetooth y los reenvíe por WiFi, además de almacenar el histórico de llenados.

La alternativa sería sustituir el microcontrolador por uno con WiFi integrado. Se mantiene la pasarela por dos motivos: permite conservar el equipo disponible y concentra en la vivienda el almacenamiento del histórico.

## 7. Interacción con el usuario

Los usuarios no desean manejar el sistema, de modo que la interacción se reduce al mínimo:

- **El móvil recibe, no manda.** Avisos de anomalía y consulta del histórico, en un solo sentido.
- **Un interruptor físico** para apagar el sistema y para desbloquearlo tras una alarma.

Que la comunicación sea unidireccional es además una decisión de seguridad: nadie puede abrir la válvula de forma remota, ni por fallo ni de forma intencionada.

## 8. Líneas futuras

- Pasarela Bluetooth y almacenamiento del histórico en la Raspberry Pi.
- Sonda de temperatura, para relacionar el consumo con las condiciones ambientales.
- Detección de pérdidas por comparación entre el consumo real y el esperado.
- Control de parámetros químicos del agua.