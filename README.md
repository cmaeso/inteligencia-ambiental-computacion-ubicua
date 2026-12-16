# Automatización del llenado de una piscina doméstica

**Control autónomo de nivel y registro de consumo de agua**

Carmen Maeso Soler · Miriam Kilani Kasbashi
Inteligencia Ambiental y Computación Ubicua · Grado en Inteligencia Artificial, URJC
Curso 2026/2027

---

## 1. Resumen

Sistema empotrado que mantiene de forma autónoma el nivel de agua de una piscina doméstica y registra el volumen aportado en cada llenado.

El nodo detecta que el nivel ha bajado del mínimo mediante un interruptor de flotador instalado en el skimmer, confirma la señal durante una ventana de tiempo para descartar oscilaciones, abre una electroválvula a través de un relé, contabiliza los litros con un caudalímetro de efecto Hall y cierra al recuperarse el nivel. Si el nivel no sube, el sistema corta el agua y se bloquea.

Toda la lógica de control reside en el microcontrolador. Las comunicaciones por Bluetooth Low Energy se emplean exclusivamente para informar: ante una caída de la red, el sistema pierde el registro pero no la función principal.

---

## 2. El problema

El mantenimiento del nivel del agua de la piscina de una vivienda familiar se realiza de forma completamente manual. Durante el verano, la evaporación hace que el nivel baje con rapidez, de forma que es necesario reponer agua cada pocos días. Actualmente dicho procedimiento se realiza abriendo una toma de agua y cerrándola un rato después, calculando a ojo el tiempo necesario.

Este método falla con frecuencia por error humano al calcular o al estar pendiente del tiempo, siendo habitual que la piscina se desborde y se desperdicie una cantidad notable de agua. El problema es por tanto doble: aumenta el coste innecesariamente y, aun así, el nivel rara vez queda en el rango adecuado para el correcto funcionamiento de la depuradora.

Además, no se lleva a cabo ningún registro del agua consumida, lo que impide distinguir entre evaporación normal, uso intensivo y una posible fuga.

---

## 3. Contexto operativo

El sistema se desarrolla sobre **dos piscinas distintas**, situadas en Almería y en Madrid. Trabajar sobre dos instalaciones diferentes es una decisión deliberada: obliga a que la solución no quede ajustada a las particularidades de una piscina concreta y a que el procedimiento de instalación sea reproducible.

### 3.1. Piscina de Almería

Vivienda unifamiliar en Vera, provincia de Almería. Piscina de obra con gresite, enterrada, de aproximadamente 6 × 3 × 1,8 m en la parte más profunda, sin cubierta. El llenado se realiza desde un grifo exterior mediante manguera.

Los usuarios son adultos de entre 60 y 70 años, que se encargan del mantenimiento íntegro de la piscina: limpieza, tratamiento y llenado. De ahí el requisito central del proyecto: **el sistema debe ser desatendido y no exigir configuración ni supervisión**.

### 3.2. Piscina de Madrid

> **[COMPLETAR]** Tipo de piscina y dimensiones, si tiene cubierta y quién se encarga del mantenimiento.

El dato relevante que sí se conoce es que el llenado **no se realiza con manguera, sino desde una toma fija con tubería**. La intervención es más compleja que en el caso anterior, pero el punto de corte es el mismo: una electroválvula instalada antes de la entrada de agua.

### 3.3. Punto de instalación: el skimmer

El sensor de nivel no se instala en el vaso de la piscina, sino dentro del **skimmer**: la arqueta registrable situada en el borde, por la que la bomba de la depuradora aspira el agua de la superficie.

Esta ubicación resuelve varios problemas a la vez sin coste añadido:

- **Mide el mismo nivel.** El skimmer es una cámara comunicada con la piscina, de modo que el agua de su interior está siempre a la misma altura que la del vaso.
- **El agua está en reposo.** La comunicación es estrecha y la cámara está cerrada, por lo que el oleaje provocado por bañistas o viento queda amortiguado antes de llegar al sensor. Es un filtro físico que no requiere electrónica ni código.
- **No exige obra.** La tapa es registrable y se levanta a mano, de modo que tanto la instalación del flotador como el paso del cable se resuelven sin modificar la estructura.
- **No invade el vaso.** El sensor queda fuera del alcance de los bañistas y no hay ningún soporte visible sobre la lámina de agua.
- **Es común a las dos instalaciones**, por lo que el procedimiento de montaje es idéntico.

Además, el skimmer es precisamente el punto donde el nivel resulta crítico: si el agua baja por debajo de su boca, la bomba aspira aire y puede dañarse. Medir ahí es medir donde el problema se manifiesta.

Como limitación, el cesto recogehojas obliga a situar el flotador de forma que no interfiera con la aspiración. El cesto actúa, de hecho, como protección adicional del sensor.

---

## 4. Cuantificación del problema

### 4.1. Cuánta agua se pierde

La lámina de agua de la piscina de Vera mide 6 × 3 m, es decir, **18 m²**. Cada milímetro que baja el nivel equivale a 18 litros.

Para estimar cuánto baja ese nivel se han contrastado tres fuentes independientes:

| Fuente | Tasa de evaporación |
|---|---|
| Norma europea **EN 17645**, sobre comportamiento ambiental de piscinas domésticas exteriores | 6 l/m²·día |
| **Planificación hidrológica de las Illes Balears**, tasa aplicada para estimar la evaporación en piscinas | 4,4 l/m²·día |
| **Red de Información Agroclimática de Andalucía**, estación de Almería, evapotranspiración de referencia en julio | ≈ 4,7 mm/día |

