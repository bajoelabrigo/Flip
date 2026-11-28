"""52076951 (marker-style liquid lower thirds): each element rebuilt drawing by drawing from positions read by eye
off a grid (ref_52076951_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Tercio inferior: barra lavanda (centro, picnic)"),
    ("e02", "Tercio inferior: barra roja (pantalla en tres, izq.)"),
    ("e03", "Tercio inferior: barra rosa (centro, abajo)"),
    ("e04", "Tercio inferior: barra morada (der., arriba)"),
    ("e05", "Tercio inferior: barra amarilla y blanca (arriba izq.)"),
    ("e06", "Tercio inferior: barra melocotón (arriba der.)"),
    ("e07", "Tercio inferior: barra azul (abajo izq.)"),
    ("e08", "Tercio inferior: barra verde azulado (abajo der.)"),
    ("e09", "Tercio inferior: barra naranja (arriba izq.)"),
    ("e10", "Tercio inferior: barra amarillo pálido (arriba der.)"),
    ("e11", "Tercio inferior: barra celeste (abajo izq.)"),
    ("e12", "Tercio inferior: barra lima (abajo der.)"),
)

register_pack("52076951", "l50", ELEMENTS, style="flat", seed0=3100)
