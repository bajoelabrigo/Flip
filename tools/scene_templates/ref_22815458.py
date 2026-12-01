"""22815458 (cartoon cyan and white explosions): each element rebuilt drawing by drawing from positions read by eye
off a grid (ref_22815458_eNN.py, DRAWING_BRIEF.md); white body and cyan rim each their own part."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Explosión: cortinilla de humo en S"),
    ("e02", "Explosión: nube sobre el parlante"),
    ("e03", "Explosión: estallido de rayos"),
    ("e04", "Explosión: humo que revela el texto"),
    ("e05", "Explosión: cortinilla en espiral"),
    ("e06", "Explosión: nube cian sobre la banda"),
    ("e07", "Explosión: bola blanca y cortinilla de círculos"),
    ("e09", "Explosión: chispa en estrella"),
    ("e10", "Explosión: cortinilla en remolino"),
    ("e11", "Explosión: remolino pequeño"),
    ("e12", "Explosión: remolino que estalla"),
    ("e13", "Explosión: rayos de luz"),
    ("e14", "Explosión: anillo de humo sobre el texto"),
    ("e15", "Explosión: corona de chispas"),
    ("e16", "Explosión: arcos eléctricos"),
    ("e17", "Explosión: coma que se enrosca"),
    ("e18", "Explosión: bola que se vuelve anillo de puntos"),
    ("e19", "Explosión: rayo en zigzag"),
    ("e20", "Explosión: anillo que se deshace"),
    ("e21", "Explosión: dispersión de chispas"),
    ("e22", "Explosión: corona cian"),
    ("e23", "Explosión: onda de choque"),
    ("e24", "Explosión: nube baja"),
    ("e25", "Explosión: media luna en remolino"),
    ("e26", "Explosión: bola cortada"),
    ("e27", "Explosión: humo a ras del suelo"),
    ("e08", "Explosión: nave entre asteroides que estallan"),   # last, so the seeds of the published ones stay
)

register_pack("22815458", "x22", ELEMENTS, style="flat", seed0=1700)
