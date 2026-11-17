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
    ("w14", "Transición: entrada en tres tonos"),
    ("w15", "Transición: remolino negro"),
    ("w16", "Líquido: salpicón contra el logo"),
    ("w17", "Transición: remolino azul a blanco"),
    ("w18", "Transición: capas azules"),
    ("w19", "Líquido: corona desde un hoyo"),
    ("w20", "Líquido: salpicón azul"),
    ("w21", "Líquido: salpicón azul 2"),
    ("w22", "Transición: ola que descubre"),
    ("w23", "Título: VIDEO que gotea"),
    ("w24", "Transición: remolino"),
    ("w25", "Transición: remolino 2"),
    ("w26", "Líquido: salpicón por el título"),
    ("w27", "Transición: manchas blancas"),
)


def _make(key, seed):
    """COLOURS (in back-to-front order) gives each list its colour; lists before DRAWINGS go behind it, after it in
    front, each its own part so each colour stays editable."""
    def make(rng):
        mod = importlib.import_module(f"ref_21114145_{key}")
        cols = getattr(mod, "COLOURS", {"DRAWINGS": "#ffffff"})
        order = [n for n in cols if n == "DRAWINGS" or hasattr(mod, n)]
        order += [n for n in sorted(dir(mod)) if n.startswith("DRAWINGS_") and n not in order]
        main = order.index("DRAWINGS") if "DRAWINGS" in order else 0
        extras = []
        for j, n in enumerate(order):
            if n == "DRAWINGS":
                continue
            front = j > main
            e = {"list": n, "name": n.split("_", 1)[1].capitalize(), "colour": cols.get(n, "#000000"), "front": front}
            # parts are listed top first: front ones are inserted at the top nearest first, back ones appended nearest first
            extras.append((j if front else -j, e))
        extras = [e for _, e in sorted(extras, key=lambda x: (not x[1]["front"], x[0]))]
        c = cols.get("DRAWINGS", "#ffffff")
        return _drawn(f"ref_21114145_{key}", (c, c, c, c), seed=seed, style="flat", extras=tuple(extras))
    return make


for _k, (_key, _es) in enumerate(ELEMENTS):
    if importlib.util.find_spec(f"ref_21114145_{_key}") is not None:
        register(f"c21_{_key}", _make(_key, 300 + _k), _es)
