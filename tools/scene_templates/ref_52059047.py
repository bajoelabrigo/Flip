"""52059047 (liquid lower thirds and social elements): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_52059047_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Tercio inferior: salpicadura celeste (título)"),
    ("e02", "Tercio inferior: barra morada (pantalla en tres, izq.)"),
    ("e03", "Tercio inferior: barra fucsia (centro, abajo)"),
    ("e04", "Tercio inferior: rizo naranja (der., arriba)"),
    ("e05", "Redes: barra morada «¡SÍGUEME!» (arriba izq.)"),
    ("e06", "Redes: círculo naranja con logo (arriba der.)"),
    ("e07", "Redes: círculo azul Threads (abajo izq.)"),
    ("e08", "Redes: círculo morado con logo (abajo der.)"),
    ("e09", "Tercio inferior: barra azul lavanda (arriba izq.)"),
    ("e10", "Tercio inferior: morado sobre blanco (arriba der.)"),
    ("e11", "Tercio inferior: barra azul degradada (abajo izq.)"),
    ("e12", "Tercio inferior: morado sobre blanco (abajo der.)"),
)

register_pack("52059047", "l52", ELEMENTS, style="flat", seed0=3000)
