#!/usr/bin/env python3
"""Análisis de los registros de CO2 del pulmón casero de microalgas.

Convierte los CSV del reactor en gramos de CO2 capturados por día, corrigiendo
por la fuga de la cámara de prueba y por la presión atmosférica de Guadalajara.

Solo usa biblioteca estándar. matplotlib es opcional; si no está, las gráficas
se generan como SVG.

Uso:
    analizar_log.py fuga    <csv> --volumen 54
    analizar_log.py camara  <csv> --volumen 54 --k-fuga 0.31
    analizar_log.py resumen <csv>
    analizar_log.py ejemplo

Ver docs/06-protocolo-medicion-co2.md para el protocolo completo.
"""

import argparse
import csv
import math
import os
import random
import statistics
import sys
from datetime import datetime, timedelta

# --- Constantes ------------------------------------------------------------

# Densidad del CO2. Guadalajara está a 1,566 m: P = 83.9 kPa, volumen molar
# 29.5 L/mol a 25 C, densidad = 44.01/29.5 = 1.49 g/L.
# A nivel del mar serían 1.80 g/L; usar ese valor aquí infla el resultado 17%.
DENSIDAD_CO2_GDL = 1.49  # g/L
DENSIDAD_CO2_NIVEL_MAR = 1.80  # g/L

CO2_AMBIENTE_DEFECTO = 420.0  # ppm
CO2_POR_BIOMASA = 1.8  # g CO2 por g de biomasa seca
EXHALACION_PERSONA = 1000.0  # g CO2/día


# --- Lectura de CSV --------------------------------------------------------

def _buscar_columna(encabezados, candidatos):
    """Encuentra la primera columna cuyo nombre contenga alguno de los candidatos."""
    for cand in candidatos:
        for h in encabezados:
            if cand in h.lower():
                return h
    return None


def _parsear_tiempo(valor):
    """Acepta ISO 8601, 'YYYY-MM-DD HH:MM:SS' o segundos desde epoch."""
    valor = valor.strip()
    try:
        return datetime.fromtimestamp(float(valor))
    except ValueError:
        pass
    for fmt in ("%Y-%m-%dT%H:%M:%S", "%Y-%m-%d %H:%M:%S",
                "%Y-%m-%dT%H:%M", "%Y-%m-%d %H:%M"):
        try:
            return datetime.strptime(valor, fmt)
        except ValueError:
            continue
    raise ValueError("No pude interpretar la marca de tiempo: %r" % valor)


def leer_csv(ruta):
    """Devuelve (columnas, filas) donde filas es una lista de diccionarios."""
    if not os.path.exists(ruta):
        sys.exit("No encuentro el archivo: %s" % ruta)
    with open(ruta, newline="", encoding="utf-8") as f:
        lector = csv.DictReader(f)
        if not lector.fieldnames:
            sys.exit("El archivo %s está vacío o no tiene encabezados." % ruta)
        filas = [fila for fila in lector]
    if not filas:
        sys.exit("El archivo %s no tiene datos." % ruta)
    return lector.fieldnames, filas


def serie_co2(ruta):
    """Extrae (horas_transcurridas, ppm) de un CSV de registro.

    Las horas son relativas al primer renglón, que es lo que piden los modelos.
    """
    columnas, filas = leer_csv(ruta)
    col_t = _buscar_columna(columnas, ["timestamp", "tiempo", "fecha", "hora", "time"])
    col_c = _buscar_columna(columnas, ["co2", "ppm"])
    if col_t is None:
        sys.exit("No encontré columna de tiempo. Columnas: %s" % ", ".join(columnas))
    if col_c is None:
        sys.exit("No encontré columna de CO2. Columnas: %s" % ", ".join(columnas))

    t, c = [], []
    t0 = None
    descartadas = 0
    for fila in filas:
        try:
            marca = _parsear_tiempo(fila[col_t])
            ppm = float(fila[col_c])
        except (ValueError, TypeError, KeyError):
            descartadas += 1
            continue
        if t0 is None:
            t0 = marca
        t.append((marca - t0).total_seconds() / 3600.0)
        c.append(ppm)
    if len(t) < 5:
        sys.exit("Necesito al menos 5 mediciones válidas; encontré %d." % len(t))
    if descartadas:
        print("  (se descartaron %d renglones ilegibles)" % descartadas)
    return t, c


