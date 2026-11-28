"""28720706 (2D explosion elements, flat white with a colour-glow version noted in each module): each element rebuilt
drawing by drawing from positions read by eye off a grid (ref_28720706_eNN.py / tN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Explosión: cortina de esquirlas"),
    ("e02", "Explosión: abanico de llamas"),
    ("e03", "Explosión: nube que se abre"),
    ("e04", "Explosión: estallido en estrella"),
    ("e05", "Explosión: impacto con arcos"),
    ("e06", "Explosión: hongo que se abre en alas"),
    ("e07", "Explosión: anillo de humo"),
    ("e08", "Explosión: chispazo de esquirlas"),
    ("e09", "Explosión: cúpula con columna"),
    ("e10", "Explosión: rayos en zigzag"),
    ("e11", "Explosión: abanico de chispas"),
    ("e12", "Explosión: chispa en estrella"),
    ("e13", "Explosión: estallido de cómic"),
    ("t1", "Título: estallido de cómic"),
    ("t2", "Título: chispa que escribe"),
    ("t3", "Título: fila de llamas de colores"),
    ("t4", "Título: explosión verde que escribe"),
    ("t5", "Título: salida en línea verde"),
)

register_pack("28720706", "x28", ELEMENTS, style="flat", seed0=1600)
