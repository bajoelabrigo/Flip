"""26206919 (FXBOX liquid splashes, mostly flat white over footage): each element rebuilt drawing by drawing from
positions read by eye off a grid (ref_26206919_eNN.py, DRAWING_BRIEF.md); each colour its own part."""

from __future__ import annotations

from ref_pack import register_pack, title

ELEMENTS = (
    ("e01", "Líquido: corona pequeña"),
    ("e02", "Líquido: fuente de gotas"),
    ("e03", "Líquido: gancho que se pliega"),
    ("e04", "Líquido: arco largo en látigo"),
    ("e05", "Líquido: látigo de tres hojas"),
    ("e06", "Líquido: ala de plumas"),
    ("e07", "Líquido: anillo que estalla"),
    ("e08", "Líquido: dos gotas en remolino"),
    ("e09", "Transición: remolino que cubre"),
    ("e10", "Transición: barrido líquido"),
    ("e11", "Líquido: látigo magenta"),
    ("e12", "Líquido: cuchillas cian"),
    ("e13", "Líquido: mancha y anillos rosas"),
    ("e14", "Líquido: salpicones blancos y naranjas"),
    ("e15", "Líquido: medialunas rosas y blancas"),
    ("e16", "Transición: remolino azul y blanco"),
    ("e17", "Líquido: anillo blanco y gotas"),
    ("e18", "Líquido: mancha naranja"),
    ("e19", "Líquido: manchas verdes"),
    ("e20", "Transición: anillos rojos y blancos"),
    ("e21", "Líquido: látigos blancos"),
    ("e22", "Transición: remolino rojo y blanco"),
    ("e23", "Título: salpicones de TRENDY LOOK"),
    ("e24", "Transición: barrido rosa, azul y blanco"),
    ("e25", "Líquido: salpicón rosa"),
    ("e25b", "Líquido: hojas rojas, bumeranes y alas"),
    ("e26", "Líquido: mancha azul marino"),
    ("e27", "Líquido: salpicón turquesa"),
    ("e27b", "Transición: remolino blanco con banda"),
    ("e28", "Líquido: salpicón blanco"),
    ("e29", "Transición: barrido gris y blanco"),
    ("e30", "Líquido: mancha crema y naranja"),
    ("e31", "Líquido: gotas grises y naranjas"),
    ("e32", "Líquido: látigos blancos 2"),
    ("e33", "Líquido: látigos negros y rojos"),
    ("e34", "Transición: barrido rojo y gris a negro"),
    ("e35", "Título: gracias por ver, con gotas"),
    ("e36", "Transición: chorro naranja que inunda"),
    ("e37", "Transición: nubes blancas que cubren"),
)

DECOS = {
    "e23": title("TRENDY\nLOOK", 330, 200, 110, t_in=0.0, font="Montserrat", weight=900),
    "e35": title("THANKS FOR WATCHING!", 320, 170, 24, t_in=0.0),
}

register_pack("26206919", "c26", ELEMENTS, style="flat", seed0=700, decorations=DECOS)