# --- Ajustes ---------------------------------------------------------------

def regresion_lineal(x, y):
    """Mínimos cuadrados y = a + b*x. Devuelve (a, b, r2, error_estandar_b)."""
    n = len(x)
    mx, my = statistics.fmean(x), statistics.fmean(y)
    sxx = sum((xi - mx) ** 2 for xi in x)
    sxy = sum((xi - mx) * (yi - my) for xi, yi in zip(x, y))
    if sxx == 0:
        sys.exit("Todas las mediciones tienen la misma marca de tiempo.")
    b = sxy / sxx
    a = my - b * mx
    syy = sum((yi - my) ** 2 for yi in y)
    residual = sum((yi - (a + b * xi)) ** 2 for xi, yi in zip(x, y))
    r2 = 1 - residual / syy if syy > 0 else float("nan")
    ee_b = math.sqrt(residual / (n - 2) / sxx) if n > 2 else float("nan")
    return a, b, r2, ee_b


def ajustar_fuga(t, c, c_ambiente):
    """Ajusta C(t) = C_amb + (C0 - C_amb)*exp(-k*t).

    Linealiza tomando logaritmo del exceso sobre el ambiente. Solo usa los
    puntos con exceso > 50 ppm: por debajo de eso el ruido del sensor domina
    y el logaritmo amplifica la basura.
    """
    xs, ys = [], []
    for ti, ci in zip(t, c):
        exceso = ci - c_ambiente
        if exceso > 50:
            xs.append(ti)
            ys.append(math.log(exceso))
    if len(xs) < 5:
        sys.exit(
            "Muy pocos puntos por encima de %.0f ppm de ambiente.\n"
            "¿Elevaste el CO2 antes de sellar? ¿El valor de --ambiente es correcto?"
            % c_ambiente
        )
    intercepto, pendiente, r2, ee = regresion_lineal(xs, ys)
    k = -pendiente
    return {
        "k": k,
        "ee_k": ee,
        "c0": math.exp(intercepto) + c_ambiente,
        "r2": r2,
        "n": len(xs),
        "tau": 1.0 / k if k > 0 else float("inf"),
    }


def ajustar_camara(t, c, c_ambiente, k):
    """Ajusta dC/dt = -k*(C - C_amb) - B, con k fija de la corrida de fuga.

    La solución analítica es lineal en sus dos parámetros, así que se resuelve
    con mínimos cuadrados exactos en vez de optimización numérica:

        y = C - C_amb = a*u - b*(1 - u),   con u = exp(-k*t)
        a = C0 - C_amb        b = B/k

    B queda en ppm/h y es la parte del descenso que NO explica la fuga.
    """
    if k <= 0:
        sys.exit("La constante de fuga debe ser positiva (recibí %.4f)." % k)

    u = [math.exp(-k * ti) for ti in t]
    v = [-(1.0 - ui) for ui in u]
    y = [ci - c_ambiente for ci in c]

    s_uu = sum(ui * ui for ui in u)
    s_uv = sum(ui * vi for ui, vi in zip(u, v))
    s_vv = sum(vi * vi for vi in v)
    s_uy = sum(ui * yi for ui, yi in zip(u, y))
    s_vy = sum(vi * yi for vi, yi in zip(v, y))

    det = s_uu * s_vv - s_uv * s_uv
    if abs(det) < 1e-12:
        sys.exit(
            "El ajuste es singular: la corrida es demasiado corta para separar\n"
            "la fuga de la captura. Necesitas más tiempo o más caída de ppm."
        )

    a = (s_uy * s_vv - s_vy * s_uv) / det
    b = (s_uu * s_vy - s_uv * s_uy) / det

    n = len(t)
    ajustados = [a * ui + b * vi for ui, vi in zip(u, v)]
    residual = sum((yi - fi) ** 2 for yi, fi in zip(y, ajustados))
    s2 = residual / (n - 2) if n > 2 else float("nan")
    ee_b = math.sqrt(s2 * s_uu / det) if s2 == s2 and s2 >= 0 else float("nan")

    media_y = statistics.fmean(y)
    syy = sum((yi - media_y) ** 2 for yi in y)
    r2 = 1 - residual / syy if syy > 0 else float("nan")

    return {
        "B": b * k,
        "ee_B": ee_b * k,
        "c0": a + c_ambiente,
        "r2": r2,
        "n": n,
        "ajustados": [fi + c_ambiente for fi in ajustados],
    }


