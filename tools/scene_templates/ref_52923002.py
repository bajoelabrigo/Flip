"""52923002 (liquid titles): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_52923002_eNN.py, DRAWING_BRIEF.md); the letters stay real text."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Título líquido: letras azules (montaña)"),
    ("e02", "Título líquido: relleno turquesa (furgoneta)"),
    ("e03", "Título líquido: salpicadura blanca y cian (piscina)"),
    ("e04", "Título líquido: motas blancas (chica)"),
    ("e05", "Título líquido: burbujas de colores (negro)"),
    ("e06", "Título líquido: pintura ámbar (negro)"),
    ("e07", "Título líquido: líquido azul que sube (negro)"),
    ("e08", "Título líquido: manchas rojas (negro)"),
)

register_pack("52923002", "y92", ELEMENTS, style="flat", seed0=3600)
