"""Mirrored copies of hand-drawn elements: a piece the reference shows again flipped left to right is not redrawn;
its drawings are the original's own numbers with x -> 640 - x (and angles negated). Nothing comes from the video."""

from __future__ import annotations

W = 640.0


def _flip_item(it):
    k = it[0]
    if k in ("s", "hs"):
        return (k, [(W - x, y) for x, y in it[1]], it[2]) + tuple(it[3:])
    if k in ("p", "hp"):
        return (k, [(W - x, y) for x, y in it[1]]) + tuple(it[2:])
    if k in ("d", "hd"):
        cx, cy, rx, ry = it[1:5]
        ang = it[5] if len(it) > 5 else 0.0
        return (k, W - cx, cy, rx, ry, -ang) + tuple(it[6:])
    return it


def flip(drawings):
    return [[_flip_item(it) for it in d] for d in drawings]


def mirror_module(src, ns, t0=None):
    """Fill the namespace `ns` of a module with the flipped lists of module `src` (and its colours/style/glow),
    shifted to start at t0 if given."""
    import importlib
    m = importlib.import_module(src)
    T = list(m.TIMES)
    dt = (t0 - T[0]) if t0 is not None else 0.0
    ns["TIMES"] = [round(t + dt, 4) for t in T]
    for n in dir(m):
        if n.startswith("DRAWINGS"):
            ns[n] = flip(getattr(m, n))
        elif n in ("COLOURS", "STYLE", "GLOW", "PALETTE", "ORDER") or n.startswith("GLOW_"):
            ns[n] = getattr(m, n)
