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


def scallop(r):
    """A cartoon puff edge for a smooth hand-read silhouette: the mask pulled in a little and a row of round bumps of
    radius ~r set along its outer edge (evenly spaced, so it reads as cumulus; the outline itself stays the one read
    off the grid)."""
    import cv2
    import numpy as np

    def post(m):
        u = m.astype(np.uint8)
        el = lambda k: cv2.getStructuringElement(cv2.MORPH_ELLIPSE, (2 * k + 1, 2 * k + 1))
        out = np.zeros_like(u)
        cs, _ = cv2.findContours(u, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
        for c in cs:
            piece = np.zeros_like(u)
            cv2.drawContours(piece, [c], -1, 1, -1)
            piece &= u
            # bumps grow with the puff: about r for a mid-size puff, bigger on a cloud that fills the screen
            rr = float(np.clip(r * (cv2.contourArea(c) ** 0.5) / 75.0, r * 0.4, r * 2.6))
            k = lambda f: max(1, int(round(rr * f)))
            core = cv2.erode(piece, el(k(0.9)))                   # the line the bump centres run along
            cc, _ = cv2.findContours(core, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_NONE)
            if not cc or sum(len(x) for x in cc) < 12:            # too small for bumps: stays as it is
                out |= piece
                continue
            filled = np.zeros_like(u)
            cv2.drawContours(filled, [c], -1, 1, -1)
            body = cv2.erode(filled, el(k(1.5))) & piece            # pulled in from the outside only: holes stay
            for c2 in cc:
                pts = c2.reshape(-1, 2)
                j, q = 0, 0
                while j < len(pts):                               # round bumps of uneven size, as drawn by hand
                    f = (0.8, 1.15, 0.95, 1.3, 0.85, 1.05)[q % 6]
                    x, y = pts[j]
                    cv2.circle(body, (int(x), int(y)), k(f), 1, -1)
                    j += max(3, int(round(rr * 1.7 * f)))
                    q += 1
            out |= body & piece | (body & ~filled)                 # bumps may reach just past the old edge
            out |= piece & ~cv2.dilate(core, el(k(1.9)))          # thin parts (a stem, a tail) keep their shape
        return out.astype(bool)
    return post


def _gopts(gr):
    """Extra options of a GRADIENT tuple: a trailing dict such as {"kind": "radial", "center": (x, y), "scale": s}."""
    return dict(gr[-1]) if gr and isinstance(gr[-1], dict) else {}


def _make(video, key, seed, style, deco=None, post=None, name=None):
    def make(rng):
        mod = importlib.import_module(f"ref_{video}_{key}")
        if name:
            import ref_reveal
            ref_reveal.prepare(mod, name)                      # a half transition gets its other half
        cols = getattr(mod, "COLOURS", {"DRAWINGS": "#ffffff"})
        order = list(getattr(mod, "ORDER", None) or [n for n in cols if n == "DRAWINGS" or hasattr(mod, n)])
        order += [n for n in sorted(dir(mod)) if n.startswith("DRAWINGS_") and n not in order]
        order = [n for n in order if n not in getattr(mod, "IGNORE", ())]   # e.g. a mask that is not liquid
        main = order.index("DRAWINGS") if "DRAWINGS" in order else 0
        extras = []
        for j, n in enumerate(order):
            if n == "DRAWINGS":
                continue
            front = j > main
            e = {"list": n, "name": n.split("_", 1)[1].capitalize(), "colour": cols.get(n, "#000000"), "front": front,
                 "glow": getattr(mod, "GLOW_" + n.split("_", 1)[1], None)}
            op = getattr(mod, "OPACITY_" + n.split("_", 1)[1], None)   # a see-through tint over the footage
            if op is not None:
                e["opacity"] = op
            gr = getattr(mod, "GRADIENT_" + n.split("_", 1)[1], None)  # ([(pos, colour[, alpha]), ...], angle)
            if gr is not None:                                          # e.g. a gloss that fades at both edges
                from scene import gradient
                e["paint"] = gradient(list(gr[0]), gr[1] if len(gr) > 1 else 90.0, **_gopts(gr))
                if len(gr) > 2 and gr[2] == "screen":                  # fixed to the frame, not to each drawing
                    e["paint"]["screen"] = True
            # parts are listed top first: front ones are inserted at the top nearest first, back ones appended nearest first
            extras.append((j if front else -j, e))
        extras = [e for _, e in sorted(extras, key=lambda x: (not x[1]["front"], x[0]))]
        d = deco
        tts = [x for x in ([getattr(mod, "TITLE", None)] + list(getattr(mod, "TITLES", []))) if x and "text" in x]
        lgs = list(getattr(mod, "LOGOS", []))
        # Titles behind the liquid each go to a new BOTTOM track, so they are added last-first: the list stays
        # back-to-front (a shadow listed before its letters ends up under them).
        tts = [x for x in reversed(tts) if not x.get("front")] + [x for x in tts if x.get("front")]
        if d is None and (tts or lgs):           # titles (TITLE / TITLES) and logo slots (LOGOS) noted in the module
            t0 = list(mod.TIMES)[0]
            ds = [title(tt["text"], tt["cx"], tt["cy"], tt.get("size_px", tt.get("size", 40)), tt.get("colour", "#ffffff"),
                        t_in=max(0.0, tt.get("t_in", t0) - t0),
                        t_out=(tt["t_out"] - t0) if tt.get("t_out") else None, front=tt.get("front", False),
                        font=tt.get("font", "Montserrat"), weight=tt.get("weight", 900),
                        stroke=tt.get("stroke"), shadow=tt.get("shadow"), gradient=tt.get("gradient"))
                  for tt in tts]
            ds += [logo(lg["cx"], lg["cy"], lg["size"], t_in=max(0.0, lg.get("t_in", t0) - t0),
                        t_out=(lg["t_out"] - t0) if lg.get("t_out") else None) for lg in lgs]
            d = ds[0] if len(ds) == 1 else (lambda *a, _ds=ds: [f(*a) for f in _ds])
        c = cols.get("DRAWINGS", "#ffffff")
        st = getattr(mod, "STYLE", style)
        pal = getattr(mod, "PALETTE", None) or ((c, _shade(c, 0.72), "#ffffff", c) if st != "flat" else (c, c, c, c))
        body_gr = getattr(mod, "GRADIENT", None)                         # the body shading from one colour to another
        if body_gr is not None:
            from scene import gradient
            screen = len(body_gr) > 2 and body_gr[2] == "screen"           # ([...], angle, "screen"): fixed to the frame
            body_gr = gradient(list(body_gr[0]), body_gr[1] if len(body_gr) > 1 else 90.0, **_gopts(body_gr))
            if screen:
                body_gr["screen"] = True
        return _drawn(f"ref_{video}_{key}", pal, seed=seed, style=st, extras=tuple(extras), paint=body_gr,
                      glow=getattr(mod, "GLOW", None), decorate=d,
                      post=scallop(mod.SCALLOP) if isinstance(getattr(mod, "SCALLOP", None), (int, float)) else post)
    return make


def register_pack(video, prefix, elements, style="flat", seed0=0, decorations=None, post=None):
    """elements: [(key, Spanish name)]; registers <prefix>_<key> for each module that exists. `decorations`:
    {key: (template, track, W, H, dur) -> None} for the text of a title."""
    for k, (key, es) in enumerate(elements):
        if importlib.util.find_spec(f"ref_{video}_{key}") is not None:
            register(f"{prefix}_{key}", _make(video, key, seed0 + k, style, (decorations or {}).get(key), post,
                                               name=f"{prefix}_{key}"), es)


def logo(cx, cy, size, t_in=0.0, t_out=None, sample="logo-10"):
    """The «Tu logo» picture slot where the reference shows a brand or social icon (its hole in the drawing): centre
    and size (the square's side) in sim px, from t_in to t_out (s, from the element's start), over the liquid. The
    user puts their own logo in the Template panel; the sample is the app's flame, like the logo lower thirds."""
    def deco(t, tr, W, H, dur):
        from scene import centered, keys
        from water_g import _track
        k = W / 640.0
        trk = _track(t, False, "Logo")
        # A second place of the same element (an icon that moves) shows the same picture: one logo to fill.
        first = next((sl.id for sl in t.slots if sl.label == "Tu logo"), None)
        c = t.photo(trk, sample, 0.0, t.duration, centered(cx * k, cy * k, size * k, size * k), label="Tu logo",
                    reuse=first, brandRole="logo")
        ops = [(0, 0.0, "hold"), (t_in, 1.0, "hold")] + ([(t_out, 0.0, "hold")] if t_out else [])
        c["opacity"] = keys(ops)
    return deco


def title(text, cx, cy, size, colour="#ffffff", t_in=0.0, t_out=None, font="Montserrat", weight=900, stroke=None,
          colour2=None, t_colour=None, front=False, shadow=None, gradient=None):
    """A text clip for a title that the liquid plays round: centre and size in sim px (640x360), shown from t_in (s,
    from the element's start) to t_out; colour2 at t_colour switches it (a second clip that takes over)."""
    def deco(t, tr, W, H, dur):
        from scene import centered, fill, keys, shadow as shadow_l, stroke as stroke_l, text_style
        from scene import gradient as _grad
        from water_g import _track
        k = W / 640.0
        trk = _track(t, not front, "Título")          # below the liquid unless front=True
        # back to front: offset shadow (colour, dx, dy in sim px), outline, fill
        layers = (([shadow_l(shadow[0], shadow[1] * k, shadow[2] * k, blur=0, opacity=1.0)] if shadow else [])
                  + ([stroke_l(stroke[0] * k / 3, stroke[1])] if stroke else [])
                  + [fill(colour) if gradient is None else _grad(list(gradient[0]), gradient[1] if len(gradient) > 1 else 90.0)])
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
