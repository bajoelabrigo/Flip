"""58324467 (flat cel electricity): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_58324467_eNN.py, DRAWING_BRIEF.md); the dark page, the watermark and the brand outro are not drawn."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Electricidad: maraña lima que estalla"),
    ("e02", "Electricidad: contorno amarillo con cuerda en zigzag"),
    ("e03", "Electricidad: cadena verde de lazos"),
    ("e04", "Electricidad: aros menta que giran"),
)

register_pack("58324467", "z58", ELEMENTS, style="flat", seed0=4000)
