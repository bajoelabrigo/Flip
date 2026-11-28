"""7808697 (Pixflow cartoon smoke): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_7808697_eNN.py, DRAWING_BRIEF.md); white smoke with a pale-blue cel shadow, or flat grey and purple."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Humo: estela gris"),
    ("e02", "Humo: hongo"),
    ("e03", "Humo: ola que rompe"),
    ("e04", "Humo: estallido en cúmulo"),
    ("e05", "Humo: puf que se abre en anillo"),
    ("e06", "Humo: estela con doble rizo"),
    ("e07", "Humo: anillos en fila"),
    ("e08", "Humo: pila que se asienta"),
    ("e09", "Humo: banco de nubes que se deshace"),
    ("e10", "Humo: estela oscura"),
    ("e11", "Humo: tornado morado"),
    ("e12", "Humo: puf en tallo"),
    ("e13", "Humo: dos bancos desde el suelo"),
    ("e14", "Humo: puf que rueda y se hincha"),
    ("e15", "Humo: anillo de bocanadas que gira"),
    ("e16", "Humo: espiral"),
    ("e17", "Humo: anillo que estalla"),
    ("e18", "Humo: hilo ondulado"),
    ("e19", "Humo: estela que se enrosca"),
    ("e20", "Humo: árbol de humo"),
)

register_pack("7808697", "h78", ELEMENTS, style="core", seed0=600)
