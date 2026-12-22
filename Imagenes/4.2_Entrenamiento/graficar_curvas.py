#!/usr/bin/env python3
"""Grafica el error de entrenamiento por iteración a partir de los registros.

Lee Resultados/<tipografia>_entrenamiento.log (líneas "L= <valor>") y escribe
curvas_error.png en esta carpeta. Requiere matplotlib.

Uso, desde la raíz del repositorio:
    python Imagenes/4.2_Entrenamiento/graficar_curvas.py        # curvas_error.png (español)
    python Imagenes/4.2_Entrenamiento/graficar_curvas.py en     # curvas_error_en.png (inglés)
"""
import re
import sys
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
from matplotlib.ticker import FuncFormatter, LogLocator, NullFormatter

RAIZ = Path(__file__).resolve().parents[2]
INGLES = len(sys.argv) > 1 and sys.argv[1] == "en"
SALIDA = Path(__file__).resolve().parent / ("curvas_error_en.png" if INGLES else "curvas_error.png")

# Textos del gráfico en cada idioma. El separador decimal sigue el idioma.
if INGLES:
    T_CONFIG = "{n} hidden neurons, η = {e}"
    T_SERIE = "{nombre} ({n} iterations; {config})"
    T_X = "Iteration (log scale)"
    T_Y = "Error L of the iteration (log scale)"
    T_NOTA = "alfabeto: the error stayed around 43.5\nbetween iterations 10 and 100"
    DECIMAL = "."
else:
    T_CONFIG = "{n} neuronas ocultas, η = {e}"
    T_SERIE = "{nombre} ({n} iteraciones; {config})"
    T_X = "Iteración (escala logarítmica)"
    T_Y = "Error L de la iteración (escala logarítmica)"
    T_NOTA = "alfabeto: el error se mantuvo en torno a 43,5\nentre las iteraciones 10 y 100"
    DECIMAL = ","

# Orden y colores fijos de la paleta categórica (azul, naranja, aqua, amarillo, magenta).
SERIES = [
    ("aaññ", "#257de0", T_CONFIG.format(n="10", e="0.5".replace(".", DECIMAL))),
    ("alfabeto", "#f47230", T_CONFIG.format(n="50", e="0.5".replace(".", DECIMAL))),
    ("patentes", "#00b894", T_CONFIG.format(n="40", e="0.5".replace(".", DECIMAL))),
    ("patentes_viejas", "#f2a600", T_CONFIG.format(n="40", e="0.5".replace(".", DECIMAL))),
    ("mnist", "#ee7fac", T_CONFIG.format(n="30", e="0.1".replace(".", DECIMAL))),
]

SUPERFICIE = "#ffffff"
TEXTO = "#191919"
TEXTO_SEC = "#666666"
REJILLA = "#e6e6e6"
EJES = "#cfcfcf"


def leer_errores(nombre):
    texto = (RAIZ / "Resultados" / f"{nombre}_entrenamiento.log").read_text(
        encoding="utf-8", errors="replace")
    return [float(v) for v in re.findall(r"L= ([0-9.]+)", texto)]


def formato_coma(valor, _pos=None):
    texto = f"{valor:g}"
    return texto.replace(".", DECIMAL)


fig, ax = plt.subplots(figsize=(9, 5.4), dpi=200)
fig.patch.set_facecolor(SUPERFICIE)
ax.set_facecolor(SUPERFICIE)

for nombre, color, config in SERIES:
    errores = leer_errores(nombre)
    iteraciones = range(1, len(errores) + 1)
    etiqueta = T_SERIE.format(nombre=nombre, n=len(errores), config=config)
    ax.plot(iteraciones, errores, color=color, linewidth=1.8,
            solid_capstyle="round", solid_joinstyle="round", label=etiqueta)
    ax.plot([len(errores)], [errores[-1]], marker="o", markersize=6.5,
            markerfacecolor=color, markeredgecolor=SUPERFICIE,
            markeredgewidth=1.6, linestyle="none")

ax.set_xscale("log")
ax.set_yscale("log")
ax.set_xlim(0.9, 4000)
ax.set_ylim(4e-4, 1500)

ax.xaxis.set_major_locator(LogLocator(base=10, numticks=6))
ax.yaxis.set_major_locator(LogLocator(base=10, numticks=10))
ax.xaxis.set_major_formatter(FuncFormatter(formato_coma))
ax.yaxis.set_major_formatter(FuncFormatter(formato_coma))
ax.xaxis.set_minor_formatter(NullFormatter())
ax.yaxis.set_minor_formatter(NullFormatter())

ax.grid(True, which="major", color=REJILLA, linewidth=0.8, linestyle="-")
ax.set_axisbelow(True)
for lado in ("top", "right"):
    ax.spines[lado].set_visible(False)
for lado in ("left", "bottom"):
    ax.spines[lado].set_color(EJES)
ax.tick_params(which="both", colors=TEXTO_SEC, labelsize=9, color=EJES)
ax.tick_params(which="major", length=3)
ax.tick_params(which="minor", length=1.5)

ax.set_xlabel(T_X, color=TEXTO, fontsize=10, labelpad=8)
ax.set_ylabel(T_Y, color=TEXTO,
              fontsize=10, labelpad=8)

# Una sola anotación: la meseta de alfabeto, que justifica no cortar el entrenamiento antes.
ax.annotate(T_NOTA,
            xy=(110, 43.5), xytext=(70, 130), color=TEXTO_SEC, fontsize=8.5,
            ha="left", va="center",
            arrowprops=dict(arrowstyle="-", color=EJES, linewidth=0.9,
                            shrinkA=2, shrinkB=2))

# La esquina inferior izquierda está libre: ninguna curva pasa por ahí.
ax.legend(loc="lower left", bbox_to_anchor=(0.01, 0.02), frameon=False, fontsize=8.5,
          labelcolor=TEXTO, handlelength=2.2, borderaxespad=0.4)

fig.tight_layout()
fig.savefig(SALIDA, facecolor=SUPERFICIE)
print("escrito:", SALIDA)
