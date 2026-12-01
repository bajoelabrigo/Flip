"""34240753 (liquid titles): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_34240753_eNN.py, DRAWING_BRIEF.md); the letters stay real text."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Título líquido: cúpula azul «HELLO» (piscina)"),
    ("e02", "Título líquido: cintas violetas «USE FOR STORIES» (izq.)"),
    ("e03", "Título líquido: anillo cian «ANY FONT YOU WANT» (der.)"),
    ("e04", "Título líquido: olas cian «SMOOOOTH ANIMATION» (mar)"),
    ("e05", "Título líquido: pintura de colores «USE FOR BLOG» (sofá) 19.80 - 23.47"),
    ("e06", "Título líquido: trazos blanco y verdeazulado «UNIQUE DESIGN» (fruta) 24.03 - 27.73"),
    ("e07", "Título líquido: olas azules «EASY TO CUSTOMIZE» (pareja) 27.93 - 31.90"),
    ("e08", "Título líquido: manchas magenta «FLOWERS» (flores)"),
    ("e09", "Título líquido: trazos amarillos «CREATIVE STUFF» (rosa)"),
    ("e10", "Título líquido: chorro naranja «CHECK OUT OUR PORTFOLIO» (copa) 42.20 - 43.67"),
    ("e11", "Título líquido: chorro naranja «FOR MORE COOL STUFF» (copa)"),
)

register_pack("34240753", "y34", ELEMENTS, style="flat", seed0=3700)
