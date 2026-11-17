"""21241950 (flat white cartoon smoke): each element rebuilt drawing by drawing from positions read by eye off a
grid (ref_21241950_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack, scallop

ELEMENTS = (
    ("e01", "Humo: estela que llena la pantalla"),
    ("e02", "Humo: bocanadas y tinta"),
    ("e03", "Humo: anillo"),
    ("e04", "Humo: bola"),
    ("e05", "Humo: voluta de cisne"),
    ("e06", "Humo: chorro que florece"),
    ("e07", "Humo: vetas"),
    ("e08", "Humo: rizo"),
    ("e09", "Humo: columna que sube"),
    ("e10", "Humo: salpicón"),
)

# the puffs were read as smooth outlines: give them the round-bump edge of cartoon smoke
register_pack("21241950", "h21", ELEMENTS, style="flat", seed0=900, post=scallop(10))
