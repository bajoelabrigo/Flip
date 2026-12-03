"""34240753 (liquid titles): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_34240753_eNN.py, DRAWING_BRIEF.md); the letters stay real text."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Título líquido: cúpula azul (piscina)"),
    ("e02", "Título líquido: cintas violetas (izq.)"),
    ("e03", "Título líquido: anillo cian (der.)"),
    ("e04", "Título líquido: olas cian (mar)"),
    ("e05", "Título líquido: pintura de colores (sofá)"),
    ("e06", "Título líquido: trazos blanco y verdeazulado (fruta)"),
    ("e07", "Título líquido: olas azules (pareja)"),
    ("e08", "Título líquido: manchas magenta (flores)"),
    ("e09", "Título líquido: trazos amarillos (rosa)"),
    ("e10", "Título líquido: chorro naranja (copa)"),
    ("e11", "Título líquido: chorro naranja que se va (copa)"),
)

register_pack("34240753", "y34", ELEMENTS, style="flat", seed0=3700)
