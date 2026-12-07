"""
Simulador de ciclos de llenado de la piscina (Práctica 2 - Edge Computing)

Genera un dataset etiquetado a partir del sistema de la Práctica 1:
un flotador en el skimmer que abre una electroválvula cuando el nivel
baja de la marca y la cierra cuando vuelve a subir, con un tiempo
máximo de llenado que bloquea el sistema (BLOQUEADO) si se supera.

Cada fila del dataset es un CICLO DE LLENADO, que es lo único que el
dispositivo puede observar con un flotador (señal binaria).

Uso:
    python simulador_piscina.py            # genera los CSV en ./salida
    python simulador_piscina.py --semilla 7 --temporadas 20
"""

import argparse
import csv
import math
import os
import random
from datetime import datetime, timedelta

# ---------------------------------------------------------------------------
# PARÁMETROS DE LA INSTALACIÓN  (cambiar cuando se midan los valores reales)
# ---------------------------------------------------------------------------
SUPERFICIE_M2 = 18.0         # lámina de agua 6 x 3 m (piscina de Vera)
CAUDAL_LPM = 15.0            # PROVISIONAL: caudal de la toma (L/min). Medir con un cubo.
HISTERESIS_MM = 15.0         # PROVISIONAL: lo que baja el agua antes de que el flotador active el llenado
TIEMPO_MAX_MIN = 60.0        # tiempo máximo de llenado antes de BLOQUEADO
HORAS_HASTA_REARME = (10, 24)  # tiempo que tarda alguien en rearmar el sistema tras un bloqueo

# ---------------------------------------------------------------------------
# PARÁMETROS DE LA SIMULACIÓN
# ---------------------------------------------------------------------------
INICIO_TEMPORADA = (6, 1)    # 1 de junio
FIN_TEMPORADA = (9, 30)      # 30 de septiembre
PROB_FUGA_TEMPORADA = 0.4    # probabilidad de que aparezca una fuga en una temporada
# intensidad de la fuga (mm/día): las temporadas con fuga van rotando por los tres tramos
# para que el dataset tenga fugas de todos los tamaños en la misma proporción.
# Las pequeñas son las difíciles, porque se confunden con un día de calor.
FUGA_TRAMOS_MM_DIA = [(2.0, 4.0), (4.0, 8.0), (8.0, 12.0)]
DIAS_ENTRE_LAVADOS = (6, 9)  # cada cuánto se hace lavado de filtro
LAVADO_LITROS = (300, 500)   # agua que se gasta en cada lavado
LITROS_POR_BANISTA = (4.0, 10.0)  # agua que se lleva cada bañista en el día (salpicaduras, salidas)
PROB_FALLO_LLENADO = 0.015   # probabilidad de que un llenado falle (válvula atascada, sin presión...)

LITROS_POR_MM = SUPERFICIE_M2  # 1 mm sobre 18 m² = 18 L
MM_POR_MIN = CAUDAL_LPM / LITROS_POR_MM


# ---------------------------------------------------------------------------
# Meteorología sintética (clima de verano del sureste peninsular)
# Se puede sustituir por datos reales de AEMET OpenData.
# ---------------------------------------------------------------------------
def tiempo_del_dia(fecha, rng):
    dia_temporada = (fecha - datetime(fecha.year, *INICIO_TEMPORADA)).days
    # pico de calor a finales de julio / principios de agosto
    estacional = math.sin(math.pi * dia_temporada / 122)
    t_max = 27 + 6 * estacional + rng.gauss(0, 1.8)
    t_min = t_max - rng.uniform(8, 12)
    humedad = min(90, max(30, rng.gauss(60, 10)))
    viento = max(0.3, rng.gauss(3.0, 1.2))
    # tormentas de verano poco frecuentes, algo más en septiembre
    prob_lluvia = 0.03 if fecha.month < 9 else 0.10
    lluvia = rng.uniform(3, 25) if rng.random() < prob_lluvia else 0.0
    return {"t_max": t_max, "t_min": t_min, "humedad": humedad,
            "viento": viento, "lluvia": lluvia}


def evaporacion_mm_dia(m):
    """Modelo empírico simple basado en el déficit de presión de vapor."""
    t = (m["t_max"] + m["t_min"]) / 2
    es = 0.6108 * math.exp(17.27 * t / (t + 237.3))  # kPa
    deficit = es * (1 - m["humedad"] / 100)
    e = 2.2 * deficit * (1 + 0.15 * m["viento"])
    if m["lluvia"] > 0:
        e *= 0.5  # día nublado
    return e