def a_gramos_por_dia(B_ppm_h, volumen_l, densidad=DENSIDAD_CO2_GDL):
    """ppm/h -> g CO2/día."""
    return B_ppm_h * 1e-6 * volumen_l * densidad * 24.0


# --- Gráficas --------------------------------------------------------------

def graficar(ruta_salida, t, c, ajustados, titulo, etiqueta_ajuste):
    """Genera la gráfica con matplotlib si existe; si no, un SVG propio."""
    try:
        import matplotlib
        matplotlib.use("Agg")
        import matplotlib.pyplot as plt
    except ImportError:
        _graficar_svg(ruta_salida, t, c, ajustados, titulo, etiqueta_ajuste)
        return

    fig, ax = plt.subplots(figsize=(9, 5))
    ax.plot(t, c, ".", markersize=4, label="medido", color="#3b6ea5")
    if ajustados:
        ax.plot(t, ajustados, "-", linewidth=2, label=etiqueta_ajuste, color="#c25a3c")
    ax.set_xlabel("tiempo (h)")
    ax.set_ylabel("CO₂ (ppm)")
    ax.set_title(titulo)
    ax.grid(alpha=0.3)
    ax.legend()
    fig.tight_layout()
    if ruta_salida.endswith(".svg"):
        ruta_salida = ruta_salida[:-4] + ".png"
    fig.savefig(ruta_salida, dpi=130)
    plt.close(fig)
    print("Gráfica: %s" % ruta_salida)


def _graficar_svg(ruta, t, c, ajustados, titulo, etiqueta_ajuste):
    """Gráfica SVG mínima, sin dependencias."""
    ancho, alto = 860, 460
    m_izq, m_der, m_arr, m_aba = 70, 20, 50, 55
    pw, ph = ancho - m_izq - m_der, alto - m_arr - m_aba

    tmin, tmax = min(t), max(t)
    todos = list(c) + (list(ajustados) if ajustados else [])
    cmin, cmax = min(todos), max(todos)
    margen = (cmax - cmin) * 0.08 or 10
    cmin, cmax = cmin - margen, cmax + margen

    def px(ti):
        return m_izq + (ti - tmin) / (tmax - tmin or 1) * pw

    def py(ci):
        return m_arr + ph - (ci - cmin) / (cmax - cmin or 1) * ph

    partes = [
        '<?xml version="1.0" encoding="UTF-8"?>',
        '<svg xmlns="http://www.w3.org/2000/svg" width="%d" height="%d" '
        'viewBox="0 0 %d %d" font-family="system-ui, sans-serif">' % (ancho, alto, ancho, alto),
        '<rect width="%d" height="%d" fill="#ffffff"/>' % (ancho, alto),
        '<text x="%d" y="30" font-size="17" font-weight="600" fill="#1a1a1a">%s</text>'
        % (m_izq, _escapar(titulo)),
    ]

    for i in range(5):
        val = cmin + (cmax - cmin) * i / 4
        yy = py(val)
        partes.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="#e3e3e3"/>'
                      % (m_izq, yy, m_izq + pw, yy))
        partes.append('<text x="%.1f" y="%.1f" font-size="12" text-anchor="end" '
                      'fill="#555">%.0f</text>' % (m_izq - 8, yy + 4, val))
    for i in range(5):
        val = tmin + (tmax - tmin) * i / 4
        xx = px(val)
        partes.append('<line x1="%.1f" y1="%.1f" x2="%.1f" y2="%.1f" stroke="#e3e3e3"/>'
                      % (xx, m_arr, xx, m_arr + ph))
        partes.append('<text x="%.1f" y="%.1f" font-size="12" text-anchor="middle" '
                      'fill="#555">%.2f</text>' % (xx, m_arr + ph + 20, val))

    partes.append('<text x="%.1f" y="%d" font-size="13" text-anchor="middle" fill="#333">'
                  'tiempo (h)</text>' % (m_izq + pw / 2, alto - 14))
    partes.append('<text transform="translate(20,%.1f) rotate(-90)" font-size="13" '
                  'text-anchor="middle" fill="#333">CO2 (ppm)</text>' % (m_arr + ph / 2))

    for ti, ci in zip(t, c):
        partes.append('<circle cx="%.1f" cy="%.1f" r="2.1" fill="#3b6ea5"/>' % (px(ti), py(ci)))

    if ajustados:
        puntos = " ".join("%.1f,%.1f" % (px(ti), py(ci)) for ti, ci in zip(t, ajustados))
        partes.append('<polyline points="%s" fill="none" stroke="#c25a3c" stroke-width="2.2"/>'
                      % puntos)
        partes.append('<circle cx="%d" cy="%d" r="4" fill="#c25a3c"/>' % (m_izq + pw - 170, m_arr - 16))
        partes.append('<text x="%d" y="%d" font-size="12" fill="#333">%s</text>'
                      % (m_izq + pw - 160, m_arr - 12, _escapar(etiqueta_ajuste)))

    partes.append('<circle cx="%d" cy="%d" r="4" fill="#3b6ea5"/>' % (m_izq + pw - 250, m_arr - 16))
    partes.append('<text x="%d" y="%d" font-size="12" fill="#333">medido</text>'
                  % (m_izq + pw - 240, m_arr - 12))
    partes.append('</svg>')

    with open(ruta, "w", encoding="utf-8") as f:
        f.write("\n".join(partes))
    print("Gráfica: %s" % ruta)


