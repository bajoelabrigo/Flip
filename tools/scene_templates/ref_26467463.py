"""26467463 (cartoon fire in flat red, orange and yellow): each element rebuilt drawing by drawing from positions
read by eye off a grid (ref_26467463_eNN.py, DRAWING_BRIEF.md); each tone its own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Fuego: fila de llamas"),
    ("e02", "Fuego: bola de fuego"),
    ("e03", "Fuego: bola de fuego horizontal"),
    ("e04", "Fuego: llama grande en S"),
    ("e05", "Fuego: llama pequeña"),
    ("e06", "Fuego: hoguera"),
    ("e07", "Fuego: dos llamas curvas"),
    ("e08", "Fuego: remolino con brasas"),
    ("e09", "Fuego: hoguera tras el título"),
    ("e10", "Fuego: alas"),
)

register_pack("26467463", "f26", ELEMENTS, style="flat", seed0=1300)
