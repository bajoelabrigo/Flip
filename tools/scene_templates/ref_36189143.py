"""Reference video 36189143 (a pack of 25 cartoon water elements): our hand-made versions, as close as we can,
studied frame by frame (docs/videos-base.md). Everything drawn by our own code — no pixels taken from the video.

Look of this pack: a light cyan body with a thick electric-blue rim, darker blue patches inside, near-white cyan
streaks, and a soft cyan glow round it, on a dark grey background (#1d1d1d). 1920x1080, drawn on twos (24 fps feel).
"""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import Sim, _ease
from vfx_water import register

PACK = ("#2bb7f5", "#2a6fd0", "#9ff8ff", "#2679f4")   # body, dark, shine, rim
GLOW = ("#22c8ea", 30, 0.55)
W_, H_ = 640, 360                                      # sim px; output 1920x1080 (K = 3)
REF = "36189143"


def _sim(frames):
    s = Sim(W_, H_, frames, gravity=0.0)
    s.palette = PACK
    s.rim_w = 2.3
    s.glow = GLOW
    return s


def _capsule(m, p0, p1, w0, w1):
    """A tapered stroke with round ends from p0 (width w0) to p1 (width w1)."""
    (x0, y0), (x1, y1) = p0, p1
    n = max(1, int(math.hypot(x1 - x0, y1 - y0) / 1.5))
    for k in range(n + 1):
        u = k / n
        r = w0 + (w1 - w0) * u
        if r >= 0.7:
            cv2.circle(m, (int(round((x0 + (x1 - x0) * u) * 4)), int(round((y0 + (y1 - y0) * u) * 4))),
                       int(round(r * 4)), 1, -1, shift=2)


def _soft(m, s=1.2):
    return cv2.GaussianBlur(m.astype(np.float32), (0, 0), s) > 0.5


_YS, _XS = np.mgrid[0:H_, 0:W_].astype(np.float32)


def _meta(balls, thr=1.0):
    """Organic water from balls (x, y, r[, sx, sy, angle]): their fields melt into one another (round tips, necks,
    no straight edges). sx/sy stretch a ball along `angle` (a drop flying fast)."""
    fld = np.zeros((H_, W_), np.float32)
    for b in balls:
        x, y, r = b[0], b[1], b[2]
        if r < 0.5:
            continue
        sx, sy, ang = (b[3], b[4], b[5]) if len(b) > 3 else (1.0, 1.0, 0.0)
        R = int(r * max(sx, sy) * 3) + 2
        x0, x1, y0, y1 = max(0, int(x) - R), min(W_, int(x) + R), max(0, int(y) - R), min(H_, int(y) + R)
        if x0 >= x1 or y0 >= y1:
            continue
        dx, dy = _XS[y0:y1, x0:x1] - x, _YS[y0:y1, x0:x1] - y
        if sx != 1.0 or sy != 1.0:
            c, s_ = math.cos(ang), math.sin(ang)
            dx, dy = (dx * c + dy * s_) / sx, (-dx * s_ + dy * c) / sy
        fld[y0:y1, x0:x1] += r * r / (dx * dx + dy * dy + 1e-3)
    return fld > thr