def _escapar(texto):
    return (texto.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")
            .replace("₂", "2"))


# --- Comandos --------------------------------------------------------------

def cmd_fuga(args):
    t, c = serie_co2(args.csv)
    r = ajustar_fuga(t, c, args.ambiente)

    print()
    print("CORRIDA A — Línea base de fuga de la cámara")
    print("=" * 52)
    print("  Puntos usados          %d de %d" % (r["n"], len(t)))
    print("  CO2 inicial ajustado   %.0f ppm" % r["c0"])
    print("  Constante de fuga k    %.4f ± %.4f /h" % (r["k"], r["ee_k"]))
    print("  Tiempo característico  %.2f h" % r["tau"])
    print("  R²                     %.4f" % r["r2"])
    print()
    if r["k"] > 1.0:
        print("  ⚠ k > 1/h: la cámara fuga demasiado. Sella mejor antes de seguir;")
        print("    con esta fuga, la corrección se va a comer la señal biológica.")
    elif r["k"] < 0.05:
        print("  ⚠ k < 0.05/h es sospechosamente hermético. Verifica que el sensor")
        print("    esté respondiendo y que de verdad elevaste el CO2.")
    else:
        print("  ✓ Fuga en rango razonable (0.1–0.5 /h es lo típico).")
    print()
    print("  Pasa este valor a la corrida C:")
    print("      analizar_log.py camara <csv> --volumen %g --k-fuga %.4f"
          % (args.volumen or 54, r["k"]))
    print()

    if args.grafica:
        ajustados = [args.ambiente + (r["c0"] - args.ambiente) * math.exp(-r["k"] * ti) for ti in t]
        graficar(args.grafica, t, c, ajustados,
                 "Corrida A — fuga de la cámara (k = %.3f /h)" % r["k"], "modelo de fuga")
    return r


