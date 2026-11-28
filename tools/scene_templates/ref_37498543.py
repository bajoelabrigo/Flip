"""37498543 (liquid elements over footage and on their own): each element rebuilt drawing by drawing from positions
read by eye off a grid (ref_37498543_eNN.py, DRAWING_BRIEF.md); each colour its own part."""

from __future__ import annotations

from ref_pack import register_pack, title

ELEMENTS = (
    ("e01", "Transición: mancha blanca y azul"),
    ("e02", "Líquido: gotas y salpicones de colores"),
    ("e03", "Transición: anillo rosa"),
    ("e04", "Líquido: gotas y salpicones azul y magenta"),
    ("e05", "Transición: líquido morado con arcos"),
    ("e06", "Título: gotas naranjas"),
    ("e07", "Transición: bola turquesa"),
    ("e08", "Líquido: gotas naranja y turquesa"),
    ("e09", "Transición: salpicón naranja"),
    ("e10", "Título: líquido que barre con gotas rojas"),
    ("e11", "Líquido: gotas de colores y bola"),
    ("e12", "Transición: mancha blanca y azul (espejada)"),
    ("e13", "Líquido: gota que sube y estalla"),
    ("e14", "Líquido: corona"),
    ("e15", "Líquido: estela"),
    ("e16", "Líquido: chorro que llena"),
    ("e17", "Líquido: estallido"),
    ("e18", "Líquido: columna"),
    ("e20", "Líquido: anillo que se cierra en bola"),
    ("e21", "Líquido: gota y estrella"),
    ("e22", "Líquido: gotas que rebotan"),
    ("e23", "Transición: mancha blanca con huecos"),
)

DECOS = {
    # «USE FOR TITLES» settles round 0.63 s into e06 (x 100–520, y 160–215)
    "e06": title("USE FOR TITLES", 310, 188, 58, t_in=0.5),
    "e07": title("USE FOR TITLES", 310, 188, 58),
    # «MAKE YOUR / LOGO REVEAL», blue filling to white, gone when the red drops burst (19.40 s)
    "e10": title("MAKE YOUR\nLOGO REVEAL", 315, 181, 48, colour="#6ea3e3", t_in=0.03, colour2="#ffffff",
                 t_colour=1.0),
}

register_pack("37498543", "c37", ELEMENTS, style="core", seed0=400, decorations=DECOS)
