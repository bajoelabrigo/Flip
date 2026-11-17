"""21114231 (FXBOX cartoon smoke, flat white): each element rebuilt drawing by drawing from positions read by eye
off a grid (ref_21114231_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack, scallop

ELEMENTS = (
    ("e01", "Humo: bocanadas de logo"),
    ("e02", "Transición: nube blanca"),
    ("e03", "Humo: puf alrededor del título"),
    ("e04", "Transición: nube blanca 2"),
    ("e05", "Humo: polvo de rueda"),
    ("e06", "Transición: nubes que estallan"),
    ("e07", "Humo: estela de la rueda"),
    ("e08", "Humo: frenada"),
    ("e09", "Transición: nubes que ruedan"),
    ("e10", "Humo: hongo"),
    ("e11", "Humo: puf alrededor"),
    ("e12", "Humo: oleaje blanco"),
    ("e13", "Humo: arco y hongo grande"),
    ("e14", "Humo: nubes que se abren"),
    ("e15", "Humo: polvo de los pies"),
    ("e16", "Humo: golpes"),
    ("e17", "Transición: nubes que suben"),
    ("e18", "Humo: salpicón"),
    ("e19", "Humo: golpes del martillo"),
    ("e20", "Humo: nube del título"),
    ("e21", "Humo: chasquido"),
    ("e22", "Transición: nube que barre"),
    ("e23", "Humo: columna con ojo"),
    ("e24", "Transición: nube oscura"),
    ("e25", "Humo: puf"),
    ("e27", "Humo: nube que se abre"),
    ("e28", "Humo: nube con cola"),
    ("e29", "Humo: nube doble"),
    ("e30", "Humo: hongo"),
    ("e31", "Humo: salpicón 2"),
    ("e32", "Humo: polvareda del suelo"),
    ("e33", "Humo: puf que se reparte"),
    ("e34", "Transición: nube blanca final"),
)

# the puffs were read as smooth outlines: give them the pack's round-bump edge
register_pack("21114231", "h11", ELEMENTS, style="flat", seed0=1200, post=scallop(10))