def cmd_camara(args):
    t, c = serie_co2(args.csv)

    if args.ventana:
        try:
            lo, hi = (float(x) for x in args.ventana.split(":"))
        except ValueError:
            sys.exit("--ventana se escribe como MIN:MAX, por ejemplo 600:1200")
        pares = [(ti, ci) for ti, ci in zip(t, c) if lo <= ci <= hi]
        if len(pares) < 5:
            sys.exit("La ventana %g–%g ppm deja solo %d puntos." % (lo, hi, len(pares)))
        t0 = pares[0][0]
        t = [p[0] - t0 for p in pares]
        c = [p[1] for p in pares]

    r = ajustar_camara(t, c, args.ambiente, args.k_fuga)
    g_dia = a_gramos_por_dia(r["B"], args.volumen)
    ee_g_dia = a_gramos_por_dia(r["ee_B"], args.volumen)
    g_dia_nivel_mar = a_gramos_por_dia(r["B"], args.volumen, DENSIDAD_CO2_NIVEL_MAR)
    ppm_medio = statistics.fmean(c)

    print()
    print("CORRIDA C — Captura de CO2 del cultivo")
    print("=" * 52)
    print("  Puntos                 %d" % r["n"])
    print("  Ventana medida         %.0f → %.0f ppm (media %.0f ppm)" % (c[0], c[-1], ppm_medio))
    print("  Duración               %.0f min" % ((t[-1] - t[0]) * 60))
    print("  k de fuga (dada)       %.4f /h" % args.k_fuga)
    print("  Volumen de gas         %.1f L" % args.volumen)
    print("  R² del ajuste          %.4f" % r["r2"])
    print()
    print("  Captura biológica B    %.1f ± %.1f ppm/h" % (r["B"], r["ee_B"]))
    print("  ┌────────────────────────────────────────────────┐")
    print("  │  CAPTURA:  %6.2f ± %.2f g CO2/día              │" % (g_dia, ee_g_dia))
    print("  └────────────────────────────────────────────────┘")
    print("  Equivalente en biomasa %.2f g seca/día" % (g_dia / CO2_POR_BIOMASA))
    print("  Fracción de 1 persona  %.3f %%" % (100 * g_dia / EXHALACION_PERSONA))
    print()
    print("  (Con la densidad de nivel del mar habrían salido %.2f g/día," % g_dia_nivel_mar)
    print("   un %.0f %% más. Se usó 1.49 g/L por la altitud de Guadalajara.)"
          % (100 * (g_dia_nivel_mar / g_dia - 1) if g_dia else 0))
    print()
    if r["B"] <= 0:
        print("  ⚠ B salió negativo o cero: el CO2 no bajó más rápido que la fuga.")
        print("    O el cultivo no está fijando, o la k de fuga está sobrestimada.")
    elif ppm_medio > 1000:
        print("  ⚠ La media de %.0f ppm está muy por encima del aire de una casa." % ppm_medio)
        print("    Este número NO se extrapola al desempeño doméstico: corre también")
        print("    una prueba de 700 → 480 ppm. Ver docs/06 §4.")
    print()

    if args.grafica:
        graficar(args.grafica, t, c, r["ajustados"],
                 "Corrida C — captura (%.2f g CO2/día)" % g_dia, "fuga + captura")
    return r