La tercera es la más pertinente, porque procede de una estación oficial situada en la misma provincia que la piscina y mide las condiciones reales de la zona. Conviene precisar, no obstante, que la ETo es la evapotranspiración de referencia de un cultivo de pradera, no la evaporación de una lámina de agua libre: son magnitudes comparables y del mismo orden, pero no idénticas.

Los tres valores convergen en una franja estrecha. **Se adopta 5 mm diarios** como valor de trabajo, que queda dentro del rango y próximo al dato local. Sobre 18 m² son unos **90 litros al día**, y alrededor de **11 m³** a lo largo de la temporada de baño.

Sigue siendo una estimación: la evaporación depende de la temperatura, de la humedad y sobre todo del viento, y no existe ninguna medida tomada en esta piscina concreta. Precisamente por eso el sistema incorpora un caudalímetro, que sustituirá la estimación por una medida.

Conviene distinguir dos conceptos que se confunden con facilidad:

- **La evaporación es consumo legítimo.** Hay que reponerla, y el sistema no la evita: la repone con precisión en lugar de a ojo.
- **El desbordamiento es desperdicio puro.** Es agua ya pagada que se tira por el rebosadero, y es lo que el sistema elimina.

### 4.2. Cuánto cuesta realmente ese agua

El agua no se factura a un precio único, sino **por tramos de consumo crecientes**, y el recibo contiene cuatro conceptos distintos.

El abastecimiento en la comarca lo gestiona GALASA, con las siguientes tarifas para uso doméstico en la zona de Levante (Resolución de 19 de julio de 2024, *BOJA* n.º 149):

| Tramo de consumo | Abastecimiento |
|---|---|
| Hasta 10 m³ por vivienda y mes | 0,99 €/m³ |
| Más de 10 y hasta 15 m³ | 2,49 €/m³ |
| Más de 15 m³ | 3,74 €/m³ |

A esa cifra se suman, sobre el mismo metro cúbico, el **alcantarillado y la depuración**, que suponen en Andalucía unos 0,79 €/m³ de media; el **canon de mejora autonómico**, que en el tramo alto es de 0,78 €/m³ (Ley 9/2010, de Aguas de Andalucía); y el **IVA**.

Sumando los cuatro conceptos, **el metro cúbico consumido en el tramo alto se acerca a los 5,80 €**, frente a poco más de 1 € en el primer tramo. El precio marginal del agua se multiplica por cinco a medida que sube el consumo.

Como referencia comparativa, el coste unitario medio del agua en 2024 fue de 2,02 €/m³ en el conjunto de España, 1,86 €/m³ en Andalucía y 1,74 €/m³ en la Comunidad de Madrid (INE, 2026). Son promedios sobre todos los tramos, y por eso quedan muy por debajo de lo que paga realmente una vivienda con piscina.

### 4.3. El coste de un desbordamiento

La consecuencia del sistema de tramos es que **el agua desperdiciada no se paga al precio medio, sino al del tramo más caro**: una vivienda con piscina ya consume en la parte alta de la tarifa, de modo que cada litro que se tira es de los más caros del recibo.

Olvidar la toma abierta una noche —unas ocho horas a 12 litros por minuto— son **5,8 m³**, que a precio de tramo alto suponen alrededor de **34 €** en un solo episodio. Y el efecto no se detiene ahí: ese consumo empuja el resto del mes hacia tramos superiores, encareciendo también el agua que sí se ha usado.

En el caso de la piscina de Madrid el efecto se agrava, porque la tarifa del Canal de Isabel II incorpora un **recargo estacional en el término de aducción**: en el tramo alto, por encima de 60 m³ bimestrales, pasa de 1,8629 €/m³ en invierno a 2,7945 €/m³ entre el 1 de junio y el 30 de septiembre (Canal de Isabel II, 2026). Son exactamente un 50 % más, y se aplica justo en los meses en que hay que llenar la piscina.

Conviene precisar que los tramos de consumo son los mismos todo el año y que el recargo afecta únicamente a la aducción y solo a partir del segundo tramo. Los demás conceptos —distribución, alcantarillado y depuración— no varían con la estación.

### 4.4. Retorno de la inversión

El coste estimado del sistema completo es de unos 45 €. Si en una temporada se evitan tres o cuatro desbordamientos —hipótesis conservadora, dado que el procedimiento actual se basa en calcular el tiempo a ojo—, el ahorro supera con holgura esa cifra. **El sistema se amortiza en el primer verano.**

> **Nota sobre las cifras.** Los importes proceden de las tarifas publicadas y sirven para dimensionar el problema. Las cifras definitivas se tomarán de una factura real de la vivienda, que recoge el tramo efectivamente aplicado y todos los conceptos del recibo.

---

## 5. Estado del arte y brecha detectada

El mantenimiento automático del nivel es un problema resuelto comercialmente. La oferta se reparte en tres familias, con precios que abarcan casi dos órdenes de magnitud.

### 5.1. Las tres familias

**Reguladores mecánicos de skimmer.** Una boya acciona una válvula de paso conectada a la red. Es la solución más extendida y la más barata: entre **21 € y 82 €** según material y acabado. No llevan electrónica de ningún tipo.

**Reguladores electrónicos.** Sustituyen la boya por una sonda de nivel y accionan una electroválvula. El RNS-2 de CCEI cuesta **380 €** e incorpora dos programas, uno para nivel bajo y otro para nivel alto. El Modul'Eau de ACIS, de instalación en skimmer, tiene un precio de catálogo de **745 €**.

**Reguladores conectados.** El Constance de e.Dro mide el nivel en el skimmer, se ajusta desde el móvil por Bluetooth y ofrece una **estimación del consumo de agua**.

### 5.2. Comparación