# reparto horario: la evaporación se concentra en horas de sol,
# los bañistas entre las 11 y las 20
PESO_SOL = [0.2 if (h < 8 or h >= 21) else 1.5 if 12 <= h < 18 else 1.0 for h in range(24)]
PESO_SOL = [p / sum(PESO_SOL) for p in PESO_SOL]
HORAS_BANO = list(range(11, 20))


def banistas_del_dia(fecha, rng):
    finde = fecha.weekday() >= 5
    agosto = fecha.month == 8
    media = 3 + (5 if finde else 0) + (4 if agosto else 0)
    return max(0, int(rng.gauss(media, media * 0.4)))


# ---------------------------------------------------------------------------
# Simulación de una temporada, hora a hora
# ---------------------------------------------------------------------------
def simular_temporada(anio, rng, id_inicial, tramo_fuga):
    inicio = datetime(anio, *INICIO_TEMPORADA)
    fin = datetime(anio, *FIN_TEMPORADA) + timedelta(days=1)

    # fuga: aparece (o no) en un día aleatorio y dura hasta final de temporada
    fuga_inicio, fuga_mm_dia = None, 0.0
    if rng.random() < PROB_FUGA_TEMPORADA:
        fuga_inicio = inicio + timedelta(days=rng.randint(15, 100))
        fuga_mm_dia = rng.uniform(*tramo_fuga)

    proximo_lavado = inicio + timedelta(days=rng.randint(*DIAS_ENTRE_LAVADOS))

    nivel = 0.0  # mm respecto a la marca del flotador (0 = lleno)
    bloqueado_hasta = None
    ultimo_fin_llenado = inicio
    ciclos, detalle = [], []

    # acumuladores del intervalo entre llenados (la "verdad" del simulador)
    acc = dict(evap=0.0, banistas=0.0, fuga=0.0, lavado=0.0, lluvia=0.0,
               evap_esperada=0.0, horas=0, t_max=[], humedad=[], viento=[], n_banistas=0)

    hora = inicio
    meteo, n_ban = None, 0
    while hora < fin:
        if hora.hour == 0 or meteo is None:
            meteo = tiempo_del_dia(hora, rng)
            evap_dia = evaporacion_mm_dia(meteo)
            n_ban = banistas_del_dia(hora, rng)
            acc["t_max"].append(meteo["t_max"])
            acc["humedad"].append(meteo["humedad"])
            acc["viento"].append(meteo["viento"])
            acc["n_banistas"] += n_ban
            acc["evap_esperada"] += evap_dia  # lo que el dispositivo podría calcular con la previsión

        # --- pérdidas y ganancias de esta hora ---
        evap = evap_dia * PESO_SOL[hora.hour]
        ban = 0.0
        if hora.hour in HORAS_BANO and n_ban:
            litros = n_ban * rng.uniform(*LITROS_POR_BANISTA) / len(HORAS_BANO)
            ban = litros / LITROS_POR_MM
        fuga = fuga_mm_dia / 24 if fuga_inicio and hora >= fuga_inicio else 0.0
        lluvia = meteo["lluvia"] if hora.hour == 17 else 0.0  # la tormenta cae de golpe
        lavado = 0.0
        if hora >= proximo_lavado and hora.hour == 10:
            lavado = rng.uniform(*LAVADO_LITROS) / LITROS_POR_MM
            proximo_lavado = hora + timedelta(days=rng.randint(*DIAS_ENTRE_LAVADOS))

        nivel += lluvia - evap - ban - fuga - lavado
        nivel = min(nivel, 30.0)  # por encima rebosa por el skimmer/rebosadero
        acc["evap"] += evap; acc["banistas"] += ban; acc["fuga"] += fuga
        acc["lavado"] += lavado; acc["lluvia"] += lluvia; acc["horas"] += 1

        # --- lógica del flotador + electroválvula (igual que en la P1) ---
        if bloqueado_hasta and hora >= bloqueado_hasta:
            bloqueado_hasta = None  # alguien rearma el sistema

        if bloqueado_hasta is None and nivel <= -HISTERESIS_MM:
            fallo = rng.random() < PROB_FALLO_LLENADO
            caudal = MM_POR_MIN * rng.uniform(0.9, 1.1)  # la presión de red varía
            if fallo:
                caudal *= rng.uniform(0.0, 0.3)  # válvula atascada o sin presión
            # el nivel sigue bajando mientras se llena (pérdidas de esta hora)
            perdida_min = (evap + ban + fuga) / 60
            neto = caudal - perdida_min
            duracion = (-nivel / neto) if neto > 0 else float("inf")
            bloqueo = duracion > TIEMPO_MAX_MIN
            duracion = min(duracion, TIEMPO_MAX_MIN)

            # rebotes del flotador: oleaje por bañistas y viento
            hay_bano = hora.hour in HORAS_BANO and n_ban > 0
            media_reb = 0.3 + (n_ban * 0.4 if hay_bano else 0) + max(0, meteo["viento"] - 3) * 0.5
            rebotes = sum(1 for _ in range(int(media_reb * 4)) if rng.random() < 0.25)

            if bloqueo:
                nivel += neto * duracion if neto > 0 else 0
                bloqueado_hasta = hora + timedelta(hours=rng.randint(*HORAS_HASTA_REARME))
            else:
                nivel = 0.0

            # --- etiqueta: causa principal del ciclo ---
            perdidas = acc["evap"] + acc["banistas"] + acc["fuga"] + acc["lavado"]
            if bloqueo:
                etiqueta = "fallo"
            elif acc["lavado"] > 0:
                etiqueta = "lavado_filtro"  # el llenado lo provoca el lavado, haya fuga o no
            elif acc["fuga"] > 0:
                etiqueta = "fuga"
            elif acc["banistas"] > 0.30 * perdidas:
                etiqueta = "uso_intenso"
            else:
                etiqueta = "normal"

            dias = max(acc["horas"] / 24, 1.0)  # mínimo un día para que el ritmo no se dispare
            fila = {
                "ciclo_id": id_inicial + len(ciclos),
                "temporada": anio,
                "inicio": hora.strftime("%Y-%m-%d %H:00"),
                "hora_del_dia": hora.hour,
                "dia_semana": hora.weekday(),
                "horas_desde_anterior": round((hora - ultimo_fin_llenado).total_seconds() / 3600, 1),
                "duracion_llenado_min": round(duracion, 1),
                "volumen_estimado_l": round(duracion * CAUDAL_LPM, 0),
                "rebotes_flotador": rebotes,
                "bloqueado": int(bloqueo),
                "t_max_media_c": round(sum(acc["t_max"]) / len(acc["t_max"]), 1),
                "humedad_media_pct": round(sum(acc["humedad"]) / len(acc["humedad"]), 0),
                "viento_medio_ms": round(sum(acc["viento"]) / len(acc["viento"]), 1),
                "lluvia_mm": round(acc["lluvia"], 1),
                "evap_esperada_mm_dia": round(acc["evap_esperada"] / len(acc["t_max"]), 2),
                "perdida_observada_mm_dia": round(duracion * CAUDAL_LPM / LITROS_POR_MM / dias, 2),
                "etiqueta": etiqueta,
            }
            ciclos.append(fila)
            detalle.append({
                "ciclo_id": fila["ciclo_id"],
                "real_evaporacion_mm": round(acc["evap"], 2),
                "real_banistas_mm": round(acc["banistas"], 2),
                "real_fuga_mm": round(acc["fuga"], 2),
                "real_lavado_mm": round(acc["lavado"], 2),
                "real_lluvia_mm": round(acc["lluvia"], 2),
                "fuga_activa_mm_dia": round(fuga_mm_dia, 2) if acc["fuga"] > 0 else 0,
                "num_banistas": acc["n_banistas"],
            })

            ultimo_fin_llenado = hora + timedelta(minutes=duracion)
            acc = dict(evap=0.0, banistas=0.0, fuga=0.0, lavado=0.0, lluvia=0.0,
                       evap_esperada=evap_dia, horas=0, t_max=[meteo["t_max"]],
                       humedad=[meteo["humedad"]], viento=[meteo["viento"]], n_banistas=0)

        hora += timedelta(hours=1)

    return ciclos, detalle