def cmd_resumen(args):
    columnas, filas = leer_csv(args.csv)

    def numerica(nombres):
        col = _buscar_columna(columnas, nombres)
        if col is None:
            return None, []
        vals = []
        for fila in filas:
            try:
                vals.append(float(fila[col]))
            except (ValueError, TypeError, KeyError):
                continue
        return col, vals

    print()
    print("RESUMEN DEL REGISTRO — %s" % os.path.basename(args.csv))
    print("=" * 52)
    print("  Renglones              %d" % len(filas))

    col_t = _buscar_columna(columnas, ["timestamp", "tiempo", "fecha", "hora", "time"])
    horas = None
    if col_t:
        try:
            ini = _parsear_tiempo(filas[0][col_t])
            fin = _parsear_tiempo(filas[-1][col_t])
            horas = (fin - ini).total_seconds() / 3600.0
            print("  Periodo                %s → %s (%.1f h)"
                  % (ini.strftime("%Y-%m-%d %H:%M"), fin.strftime("%Y-%m-%d %H:%M"), horas))
        except ValueError:
            pass

    for etiqueta, nombres, unidad in [
        ("CO2", ["co2", "ppm"], "ppm"),
        ("Temp. cultivo", ["temp_cultivo", "temp_c"], "°C"),
        ("Humedad", ["rh", "humedad"], "%"),
        ("Luz", ["lux"], "lux"),
        ("pH", ["ph"], ""),
    ]:
        col, vals = numerica(nombres)
        if not vals:
            continue
        print("  %-22s min %7.1f  media %7.1f  max %7.1f  %s"
              % (etiqueta, min(vals), statistics.fmean(vals), max(vals), unidad))

    for etiqueta, nombres in [("Luz", ["rele_luz"]), ("Bomba", ["rele_bomba"]),
                              ("Calentador", ["rele_calentador"])]:
        col, vals = numerica(nombres)
        if not vals or horas in (None, 0):
            continue
        fraccion = statistics.fmean(vals)
        print("  %-22s encendido %.1f %% del tiempo (%.1f h)"
              % ("Relé " + etiqueta, 100 * fraccion, fraccion * horas))

    col, temps = numerica(["temp_cultivo", "temp_c"])
    if temps:
        fuera = sum(1 for v in temps if not 28 <= v <= 36)
        print()
        print("  Fuera del rango 28–36 °C: %.1f %% de las mediciones"
              % (100 * fuera / len(temps)))
        if fuera / len(temps) > 0.3:
            print("  ⚠ Más de un tercio fuera de rango: es el predictor más fuerte")
            print("    de baja productividad. Revisa el calentador y la ubicación.")

    col, phs = numerica(["ph"])
    if phs and min(phs) < 8.5:
        print()
        print("  ⚠ pH mínimo de %.2f, por debajo de 8.5." % min(phs))
        print("    Es la señal temprana de contaminación. Ver docs/05 tabla de fallas.")
    print()


def cmd_ejemplo(args):
    """Genera CSV sintéticos con parámetros conocidos, para verificar el script."""
    destino = args.dir
    os.makedirs(destino, exist_ok=True)

    k_real = 0.30
    c_amb = 420.0
    volumen = 54.0
    captura_real = 1.60  # g CO2/día

    # B es la parte del descenso atribuible a la biología, en ppm/h.
    B_real = captura_real / 24.0 / (volumen * 1e-6 * DENSIDAD_CO2_GDL)

    rnd = random.Random(20260919)  # semilla fija: el ejemplo es reproducible
    inicio = datetime(2026, 9, 19, 9, 0, 0)

    # --- Corrida A: solo fuga ---
    ruta_a = os.path.join(destino, "ejemplo_fuga.csv")
    with open(ruta_a, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["timestamp", "co2_ppm", "temp_c", "rh_pct"])
        c0 = 1500.0
        for i in range(181):  # 3 h a 1 min
            t = i / 60.0
            c = c_amb + (c0 - c_amb) * math.exp(-k_real * t)
            w.writerow([(inicio + timedelta(minutes=i)).strftime("%Y-%m-%dT%H:%M:%S"),
                        int(round(c + rnd.gauss(0, 8))), 24.5, 45])

    # --- Corrida C: fuga + captura ---
    ruta_c = os.path.join(destino, "ejemplo_camara.csv")
    with open(ruta_c, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["timestamp", "co2_ppm", "temp_c", "rh_pct"])
        c0 = 1500.0
        c_ss = c_amb - B_real / k_real
        for i in range(61):  # 1 h a 1 min
            t = i / 60.0
            c = c_ss + (c0 - c_ss) * math.exp(-k_real * t)
            w.writerow([(inicio + timedelta(minutes=i)).strftime("%Y-%m-%dT%H:%M:%S"),
                        int(round(c + rnd.gauss(0, 8))), 24.5, 45])

    # --- Registro de 24 h en formato del firmware ---
    ruta_log = os.path.join(destino, "ejemplo.csv")
    with open(ruta_log, "w", newline="", encoding="utf-8") as f:
        w = csv.writer(f)
        w.writerow(["timestamp", "co2_ppm", "temp_c", "rh_pct", "temp_cultivo_c",
                    "lux", "ph", "rele_luz", "rele_bomba", "rele_calentador", "flags"])
        base = datetime(2026, 9, 19, 0, 0, 0)
        for i in range(0, 1440, 5):  # 24 h cada 5 min
            hora = i / 60.0
            luz_on = 1 if 6 <= hora < 22 else 0  # fotoperiodo 16/8
            lux = 12000 + rnd.gauss(0, 400) if luz_on else 2
            temp = 32.0 + (1.2 if luz_on else -1.6) + rnd.gauss(0, 0.4)
            calentador = 1 if temp < 31.5 else 0
            co2 = (520 if luz_on else 610) + rnd.gauss(0, 25)
            ph = 10.1 + 0.15 * math.sin(hora / 24 * 2 * math.pi) + rnd.gauss(0, 0.03)
            w.writerow([(base + timedelta(minutes=i)).strftime("%Y-%m-%dT%H:%M:%S"),
                        int(round(co2)), round(24.0 + rnd.gauss(0, 0.5), 1), 46,
                        round(temp, 2), int(round(lux)), round(ph, 2),
                        luz_on, 1, calentador, "OK"])

    print()
    print("Archivos de ejemplo generados en %s/" % destino)
    print("=" * 52)
    print("  ejemplo_fuga.csv    k real = %.4f /h" % k_real)
    print("  ejemplo_camara.csv  k real = %.4f /h, captura real = %.2f g CO2/día"
          % (k_real, captura_real))
    print("                      (B = %.1f ppm/h con V = %.0f L)" % (B_real, volumen))
    print("  ejemplo.csv         registro de 24 h en formato del firmware")
    print()
    print("Verificación:")
    print("  python3 analizar_log.py fuga   %s --volumen %g" % (ruta_a, volumen))
    print("  python3 analizar_log.py camara %s --volumen %g --k-fuga %.4f"
          % (ruta_c, volumen, k_real))
    print()
    return {"k": k_real, "captura": captura_real, "B": B_real, "volumen": volumen}


