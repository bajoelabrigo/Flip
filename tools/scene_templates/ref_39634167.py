"""39634167 (liquid title animations: titles that come in with cartoon water): each element rebuilt drawing by drawing
from positions read by eye off a grid (ref_39634167_eNN.py, DRAWING_BRIEF.md); the words are text clips."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Título: disco cian que estalla en agujeros (bokeh)"),
    ("e02", "Título: ola que barre de izquierda a derecha (pasillo)"),
    ("e03", "Título: mancha que corre y se deshace en puntos (bañera)"),
    ("e04", "Título: ola grande con picos sobre la moto (mar)"),
    ("e05", "Título: cúpula que sube y cae en corona (cuarto)"),
    ("e06", "Título: copa que crece y se hunde en charco (calle)"),
    ("e07", "Título: chapoteo bajo que salpica (oficina)"),
    ("e08", "Título: arco que gira en anillo (silueta)"),
    ("e09", "Título: trazo que cruza y se afina (pared roja)"),
)

register_pack("39634167", "y63", ELEMENTS, style="flat", seed0=3500)
