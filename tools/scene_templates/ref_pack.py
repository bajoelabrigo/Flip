"""Shared registration for packs rebuilt drawing by drawing (DRAWING_BRIEF.md): every module ref_<video>_<key>.py
found becomes one element, its lists drawn in the colours of its COLOURS (back to front), each colour its own part
so it stays editable in the Colores panel."""

from __future__ import annotations

import importlib
import importlib.util

from ref_4498638 import _drawn
from vfx_water import register


def _shade(c, k):
    """The colour darkened (k < 1): the shadow of a cel-shaded body."""
    c = c.lstrip("#")
    return "#" + "".join(f"{int(int(c[i:i + 2], 16) * k):02x}" for i in (0, 2, 4))


def _make(video, key, seed, style):
    def make(rng):
        mod = importlib.import_module(f"ref_{video}_{key}")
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
        st = getattr(mod, "STYLE", style)
        pal = getattr(mod, "PALETTE", None) or ((c, _shade(c, 0.72), "#ffffff", c) if st != "flat" else (c, c, c, c))
        return _drawn(f"ref_{video}_{key}", pal, seed=seed, style=st, extras=tuple(extras),
                      glow=getattr(mod, "GLOW", None))
    return make


def register_pack(video, prefix, elements, style="flat", seed0=0):
    """elements: [(key, Spanish name)]; registers <prefix>_<key> for each module that exists."""
    for k, (key, es) in enumerate(elements):
        if importlib.util.find_spec(f"ref_{video}_{key}") is not None:
            register(f"{prefix}_{key}", _make(video, key, seed0 + k, style), es)