| Solución | Precio | Mide el consumo | Avisa | Toma en reposo |
|---|---|---|---|---|
| Regulador mecánico de skimmer | 21 – 82 € | No | No | Abierta |
| Regulador portátil | 222 € | No | No | Abierta |
| CCEI RNS-2, electrónico | 380 € | No | No | Cerrada |
| ACIS Modul'Eau, electrónico | 745 € | No | No | Cerrada |
| e.Dro Constance, conectado | — | Estimación | Sí | Cerrada |
| **Este proyecto** | **~45 €** | **Medición directa** | **Sí** | **Cerrada** |

### 5.3. Qué aporta este proyecto

**Mide el consumo en lugar de estimarlo.** Un caudalímetro de efecto Hall instalado en línea cuenta los litros que pasan realmente. Las soluciones conectadas del mercado calculan el gasto multiplicando el tiempo de apertura de la válvula por un caudal supuesto, y esa diferencia resulta determinante para el objetivo de la segunda fase: una fuga se detecta comparando el consumo real con el esperado, de modo que el consumo real tiene que ser una medida y no una estimación procedente del mismo modelo contra el que se quiere comparar. Medir es, por tanto, la condición de posibilidad de la detección de pérdidas.

**Mantiene la toma de agua cerrada en reposo.** La electroválvula es normalmente cerrada y solo se abre cuando el nodo lo decide. Toda la gama mecánica, que es la más extendida, funciona al revés: exige dejar la toma permanentemente abierta y confía en que un flotador la cierre. Eso no elimina el riesgo de inundación, lo traslada al flotador, y si falla el agua corre sin control y sin que nadie se entere.

**Detecta y comunica sus propias averías.** Distingue entre tres fallos distintos —el nivel no sube, no circula agua con la válvula abierta, o los llenados se repiten sin resolver nada— y ante cualquiera de ellos corta el agua, se bloquea y lo señala. Ningún regulador mecánico o electrónico de los consultados sabe que está fallando.

**Y lo hace al precio de la gama más barata.** Unos 45 € en componentes, frente a los 380 € a 745 € que cuestan los equipos electrónicos y conectados que cierran el paso.

Conviene reconocer el contexto con precisión: mantener el nivel es un problema resuelto, lo resuelve bien un dispositivo mecánico de veintiún euros, y existen ya productos conectados que avisan al móvil y estiman el consumo. La aportación de este proyecto no está en hacer algo que nadie hace, sino en **medir en vez de estimar, fallar de forma segura y hacerlo al coste de la solución más elemental**.

Una precisión sobre el aviso de anomalías. El sistema **ya las señala localmente**: el LED pasa a parpadeo rápido, el zumbador suena de forma intermitente y el motivo del bloqueo se emite por Bluetooth. Lo que no existe todavía es el **aviso remoto**, que requiere la pasarela y se aborda en la Práctica 2.

---

## 6. Objetivos y criterios de éxito

| Objetivo | Criterio de éxito verificable |
|---|---|
| Mantener el nivel sin intervención humana | El nivel permanece dentro del rango durante toda la temporada sin que nadie abra ni cierre nada |
| No desbordar nunca | Ningún llenado termina por tiempo estando el nivel ya recuperado; el cierre siempre lo ordena el sensor |
| Registrar el consumo | Cada llenado queda registrado con duración y litros aportados |
| No actuar ante falsas alarmas | Una señal de nivel bajo que no se mantenga durante toda la ventana de confirmación no abre la válvula |
| Fallar de forma segura | Ante pérdida de alimentación, fallo del sensor o ausencia de caudal, la válvula queda cerrada y el sistema avisa |
| Funcionar sin red | La pérdida de conectividad no interrumpe el mantenimiento del nivel |

---

## 7. Arquitectura

### 7.1. Visión general

```
 Grifo ──► Electroválvula ──► Caudalímetro ──► Manguera ──► Piscina
                  ▲                 │                          │
                  │                 ▼                          ▼
                Relé ◄──── Microcontrolador ◄──── Flotador (en el skimmer)
                                    │
                               Bluetooth
                                    │
                    ┌───────────────┴───────────────┐
                    ▼                               ▼
            Panel de control                    Pasarela
            (implementado)                      (pendiente) ····► Histórico y avisos
```

Flechas gruesas: circuito hidráulico. Flechas finas: señales y datos.

El flotador **dispara**, el caudalímetro **mide**, el microcontrolador **decide** y el relé **conmuta**. Cada pieza hace una sola cosa.

### 7.2. Componentes

| Pieza | Función | Precio aproximado |
|---|---|---|
| Microcontrolador Seeed XIAO nRF52840 | Lógica de control y Bluetooth | ~10 € |
| Interruptor de flotador ZP4510 | Detecta el nivel mínimo | 8 € (pack de 5) |
| Electroválvula 12 V CC, normalmente cerrada, G1/2" | Corta o permite el paso de agua | ~4 € |
| Módulo de relé de 1 canal | Interfaz de potencia entre control y válvula | ~2 € |
| Caudalímetro de efecto Hall, G3/4" | Mide el volumen aportado | ~4 € |
| Fuente de alimentación 12 V | Alimenta la electroválvula | ~5 € |
| LED, resistencia de 220 Ω y zumbador activo | Indicación local de estado y alarma | ~1 € |
| Racores, latiguillo y cinta de teflón | Conexionado hidráulico | ~10 € |

**Coste total estimado: unos 45 €.**

Nótese que la electroválvula es de 1/2" y el caudalímetro de 3/4". La diferencia se resuelve con dos reducciones hembra-hembra de 3/4 a 1/2. La restricción de caudal que introduce la válvula de 1/2" es irrelevante para esta aplicación y mantiene el caudal dentro del rango de medida del caudalímetro.

### 7.3. Decisiones de diseño

