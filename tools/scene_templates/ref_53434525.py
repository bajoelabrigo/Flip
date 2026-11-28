"""53434525 (colour liquid transitions over footage): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_53434525_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: ola menta y blanca"),
    ("e02", "Elemento: remolino rosa y amarillo en el título"),
    ("e03", "Transición: burbujas amarillas y rosas"),
    ("e04", "Elemento: trazos verdes y magenta"),
    ("e05", "Transición: ola de agua azul"),
    ("e06", "Elemento: trazos amarillos"),
    ("e07", "Elemento: salpicaduras verde lima"),
    ("e08", "Elemento: trazo magenta en las zapatillas"),
    ("e09", "Transición: aro amarillo y arcos magenta"),
    ("e10", "Elemento: trazos magenta, verdes y amarillos"),
    ("e11", "Transición: burbujas naranjas y rosas"),
)

register_pack("53434525", "t53", ELEMENTS, style="flat", seed0=2300)
