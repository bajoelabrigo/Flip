"""21798952 (cartoon fire, red with a yellow core): each element rebuilt from positions read by eye off a grid
(ref_21798952_eNN.py, DRAWING_BRIEF.md); each tone its own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = tuple((f"e{i:02d}", n) for i, n in enumerate((
    "Fuego: remolino de llamas", "Fuego: ráfagas y alas", "Fuego: anillo de llamas", "Fuego: ola de llamas",
    "Fuego: llamarada con hueco", "Fuego: llama en la mano", "Fuego: látigo en torbellino", "Fuego: bola de fuego",
    "Fuego: bola con cuatro lanzas", "Fuego: columna", "Fuego: muro de llamas", "Fuego: látigo de llama",
    "Fuego: llama simétrica", "Fuego: hoguera", "Fuego: bocanada que sube", "Fuego: llama gruesa en ciclo",
    "Fuego: llama de vela", "Fuego: bola de fuego voladora", "Fuego: llamas al borde", "Fuego: explosión que cubre",
    "Fuego: estela fugaz", "Fuego: látigo con gota", "Fuego: bola pequeña voladora", "Fuego: llamas sobre un balón"),
    start=1))

register_pack("21798952", "f21", ELEMENTS, style="flat", seed0=1100)
