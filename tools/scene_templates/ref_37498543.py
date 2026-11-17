"""37498543 (liquid elements over footage and on their own): each element rebuilt drawing by drawing from positions
read by eye off a grid (ref_37498543_eNN.py, DRAWING_BRIEF.md); each colour its own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: mancha blanca y azul"),
    ("e02", "Líquido: gotas y salpicones de colores"),
    ("e03", "Transición: anillo rosa"),
    ("e04", "Líquido: gotas y salpicones azul y magenta"),
    ("e05", "Transición: líquido morado con arcos"),
    ("e06", "Título: gotas naranjas"),
    ("e07", "Transición: bola turquesa"),
    ("e08", "Líquido: gotas naranja y turquesa"),
    ("e09", "Transición: salpicón naranja"),
    ("e10", "Título: líquido que barre con gotas rojas"),
    ("e11", "Líquido: gotas de colores y bola"),
    ("e13", "Líquido: gota que sube y estalla"),
    ("e14", "Líquido: corona"),
    ("e15", "Líquido: estela"),
    ("e16", "Líquido: chorro que llena"),
    ("e17", "Líquido: estallido"),
    ("e18", "Líquido: columna"),
    ("e20", "Líquido: anillo que se cierra en bola"),
    ("e21", "Líquido: gota y estrella"),
    ("e22", "Líquido: gotas que rebotan"),
    ("e23", "Transición: mancha blanca con huecos"),
)

register_pack("37498543", "c37", ELEMENTS, style="core", seed0=400)