# --- CLI -------------------------------------------------------------------

def main(argv=None):
    p = argparse.ArgumentParser(
        description="Analiza los registros de CO2 del pulmón de microalgas.",
        formatter_class=argparse.RawDescriptionHelpFormatter,
        epilog="Protocolo completo en docs/06-protocolo-medicion-co2.md",
    )
    sub = p.add_subparsers(dest="comando", required=True)

    def comunes(sp, volumen_requerido=True):
        sp.add_argument("csv", help="archivo CSV del registro")
        sp.add_argument("--volumen", type=float, required=volumen_requerido,
                        help="volumen de gas de la cámara en litros (caja menos reactor)")
        sp.add_argument("--ambiente", type=float, default=CO2_AMBIENTE_DEFECTO,
                        help="CO2 ambiente en ppm (por defecto %(default)s)")
        sp.add_argument("--grafica", metavar="ARCHIVO.svg",
                        help="genera la gráfica en este archivo")

    sp = sub.add_parser("fuga", help="Corrida A: constante de fuga de la cámara")
    comunes(sp, volumen_requerido=False)

    sp = sub.add_parser("camara", help="Corrida C: captura de CO2 del cultivo")
    comunes(sp)
    sp.add_argument("--k-fuga", type=float, required=True,
                    help="constante de fuga en 1/h, de la corrida A")
    sp.add_argument("--ventana", metavar="MIN:MAX",
                    help="analiza solo el tramo dentro de este rango de ppm, p.ej. 480:700")

    sp = sub.add_parser("resumen", help="Estadísticas de un registro largo")
    sp.add_argument("csv", help="archivo CSV del registro")

    sp = sub.add_parser("ejemplo", help="Genera CSV sintéticos de verificación")
    sp.add_argument("--dir", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "datos"),
                    help="carpeta destino (por defecto %(default)s)")

    args = p.parse_args(argv)
    return {"fuga": cmd_fuga, "camara": cmd_camara,
            "resumen": cmd_resumen, "ejemplo": cmd_ejemplo}[args.comando](args)


if __name__ == "__main__":
    main()
