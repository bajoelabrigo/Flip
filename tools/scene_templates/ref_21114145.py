"""21114145 (FXBOX «Liquid Elements», flat white liquid drawn at 24 drawings/s): each element rebuilt drawing by
drawing from positions read by eye off a grid (ref_21114145_wNN.py, DRAWING_BRIEF.md). One plain colour, no
shading, so the colour is just the body fill (editable in the Colores panel)."""

from __future__ import annotations

import importlib.util

from ref_4498638 import _drawn
from vfx_water import register

FLAT = ("#ffffff", "#ffffff", "#ffffff", "#ffffff")

ELEMENTS = (
    ("w01", "Líquido: lluvia de gotas"),
    ("w02", "Líquido: corona y anillo que gotea"),
    ("w03", "Líquido: salpicón en alas"),
    ("w04", "Líquido: salpicón en diagonal"),
    ("w05", "Líquido: corona"),
    ("w06", "Líquido: salpicón en copa"),
    ("w07", "Líquido: salpicón chico"),
    ("w08", "Transición: mancha blanca con rizo"),
    ("w09", "Líquido: gotitas"),
    ("w10", "Líquido: gota que cae"),
    ("w11", "Líquido: columna que se rompe"),
    ("w12", "Líquido: gotera"),
    ("w13", "Transición: mancha blanca a negro"),
)


def _make(key, seed):
    def make(rng):
        mod = importlib.import_module(f"ref_21114145_{key}")
        extras = tuple({"list": n, "name": n.split("_", 1)[1].capitalize(), "colour": getattr(mod, "COLOURS", {}).get(n, "#000000"),
                        "front": False} for n in dir(mod) if n.startswith("DRAWINGS_"))
        return _drawn(f"ref_21114145_{key}", FLAT, seed=seed, style="flat", extras=extras)
    return make


for _k, (_key, _es) in enumerate(ELEMENTS):
    if importlib.util.find_spec(f"ref_21114145_{_key}") is not None:
        register(f"c21_{_key}", _make(_key, 300 + _k), _es)
