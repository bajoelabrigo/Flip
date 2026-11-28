"""23506208 (coloured liquid transitions between shots): each element rebuilt drawing by drawing from positions
read by eye off a grid (ref_23506208_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: remolino blanco, rosa y azul"),
    ("e02", "Transición: ola blanca con franjas diagonales"),
    ("e03", "Transición: goteo azul y blanco"),
    ("e04", "Transición: olas blancas que suben y bajan"),
    ("e05", "Transición: gota que se abre en anillos"),
    ("e06", "Transición: manchas verdes y blancas"),
    ("e07", "Transición: cintas blancas en remolino"),
    ("e08", "Transición: ola blanca desde la derecha (borde rojo)"),
    ("e09", "Transición: ola blanca de la derecha a la izquierda"),
    ("e10", "Transición: lengua blanca y negra"),
    ("e11", "Transición: goteo amarillo y blanco"),
    ("e12", "Transición: goteo blanco sobre amarillo"),
    ("e13", "Transición: ola turquesa con borde blanco"),
    ("e14", "Transición: ola rosa con borde turquesa"),
    ("e15", "Transición: ola rosa claro diagonal"),
    ("e16", "Transición: manchas grises"),
    ("e17", "Transición: gota azul y roja en anillos"),
    ("e18", "Transición: diagonal salmón y granate"),
    ("e19", "Transición: verde azulado desde la izquierda"),
    ("e20", "Transición: rosa desde la derecha"),
    ("e21", "Transición: ondas azules y blancas"),
    ("e22", "Transición: ola crema"),
    ("e23", "Transición: manchas negras"),
)

register_pack("23506208", "t23", ELEMENTS, style="flat", seed0=2100)
