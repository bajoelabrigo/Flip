"""24233504 (colour liquid transitions over footage): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_24233504_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: vetas blancas sobre negro"),
    ("e02", "Transición: láminas blancas sobre el catálogo"),
    ("e03", "Transición: láminas naranjas y blancas"),
    ("e04", "Transición: ondas aguamarina y blancas"),
    ("e05", "Transición: trazos aguamarina sobre menta"),
    ("e06", "Transición: vetas aguamarina y blancas"),
    ("e07", "Transición: vetas salmón y oscuras"),
    ("e08", "Transición: rizos blancos sobre gris"),
    ("e09", "Transición: rizos blancos que abren el mar"),
    ("e10", "Transición: tinte azul que cae"),
    ("e11", "Transición: tinte azul que gotea"),
    ("e12", "Transición: ondas blancas y azul acero"),
    ("e13", "Transición: picos rosas"),
    ("e14", "Transición: picos celeste, blanco y lila"),
    ("e15", "Transición: estallido blanco y celeste"),
    ("e16", "Transición: remolino aguamarina"),
    ("e17", "Transición: remolino salmón y blanco"),
    ("e18", "Transición: llamas negras y blancas"),
    ("e19", "Transición: estallido en X blanco y salmón"),
    ("e20", "Transición: picos aguamarina y celestes"),
    ("e21", "Transición: ola blanca que se enrosca"),
    ("e22", "Transición: remolino azul con melocotón"),
    ("e23", "Transición: vetas rojas y blancas"),
    ("e24", "Transición: remolino azul marino"),
    ("e25", "Transición: llamas blancas y salmón"),
    ("e26", "Transición: ondas blancas y violetas"),
    ("e27", "Transición: estrella beige y blanca"),
    ("e28", "Transición: espuma magenta y menta"),
    ("e29", "Transición: banda de espuma blanca y azul"),
    ("e30", "Transición: remolino blanco"),
    ("e31", "Transición: remolino naranja"),
    ("e32", "Transición: manchas blancas y negras"),
)

register_pack("24233504", "t42", ELEMENTS, style="flat", seed0=2600)
