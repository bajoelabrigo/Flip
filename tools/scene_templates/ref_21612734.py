"""21612734 (white liquid transitions and elements over footage): each element rebuilt drawing by drawing from
positions read by eye off a grid (ref_21612734_eNN.py, DRAWING_BRIEF.md); e06p is our own sparkle emitter."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: goteo blanco desde arriba"),
    ("e02", "Elemento: chorro de espuma «BOOM!»"),
    ("e03", "Transición: flor blanca que estalla"),
    ("e04", "Elemento: remolino que revela el texto"),
    ("e05", "Transición: flor blanca y verde"),
    ("e06", "Elemento: salpicaduras alrededor de la chica"),
    ("e06p", "Elemento: polvo brillante"),
    ("e07", "Transición: goteo blanco y azul"),
    ("e08", "Transición: flor azul oscuro"),
    ("e09", "Transición: franjas blancas horizontales"),
    ("e10", "Elemento: salpicaduras sobre el bol"),
    ("e11", "Transición: goteo blanco a negro"),
    ("e12", "Elemento: mancha y anillo del logo"),
    ("e13", "Transición: flor blanca y celeste"),
    ("e14", "Elemento: hilos blancos"),
    ("e15", "Elemento: líquido que escribe el texto"),
    ("e16", "Transición: franjas blancas y negras"),
    ("e17", "Transición: franjas oscuras"),
    ("e18", "Elemento: hilo que cae"),
    ("e19", "Elemento: remolino blanco"),
    ("e20", "Elemento: arcos de remolino"),
    ("e21", "Elemento: estallido de líneas"),
    ("e22", "Transición: flor blanca que cubre"),
    ("e23", "Transición: goteo que se abre"),
    ("e24", "Elemento: ola que gira"),
    ("e25", "Elemento: llama líquida"),
    ("e26", "Elemento: hilos sueltos"),
    ("e27", "Elemento: estrella y polvo"),
    ("e28", "Elemento: estallido de gotas"),
    ("e29", "Elemento: líquido alrededor del texto"),
    ("e30", "Transición: estrella blanca que estalla"),
)

register_pack("21612734", "t21", ELEMENTS, style="flat", seed0=2000)
