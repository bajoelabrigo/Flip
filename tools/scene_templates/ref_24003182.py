"""24003182 (liquid transitions over footage): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_24003182_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: estallido blanco en estrella"),
    ("e02", "Transición: franjas blancas y celestes"),
    ("e03", "Transición: goteo gris y blanco"),
    ("e04", "Transición: ondas blancas y grises en huella"),
    ("e05", "Transición: lenguas blancas onduladas"),
    ("e06", "Transición: ola blanca con manchas"),
    ("e07", "Transición: manchas crema, carmín y lima"),
    ("e08", "Transición: manchas blancas y marrones"),
    ("e09", "Transición: remolino blanco y turquesa"),
    ("e10", "Transición: pinceladas violetas"),
    ("e11", "Transición: mancha blanca con dedos"),
    ("e12", "Transición: rayas blancas curvas"),
    ("e13", "Transición: barras blancas diagonales"),
    ("e14", "Transición: mancha blanca y negra"),
    ("e15", "Transición: rayas blancas en abanico"),
    ("e16", "Transición: mancha violeta"),
    ("e17", "Transición: remolino negro y blanco"),
    ("e18", "Transición: salpicaduras celeste, rosa y blanca"),
    ("e19", "Transición: ola aguamarina diagonal"),
    ("e20", "Transición: ondas verde oscuro"),
    ("e21", "Transición: ondas grises y blancas"),
    ("e22", "Transición: ondas azules, blancas y marino"),
    ("e23", "Transición: remolino celeste y rojo"),
    ("e24", "Transición: goteo blanco sobre rojo"),
    ("e25", "Transición: manchas negras"),
    ("e26", "Transición: remolino azul y blanco"),
)

register_pack("24003182", "t40", ELEMENTS, style="flat", seed0=2700)