**La lógica reside en el microcontrolador.** El nodo decide por sí mismo cuándo abrir y cuándo cerrar. La alternativa sería que un servidor tomase las decisiones, pero eso haría que el mantenimiento del nivel dependiera de que la red funcione. Ante una caída de conectividad, este sistema pierde el registro, no la función principal.

**Un flotador que dispara y un caudalímetro que mide.** El flotador no indica cuándo parar, solo cuándo empezar. El caudalímetro contabiliza los litros aportados, que es el dato que el proyecto quiere registrar. Esta separación permite elegir el sensor de nivel por robustez y no por precisión.

**Por qué se descartó el sensor de ultrasonidos.** Era la primera opción, pero exige un soporte fijo sobre la lámina de agua, con una distancia mínima de unos 25 cm y un cono de 75° despejado. En una piscina en uso, con bañistas y viento, ese montaje es frágil. Como la precisión en el nivel no es necesaria —solo hace falta saber si se ha cruzado un umbral—, se eligió la opción más robusta.

**El relé no es un actuador.** Es la interfaz de potencia. El actuador es la electroválvula. El relé existe para que el circuito de control, a 3,3 y 5 V, no comparta nada con el de potencia, a 12 V. La válvula se conecta a los bornes **COM** y **NO**, de modo que en reposo el circuito queda abierto.

**Filtrado de la señal de nivel a tres escalas.** Un flotador no distingue entre que falte agua y que el agua se mueva:

| Filtro | Escala | Qué descarta |
|---|---|---|
| Ubicación en el skimmer | — | El oleaje general: el agua del skimmer está al mismo nivel pero en reposo |
| Antirrebote | milisegundos | La vibración mecánica del contacto al conmutar |
| Ventana de confirmación | segundos o minutos | Bañistas y viento: la señal debe mantenerse toda la ventana |

Los tres están encadenados: la ventana de confirmación opera sobre la señal ya filtrada por el antirrebote, de modo que nunca llega a ver el rebote del contacto.

---

## 8. Configuración del sistema

### 8.1. Conexionado

| Señal | Pin del XIAO | Notas |
|---|---|---|
| Flotador | D1 y GND | Resistencia de pull-up interna; el contacto cierra a GND |
| Relé, señal | D0 | Activo alto: HIGH activa el relé y abre la válvula |
| Relé, alimentación | 5V y GND | La bobina del módulo es de 5 V, no de 3,3 V |
| Caudalímetro, señal | D2 | Lectura por interrupción en flanco de bajada, con pull-up interna |
| Caudalímetro, alimentación | 5V y GND | Cable rojo y negro |
| LED indicador | D3, con resistencia de 220 Ω a GND | Pata larga hacia la resistencia |
| Zumbador activo | D4 y GND | |

Circuito de potencia, **separado del anterior**:

```
Fuente 12 V (+) → COM del relé
NO del relé     → un terminal faston de la válvula
Otro terminal   → Fuente 12 V (−)
```

La electroválvula es una bobina, de modo que **la polaridad es indiferente**. Las masas del circuito de control y del de potencia **no se unen**: esa separación es la función del relé.

### 8.2. Parámetros de tiempo

Las constantes de tiempo están agrupadas al principio del sketch. Los valores actuales están reducidos para que el comportamiento sea observable durante una demostración.

| Constante | Valor de demostración | Valor en explotación | Qué controla |
|---|---|---|---|
| `T_ANTIRREBOTE` | 200 ms | Igual | Tiempo que una lectura debe mantenerse estable |
| `T_CONFIRMACION` | 12 s | Varios minutos | Ventana durante la que la señal debe sostenerse |
| `T_MAX_LLENADO` | 60 s | Del orden de media hora | Duración máxima de un llenado |
| `T_REPOSO_SANO` | 30 s | Varias horas | Reposo que reinicia el contador de llenados |
| `MAX_LLENADOS_SEGUIDOS` | 3 | Igual | Llenados encadenados tolerados |
| `T_SIN_CAUDAL` | 15 s | Igual | Tiempo con la válvula abierta sin que pase agua |
| `PULSOS_MIN_CAUDAL` | 20 pulsos | Igual | Pulsos mínimos para dar el caudal por bueno |
| `T_LATIDO` | 60 s | Varios minutos | Intervalo entre mensajes de "sigo vivo" |

### 8.3. Opciones de compilación

| Opción | Efecto |
|---|---|
| `RELE_ACTIVO_ALTO` | `true` si el jumper del módulo de relé está en posición *High* |
| `USAR_CAUDALIMETRO` | `false` deshabilita la lectura de caudal y el bloqueo por falta de caudal |
| `USAR_ZUMBADOR` | `false` silencia la alarma acústica |
| `SIMULAR_FLOTADOR` | `true` sustituye la lectura del pin por un nivel simulado desde el teclado |

> **Importante para las pruebas sin agua.** Con `USAR_CAUDALIMETRO = true` y sin circulación de agua, el bloqueo por falta de caudal salta a los 15 s y el sistema nunca llega al tiempo máximo de llenado. Para validar la lógica en seco hay que poner esta opción a `false`.

### 8.4. Calibración del caudalímetro

La constante `PULSOS_POR_LITRO` depende del modelo concreto y debe medirse:

1. Cargar el sketch `03_test_caudalimetro`.
2. Poner el contador a cero enviando cualquier tecla.
3. Hacer pasar un volumen conocido de agua a través del caudalímetro.
4. Dividir los pulsos totales entre los litros.

El caudalímetro es una turbina y funciona por gravedad, de modo que la calibración puede hacerse vaciando una botella de volumen conocido, sin necesidad de presión de red. Conviene repetir la medida tres veces y promediar.

> **[COMPLETAR]** Valor medido de `PULSOS_POR_LITRO`. El valor actualmente en el código, 450, es el nominal de un modelo distinto y debe sustituirse por el medido.

