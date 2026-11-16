"""Reference video 4498638 (a pack of flat liquid elements): our hand-made versions, as close as we can, studied
frame by frame (docs/videos-base.md). Everything drawn by our own code — no pixels taken from the video.

Look of this pack: flat saturated sky blue, no outline and no glow, a few darker blue patches inside and thin white
streaks running just inside the edges; very fast (each element about half a second), drawn at 12 drawings a second.
"""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import Sim, _ease
from vfx_water import register
from ref_36189143 import H_, W_, _boil, _meta, _soft

PACK = ("#23b1f7", "#1a8ad2", "#ffffff", "#23b1f7")     # body, dark, shine, rim (no visible rim)
WHITE = ("#f4fbff", "#8ccff5", "#ffffff", "#bfe6fb")    # the white elements (arcs, curls)


def _sim(frames, palette=PACK):
    s = Sim(W_, H_, frames, gravity=0.0)
    s.palette = palette
    s.rim_w = 0.6
    return s


_YS, _XS = np.mgrid[0:H_, 0:W_].astype(np.float32)


def _noise(f, scale=26.0, seed=0):
    rs = np.random.default_rng(seed * 997 + f // 2)
    g = rs.uniform(-1, 1, (H_ // int(scale) + 2, W_ // int(scale) + 2)).astype(np.float32)
    return cv2.resize(g, (W_, H_), interpolation=cv2.INTER_CUBIC)


def _flat_shade(seed):
    """This pack's shading: white streaks running just inside the edge, in pieces; a few darker patches inside."""
    def shade(f, liquid, dark, shine):
        m = liquid.astype(np.uint8)
        if not m.any():
            return np.zeros_like(liquid), np.zeros_like(liquid)
        dist = cv2.distanceTransform(cv2.copyMakeBorder(m, 1, 1, 1, 1, cv2.BORDER_CONSTANT, 0), cv2.DIST_L2, 3)[1:-1, 1:-1]
        n = _noise(f, 22.0, seed)
        streak = liquid & (dist > 2.0) & (dist < 3.6) & (n > 0.15)
        patch = liquid & (dist > 7) & (_noise(f, 40.0, seed + 5) > 0.45)
        return patch, streak & ~patch
    return shade


def _finish(s, seed, frame):
    s.raster = frame
    s.shade = _flat_shade(seed)
    return s


# ------------------------------------------------------------------------------------------- M1: pinwheel
def m01_remolino(rng):
    """A thin streak lashes in diagonally, twists into a pinwheel of four S-curved arms that spins and swells, then
    bursts into bits flying out, leaving a few streaks that fade."""
    s = _sim(20)
    cx, cy = 300, 185
    bits = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.5, 1.0), rng.uniform(0.6, 1.4)) for _ in range(40)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.25)
        brk = _ease((sec - 0.32) / 0.2)
        balls = []
        if sec < 0.1:
            for q in range(30):
                v = q / 29
                balls.append((cx - 140 + 260 * v, cy + 110 - 220 * v + 30 * math.sin(v * 6), 5 * math.sin(math.pi * v) + 1))
        elif brk < 1:
            for arm in range(4):
                a0 = arm * math.pi / 2 + 2.5 * sec
                for q in range(26):
                    v = q / 25
                    r = 34 + 100 * v * g
                    a = a0 + 1.5 * v
                    w = (10 * math.sin(math.pi * (0.2 + 0.8 * v)) + 3) * g * (1 - brk)
                    balls.append((cx + r * math.cos(a), cy + r * math.sin(a) * 0.85, w))
        if brk > 0:
            for (a, sp, sz) in bits:
                r = 60 + 170 * sp * brk
                balls.append((cx + r * math.cos(a), cy + r * math.sin(a) * 0.85, 5 * sz * (1 - brk) + 0.8,
                              1.8, 0.7, a))
        m = _meta(balls)
        return _boil(m, f, 101), np.zeros((H_, W_), bool)
    return _finish(s, 1, frame)


# ------------------------------------------------------------------------------------------- M2: holey cloud
def m02_nube(rng):
    """A drop pops into a puffy cloud of water with holes in it; the holes open up until it is only a lumpy outline,
    which breaks into thin pieces and is gone."""
    s = _sim(14)
    cx, cy = 335, 185
    lobes = [(2 * math.pi * k / 9 + rng.uniform(-0.2, 0.2), rng.uniform(0.75, 1.15)) for k in range(9)]
    holes = [(rng.uniform(-50, 50), rng.uniform(-40, 40), rng.uniform(0.6, 1.2)) for _ in range(5)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.1)
        op = _ease((sec - 0.08) / 0.25)
        balls = [(cx + 75 * g * r * math.cos(a), cy + 65 * g * r * math.sin(a), 42 * g * (1 - 0.1 * op))
                 for (a, r) in lobes]
        balls.append((cx, cy, 55 * g))
        m = _meta(balls)
        hole = np.zeros((H_, W_), np.uint8)
        for (dx, dy, sz) in holes:
            cv2.ellipse(hole, (int(cx + dx * g), int(cy + dy * g)), (int(18 * sz * (0.3 + 2.6 * op)), int(13 * sz * (0.3 + 2.4 * op))),
                        20, 0, 360, 1, -1)
        m &= ~hole.astype(bool)
        if op > 0.6:
            m &= _noise(f, 18.0, 7) > -0.2 + 0.9 * (op - 0.6)
        if sec > 0.43:
            m[:] = False
        return _boil(m, f, 102), np.zeros((H_, W_), bool)
    return _finish(s, 2, frame)


