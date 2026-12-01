"""22809113 (electricity pack): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_22809113_eNN.py, DRAWING_BRIEF.md); the footage and the logo are never drawn."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Electricidad: rayo que cae y estalla"),
    ("e02", "Electricidad: anillo de arcos que se cierra"),
    ("e03", "Electricidad: rayos sobre el DJ"),
    ("e04", "Electricidad: chispas en la mesa"),
    ("e05", "Electricidad: arcos en la guitarra"),
    ("e06", "Energía: cuerdas brillantes"),
    ("e07", "Energía: bola eléctrica que choca"),
    ("e08", "Electricidad: rayos en el velocímetro"),
    ("e09", "Energía: ruedas cargadas"),
    ("e10", "Electricidad: telaraña de arcos"),
    ("e11", "Energía: estallido de rayos"),
    ("e12", "Energía: bola y cortinilla de arcos"),
    ("e13", "Electricidad: rayo sobre el logo"),
    ("e14", "Electricidad: rayos que suben"),
    ("e15", "Energía: línea de chispas"),
    ("e16", "Electricidad: maraña de arcos"),
    ("e17", "Electricidad: chispitas sueltas"),
    ("e18", "Energía: estrella y bola"),
    ("e19", "Energía: estrella blanca y ovillo"),
    ("e20", "Electricidad: chispa corta"),
    ("e21", "Electricidad: arco en curva"),
    ("e22", "Electricidad: arco que gira"),
    ("e23", "Electricidad: rayo en zigzag"),
    ("e24", "Electricidad: rayo blanco ramificado"),
    ("e25", "Energía: cruz de chispas"),
    ("e26", "Energía: cruz blanca"),
    ("e27", "Electricidad: arcos sueltos"),
    ("e28", "Electricidad: rayo cian ramificado"),
    ("e29", "Electricidad: rayo blanco que cae"),
    ("e30", "Electricidad: chispas en racimo"),
    ("e31", "Electricidad: rayo cian en zigzag"),
    ("e32", "Electricidad: chispas blancas"),
    ("e33", "Electricidad: descarga vertical"),
    ("e34", "Electricidad: impacto en el suelo"),
    ("e35", "Electricidad: impacto bajo el texto"),
    ("e36", "Electricidad: chispa corta blanca"),
)

register_pack("22809113", "z22", ELEMENTS, style="flat", seed0=3900)