### 8.5. Quién configura qué

**El usuario final no configura nada**, y no es una simplificación: es un requisito que viene directamente del contexto. Los propietarios no quieren manejar el sistema, y cualquier parámetro expuesto sería un parámetro que alguien puede dejar mal puesto.

La configuración se reparte en tres niveles, con destinatarios distintos:

| Nivel | Quién lo fija | Qué incluye | Cuándo cambia |
|---|---|---|---|
| **Diseño** | Desarrollo | Antirrebote, ventana de confirmación, umbrales de caudal, llenados tolerados | Nunca |
| **Instalación** | Quien instala el equipo | Tiempo máximo de llenado y pulsos por litro, que dependen del caudal de la toma y del modelo de caudalímetro | Una vez por piscina |
| **Uso** | El propietario | Encender, apagar y desbloquear tras una alarma | Cuando haga falta |

Lo que el propietario puede hacer se reduce, por tanto, a tres acciones, y ninguna requiere interpretar un número: un interruptor físico de corte, el desbloqueo tras una avería, y consultar el estado si le apetece.

**Limitación actual.** Los tres niveles están hoy implementados de la misma forma: como constantes en el código. Adaptar el tiempo máximo de llenado a una toma de agua con menos caudal exige recompilar el programa y reprogramar la placa.

Para un prototipo es aceptable, pero entra en tensión con el objetivo declarado del proyecto. **Si la solución debe servir para dos piscinas distintas, adaptarla a la segunda no debería exigir un ordenador y un entorno de desarrollo, sino un instalador.** Tal como está, la configuración de instalación sigue siendo una tarea de programación.

**Mejora identificada: un archivo de configuración en el propio equipo.**

El nRF52840 dispone de memoria no volátil y de un sistema de archivos interno, y la librería Adafruit TinyUSB —que este proyecto ya emplea para el puerto serie— permite exponer ese sistema de archivos como **unidad de almacenamiento USB**. Al conectar el equipo a un ordenador aparecería como una memoria extraíble, con un archivo de configuración dentro.

Instalar en una piscina nueva se reduciría entonces a conectar un cable, abrir un archivo de texto, ajustar el tiempo máximo de llenado y los pulsos por litro del caudalímetro, guardar y desconectar. **Sin entorno de desarrollo, sin recompilar y sin emparejar nada.** La configuración de instalación dejaría de ser una tarea de programación para convertirse en lo que debe ser: un paso del montaje.

Sobre el formato, JSON es lo habitual pero obliga a incorporar una librería de análisis. Para el número de parámetros implicados, un archivo de líneas `clave = valor` se interpreta en unas veinte líneas de código y resulta más difícil de invalidar al editarlo a mano, que es exactamente lo que se espera que haga el instalador: un paréntesis mal cerrado no debería dejar el equipo sin arrancar.

Como complemento, los mismos parámetros podrían fijarse por BLE desde el panel ya existente y conservarse en esa misma memoria, lo que permitiría ajustarlos sin desmontar el equipo una vez instalado.

En cualquiera de las dos vías se mantiene intacto el principio de partida: **quien ajusta es quien instala, una sola vez. El usuario final sigue sin configurar nada.**

### 8.6. Entorno de desarrollo

- Arduino IDE con el paquete de placas de Seeed para nRF52
- Placa seleccionada: *Seeed XIAO nRF52840*
- Librerías: `Adafruit_TinyUSB` (necesaria para el puerto serie por USB) y `bluefruit`
- Monitor serie a **115200 baudios**

Dos incidencias documentadas del entorno:

**Colisión de nombres.** La variante de Seeed define `PIN_LED` como el LED rojo interno de la placa, de modo que declarar una variable con ese nombre produce un error de compilación. La variable del LED indicador se llama `PIN_LUZ`.

**Cambio de puerto al subir.** La placa presenta dos identidades USB distintas, una en modo aplicación y otra en modo bootloader, por lo que el número de puerto cambia al reiniciarse. Si el IDE da un error de puerto, basta desconectar y volver a conectar el USB y seleccionar de nuevo el puerto.

---

## 9. Protocolo de comunicación

### 9.1. Tecnología y justificación

El nodo se comunica por **Bluetooth Low Energy**. El XIAO nRF52840 integra radio BLE pero **no dispone de WiFi**, por lo que no puede alcanzar Internet por sí mismo.

Esta limitación se resuelve con una **pasarela**: una Raspberry Pi situada en la vivienda que actúa como central BLE, recibe los eventos y los reenvía por la red, además de almacenar el histórico de llenados.

**Alternativa considerada: un microcontrolador con WiFi integrado.** Permitiría prescindir de la pasarela y que el nodo alcanzase la red por sí mismo. Se descartó por dos razones. La primera es el consumo: WiFi es un orden de magnitud más costoso que BLE, y la alimentación eléctrica del nodo junto a la piscina es uno de los riesgos abiertos del proyecto. La segunda es que obligaría a introducir las credenciales de la red doméstica en un equipo expuesto a la intemperie. La pasarela concentra en el interior de la vivienda tanto la conectividad como el almacenamiento.

**Estado: diseñada y justificada, no construida.** La pasarela queda fuera del alcance de esta primera fase. Su construcción se aborda en la **Práctica 2**, donde cumple una función concreta: registrar el consumo real de cada ciclo de llenado para alimentar el detector de fugas. El conjunto de datos de esa práctica se ha generado por simulación precisamente porque todavía no existe ese histórico; la pasarela es el componente que permitirá sustituir los datos simulados por medidas reales.

### 9.2. Servicio y características

Se emplea el **Nordic UART Service (NUS)**, un perfil BLE ampliamente soportado que emula un puerto serie sobre GATT. El nodo actúa como periférico y se anuncia con el nombre **`Piscina`**.

