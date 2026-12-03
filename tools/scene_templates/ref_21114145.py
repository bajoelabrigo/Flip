"""21114145 (FXBOX «Liquid Elements», flat white liquid drawn at 24 drawings/s): each element rebuilt drawing by
drawing from positions read by eye off a grid (ref_21114145_wNN.py, DRAWING_BRIEF.md). One plain colour, no
shading, so the colour is just the body fill (editable in the Colores panel)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("w01", "Líquido: lluvia de gotas"),
    ("w02", "Líquido: corona y anillo que gotea"),
    ("w03", "Líquido: salpicón en alas"),
    ("w04", "Líquido: salpicón en diagonal"),
    ("w05", "Líquido: corona"),
    ("w06", "Líquido: salpicón en copa"),
    ("w07", "Líquido: salpicón chico"),
    ("w08", "Transición: mancha blanca con rizo"),
    ("w09", "Líquido: gotitas"),
    ("w10", "Líquido: gota que cae"),
    ("w11", "Líquido: columna que se rompe"),
    ("w12", "Líquido: gotera"),
    ("w13", "Transición: mancha blanca que se abre"),
    ("w14", "Transición: entrada en tres tonos"),
    ("w15", "Transición: remolino negro"),
    ("w16", "Líquido: salpicón contra el logo"),
    ("w17", "Transición: remolino azul a blanco"),
    ("w18", "Transición: capas azules"),
    ("w19", "Líquido: corona desde un hoyo"),
    ("w20", "Líquido: salpicón azul"),
    ("w21", "Líquido: salpicón azul 2"),
    ("w22", "Transición: ola que descubre"),
    ("w22b", "Transición: la ola se abre"),
    ("w23", "Título: VIDEO que gotea"),
    ("w24", "Transición: remolino"),
    ("w25", "Transición: remolino 2"),
    ("w26", "Líquido: salpicón blanco que sube"),
    ("w27", "Transición: manchas blancas"),
)

register_pack("21114145", "c21", ELEMENTS, style="flat", seed0=300)
