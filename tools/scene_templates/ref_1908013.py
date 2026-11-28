"""1908013 (cartoon electricity and energy, white core with a cyan rim and glow): each element rebuilt drawing by
drawing from positions read by eye off a grid (ref_1908013_eNN.py, DRAWING_BRIEF.md); each tone its own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Electricidad: chispazo horizontal"),
    ("e02", "Energía: remolino"),
    ("e03", "Energía: onda que estalla"),
    ("e04", "Electricidad: rayo ramificado"),
    ("e05", "Energía: estallido en cuadro"),
    ("e06", "Electricidad: chispazo al suelo"),
    ("e07", "Electricidad: rayo serpiente"),
    ("e08", "Energía: flor que estalla"),
    ("e09", "Electricidad: fuegos artificiales"),
    ("e10", "Electricidad: flecha de chispas"),
    ("e11", "Energía: racimo de burbujas"),
    ("e12", "Energía: media luna"),
    ("e13", "Energía: anillo del título"),
)

register_pack("1908013", "z19", ELEMENTS, style="flat", seed0=1400)