def _boil(m, f, rng_seed=0, amp=2.2, scale=18.0):
    """A hand-drawn wobble: the edge is pushed about by a smooth random field that changes every drawing."""
    rs = np.random.default_rng(rng_seed * 1000 + f // 2)
    gh, gw = H_ // int(scale) + 2, W_ // int(scale) + 2
    fx = cv2.resize(rs.uniform(-amp, amp, (gh, gw)).astype(np.float32), (W_, H_), interpolation=cv2.INTER_CUBIC)
    fy = cv2.resize(rs.uniform(-amp, amp, (gh, gw)).astype(np.float32), (W_, H_), interpolation=cv2.INTER_CUBIC)
    out = cv2.remap(m.astype(np.uint8), _XS + fx, _YS + fy, cv2.INTER_NEAREST)
    return out.astype(bool)


def _streaks(lines, width=1.6):
    """The near-white streaks inside the water: thin lines along its flow."""
    m = np.zeros((H_, W_), np.uint8)
    for pts in lines:
        if len(pts) > 1:
            cv2.polylines(m, [np.round(np.array(pts) * 4).astype(np.int32)], False, 1, max(1, int(width * 4)),
                          lineType=cv2.LINE_8, shift=2)
    return m.astype(bool)


# ------------------------------------------------------------------------------------------- 1: crescent swirl
def e01_media_luna(rng):
    """A blob of water whips round anticlockwise (seen from the front): it stretches into a ragged crescent whose head
    runs from the top down the left side, round the bottom and up the right side; the tail thins and tears into
    droplets left behind; at the end it is a crescent on the right that breaks up and vanishes."""
    s = _sim(20)
    cx, cy, R = 330, 178, 120
    # Where the middle of the water is, measured on the reference (seconds -> degrees round the centre).
    path = [(0.0, -97), (0.13, -160), (0.25, -227), (0.33, -277), (0.42, -306), (0.54, -358), (0.62, -372)]
    jit = [(rng.uniform(-1, 1), rng.uniform(0.75, 1.25)) for _ in range(40)]
    drops = [(rng.uniform(0, 1), rng.uniform(-14, 14), rng.uniform(1.6, 3.4)) for _ in range(22)]
    geo = {}

    def frame(f):
        sec = f / 30.0
        t = sec / 0.62
        mid = float(np.interp(sec, [p_[0] for p_ in path], [p_[1] for p_ in path]))
        span = math.radians(35 + 140 * math.sin(math.pi * min(1.0, t / 0.95)) ** 0.7)
        head = math.radians(mid) - 0.5 * span                         # the head leads the middle
        r = R * (0.55 + 0.45 * _ease(t / 0.3))
        thick = 26 * (0.55 + 0.45 * _ease(t / 0.3)) * (1 - 0.5 * _ease((t - 0.72) / 0.28))
        balls, line = [], []
        n = 40
        for k in range(n):
            u = k / (n - 1)                                            # 0 tail … 1 head
            a = head + span * (1 - u)
            j, sz = jit[k]
            w = thick * (0.25 + 0.75 * u ** 0.6) * sz
            rr = r + j * 4
            x, y = cx + rr * math.cos(a), cy + rr * math.sin(a)
            balls.append((x, y, w * 0.62))
            line.append((cx + (rr - 0.25 * w) * math.cos(a), cy + (rr - 0.25 * w) * math.sin(a)))
        for (ph, off, sz) in drops:
            tt = t - 0.15 - 0.55 * ph
            if 0 < tt < 0.45:
                a = head + span + 0.25 + 1.4 * ph
                rr = r + off + 40 * tt
                balls.append((cx + rr * math.cos(a), cy + rr * math.sin(a), sz * (1 - tt / 0.45)))
        m = _meta(balls)
        m = _boil(m, f, 1)
        geo[f] = _streaks([line[n // 3:]], 2.0) & m
        return m, np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        return dark, (shine | geo.get(f, np.zeros_like(liquid))) & liquid
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- 2: star burst
def e02_estrella(rng):
    """A splash seen from the front: a small cross swells into a blobby six-armed star with holes in the middle and
    holds a moment; the arms stretch and the skin between them tears into a web of strands; the web breaks into long
    drops that fly out (most of them falling to the sides and down) and fade."""
    s = _sim(22)
    cx, cy = 317, 173
    arms = [(math.radians(a + rng.uniform(-14, 14)), rng.uniform(0.75, 1.25)) for a in range(-90, 270, 60)]
    web = [(math.radians(a + rng.uniform(-20, 20)), rng.uniform(0.5, 1.0)) for a in range(-80, 280, 30)]
    bits = [(rng.uniform(math.radians(-210), math.radians(30)) if rng.random() < 0.7 else
             rng.uniform(math.radians(30), math.radians(150)), rng.uniform(0.35, 1.0), rng.uniform(0.6, 1.4))
            for _ in range(95)]

    def arm(a, L, w0, w1, wav=0.0):
        out = []
        for k in range(12):
            u = k / 11
            bend = wav * math.sin(u * 3.0) * L * 0.08
            x = cx + L * u * math.cos(a) - bend * math.sin(a)
            y = cy + L * u * math.sin(a) + bend * math.cos(a)
            out.append((x, y, (w0 + (w1 - w0) * u) * (1.25 if k == 11 else 1.0)))
        return out

    def frame(f):
        t = f / 22
        balls = []
        if t < 0.3:
            g = _ease(t / 0.18)
            for (a, ln) in arms:
                balls += arm(a, 100 * ln * g, 7 * g + 2, 4 * g + 1.5, 1.0)
                tip = (cx + 100 * ln * g * math.cos(a), cy + 100 * ln * g * math.sin(a))
                balls.append((tip[0], tip[1], 6 * g + 1))
            for k in range(10):                                        # the ring in the middle
                a = 2 * math.pi * k / 10
                balls.append((cx + 22 * g * math.cos(a), cy + 18 * g * math.sin(a), 6 * g + 1))
            m = _meta(balls)
            hole = np.zeros((H_, W_), np.uint8)
            cv2.ellipse(hole, (cx, cy), (int(13 * g), int(10 * g)), 20, 0, 360, 1, -1)
            for (a, ln) in arms[::2]:
                cv2.circle(hole, (int(cx + 34 * g * math.cos(a + 0.5)), int(cy + 34 * g * math.sin(a + 0.5))),
                           int(6 * g), 1, -1)
            m &= ~hole.astype(bool)
        elif t < 0.56:
            k = (t - 0.3) / 0.26
            for (a, ln) in arms:
                balls += arm(a, 98 * ln * (1 + 0.6 * k), 3.5 * (1 - k) + 2.2, 2.5, 1.5)
            for (a, ln) in web:
                L = 150 * ln * (0.8 + 0.6 * k)
                a2 = a + 0.35
                p0 = (cx + 0.55 * L * math.cos(a), cy + 0.55 * L * math.sin(a))
                p1 = (cx + L * math.cos(a2), cy + L * math.sin(a2))
                for q in range(24):
                    u = q / 23
                    balls.append((p0[0] + (p1[0] - p0[0]) * u, p0[1] + (p1[1] - p0[1]) * u, 1.6 * (1 - k) + 1.2))
            m = _meta(balls)
        else:
            m = np.zeros((H_, W_), bool)
        if t > 0.45:
            k = (t - 0.45) / 0.55
            fly = []
            for (a, sp, sz) in bits:
                rr = 70 + 60 * sp + 240 * sp * k ** 0.75
                x = cx + rr * math.cos(a)
                y = cy + rr * math.sin(a) * 0.85 + 90 * k * k
                w = (5.5 * sz * (1 - k) + 0.8) * min(1.0, 0.35 + 3 * k)
                ang = math.atan2(math.sin(a) * 0.85 + 2 * k, math.cos(a))
                fly.append((x, y, w, 3.4, 0.7, ang))
            m = m | _meta(fly)
        return _boil(m, f, 2), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 3: water tornado
def e03_tornado(rng):
    """A water spout: a spark of water at the bottom starts spinning into loops, the loops stack up and grow into a
    tall spinning column (horizontal rings seen from the side, bright where they come toward us); then the rings fling
    out sideways into long streaks, the column thins to a narrow splash and drops back."""
    s = _sim(30)
    cx, base = 300, 290
    rings = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.7, 1.3), rng.uniform(0.85, 1.15)) for _ in range(17)]
    geo = {}

    def frame(f):
        sec = f / 30.0
        grow = _ease(sec / 0.5)
        out = _ease((sec - 0.72) / 0.25)                  # the rings flung out
        hgt = 230 * grow * (1 - 0.3 * out)
        balls, lines = [], []
        n = len(rings)
        for i, (ph, wd, th) in enumerate(rings):
            u = (i + 0.5) / n
            y = base - hgt * u
            rx = (14 + 70 * grow * (0.55 + 0.45 * math.sin(math.pi * u ** 0.8))) * wd
            rx *= 1 - 0.55 * out * (0.4 + 0.6 * ((i * 37) % 10) / 10)
            ry = rx * 0.22
            spin = ph + 9.0 * sec
            # The front of each ring: a thick arc (the part coming toward us), thinning at its ends.
            for k in range(26):
                v = k / 25
                a = spin + math.pi * 0.15 + math.pi * 0.95 * v
                w = (5.0 * th * math.sin(math.pi * v) ** 0.5 + 1.0) * (0.5 + 0.5 * grow) * (1 - 0.4 * out)
                balls.append((cx + 0.25 * hgt * u * (1 - out) * 0.15 + rx * math.cos(a), y + ry * math.sin(a), w))
            lines.append([(cx + rx * 0.8 * math.cos(spin + math.pi * (0.4 + 0.5 * v)),
                           y + ry * 0.8 * math.sin(spin + math.pi * (0.4 + 0.5 * v)) - 1) for v in np.linspace(0, 1, 8)])
        if sec < 0.2:
            balls.append((cx, base, 6 * _ease(sec / 0.1)))
        # The spinning core: filled, a little wider at the top.
        for k in range(12):
            u = k / 11
            balls.append((cx, base - hgt * u, (4 + 6 * u) * grow * (1 - 0.5 * out)))
        # A few streaks flung out sideways at the end.
        for i in range(5):
            if out > 0:
                y = base - hgt * (0.25 + 0.15 * i)
                sd = -1 if i % 2 else 1
                for k in range(10):
                    balls.append((cx + sd * (30 + 9 * k) * (0.6 + out), y - 2 * k * sd * 0.3, 3.5 * (1 - k / 10) * (1 - out) + 0.5))
        m = _meta(balls) if sec < 0.98 else np.zeros((H_, W_), bool)
        m = _boil(m, f, 3)
        geo[f] = _streaks(lines, 1.6) & m
        return m, np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        return dark, (shine | geo.get(f, np.zeros_like(liquid))) & liquid
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- 4: drop jet
def e04_chorro_gota(rng):
    """A drop falls into water (we see where it lands): a little mound rises into a column with a round bulb on top,
    arms fly out to both sides with drops at their tips, rings spread on the surface; the bulb lets go and floats up a
    moment while the column falls back, and the drops come down."""
    s = _sim(22)
    cx, base = 293, 287
    side = [(-1, 0.9, 1.0), (-1, 0.55, 0.8), (1, 0.85, 1.0), (1, 0.5, 0.75)]

    def frame(f):
        sec = f / 30.0
        up = _ease(sec / 0.22)
        fall = _ease((sec - 0.45) / 0.25)
        col = 150 * up * (1 - fall)
        balls = []
        for k in range(14):
            u = k / 13
            balls.append((cx + 4 * math.sin(u * 3), base - col * u, (8 - 3.5 * u) * (0.5 + 0.5 * up) * (1 - fall)))
        # The bulb on top: grows, then lets go and floats up, tilting.
        bt = max(0.0, sec - 0.35)
        bx, by = cx + 10 * bt, base - 150 * up - 30 * math.sin(min(1.0, bt / 0.5) * math.pi / 2) + 60 * max(0, bt - 0.4) ** 2
        balls.append((bx, by, 32 * _ease(sec / 0.25) * (1 - _ease((sec - 0.62) / 0.12))))
        # Arms to both sides, drops at their tips that fly on.
        for (sd, reach, sz) in side:
            g = _ease((sec - 0.08) / 0.2)
            L = 125 * reach * g
            for k in range(18):
                u = k / 17
                x = cx + sd * L * u
                y = base - 10 - 95 * reach * math.sin(math.pi * u * 0.75) * g * (1 - 0.6 * fall) + 70 * fall * u
                w = (5 * (1 - u) + 3.0) * sz * (1 - 0.7 * fall)
                balls.append((x, y, w))
            tipx = cx + sd * (L + 40 * max(0.0, sec - 0.3))
            tipy = base - 10 - 95 * reach * math.sin(math.pi * 0.75) * g + 120 * max(0.0, sec - 0.35) ** 2
            balls.append((tipx, tipy, 9 * sz * g * (1 - _ease((sec - 0.62) / 0.1))))
        m = _meta(balls)
        # Rings on the surface.
        rim = np.zeros((H_, W_), np.uint8)
        for k, born in enumerate((0.05, 0.2)):
            age = sec - born
            if age > 0:
                rx = 60 + 220 * age
                cv2.ellipse(rim, (cx, base + 4), (int(rx), int(rx * 0.1)), 0, 0, 360, 1, max(1, int(3 * (1 - age))))
        m = m | rim.astype(bool)
        return _boil(m, f, 4), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


for _n, _fn, _es in (("a36_03", e03_tornado, "Agua: tornado"), ("a36_04", e04_chorro_gota, "Agua: chorro de la gota"), ("a36_01", e01_media_luna, "Agua: media luna"), ("a36_02", e02_estrella, "Agua: estrella")):
    register(_n, _fn, _es)