def escribir_csv(ruta, filas):
    with open(ruta, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=list(filas[0].keys()))
        w.writeheader()
        w.writerows(filas)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--semilla", type=int, default=42)
    p.add_argument("--temporadas", type=int, default=30)
    p.add_argument("--salida", default="salida")
    a = p.parse_args()

    rng = random.Random(a.semilla)
    os.makedirs(a.salida, exist_ok=True)
    ciclos, detalle = [], []
    for i in range(a.temporadas):
        c, d = simular_temporada(2016 + i, rng, len(ciclos),
                                 FUGA_TRAMOS_MM_DIA[i % len(FUGA_TRAMOS_MM_DIA)])
        ciclos += c
        detalle += d

    escribir_csv(os.path.join(a.salida, "dataset_ciclos.csv"), ciclos)
    escribir_csv(os.path.join(a.salida, "dataset_verdad_simulador.csv"), detalle)

    print(f"Ciclos generados: {len(ciclos)} en {a.temporadas} temporadas")
    conteo = {}
    for c in ciclos:
        conteo[c["etiqueta"]] = conteo.get(c["etiqueta"], 0) + 1
    for k, v in sorted(conteo.items(), key=lambda x: -x[1]):
        print(f"  {k:15s} {v:5d}  ({100 * v / len(ciclos):.1f} %)")


if __name__ == "__main__":
    main()