| Elemento | UUID | Dirección |
|---|---|---|
| Servicio NUS | `6E400001-B5A3-F393-E0A9-E50E24DCCA9E` | — |
| Característica RX | `6E400002-B5A3-F393-E0A9-E50E24DCCA9E` | Central → nodo (escritura) |
| Característica TX | `6E400003-B5A3-F393-E0A9-E50E24DCCA9E` | Nodo → central (notificación) |

El anuncio incluye los flags de descubrimiento general, la potencia de transmisión y el UUID del servicio, y se reanuda automáticamente tras una desconexión.

Se eligió NUS en lugar de definir un servicio GATT propio porque es compatible con aplicaciones genéricas como **nRF Connect**, lo que permitió validar las comunicaciones desde un móvil sin desarrollar una aplicación específica.

### 9.3. Formato de los mensajes

Los mensajes son **líneas de texto ASCII terminadas en salto de línea**. Cada evento se emite simultáneamente por el puerto serie y, si hay un cliente conectado con las notificaciones activas, por la característica TX. El puerto serie y el Bluetooth muestran exactamente el mismo flujo.

**Mensajes de cambio de estado:**

| Mensaje | Significado |
|---|---|
| `REPOSO` | Estado de espera, válvula cerrada |
| `CONFIRMANDO` | Señal de nivel bajo detectada, en proceso de confirmación |
| `REPOSO (descartado)` | La señal no se mantuvo: era una oscilación, no falta de agua |
| `LLENANDO` | Válvula abierta |
| `REPOSO (nivel alcanzado)` | Llenado terminado correctamente |
| `REPOSO (desbloqueado a mano)` | Bloqueo levantado por intervención humana |

**Mensajes de bloqueo:**

| Mensaje | Causa |
|---|---|
| `BLOQUEADO: tiempo maximo superado` | El nivel no se recupera dentro del tiempo máximo |
| `BLOQUEADO: sin caudal` | Válvula abierta sin que circule agua: toma cerrada o válvula atascada |
| `BLOQUEADO: demasiados llenados seguidos` | Varios llenados encadenados sin resolver la falta de agua |

**Mensajes de datos:**

```
LLENADO seg=<duración> litros=<aportados> total=<acumulado>
LLENADO_INCOMPLETO seg=<duración> litros=<aportados> total=<acumulado>
ESTADO <estado> nivel=<bajo|ok> total=<acumulado>
LATIDO <estado> nivel=<bajo|ok> total=<acumulado>
   sensor: falta agua
   sensor: nivel correcto
```

Los campos `litros` y `total` solo aparecen si el caudalímetro está habilitado.

### 9.4. Comandos admitidos

Se aceptan los mismos comandos desde el puerto serie y desde la característica RX:

| Carácter | Efecto |
|---|---|
| `e` o `E` | Responde con una línea `ESTADO ...` |
| Cualquier otro | Levanta el bloqueo si el sistema está en estado BLOQUEADO |
| Salto de línea, retorno o espacio | Ignorados |

### 9.5. Latido

Cada `T_LATIDO` el nodo emite una línea `LATIDO ...` con su estado actual. Cumple dos funciones: permite al receptor distinguir entre *"no ha pasado nada"* y *"el nodo ha dejado de responder"*, y mantiene actualizado el valor acumulado de litros aunque no haya habido llenados.

### 9.6. Decisión de diseño: qué puede y qué no puede hacer el móvil

El canal de comunicación está deliberadamente limitado. Desde el móvil se puede **consultar el estado** y **levantar un bloqueo**, pero **no existe ningún comando que abra la válvula**.

Esto no es una carencia, es una decisión de seguridad: ni un fallo de software en el cliente, ni una conexión no autorizada, ni un error del usuario pueden provocar que entre agua en la piscina. La única forma de que la válvula se abra es que el nodo lo decida a partir de su propio sensor.

### 9.7. Cliente actual: panel de control por Web Bluetooth

Mientras la pasarela no esté construida, la información del nodo se consulta mediante un **cliente propio** desarrollado sobre **Web Bluetooth**: una página que actúa como central BLE, se suscribe a las notificaciones de la característica TX e interpreta los mensajes para presentar el estado del sistema, el volumen acumulado, el nivel, el último llenado y el registro completo de eventos. Incorpora además los dos comandos admitidos por el nodo.

Escribir este cliente **no requirió modificar una sola línea del firmware**. Los mensajes ya se emitían como líneas de texto plano sobre un servicio estándar, de modo que el nodo publica y cualquier cliente escucha. Es la consecuencia práctica de haber desacoplado el formato de los datos de quién los consume.

Las comunicaciones se validaron por tanto en dos etapas: primero con **nRF Connect**, un cliente BLE genérico, lo que confirmó que el servicio es estándar y consumible sin software específico; y después con el cliente propio, que añade la interpretación de los mensajes y la presentación.

**Limitación conocida.** Web Bluetooth está disponible en Chrome y Edge sobre ordenador y Android, pero no en iOS, donde todos los navegadores emplean el motor de Safari. El acceso desde cualquier plataforma requeriría la pasarela, que al servir una página web ordinaria sobre la red local eliminaría esta restricción. Es un segundo argumento, independiente del consumo, a favor de incorporarla.

---

## 10. Máquina de estados

```
          falta agua          se mantiene 12 s
 REPOSO ──────────────► CONFIRMANDO ──────────────► LLENANDO
    ▲                        │                          │
    │   se recupera          │                          │  nivel alcanzado
    └────────────────────────┘                          │
    ▲                                                   │
    └───────────────────────────────────────────────────┘
                                                        │
                                   tiempo máximo        │
                                   sin caudal       ────┴────► BLOQUEADO
                                   llenados encadenados            │
                                                                   │ tecla
                                                                   ▼
                                                                REPOSO
```

