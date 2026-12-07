# Automatización del llenado de una piscina doméstica

Control de nivel y registro de consumo.

**Inteligencia Ambiental y Computación Ubicua** · Grado en Inteligencia Artificial, URJC

Carmen Maeso Soler · Miriam Kilani Kasbashi

## El proyecto

El llenado de la piscina de una vivienda unifamiliar se realiza a mano, abriendo la toma de agua y cerrándola un rato después. El olvido provoca desbordamientos, y el resto del tiempo el nivel queda por debajo del correcto. Tampoco existe ningún registro del agua consumida.

El sistema detecta que falta agua, abre la toma, repone hasta recuperar el nivel y contabiliza los litros aportados. Avisa si detecta un comportamiento anómalo.

El desarrollo se realiza sobre **dos piscinas distintas**, en Almería y en Madrid, de modo que la solución no quede ajustada a una instalación concreta.

## Contenido

| Carpeta | Qué contiene |
|---|---|
| `1_propuestas/` | Propuesta inicial del proyecto |
| `2_contexto/` | Problema, contexto operativo, cuantificación del coste y estado del arte |
| `3_arquitectura/` | Componentes, decisiones de diseño y secuencia de funcionamiento |
| `4_proyecto/` | Firmware del nodo, con su propio README |
| `5_pruebas/` | Banco de pruebas: montaje, registros de los ensayos y material gráfico |
| `6_presentacion/` | Presentación en Marp y sus imágenes |
| `TareasDeClase/` | Ejercicios de la asignatura, ajenos al proyecto |

## Cómo está construido

- **Nodo:** Seeed XIAO nRF52840
- **Sensor:** interruptor de flotador instalado dentro del skimmer
- **Actuador:** electroválvula normalmente cerrada, accionada a través de un módulo de relé
- **Medida:** caudalímetro de efecto Hall en la línea de llenado
- **Comunicaciones:** Bluetooth hacia una Raspberry Pi, que hace de pasarela hacia la red y de servidor local del histórico

La lógica de control reside por completo en el nodo: ante una caída de la red el sistema pierde el registro, no la función principal.

## Estado

**Funcionando** — detección de nivel con flotador, lógica de control, actuación sobre el relé, filtrado de la señal y bloqueo ante avería.

**Pendiente, hidráulica** — electroválvula y caudalímetro.

**Pendiente, comunicaciones** — avisos e histórico, sobre la Raspberry Pi.

**Línea futura** — detección de pérdidas por comparación entre el consumo real y el esperado.