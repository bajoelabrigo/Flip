"""50287364 («Anime liquid elements», teal liquids): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_50287364_eNN.py, DRAWING_BRIEF.md); each colour its own part."""

from __future__ import annotations

from ref_pack import register_pack, title

ELEMENTS = (
    ("e01", "Líquido: charco que salta"),
    ("e02", "Transición: abanico"),
    ("e03", "Líquido: gota en S que salpica"),
    ("e04", "Líquido: salpicón hacia arriba"),
    ("e05", "Líquido: charco que se levanta en arco"),
    ("e06", "Líquido: charco con cuello en bucle"),
    ("e07", "Líquido: burbuja doble que revienta"),
    ("e08", "Líquido: columna en gancho que gotea"),
    ("e09", "Líquido: chorro hacia arriba con rocío"),
    ("e10", "Transición: tajos"),
    ("e11", "Transición: final amarillo, blanco y negro"),
    ("e12", "Transición: humo y mancha de tinta"),
)

register_pack("50287364", "c50", ELEMENTS, style="core", seed0=500)