Los tiempos se miden comparando `millis()` contra una marca temporal. **No se emplea `delay()` en ningún punto**, de modo que el nodo sigue atendiendo el sensor, el puerto serie y el Bluetooth mientras cuenta.

En estado **BLOQUEADO** la válvula queda cerrada y el sistema **no reintenta por su cuenta**: avisa y espera intervención humana. Insistir solo desperdiciaría agua ante una avería real.

### Indicación local

El LED indica el estado sin necesidad de ningún dispositivo:

| Estado | LED |
|---|---|
| REPOSO | Destello corto cada 4 s |
| CONFIRMANDO | Parpadeo lento |
| LLENANDO | Fijo encendido |
| BLOQUEADO | Parpadeo rápido |

El zumbador suena **únicamente en estado BLOQUEADO**, de forma intermitente. El reparto es deliberado: el LED informa de forma pasiva y continua, y el zumbador solo reclama atención cuando hace falta que alguien acuda.

---

## 11. Comportamiento ante fallos

| Situación | Respuesta del sistema |
|---|---|
| Corte de corriente | Válvula normalmente cerrada: el agua se corta sola |
| Arranque del equipo | La salida se pone en reposo antes de cualquier otra cosa; el relé arranca desactivado |
| Señal breve del flotador | Se descarta en la ventana de confirmación, sin abrir |
| Rebote del contacto | Filtrado por el antirrebote, no llega a la lógica |
| El nivel no sube al llenar | Corte por tiempo máximo y bloqueo con aviso |
| Toma de agua cerrada o válvula atascada | Bloqueo por falta de caudal a los 15 s |
| Avería que provoca llenados repetidos | Bloqueo por llenados encadenados |
| Pérdida de conectividad | El llenado sigue funcionando: la lógica es local |

Las barreras son **independientes entre sí**: cada una actúa aunque fallen las demás. La primera de todas, la válvula normalmente cerrada, no depende de que el software funcione ni de que haya corriente.

---

## 12. Validación experimental

### 12.1. Alcance: por qué un banco de pruebas y no una instalación real

La validación se ha realizado sobre un banco de pruebas de laboratorio y no sobre una de las dos piscinas. **Es una decisión de método, no una limitación de medios:** se dispone de todos los componentes necesarios para el montaje definitivo.

**El objetivo era una solución válida para dos instalaciones distintas.** Montar el sistema sobre una de las piscinas habría orientado el desarrollo hacia las particularidades de esa instalación concreta: su tipo de toma de agua, la geometría de su skimmer, el recorrido de su tubería. Eso es exactamente lo que se quería evitar al elegir dos piscinas diferentes como punto de partida. El banco obliga a validar el **comportamiento del sistema**, no su acoplamiento a una piscina.

**El banco permite repetir el ensayo; una piscina, no.** En un recipiente se extrae una cantidad conocida de agua y se repite la medida tantas veces como haga falta, en las mismas condiciones. Provocar un descenso de nivel equivalente en una piscina exigiría horas y no sería reproducible, de modo que cada prueba de la máquina de estados habría costado una tarde en lugar de un minuto. Las pruebas de bloqueo por tiempo máximo o por llenados encadenados serían directamente inviables.

**La estación lo impide.** El desarrollo se ha realizado en diciembre, con ambas piscinas fuera de servicio. No hay evaporación apreciable, no hay bañistas y no hay oleaje: no existen los fenómenos que el sistema está diseñado para distinguir. Validar el filtrado de la señal sobre una piscina en estas condiciones no sería más realista, sería menos.

Lo que queda pendiente no es diseño ni desarrollo, sino **instalación**: el conexionado hidráulico sobre la toma de agua y la fijación del flotador dentro del skimmer. Ambas operaciones están descritas en el apartado de configuración y ninguna exige modificar el circuito ni el firmware.

### 12.2. Pruebas realizadas

El desarrollo se validó por fases, de menor a mayor riesgo, mediante cinco sketches independientes.

| Sketch | Qué valida |
|---|---|
| `01_test_flotador` | Lectura del contacto y antirrebote |
| `02_test_rele_led_zumbador` | Actuación sobre el relé e indicadores |
| `03_test_caudalimetro` | Conteo de pulsos por interrupción y calibración |
| `04_test_ble` | Anuncio BLE y transporte de mensajes |
| `05_piscina_final` | Sistema completo |

### Pruebas realizadas sobre el sistema completo

| Prueba | Resultado esperado | Estado |
|---|---|---|
| Señal breve y recuperación antes de la ventana | `CONFIRMANDO` → `REPOSO (descartado)`, sin actuar el relé | ✅ |
| Señal sostenida | `LLENANDO` a los 12 s, relé activado | ✅ |
| Recuperación del nivel durante el llenado | `LLENADO seg=...` y cierre por nivel | ✅ |
| Señal sostenida más allá del tiempo máximo | `BLOQUEADO: tiempo maximo superado` | ✅ |
| Tecla en estado bloqueado | `REPOSO (desbloqueado a mano)` | ✅ |
| Latido periódico | `LATIDO ...` cada 60 s | ✅ |
| Notificaciones BLE desde nRF Connect | Mismos mensajes en móvil y monitor serie | ✅ |
| Llenados encadenados | `BLOQUEADO: demasiados llenados seguidos` al cuarto | *[COMPLETAR]* |
| Actuación sobre la electroválvula con 12 V | Clic de apertura y cierre | *[COMPLETAR]* |
| Medida de caudal con agua | `litros=` coherente con el volumen real | *[COMPLETAR]* |

### Traza de una sesión real

