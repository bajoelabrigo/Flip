"""38665455 (anime liquid effects over footage): each element rebuilt drawing by drawing from positions read by eye
off a grid (ref_38665455_eNN.py, DRAWING_BRIEF.md); each colour its own part."""

from __future__ import annotations

from ref_pack import register_pack, title

ELEMENTS = (
    ("e02", "Título: chorro azul"),
    ("e03", "Líquido: corona de café"),
    ("e04", "Transición: mancha rosa"),
    ("e05", "Líquido: corona de agua"),
    ("e07", "Transición: salpicón multicolor"),
    ("e08", "Líquido: nube índigo"),
    ("e09", "Transición: goteo índigo"),
    ("e10", "Líquido: ola turquesa"),
    ("e11", "Líquido: mancha rosa con anillos"),
    ("e12", "Líquido: bola turquesa"),
    ("e13", "Líquido: racimo verde"),
    ("e01", "Transición: goteo verde"),
    ("e15", "Líquido: arco azul"),
    ("e16", "Líquido: arco azul grande"),
    ("e20", "Líquido: estrella rosa con burbujas"),
    ("e21", "Líquido: estrella azul con burbujas"),
    ("e22", "Líquido: corona de leche"),
    ("e19", "Transición: tinta blanca"),
)

DECOS = {
    "e02": title("EASY TO USE", 125, 95, 34, t_in=0.2, font="Montserrat", weight=800),
    "e10": title("USE FOR LOGO REVEAL", 345, 165, 40, t_in=0.7),
}

register_pack("38665455", "c38", ELEMENTS, style="core", seed0=800, decorations=DECOS)
