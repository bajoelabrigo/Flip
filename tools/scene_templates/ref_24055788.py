"""24055788 (cartoon energy and electricity, white core over a cyan body with glow): each element rebuilt drawing by
drawing from positions read by eye off a grid (ref_24055788_eNN.py, DRAWING_BRIEF.md); each tone its own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Energía: estallido de burbujas"),
    ("e02", "Energía: bola que revienta"),
    ("e03", "Energía: chispa y anillo"),
    ("e04", "Energía: barrido"),
    ("e05", "Electricidad: rayo horizontal"),
    ("e07", "Energía: barrido blanco"),
    ("e08", "Energía: bola"),
    ("e09", "Electricidad: rayos alrededor"),
    ("e10", "Energía: barrido 2"),
    ("e11", "Energía: contornos"),
    ("e12", "Energía: anillo ovalado"),
    ("e13", "Electricidad: chispas"),
    ("e14", "Energía: círculo radial"),
    ("e15", "Energía: remolinos alrededor del texto"),
    ("e16", "Energía: gran barrido"),
    ("e17", "Energía: contorno de un ícono"),
    ("e18", "Electricidad: estallido de rayos"),
    ("e19", "Energía: masa alrededor del texto"),
    ("e20", "Energía: anillo y trazos"),
    ("e21", "Energía: remolino en ojo"),
    ("e21b", "Electricidad: alas"),
    ("e21c", "Energía: herradura"),
    ("e22", "Energía: burbujas y anillos"),
    ("e23", "Electricidad: arcos alrededor del texto"),
)

register_pack("24055788", "z24", ELEMENTS, style="flat", seed0=1500)