```
LLENANDO
   sensor: nivel correcto
LLENADO seg=8
REPOSO (nivel alcanzado)
   sensor: falta agua
CONFIRMANDO
   sensor: nivel correcto
REPOSO (descartado)
LATIDO REPOSO nivel=ok
```

Esta traza documenta dos comportamientos clave. El primero, que **el llenado termina por nivel y no por tiempo**: la línea `LLENADO seg=8` aparece inmediatamente después de que el sensor informe de nivel correcto. El segundo, y más relevante, que **la ventana de confirmación descarta efectivamente las señales transitorias**: el sistema entra en `CONFIRMANDO`, la señal se interrumpe y vuelve a `REPOSO (descartado)` sin haber llegado a actuar sobre el relé.

Obsérvese también que cada mensaje de sensor aparece una sola vez por cambio. Sin el antirrebote se observarían ráfagas de mensajes en cada movimiento del flotador.

---

## 13. Estado del proyecto

**Funcionando y validado:** detección de nivel, antirrebote, ventana de confirmación, máquina de estados completa, actuación sobre el relé, indicación por LED y zumbador, bloqueo ante avería, desbloqueo manual, comunicación BLE con notificaciones y comandos, y panel de control propio sobre Web Bluetooth.

**Montado y pendiente de validación con agua:** electroválvula y caudalímetro.

**Diseñado y no construido:** la pasarela sobre Raspberry Pi, con el almacenamiento del histórico y los avisos. Se aborda en la Práctica 2.

Conviene subrayar el reparto, porque determina qué depende de qué:

| Función | Quién la realiza | Estado |
|---|---|---|
| Medir el volumen aportado | Caudalímetro | Montado |
| Decidir y protegerse ante fallos | Microcontrolador | **Funcionando** |
| Consultar el estado y el consumo | Panel Web Bluetooth | **Funcionando** |
| Almacenar el histórico y avisar | Pasarela | Pendiente |

El sistema **no depende de la pasarela para cumplir su función principal**. Sin ella se pierde el histórico, no el control del nivel ni la medida del consumo.

---

## 14. Líneas futuras

- **Pasarela sobre Raspberry Pi** que reciba los eventos por BLE y almacene el histórico de llenados. Se aborda en la Práctica 2 y resuelve de paso el acceso desde cualquier plataforma, al servir una página web sobre la red local en lugar de exigir un cliente BLE.
- **Detección de pérdidas** por comparación entre el consumo real registrado y el esperado según las condiciones ambientales. Es la aplicación directa del registro que este sistema genera y la razón de fondo para medir el caudal. El conjunto de datos empleado actualmente es simulado; la pasarela es el componente que permitirá sustituirlo por medidas reales.
- **Sonda de temperatura**, para relacionar el consumo con la evaporación y afinar el modelo de consumo esperado.
- **Interruptor físico** de corte y desbloqueo junto al equipo, para no depender del puerto serie ni del móvil.
- **Caja estanca y conexionado definitivo**, sustituyendo la protoboard.

---

## 15. Estructura del repositorio

| Carpeta | Contenido |
|---|---|
| `1_propuestas/` | Propuesta inicial del proyecto |
| `2_contexto/` | Documentación del contexto |
| `3_arquitectura/` | Arquitectura y decisiones de diseño |
| `4_proyecto/` | Firmware: los cinco sketches |
| `5_pruebas/` | Trazas, vídeo de la demostración y material gráfico |
| `6_presentacion/` | Presentación en Marp e imágenes |

---

## 16. Referencias

Canal de Isabel II. (2026). *Tarifas 2026*. https://175aniversario.canaldeisabelsegunda.es/wp-content/uploads/2026/01/Tarifas_Canal-de-Isabel-II-web.pdf

Decreto 29/2025, de 28 de mayo, del Consejo de Gobierno, por el que se aprueban las tarifas máximas de los servicios de abastecimiento, saneamiento y reutilización del agua en la Comunidad de Madrid. *Boletín Oficial de la Comunidad de Madrid*, 129, 31 de mayo de 2025.

Comité Europeo de Normalización. *EN 17645. Comportamiento ambiental de las piscinas domésticas exteriores*.

Instituto Andaluz de Investigación y Formación Agraria, Pesquera, Alimentaria y de la Producción Ecológica (IFAPA). *Red de Información Agroclimática de Andalucía (RIA). Estación meteorológica de Almería*. https://www.juntadeandalucia.es/agriculturaypesca/ifapa/riaweb/web/

Instituto Nacional de Estadística. (2026). *Estadística sobre el Suministro y Saneamiento del Agua. Año 2024* [Nota de prensa, 2 de julio de 2026]. https://www.ine.es/dyngs/Prensa/ESSA2024.htm

Ley 9/2010, de 30 de julio, de Aguas para Andalucía. *Boletín Oficial del Estado*, 208, 27 de agosto de 2010. https://www.boe.es/eli/es-an/l/2010/07/30/9/con

Nordic Semiconductor. *Nordic UART Service (NUS)*. nRF Connect SDK Documentation. https://nrfconnectdocs.nordicsemi.com/ncs/latest/nrf/libraries/bluetooth/services/nus.html

Resolución de 19 de julio de 2024, de la Dirección General de Tributos, Financiación, Relaciones Financieras con las Corporaciones Locales y Juego, por la que se autorizan las tarifas de abastecimiento de agua potable gestionadas por Gestión de Aguas del Levante Almeriense, S.A. (Galasa). *Boletín Oficial de la Junta de Andalucía*, 149, 1 de agosto de 2024. https://www.juntadeandalucia.es/boja/2024/149/35

Seeed Studio. *Getting Started with Seeed Studio XIAO nRF52840 Series*. Seeed Studio Wiki. https://wiki.seeedstudio.com/XIAO_BLE/
