"""52923002 (liquid titles): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_52923002_eNN.py, DRAWING_BRIEF.md); the letters stay real text."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Título líquido: letras azules «LIQUID TITLES» (montaña)"),
    ("e02", "Título líquido: relleno turquesa «VIBE» (furgoneta)"),
    ("e03", "Título líquido: salpicadura blanca y cian «perfect design» (piscina)"),
    ("e04", "Título líquido: motas blancas «PRETTY SMILE» (chica)"),
    ("e05", "Título líquido: burbujas de colores «MUST SEE» (negro)"),
    ("e06", "Título líquido: pintura ámbar «크리에이티브» (negro)"),
    ("e07", "Título líquido: líquido azul que sube «FRESH» (negro)"),
    ("e08", "Título líquido: manchas rojas «HIGH QUALITY» (negro)"),
)

register_pack("52923002", "y92", ELEMENTS, style="flat", seed0=3600)