# ------------------------------------------------------------------------------------------- M3: bowl slosh
def m03_taza(rng):
    """A squiggle of water drops from the top left, lands as a column, spreads into a bowl shape along the bottom and
    sloshes up the right side, where it breaks into drops that fly up and fade."""
    s = _sim(23)
    drops = [(rng.uniform(-30, 30), rng.uniform(0.6, 1.3)) for _ in range(18)]

    def frame(f):
        sec = f / 30.0
        balls = []
        if sec < 0.17:
            k = sec / 0.17
            for q in range(14):
                v = q / 13
                balls.append((292 - 70 * k + 12 * math.sin(v * 8), 50 + (40 + 160 * k) * v, 6 + 4 * k))
        elif sec < 0.52:
            k = (sec - 0.17) / 0.35
            # The bowl: a U along the bottom, its left wall sinking, its right wall sloshing up.
            for q in range(60):
                v = q / 59
                x = 180 + 270 * v
                side = (2 * v - 1)
                h = (130 * (1 - k) if side < 0 else 70 + 170 * k) * abs(side) ** 3
                balls.append((x, 305 - h, (11 + 4 * math.sin(v * 9 + k * 6)) * (1 - 0.3 * k)))
        if sec > 0.38:
            k = (sec - 0.38) / 0.38
            for (dx, sz) in drops:
                balls.append((440 + dx - 60 * k * sz, 280 - 210 * k * sz + 80 * k * k, 4 * sz * (1 - k)))
        m = _meta(balls)
        return _boil(m, f, 103), np.zeros((H_, W_), bool)
    return _finish(s, 3, frame)


# ------------------------------------------------------------------------------------------- M4: comet
def m04_cometa(rng):
    """A blob shoots down from the top right like a comet, streaks trailing behind, and bursts on the left into a
    cloud of curly fragments that fade."""
    s = _sim(16)
    frags = [(rng.uniform(-1, 1), rng.uniform(-1, 1), rng.uniform(0.6, 1.3)) for _ in range(38)]

    def frame(f):
        sec = f / 30.0
        u = _ease(sec / 0.12)
        brk = _ease((sec - 0.14) / 0.25)
        hx, hy = 470 - 190 * u, 75 + 135 * u
        balls = []
        if brk < 1:
            balls.append((hx, hy, 40 * (1 - brk)))
            for k in range(3):
                for q in range(20):
                    v = q / 19
                    balls.append((hx + (90 + 60 * v) * v + 14 * k, hy - (90 + 50 * k) * v - 10 * k,
                                  12 * (1 - v) * (1 - brk) + 1.5))
        if brk > 0:
            for (dx, dy, sz) in frags:
                balls.append((260 + dx * 130 * (0.5 + brk), 220 + dy * 90 * (0.5 + brk), 6 * sz * (1 - brk) + 0.8,
                              1.7, 0.6, math.atan2(dy, dx) + 1.2))
        m = _meta(balls)
        return _boil(m, f, 104), np.zeros((H_, W_), bool)
    return _finish(s, 4, frame)


# ------------------------------------------------------------------------------------------- M5: white arc
def m05_arco(rng):
    """A white drop on the left springs up into a curve that sweeps over as an arc across the top, then falls down the
    right side and breaks into drops that fall and fade."""
    s = _sim(24, WHITE)

    def frame(f):
        sec = f / 30.0
        balls = []

        def curve(a0, a1, cx=330, cy=260, r=270, w=6):
            for q in range(40):
                v = q / 39
                a = a0 + (a1 - a0) * v
                balls.append((cx + r * math.cos(a), cy + 0.62 * r * math.sin(a), w * math.sin(math.pi * v) ** 0.5 + 1))
        if sec < 0.25:
            k = sec / 0.25
            head = math.radians(-170 + 50 * k)
            curve(math.radians(-180), head, w=3 + 4 * k)
        elif sec < 0.5:
            k = (sec - 0.25) / 0.25
            curve(math.radians(-120 + 60 * k), math.radians(-70 + 70 * k), w=7)
        else:
            k = (sec - 0.5) / 0.3
            for q in range(10):
                a = math.radians(-20 + 50 * q / 9)
                balls.append((330 + 270 * math.cos(a), 260 + 167 * math.sin(a) + 60 * k * k, 5 * (1 - k) + 0.8))
        m = _meta(balls)
        return _boil(m, f, 105, amp=1.5), np.zeros((H_, W_), bool)
    return _finish(s, 5, frame)


for _n, _fn, _es in (("b44_01", m01_remolino, "Líquido: remolino"), ("b44_02", m02_nube, "Líquido: nube"),
                     ("b44_03", m03_taza, "Líquido: taza"), ("b44_04", m04_cometa, "Líquido: cometa"),
                     ("b44_05", m05_arco, "Líquido: arco blanco")):
    register(_n, _fn, _es)
