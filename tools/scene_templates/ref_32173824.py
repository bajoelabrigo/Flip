"""32173824 (liquid transitions over footage and colour pages): each element rebuilt drawing by drawing from positions
read by eye off a grid (ref_32173824_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: vetas moradas y blancas"),
    ("e02", "Transición: salpicadura morada del título"),
    ("e03", "Transición: ola blanca que se enrosca"),
    ("e04", "Transición: olas azules, verdes y blancas"),
    ("e05", "Transición: remolino circular cian y magenta"),
    ("e06", "Transición: estallido azul, morado y blanco"),
    ("e07", "Transición: remolino naranja, magenta y blanco"),
    ("e08", "Transición: estallido negro y morado, goteo blanco"),
    ("e09", "Transición: remolino blanco y rizo negro"),
    ("e10", "Transición: salpicadura naranja"),
    ("e11", "Transición: goteo blanco y rojo"),
    ("e12", "Transición: salpicadura aguamarina"),
    ("e13", "Transición: vetas magenta y aguamarina"),
    ("e14", "Transición: remolino cian"),
    ("e15", "Transición: mancha morada"),
    ("e16", "Transición: remolino verde"),
    ("e17", "Transición: mancha magenta"),
    ("e18", "Transición: estallido naranja y amarillo"),
    ("e19", "Transición: rizo azul marino y amarillo"),
    ("e20", "Transición: mancha gris"),
    ("e21", "Transición: mancha naranja y rosa"),
    ("e22", "Transición: estallido aguamarina y blanco"),
    ("e23", "Transición: remolino negro y blanco"),
    ("e24", "Transición: manchas negras de cierre"),
)

register_pack("32173824", "t32", ELEMENTS, style="flat", seed0=2800)
