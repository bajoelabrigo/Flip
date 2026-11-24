"""45359259 (colour liquid transitions over footage): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_45359259_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: página amarilla que se abre"),
    ("e02", "Transición: ondas azules, moradas y amarillas"),
    ("e03", "Transición: amarillo que se abre en vetas"),
    ("e04", "Transición: ola cian que se enrosca"),
    ("e05", "Transición: bandas negras con borde verde azulado"),
    ("e06", "Transición: bandas negras que abren la calle"),
    ("e07", "Transición: remolino magenta y cian"),
    ("e08", "Transición: remolino cian que abre el DJ"),
    ("e09", "Transición: humo negro con bordes magenta"),
)

register_pack("45359259", "t45", ELEMENTS, style="flat", seed0=2400)
