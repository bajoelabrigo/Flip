"""Hand-placed drawings for the reference packs: each drawing is a list of strokes (a centre line with its half-width
at each point, smoothed through a Catmull-Rom curve and swept as discs) and drops (ellipses), in sim px. The
positions are read by eye off a grid laid over the reference (ref_grid.py) and written down by hand — nothing is
taken from the video's pixels.
"""

from __future__ import annotations

import math

import cv2
import numpy as np

from ref_36189143 import H_, W_


def _catmull(pts, hws, sub=6):
    P = np.array(pts, np.float32)
    Wd = np.array(hws, np.float32)
    if len(P) < 3:
        n = max(2, int(np.hypot(*(P[-1] - P[0])) / 1.5)) if len(P) == 2 else 1
        t = np.linspace(0, 1, n)[:, None]
        return (P[0] + (P[-1] - P[0]) * t) if len(P) == 2 else P, (Wd[0] + (Wd[-1] - Wd[0]) * t[:, 0]) if len(P) == 2 else Wd
    Pp = np.concatenate([P[:1] * 2 - P[1:2], P, P[-1:] * 2 - P[-2:-1]])
    out, ow = [], []
    for i in range(len(P) - 1):
        p0, p1, p2, p3 = Pp[i], Pp[i + 1], Pp[i + 2], Pp[i + 3]
        seg = float(np.hypot(*(p2 - p1)))
        n = max(sub, int(seg / 1.2))
        for t in np.linspace(0, 1, n, endpoint=False):
            t2, t3 = t * t, t * t * t
            q = 0.5 * ((2 * p1) + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2 + (-p0 + 3 * p1 - 3 * p2 + p3) * t3)
            out.append(q)
            ow.append(Wd[i] + (Wd[i + 1] - Wd[i]) * t)
    out.append(P[-1])
    ow.append(Wd[-1])
    return np.array(out), np.array(ow)


def stroke(m, pts, hws, scale=1.0, dx=0.0, dy=0.0):
    """Sweep discs of the given half-widths along the smoothed centre line."""
    P, Wd = _catmull([(x * scale + dx, y * scale + dy) for x, y in pts], [w * scale for w in hws])
    for (x, y), w in zip(P, Wd):
        if w > 0.12:
            cv2.circle(m, (int(round(x * 8)), int(round(y * 8))), max(1, int(round(w * 8))), 1, -1, shift=3)


def drop(m, cx, cy, rx, ry, ang=0.0, scale=1.0, dx=0.0, dy=0.0):
    cv2.ellipse(m, (int(round((cx * scale + dx) * 8)), int(round((cy * scale + dy) * 8))),
                (max(1, int(round(rx * scale * 8))), max(1, int(round(ry * scale * 8)))), ang, 0, 360, 1, -1, shift=3)


def arc(cx, cy, r, a0, a1, hw, n=8):
    """A stroke along a circle (degrees), for the little vortex rings."""
    pts = [(cx + r * math.cos(math.radians(a)), cy + r * math.sin(math.radians(a))) for a in np.linspace(a0, a1, n)]
    hws = [hw * math.sin(math.pi * (0.1 + 0.8 * u)) ** 0.4 for u in np.linspace(0, 1, n)]
    return ("s", pts, hws)


def _closed(pts, sub=6):
    """A closed outline smoothed through a closed Catmull-Rom curve."""
    P = np.array(pts, np.float32)
    n = len(P)
    out = []
    for i in range(n):
        p0, p1, p2, p3 = P[(i - 1) % n], P[i], P[(i + 1) % n], P[(i + 2) % n]
        seg = float(np.hypot(*(p2 - p1)))
        for t in np.linspace(0, 1, max(sub, int(seg / 1.2)), endpoint=False):
            t2, t3 = t * t, t * t * t
            out.append(0.5 * ((2 * p1) + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2
                              + (-p0 + 3 * p1 - 3 * p2 + p3) * t3))
    return np.array(out)


def poly(m, pts, scale=1.0, dx=0.0, dy=0.0):
    """Fill a closed outline (points read round the edge), smoothed: for big sheets and splashes."""
    P = _closed([(x * scale + dx, y * scale + dy) for x, y in pts])
    cv2.fillPoly(m, [np.round(P * 8).astype(np.int32)], 1, lineType=8, shift=3)


def render(items, scale=1.0, dx=0.0, dy=0.0, fat=1.0):
    """One drawing: [("s", pts, half-widths) | ("d", cx, cy, rx, ry[, angle]) | ("p", outline)] -> mask. "hs"/"hd"/"hp"
    are the same shapes cut out again (a hole in a sheet of water), applied in order. `fat` thickens strokes and drops (half-widths read
    off a grid tend to come out thin)."""
    m = np.zeros((H_, W_), np.uint8)
    for it in items:
        hole = it[0].startswith("h")
        lay = np.zeros_like(m) if hole else m
        if it[0] in ("p", "hp"):
            poly(lay, it[1], scale, dx, dy)
        elif it[0] in ("s", "hs"):
            stroke(lay, it[1], [w * (1.0 if hole else fat) for w in it[2]], scale, dx, dy)
        else:
            cx, cy, rx, ry = it[1:5]
            ang = it[5] if len(it) > 5 else 0.0
            f2 = 1.0 if hole else 1 + (fat - 1) * 0.6
            drop(lay, cx, cy, rx * f2, ry * f2, ang, scale=scale, dx=dx, dy=dy)
        if hole:
            m[lay > 0] = 0
    return m.astype(bool)
