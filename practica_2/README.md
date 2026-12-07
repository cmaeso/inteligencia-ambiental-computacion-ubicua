# Dataset de ciclos de llenado de piscina (Práctica 2)

Dataset etiquetado generado a partir del sistema de la Práctica 1: un flotador en el
skimmer que abre una electroválvula cuando el nivel baja de la marca y la cierra al
recuperarlo, con un tiempo máximo de llenado que bloquea el sistema (`BLOQUEADO`).

## Por qué cada fila es un ciclo de llenado

El flotador es un sensor binario: no mide cuánto ha bajado el agua, solo si está por
encima o por debajo de la marca. Lo que el dispositivo sí puede registrar es **cuándo**
empieza cada llenado, **cuánto dura** y cuántas veces rebota el flotador. Una fuga no
se ve en una lectura suelta, pero sí en el patrón de llenados: se vuelven más
frecuentes o más largos de lo que explica la evaporación de ese día.

## Origen de los datos

Los datos son **simulados**. La piscina solo se usa de junio a septiembre y no es
posible registrar una temporada real antes de la entrega. El simulador reproduce la
lógica del flotador y la válvula de la P1 sobre un modelo físico sencillo:

- Lámina de agua de 18 m² (6 × 3 m): 1 mm de nivel = 18 L.
- Evaporación calculada a partir de temperatura, humedad y viento (déficit de presión de vapor), concentrada en horas de sol. Media en torno a 4–5 mm/día.
- Bañistas entre las 11 y las 20 h, más en fines de semana y en agosto.
- Lavado de filtro cada 6–9 días (300–500 L).
- Tormentas de verano ocasionales, que suben el nivel.
- En el 40 % de las temporadas aparece una fuga. Su intensidad rota entre pequeña (2–4 mm/día), media (4–8) y grande (8–12), para que haya fugas de los tres tamaños.
- Un 1,5 % de los llenados fallan (válvula atascada o sin presión) y acaban en `BLOQUEADO`.

Valores **provisionales**, pendientes de medir en la instalación real:
`CAUDAL_LPM = 15` y `HISTERESIS_MM = 15`. Están al principio del script.

## Archivos

| Archivo | Contenido |
|---|---|
| `simulador_piscina.py` | Script que genera el dataset: 30 temporadas por defecto, reproducible con `--semilla` |
| `salida/dataset_ciclos.csv` | **Dataset**: lo que el dispositivo puede observar, más la etiqueta |
| `salida/dataset_verdad_simulador.csv` | Desglose real de pérdidas de cada ciclo. Sirve para validar las etiquetas, **no** para entrenar (el dispositivo no lo conoce) |

## Columnas de `dataset_ciclos.csv`

| Columna | Descripción | Origen en el dispositivo |
|---|---|---|
| `ciclo_id` | Identificador del ciclo | — |
| `temporada` | Año simulado | — |
| `inicio` | Fecha y hora en que se abre la válvula | Reloj |
| `hora_del_dia` | Hora de inicio (0–23) | Reloj |
| `dia_semana` | 0 = lunes … 6 = domingo | Reloj |
| `horas_desde_anterior` | Tiempo desde que terminó el llenado anterior | Reloj |
| `duracion_llenado_min` | Minutos con la válvula abierta | Reloj |
| `volumen_estimado_l` | Duración × caudal nominal | Calculado |
| `rebotes_flotador` | Señales de falta de agua descartadas en CONFIRMANDO desde el llenado anterior (oleaje) | Sketch (`descartes`) |
| `bloqueado` | 1 si se superó el tiempo máximo | Lógica de la P1 |
| `t_max_media_c` | Temperatura máxima media del intervalo | Previsión / AEMET |
| `humedad_media_pct` | Humedad relativa media | Previsión / AEMET |
| `viento_medio_ms` | Viento medio (m/s) | Previsión / AEMET |
| `lluvia_mm` | Lluvia acumulada en el intervalo | Previsión / AEMET |
| `evap_esperada_mm_dia` | Evaporación esperada según el tiempo | Calculado |
| `perdida_observada_mm_dia` | Agua repuesta dividida entre los días del intervalo (mínimo 1 día) | Calculado |
| `etiqueta` | Causa principal del ciclo | Simulador |

## Etiquetas

Se asigna una por ciclo, en este orden de prioridad:

1. `fallo`: el llenado superó el tiempo máximo y el sistema quedó bloqueado.
2. `lavado_filtro`: hubo un lavado de filtro en el intervalo, que es lo que provoca el llenado.
3. `fuga`: había una fuga activa durante el intervalo.
4. `uso_intenso`: los bañistas causaron más del 30 % de la pérdida.
5. `normal`: la pérdida se debe sobre todo a la evaporación.

## Limitaciones

- Es un dataset sintético. Antes de usar un modelo en producción habría que reentrenarlo o validarlo con registros reales de la instalación.
- Las fugas grandes son fáciles de detectar. Las pequeñas (2–3 mm/día) se confunden con días de mucho calor o mucho uso, y ese es el caso realmente interesante para el modelo.
- `fallo` es una clase muy minoritaria (≈2 %), como en la realidad.
