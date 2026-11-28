"""Shared helpers for the 7808697 smoke drawings (ref_7808697_eNN.py).

The pack's puffs are cartoon cumulus: every edge is a row of small round bumps. `SC(outline, r)` draws a hand-read
outline as that scalloped silhouette: the outline is filled a little inside itself and a row of bumps of radius about
`r` (sim px) is set along it, so the outer edge reads as round bumps. Bump size is chosen by eye per element (and
per drawing where the bumps grow); the outline itself is still read point by point off the grid. Parts of the
outline below `flat_y` (a flat ground line) get no bumps, as in the reference.
"""

from __future__ import annotations

import math

import numpy as np


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


def _closed(pts, sub=4):
    P_ = np.array(pts, np.float64)
    n = len(P_)
    out = []
    for i in range(n):
        p0, p1, p2, p3 = P_[(i - 1) % n], P_[i], P_[(i + 1) % n], P_[(i + 2) % n]
        for t in np.linspace(0, 1, sub, endpoint=False):
            t2, t3 = t * t, t * t * t
            out.append(0.5 * ((2 * p1) + (-p0 + p2) * t + (2 * p0 - 5 * p1 + 4 * p2 - p3) * t2
                              + (-p0 + 3 * p1 - 3 * p2 + p3) * t3))
    return np.array(out)


def SC(outline, r=5.0, flat_y=None, inset=0.6, phase=0.0):
    """A scalloped puff: the outline (read round the edge) with a row of round bumps of radius ~r along it."""
    C = _closed(outline)
    area = 0.5 * float(np.sum(C[:, 0] * np.roll(C[:, 1], -1) - np.roll(C[:, 0], -1) * C[:, 1]))
    sgn = 1.0 if area > 0 else -1.0
    seg = np.hypot(*(np.roll(C, -1, 0) - C).T)
    total = float(seg.sum())
    step = 1.6 * r
    nb = max(3, int(total / step))
    cum = np.concatenate([[0.0], np.cumsum(seg)])
    T = np.roll(C, -1, 0) - np.roll(C, 1, 0)
    T = T / (np.hypot(*T.T)[:, None] + 1e-9)
    Nin = np.stack([-T[:, 1] * sgn, T[:, 0] * sgn], 1)
    keep = np.ones(len(C), bool) if flat_y is None else (C[:, 1] > flat_y)
    base = C + Nin * (0.55 * r) * (~keep[:, None] if flat_y is not None else 1)
    items = [P([(float(x), float(y)) for x, y in base])]
    for k in range(nb):
        s = (k + phase) * total / nb
        i = int(np.searchsorted(cum, s, side="right") - 1) % len(C)
        a, b = C[i], C[(i + 1) % len(C)]
        tx, ty = (b - a) / (np.hypot(*(b - a)) + 1e-9)
        nx, ny = -ty * sgn, tx * sgn          # inward normal
        x, y = a[0], a[1]
        if flat_y is not None and y > flat_y:
            continue
        rr = r * (0.85 + 0.3 * ((k * 0.618) % 1.0))   # bumps a little uneven, as drawn by hand
        items.append(D(float(x + nx * rr * inset), float(y + ny * rr * inset), rr, rr))
    return items


def SCALLOP(items, r=5.0, flat_y=None):
    """Scallop every plain outline (P) of a drawing; holes, strokes and drops are kept as they are."""
    out = []
    for it in items:
        if it[0] == "p":
            out.extend(SC(it[1], r, flat_y))
        else:
            out.append(it)
    return out


def ring(cx, cy, rx, ry, n, r, a0=0.0):
    """Bumps in a ring (a smoke ring seen from the front), for the catalog pieces."""
    return [D(cx + rx * math.cos(a0 + 2 * math.pi * k / n), cy + ry * math.sin(a0 + 2 * math.pi * k / n), r, r)
            for k in range(n)]
