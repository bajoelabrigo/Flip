"""50502562 (colour liquid transitions over footage): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_50502562_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: oleada cian y violeta"),
    ("e02", "Transición: espuma blanca que cubre"),
    ("e03", "Transición: agua turquesa y espuma que abre"),
    ("e04", "Transición: manchas magenta y amarillas"),
    ("e05", "Transición: celdas turquesas"),
    ("e06", "Transición: remolino blanco y cian"),
    ("e07", "Transición: lenguas blancas que abren"),
    ("e08", "Transición: líquido amarillo y verde"),
)

register_pack("50502562", "t50", ELEMENTS, style="flat", seed0=2500)
