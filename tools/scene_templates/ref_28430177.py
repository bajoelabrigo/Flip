"""28430177 (cartoon smoke in flat tones): each element rebuilt drawing by drawing from positions read by eye off a
grid (ref_28430177_eNN.py, DRAWING_BRIEF.md); each tone its own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Humo: bocanada doble"),
    ("e02", "Humo: nube gris"),
    ("e03", "Humo: anillo"),
    ("e04", "Humo: gancho"),
    ("e05", "Humo: rizo amarillo"),
    ("e06", "Humo: bigote rosa"),
    ("e07", "Humo: llama"),
    ("e08", "Humo: bocanada con tallo"),
    ("e09", "Humo: columna en S"),
    ("e10", "Humo: culebra"),
    ("e11", "Humo: nube cian"),
    ("e12", "Humo: nube con borde blanco"),
)

register_pack("28430177", "h28", ELEMENTS, style="flat", seed0=1000)
