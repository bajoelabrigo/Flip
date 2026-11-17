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


def _make(video, key, seed, style, deco=None):
    def make(rng):
        mod = importlib.import_module(f"ref_{video}_{key}")
        cols = getattr(mod, "COLOURS", {"DRAWINGS": "#ffffff"})
        order = [n for n in cols if n == "DRAWINGS" or hasattr(mod, n)]
        order += [n for n in sorted(dir(mod)) if n.startswith("DRAWINGS_") and n not in order]
        order = [n for n in order if n not in getattr(mod, "IGNORE", ())]   # e.g. a mask that is not liquid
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
                      glow=getattr(mod, "GLOW", None), decorate=deco)
    return make


def register_pack(video, prefix, elements, style="flat", seed0=0, decorations=None):
    """elements: [(key, Spanish name)]; registers <prefix>_<key> for each module that exists. `decorations`:
    {key: (template, track, W, H, dur) -> None} for the text of a title."""
    for k, (key, es) in enumerate(elements):
        if importlib.util.find_spec(f"ref_{video}_{key}") is not None:
            register(f"{prefix}_{key}", _make(video, key, seed0 + k, style, (decorations or {}).get(key)), es)


def title(text, cx, cy, size, colour="#ffffff", t_in=0.0, t_out=None, font="Montserrat", weight=900, stroke=None,
          colour2=None, t_colour=None):
    """A text clip for a title that the liquid plays round: centre and size in sim px (640x360), shown from t_in (s,
    from the element's start) to t_out; colour2 at t_colour switches it (a second clip that takes over)."""
    def deco(t, tr, W, H, dur):
        from scene import centered, fill, keys, stroke as stroke_l, text_style
        from water_g import _track
        k = W / 640.0
        trk = _track(t, True, "Título")
        layers = [fill(colour)] + ([stroke_l(stroke[0] * k / 3, stroke[1])] if stroke else [])
        st = text_style(font, size * k, layers, weight=weight, line=1.0)
        c = t.text(trk, text, 0.0, t.duration, centered(cx * k, cy * k, W * 0.95, size * k * 2.6), st, label=text)
        ops = [(0, 0.0, "hold"), (t_in, 1.0, "hold")]
        if colour2:
            ops.append((t_colour, 0.0, "hold"))
            st2 = text_style(font, size * k, [fill(colour2)], weight=weight, line=1.0)
            c2 = t.text(trk, text, 0.0, t.duration, centered(cx * k, cy * k, W * 0.95, size * k * 2.6), st2, label=text)
            c2["opacity"] = keys([(0, 0.0, "hold"), (t_colour, 1.0, "hold")] + ([(t_out, 0.0, "hold")] if t_out else []))
        elif t_out:
            ops.append((t_out, 0.0, "hold"))
        c["opacity"] = keys(ops)
    return deco
