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
    # Linear, cut at half: the edge moves smoothly between pixels (nearest would leave single-pixel steps).
    out = cv2.remap(m.astype(np.float32), _XS + fx, _YS + fy, cv2.INTER_LINEAR)
    return out > 0.5


def _speckle(balls, every=1, dk=0.45, sh=0.22):
    """Bubbly texture: each ball gets a dark spot low-right and a bright fleck up-left (a mass of blobs, not one
    smooth shape)."""
    d = np.zeros((H_, W_), np.uint8)
    l_ = np.zeros((H_, W_), np.uint8)
    for b in balls[::every]:
        x, y, r = b[0], b[1], b[2]
        if r < 2:
            continue
        cv2.circle(d, (int(x + 0.3 * r), int(y + 0.3 * r)), max(1, int(dk * r)), 1, -1)
        cv2.circle(l_, (int(x - 0.35 * r), int(y - 0.35 * r)), max(1, int(sh * r)), 1, -1)
    return d.astype(bool), l_.astype(bool)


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


# ------------------------------------------------------------------------------------------- 5: jet into a wall
def e05_chorro_pared(rng):
    """A jet shoots in from the right edge and races left, a long thick body with a blunt head, its tail breaking into
    dashes; at the left it slams into a wall and bursts into a tall jagged splash up and down the wall, which frays
    into streaks and fades, the dashes still arriving behind it."""
    s = _sim(26)
    y0 = 177
    wall = 72
    HIT = 0.4
    dashes = [(rng.uniform(0, 1), rng.uniform(-6, 8), rng.uniform(0.6, 1.4)) for _ in range(22)]
    jag = [(rng.uniform(-1, 1), rng.uniform(0.6, 1.0), rng.uniform(0, 1)) for _ in range(9)]

    def frame(f):
        sec = f / 30.0
        balls = []
        head = 650 - (650 - wall) * min(1.0, sec / HIT) ** 0.85
        if sec < HIT:
            L = 60 + 330 * _ease(sec / 0.35)
            for k in range(30):
                u = k / 29                                             # 0 head … 1 tail
                x = head + L * u
                w = (8.0 * (1 - u) ** 0.6 + 2.0) * (0.35 + 0.65 * _ease(sec / 0.15))
                if u > 0.55 and (k % 3 == 0):
                    continue                                           # the tail already in dashes
                balls.append((x, y0 + 2 * math.sin(u * 7 + sec * 9), w))
        else:
            k = (sec - HIT) / (26 / 30.0 - HIT)
            # The splash up and down the wall: jagged strands, tall at once, then fraying and thinning.
            for (off, hgt, ph) in jag:
                top = y0 - 140 * hgt * _ease(k / 0.2)
                bot = y0 + 120 * hgt * _ease(k / 0.2)
                pts = 14
                for q in range(pts):
                    u = q / (pts - 1)
                    y = top + (bot - top) * u
                    x = wall + 10 + off * 12 + 9 * math.sin(u * 11 + ph * 6) * (0.5 + k)
                    balls.append((x, y, (5.5 * (1 - k) + 1.4) * (0.8 + 0.4 * math.sin(u * 5 + ph))))
            balls.append((wall + 14, y0, 12 * (1 - _ease(k / 0.3))))
        # The dashes the tail broke into, still flying left.
        for (ph, dy, sz) in dashes:
            x = head + 120 + 300 * ph + (sec - 0.25) * -260 * (0.6 + 0.4 * sz)
            if sec > 0.25 and wall + 20 < x < 640:
                balls.append((x, y0 + dy, 2.8 * sz, 2.4, 0.8, 0.0))
        m = _meta(balls) if sec < 0.86 else np.zeros((H_, W_), bool)
        return _boil(m, f, 5), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 6: dome wave
def e06_ola_cupula(rng):
    """A flat sheet of water on the ground lifts at its left end into a wave that rises and curls over to the right
    into a dome with a hollow under it; the dome slumps, rolls forward and collapses into a low churning sheet with
    drops kicked off its right end, which thins away."""
    s = _sim(35)
    x0, x1, base = 152, 470, 280
    geo = {}

    def frame(f):
        sec = f / 30.0
        build = _ease(sec / 0.5)
        slump = _ease((sec - 0.6) / 0.35)
        balls, lines = [], []
        # The sheet on the ground.
        for k in range(30):
            u = k / 29
            balls.append((x0 + (x1 - x0) * u, base, 5.5 * (1 - 0.4 * slump * (1 - u))))
        # The arch: from its left foot up and over to the right, curling down.
        h = 135 * build * (1 - 0.8 * slump)
        reach = (40 + 260 * build) * (1 - 0.15 * slump)
        foot = x0 + 20 + 30 * slump
        n = 40
        for k in range(n):
            v = k / (n - 1)
            ang = math.pi * (1 - v * (0.55 + 0.45 * build))
            x = foot + reach * 0.5 * (1 - math.cos(math.pi * v)) + 0.0
            y = base - h * math.sin(math.pi * min(1.0, v * (0.75 + 0.25 * build))) ** 0.8
            w = (16 - 6 * v) * (0.5 + 0.5 * build) * (1 - 0.5 * slump)
            balls.append((x, y, w))
            # Its inside wall, thick near the foot (the tube under it stays hollow).
            if v < 0.5:
                balls.append((x + 8, y + 18 * (1 - v), w * 0.8))
        for j in range(4):
            off = 6 + 7 * j
            lines.append([(foot + reach * 0.5 * (1 - math.cos(math.pi * v)) + 2, base - (h - off) *
                           math.sin(math.pi * min(1.0, v * (0.75 + 0.25 * build))) ** 0.8) for v in np.linspace(0.05, 0.9, 12)])
        # Drops kicked off the right end as it slumps.
        if slump > 0:
            for q in range(8):
                ph = q / 8
                balls.append((x1 - 30 + 50 * ph + 30 * slump, base - 30 - 50 * math.sin(math.pi * ph) * slump +
                              40 * slump * slump, 3.5 * (1 - slump) + 1.2))
        m = _meta(balls)
        # Under the arch the wave is full of water (a dome), only a small hollow at its foot on the right.
        body = [(foot + reach * 0.5 * (1 - math.cos(math.pi * v)), base - 0.9 * h *
                 math.sin(math.pi * min(1.0, v * (0.75 + 0.25 * build))) ** 0.8) for v in np.linspace(0, 1, 30)]
        fill_ = np.zeros((H_, W_), np.uint8)
        cv2.fillPoly(fill_, [np.array(body + [(body[-1][0], base), (body[0][0], base)], np.int32)], 1)
        m |= fill_.astype(bool)
        hole = np.zeros((H_, W_), np.uint8)
        if 0.3 < build and slump < 0.7:
            cv2.ellipse(hole, (int(foot + reach * 0.66), int(base - 4)), (int(reach * 0.13 * build * (1 - slump)),
                        int(h * 0.16)), 0, 180, 360, 1, -1)
        m &= ~hole.astype(bool)
        m = _boil(m, f, 6)
        geo[f] = _streaks(lines, 1.4) & m
        return m, np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        return dark, (shine | geo.get(f, np.zeros_like(liquid))) & liquid
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- 7: curl that breaks
def e07_arco_rompe(rng):
    """A wave already curled into an arch (a thin leg on the left, a thick body on the right, hollow under it) breaks:
    its top tears into a dotted arch of drops that drift up and out, while the body slumps to the right into a flat
    puddle that throws little spikes, and it all fades."""
    s = _sim(15)
    x0, x1, top, base = 195, 470, 92, 289
    beads = [(v, rng.uniform(0.7, 1.3)) for v in np.linspace(0.05, 0.95, 26)]
    spikes = [(rng.uniform(0.3, 1.0), rng.uniform(0.5, 1.2)) for _ in range(9)]

    def arch(v):
        return x0 + (x1 - 30 - x0) * 0.5 * (1 - math.cos(math.pi * v)), base - (base - top) * math.sin(math.pi * v)

    def frame(f):
        sec = f / 30.0
        brk = _ease((sec - 0.1) / 0.25)
        balls = []
        for k in range(40):
            v = k / 39
            x, y = arch(v)
            if v < 0.75 or brk < 0.5:
                w = (5 + 16 * v ** 1.5) * (1 - brk) if v < 0.75 else (5 + 16 * v ** 1.5)
                if w > 0.8:
                    balls.append((x, y + 30 * brk * v, w))
        # The body on the right: thick, slumping into a puddle.
        bx = x1 - 50 + 40 * brk
        balls.append((bx, base - 70 * (1 - brk) - 6, 34 * (1 - 0.3 * brk)))
        for k in range(18):
            u = k / 17
            balls.append((x0 + 40 + (x1 + 70 - x0) * u * (0.4 + 0.6 * brk), base, 6 + 13 * brk * math.sin(math.pi * u) ** 0.7))
        # The torn top: a dotted arch of drops drifting out.
        if brk > 0.3:
            for (v, sz) in beads:
                x, y = arch(v * 0.8)
                dx, dy = x - (x0 + x1) / 2, y - base
                n = math.hypot(dx, dy) or 1
                d = 18 * (brk - 0.3)
                balls.append((x + dx / n * d, y + dy / n * d, 3.4 * sz * (1 - 0.6 * (brk - 0.3))))
        # Spikes thrown off the puddle.
        for (u, h) in spikes:
            if brk > 0.2:
                x = x0 + 60 + (x1 + 40 - x0) * u
                for q in range(5):
                    balls.append((x + q * 2, base - 6 - q * 7 * h * brk, 3.0 * (1 - q / 5)))
        m = _meta(balls)
        if sec > 0.45:
            m[:] = False
        return _boil(m, f, 7), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 8: geyser
def e08_geiser(rng):
    """A geyser: a bubbling column shoots up from the ground, widening as it rises, and its top opens out into a big
    bushy crown of blobs; it keeps boiling at full height, then drops away."""
    s = _sim(21)
    cx, base = 319, 297
    col = [(rng.uniform(-1, 1), rng.uniform(0, 1), rng.uniform(0.6, 1.2)) for _ in range(110)]
    crown = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.15, 1.0), rng.uniform(0.5, 1.2)) for _ in range(190)]
    geo = {}

    def frame(f):
        sec = f / 30.0
        hgt = 240 * _ease(sec / 0.35)
        bloom = _ease((sec - 0.25) / 0.3)
        balls = []
        for (u, v, sz) in col:
            y = base - hgt * v
            w = 10 + 16 * v
            balls.append((cx + u * w * 0.8 + 3 * math.sin(f + v * 9), y, (3.2 + 3.2 * v) * sz))
        top = base - hgt
        for (a, r, sz) in crown:
            if bloom > 0:
                rr = 85 * r * bloom
                x = cx + rr * math.cos(a) * 1.1 + 4 * math.sin(f * 0.9 + a * 3)
                y = top + 18 + rr * math.sin(a) * 0.55 - 10 * bloom
                balls.append((x, y, (3 + 2.6 * r) * sz * (0.6 + 0.4 * bloom)))
        if sec < 0.12:
            balls.append((cx, base, 4 * _ease(sec / 0.06)))
        m = _meta(balls)
        if sec > 0.68:
            m[:] = False
        m = _boil(m, f, 8, amp=2.8, scale=12.0)
        geo[f] = _speckle(balls, 2)
        return m, np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        d, l_ = geo.get(f, (np.zeros_like(liquid), np.zeros_like(liquid)))
        return d & liquid, (l_ & liquid) & ~d
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- 9: big upward splash
def e09_salpicon_alto(rng):
    """Something plunges in: a little seed of water at the bottom bursts up into a tall mass with fingers like flames;
    it widens, its finger tips let go of drops that fly up, and then it slumps into a low sheet with spikes, drops
    still rising and falling along thin streaks, and fades."""
    s = _sim(25)
    cx, base = 330, 296
    fingers = [(x, rng.uniform(0.55, 1.0), rng.uniform(0, 1)) for x in np.linspace(-1, 1, 7) + rng.uniform(-0.08, 0.08, 7)]
    flyers = [(rng.uniform(-0.9, 0.9), rng.uniform(0.6, 1.2)) for _ in range(8)]
    geo = {}

    def frame(f):
        sec = f / 30.0
        up = _ease((sec - 0.03) / 0.14)
        wide = _ease((sec - 0.2) / 0.3)
        slump = _ease((sec - 0.45) / 0.3)
        hgt = 220 * up * (1 - 0.75 * slump)
        half = (40 + 85 * wide) * (1 + 0.3 * slump)
        balls, lines = [], []
        # The body: round at the bottom, rising into fingers.
        for k in range(10):
            u = k / 9
            balls.append((cx, base - 10 - hgt * 0.3 * u, (14 + 22 * wide) * (1 - 0.45 * u) * (0.4 + 0.6 * up)))
        for (x, h, ph) in fingers:
            fh = hgt * h
            for q in range(34):
                u = q / 33
                fx = cx + x * half * (0.3 + 0.6 * u)
                balls.append((fx + 6 * math.sin(u * 4 + ph * 6) * (1 + slump), base - 10 - fh * u,
                              (11 - 7 * u) * (0.6 + 0.4 * up)))
            lines.append([(cx + x * half * (0.3 + 0.6 * u) - 3, base - 20 - fh * u) for u in np.linspace(0.15, 0.8, 6)])
        # The sheet it slumps into.
        for k in range(44):
            u = k / 43
            balls.append((cx - half * 1.3 + 2.6 * half * u, base, 6 * slump + 3))
        # Drops let go from the finger tips, flying up then falling.
        for (x, sp) in flyers:
            t = sec - 0.3
            if t > 0:
                y = base - hgt - 60 * sp * t + 160 * t * t
                balls.append((cx + x * half, y, 4.0 * sp * (1 - _ease((sec - 0.75) / 0.12))))
        m = _meta(balls)
        if sec > 0.82:
            m[:] = False
        m = _boil(m, f, 9)
        geo[f] = _streaks(lines, 2.2) & m
        return m, np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        return dark, (shine | geo.get(f, np.zeros_like(liquid))) & liquid
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- 10: palm jet
def e10_palmera(rng):
    """A thin jet shoots straight up and at the top it opens like a palm tree: arms spread out to both sides and
    curve down, each with a bulb at its tip; then the arms break into dotted drops that fall, the stem thins and
    snaps, and it is gone."""
    s = _sim(22)
    cx, base, top = 278, 337, 85
    arms = [(math.radians(a + rng.uniform(-8, 8)), rng.uniform(0.75, 1.2)) for a in (-170, -140, -110, -70, -40, -10)]

    def frame(f):
        sec = f / 30.0
        up = _ease((sec - 0.05) / 0.22)
        open_ = _ease((sec - 0.22) / 0.2)
        brk = _ease((sec - 0.45) / 0.2)
        balls = []
        h = (base - top) * up
        for k in range(60):
            u = k / 59
            w = (3.5 + 2.5 * u) * (1 - 0.6 * brk)
            if brk > 0.3 and (k % 6 < 2):
                continue
            balls.append((cx + 3 * math.sin(u * 5 + sec * 4), base - h * u, w))
        ty = base - h
        if open_ > 0:
            for (a, ln) in arms:
                L = 150 * ln * open_
                for q in range(16):
                    u = q / 15
                    x = cx + L * u * math.cos(a) * 1.0
                    y = ty + L * u * math.sin(a) * 0.35 + 70 * (u * L / 150) ** 2 + 30 * brk * u
                    w = (7 - 3 * u) * (1 - 0.5 * brk)
                    if brk > 0.2 and (q % 2 == 1):
                        continue                                       # breaking into dotted drops
                    balls.append((x, y, w))
                tip_x = cx + L * math.cos(a)
                tip_y = ty + L * math.sin(a) * 0.35 + 70 * (L / 150) ** 2 + 30 * brk + 60 * brk * brk
                balls.append((tip_x, tip_y, 10 * open_ * (1 - 0.4 * brk)))
            balls.append((cx, ty, 14 * open_ * (1 - brk)))
        m = _meta(balls)
        if sec > 0.66:
            m[:] = False
        return _boil(m, f, 10), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 11: small crown
def e11_corona_chica(rng):
    """A small crown: a U of water opens out of the surface with four fingers, the fingers stretch up with drops at
    their tips, and it fades."""
    s = _sim(9)
    cx, base = 330, 256

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.12)
        k = _ease((sec - 0.1) / 0.18)
        balls = []
        for q in range(16):
            u = q / 15
            a = math.pi * (0.1 + 0.8 * u)
            balls.append((cx + 75 * g * math.cos(a) * -1, base - 20 * g * math.sin(a) + 25 * g * (1 - math.sin(a)) * 0,
                          (5.5 - 2 * k) * (0.6 + 0.4 * g)))
        for i, xo in enumerate((-0.9, -0.35, 0.35, 0.9)):
            fx = cx + 70 * g * xo
            h = (40 + 55 * k) * g * (0.8 + 0.2 * (i % 2))
            for q in range(10):
                u = q / 9
                balls.append((fx + xo * 10 * u * k, base - 15 - h * u, (6 - 3 * u) * (1 - 0.4 * k)))
            balls.append((fx + xo * 10 * k, base - 15 - h - 6 * k, 6.5 * k * (1 - _ease((sec - 0.24) / 0.06))))
        m = _meta(balls)
        if sec > 0.29:
            m[:] = False
        return _boil(m, f, 11), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 12: smear
def e12_trazo(rng):
    """A quick smear of water across the frame: a thin jagged streak flies diagonally down to the left, little
    splashes along it, and is gone."""
    s = _sim(7)
    jag = [(rng.uniform(0, 1), rng.uniform(-1, 1)) for _ in range(14)]

    def frame(f):
        sec = f / 30.0
        u0 = sec / 0.2
        hx, hy = 531 - 200 * u0, 146 + 45 * u0
        L = 120 + 40 * u0
        balls = []
        for q in range(30):
            v = q / 29
            x = hx - L * 0.15 + L * v
            y = hy - 0.25 * L * v
            balls.append((x, y, (4.5 * math.sin(math.pi * v) + 1.2)))
        for (v, side) in jag:
            x = hx + L * v
            y = hy - 0.25 * L * v
            balls.append((x + 4, y + side * 9, 2.2))
        m = _meta(balls)
        return _boil(m, f, 12), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 13: bright crown
def e13_corona_blanca(rng):
    """A wide crown splash, its fingers catching the light almost white: a cup of water opens out of the surface, its
    fingers leaning outward, each with a round drop on its tip; it opens wider and flatter, drops flying off, and
    fades."""
    s = _sim(6)
    cx, base = 355, 283
    fing = [(x, rng.uniform(0.55, 1.0)) for x in (-1, -0.62, -0.25, 0.12, 0.48, 0.82)]
    geo = {}

    def frame(f):
        sec = f / 30.0
        g = 0.75 + 0.25 * _ease(sec / 0.05)          # the crown is already up when we see it
        k = _ease((sec - 0.03) / 0.15)
        balls, lines = [], []
        half = 95 + 60 * k
        for q in range(26):
            u = q / 25
            a = math.pi * u
            balls.append((cx - half * math.cos(a), base - 12 - 30 * g * math.sin(a) * (1 - 0.6 * k), 8 * (1 - 0.3 * k)))
        for (xo, h) in fing:
            lean = math.radians(55 * xo * (0.6 + 0.4 * k))
            fx = cx + half * xo * 0.92
            hh = 120 * h * g * (1 - 0.4 * k)
            for q in range(14):
                u = q / 13
                balls.append((fx + math.sin(lean) * hh * u, base - 20 - math.cos(lean) * hh * u, 8 - 4 * u))
            tx, ty = fx + math.sin(lean) * (hh + 10), base - 20 - math.cos(lean) * (hh + 10)
            balls.append((tx, ty, 13 * g * (1 - 0.3 * k)))
            if k > 0.3:
                d = 30 * (k - 0.3)
                balls.append((tx + math.sin(lean) * d * 1.5, ty - math.cos(lean) * d - 10 * k, 8 * (1 - 0.5 * k)))
            lines.append([(fx + math.sin(lean) * hh * u - 2, base - 24 - math.cos(lean) * hh * u)
                          for u in np.linspace(0.1, 0.9, 6)])
        m = _meta(balls)
        m = _boil(m, f, 13)
        geo[f] = cv2.dilate(_streaks(lines, 3.0).astype(np.uint8), np.ones((3, 3), np.uint8)).astype(bool) & m
        return m, np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        return dark, (shine | geo.get(f, np.zeros_like(liquid))) & liquid
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- 14: swoosh
def e14_latigazo(rng):
    """Water thrown in from the top right: a blob flies in and stretches into a long diagonal swoosh down to the left,
    which then settles into a long puddle-like shape low on the left while a trail of drops is left behind it, up to
    the right."""
    s = _sim(19)
    trail = [(q / 7, rng.uniform(0.7, 1.3)) for q in range(8)]

    def frame(f):
        sec = f / 30.0
        u = _ease(sec / 0.35)
        sett = _ease((sec - 0.32) / 0.25)
        balls = []
        head = (576 - 400 * u, 36 + 200 * u)
        tail = (576 - 90 * u, 36 + 30 * u)
        for q in range(36):
            v = q / 35                                                   # 0 tail … 1 head
            x = tail[0] + (head[0] - tail[0]) * v
            y = tail[1] + (head[1] - tail[1]) * v
            # Settling: the body sinks into a long low shape on the left.
            y = y + sett * (250 - y) * (0.35 + 0.65 * v) * 0.9
            x = x - sett * 30 * v
            w = (5 + 14 * v ** 0.8) * (0.4 + 0.6 * _ease(sec / 0.12))
            if sett > 0:
                w *= 1 + 0.5 * sett * v
            balls.append((x, y, w))
        if sett > 0:
            for (v, sz) in trail:
                x = tail[0] - 10 + 70 * v * sett
                y = tail[1] + 50 - 60 * v * sett + 40 * sett
                balls.append((x - 60 * sett, y + 40 * sett, 4.5 * sz * (1 - 0.4 * v)))
        m = _meta(balls)
        return _boil(m, f, 14), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 15: crown in a puddle
def c15_corona_charco(rng):
    """A drop into a shallow puddle: a small crown of five fingers with drops on their tips rises, opens wider, sinks
    into a ring of beads and spreads out as a wide ring on the surface that breaks into bits and fades."""
    s = _sim(38)
    cx, base = 320, 225
    fing = [(-1.0, 0.8), (-0.5, 1.0), (0.0, 1.15), (0.5, 1.0), (1.0, 0.8)]

    def frame(f):
        sec = f / 30.0
        up = _ease(sec / 0.15)
        sink = _ease((sec - 0.25) / 0.2)
        spread = _ease((sec - 0.3) / 0.6)
        balls = []
        half = 45 + 60 * up + 30 * sink
        if sink < 1:
            for q in range(18):
                u = q / 17
                a = math.pi * u
                balls.append((cx - half * math.cos(a), base - 14 * math.sin(a) * (1 - sink), 6 * (1 - 0.6 * sink)))
            for (xo, h) in fing:
                fx = cx + xo * half * 0.85
                hh = 55 * h * up * (1 - sink)
                lean = math.radians(28 * xo)
                for q in range(8):
                    u = q / 7
                    balls.append((fx + math.sin(lean) * hh * u, base - 8 - math.cos(lean) * hh * u, 5 - 2 * u))
                tx, ty = fx + math.sin(lean) * (hh + 14), base - 8 - math.cos(lean) * (hh + 14) - 14 * sink
                balls.append((tx, ty, 6.5 * up * (1 - spread)))
        m = _meta(balls)
        # The ring running out on the surface, breaking into bits.
        if spread > 0:
            rim = np.zeros((H_, W_), np.uint8)
            rx = half + 120 * spread
            for k in range(28):
                a0 = 2 * math.pi * k / 28
                if (k * 7) % 5 < 5 * (1 - 0.7 * spread):
                    cv2.ellipse(rim, (cx, base + 25), (int(rx), int(rx * 0.22)), 0, math.degrees(a0),
                                math.degrees(a0) + 9, 1, max(1, int(4 * (1 - spread))))
            m |= rim.astype(bool)
        if sec > 1.2:
            m[:] = False
        return _boil(m, f, 15), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 16: flick
def c16_tiro_diagonal(rng):
    """A thin streak shoots up diagonally from the bottom left, its head bursts at the top right into a splash
    spread like an open hand, and the splash breaks into drops that fall in a shower and fade."""
    s = _sim(36)
    p0, p1 = (150, 292), (470, 162)
    fing = [math.radians(a) for a in (-160, -120, -80, -40, 0, 30)]
    drops = [(rng.uniform(-60, 40), rng.uniform(-40, 30), rng.uniform(0.6, 1.3)) for _ in range(26)]

    def frame(f):
        sec = f / 30.0
        u = _ease(sec / 0.25)
        burst = _ease((sec - 0.22) / 0.15)
        fall = max(0.0, sec - 0.35)
        balls = []
        hx, hy = p0[0] + (p1[0] - p0[0]) * u, p0[1] + (p1[1] - p0[1]) * u - 30 * math.sin(math.pi * u)
        if burst < 1:
            for q in range(70):
                v = q / 69
                x = hx - (hx - p0[0]) * v * 0.7
                y = hy - (hy - p0[1]) * v * 0.7 + 18 * math.sin(math.pi * v) * u
                balls.append((x, y, (5.0 * (1 - v) + 1.6) * (1 - burst)))
        if burst > 0 and fall < 0.2:
            for a in fing:
                L = 75 * burst
                for q in range(16):
                    v = q / 15
                    balls.append((hx + L * v * math.cos(a), hy + L * v * math.sin(a) * 0.8, (7 - 3 * v) * (1 - 2 * fall)))
                balls.append((hx + L * math.cos(a), hy + L * math.sin(a) * 0.8, 6.5 * burst * (1 - 2 * fall)))
            balls.append((hx, hy, 16 * burst * (1 - 3 * fall)))
        if fall > 0:
            for (dx, dy, sz) in drops:
                x = hx + dx * (1 + fall)
                y = hy + dy + 320 * fall * fall + 40 * fall
                balls.append((x, y, 3.4 * sz * (1 - fall / 0.9), 1.0, 1.8, math.radians(90)))
        m = _meta(balls)
        if sec > 1.15:
            m[:] = False
        return _boil(m, f, 16), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 17: idle mound
def c17_monticulo(rng):
    """A small mound of water on the ground that keeps moving (a loop): a low hill whose peak rises and falls and
    leans, a second hump growing beside it, a thin sheet running out to the sides; now and then a bead pops off the
    top and drops back."""
    N = 40
    s = _sim(N)
    cx, base = 340, 262
    xs = np.arange(W_, dtype=np.float32)

    def frame(f):
        ph = 2 * math.pi * f / N
        u = (xs - cx) / 110.0
        h = 66 * np.exp(-((u + 0.05 * math.sin(ph)) / 0.26) ** 2) * (1 + 0.18 * math.sin(2 * ph))
        h += 38 * np.exp(-((u - 0.42) / 0.15) ** 2) * (0.5 + 0.5 * math.sin(ph + 1.5))
        h += 5 * np.exp(-(u / 1.3) ** 4)
        h = np.where(np.abs(u) < 1.6, h, 0)
        m = (np.arange(H_)[:, None] >= (base - h)[None, :]) & (np.arange(H_)[:, None] <= base + 3) & (h[None, :] > 1)
        bt = (f % 20) / 20
        if bt < 0.6:
            b_ = np.zeros((H_, W_), np.uint8)
            cv2.circle(b_, (cx + 30, int(base - 48 - 24 * math.sin(math.pi * bt / 0.6))), 5, 1, -1)
            m |= b_.astype(bool)
        return _boil(_soft(m, 1.5), f, 17), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 18: ripples
def c18_ondas(rng):
    """Ripples: a drop hits the middle, a few concentric rings run out as flat ellipses, thin and blue, the inner ones
    born later; they widen, thin out and fade (a loop)."""
    N = 37
    s = _sim(N)
    cx, cy = 320, 245

    def frame(f):
        m = np.zeros((H_, W_), np.uint8)
        t = f / N
        for k, born in enumerate((0.0, 0.12, 0.24, 0.36)):
            for rep in (-1, 0):
                age = t - born - rep
                if 0 < age < 1.0:
                    rx = 10 + 210 * age ** 0.8
                    w = max(1, int(round(3.2 * (1 - age))))
                    cv2.ellipse(m, (cx, cy), (int(rx), int(rx * 0.14)), 0, 0, 360, 1, w)
        if t < 0.15:
            cv2.ellipse(m, (cx, cy - 4), (int(10 + 20 * t), 5), 0, 0, 360, 1, -1)
        return _boil(m.astype(bool), f, 18, amp=1.2), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 19: rolling loops
def c19_lazos(rng):
    """A blob of water rolls in from the bottom right and curls up into loops like a scribble as it climbs, then
    tears into a scatter of short drops that rain down and fade at the bottom."""
    s = _sim(38)
    loops = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.7, 1.2), rng.uniform(-1, 1)) for _ in range(4)]
    bits = [(rng.uniform(-90, 60), rng.uniform(-110, 30), rng.uniform(0.6, 1.3)) for _ in range(60)]

    def frame(f):
        sec = f / 30.0
        u = _ease(sec / 0.3)
        brk = _ease((sec - 0.5) / 0.2)
        cx, cy = 590 - 190 * u, 282 - 80 * u
        balls = []
        if brk < 1:
            for (ph, r, dx) in loops:
                R = 42 * r * u + 12
                for q in range(24):
                    a = ph + 2 * math.pi * q / 24 + 3 * sec
                    x = cx + dx * 70 * u + R * math.cos(a)
                    y = cy + R * math.sin(a) * 0.9 - 45 * r * u
                    balls.append((x, y, (5 + 2 * math.sin(q)) * (1 - brk) * (0.6 + 0.4 * u)))
            for q in range(16):
                v = q / 15
                balls.append((cx + 60 * v, cy + 40 * u + 10 * v, (9 - 4 * v) * (1 - brk)))
        if brk > 0:
            t = sec - 0.5
            for (dx, dy, sz) in bits:
                balls.append((cx + dx * (1 + 0.5 * t), cy + dy + 250 * t * t, 3.2 * sz * (1 - _ease((sec - 0.9) / 0.35)),
                              1.6, 0.7, 0.3))
        m = _meta(balls)
        return _boil(m, f, 19), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 20: little hand splash
def c20_salpicon_chico(rng):
    """A little splash: a blob lands low on the left and throws three fingers up to the right, which burst into a
    spray of drops that fade (a loop)."""
    N = 28
    s = _sim(N)
    cx, cy = 210, 262
    drops = [(rng.uniform(0, 1), rng.uniform(-1, 1), rng.uniform(0.6, 1.3)) for _ in range(24)]

    def frame(f):
        t = f / N
        g = _ease(t / 0.2)
        brk = _ease((t - 0.25) / 0.3)
        balls = []
        if brk < 1:
            balls.append((cx, cy, 11 * g * (1 - brk)))
            for i, a in enumerate((-70, -45, -20)):
                L = (60 + 15 * i) * g
                ar = math.radians(a)
                for q in range(12):
                    v = q / 11
                    balls.append((cx + L * v * math.cos(ar), cy + L * v * math.sin(ar), (6 - 3 * v) * (1 - brk)))
                balls.append((cx + L * math.cos(ar), cy + L * math.sin(ar), 6 * g * (1 - brk)))
        if brk > 0:
            for (v, side, sz) in drops:
                a = math.radians(-80 + 70 * v)
                r = 40 + 90 * brk * sz
                balls.append((cx + r * math.cos(a) + side * 8, cy + r * math.sin(a) + 60 * brk * brk,
                              3.0 * sz * (1 - brk)))
        m = _meta(balls)
        return _boil(m, f, 20), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 21: hanging drop
def c21_gota_cuelga(rng):
    """A drop hangs from above and slowly fills: its round bottom grows heavier and the neck stretches as it creeps
    down (a loop, to put under a tap or a leaf)."""
    N = 40
    s = _sim(N)
    cx, top = 320, 50

    def frame(f):
        t = f / N
        L = 40 + 30 * t
        r = 6.5 + 2 * t
        balls = [(cx, top + L * v, 3.0 + (r - 3.0) * v ** 4) for v in np.linspace(0, 1, 30)]
        m = _meta(balls)
        return m, np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 22: stretching bar
def c22_barra(rng):
    """A blob of water appears on the left and stretches out to the right into a long floating bar, a loop of water
    and a few drops underneath, which settles into a wavy rounded bar."""
    s = _sim(38)
    y0 = 166

    def frame(f):
        sec = f / 30.0
        u = _ease(sec / 0.55)
        x0, x1 = 66, 66 + 460 * u + 10
        balls = []
        for q in range(50):
            v = q / 49
            x = x0 + (x1 - x0) * v
            w = 8 + 3 * math.sin(v * 9 + sec * 2) + 4 * math.exp(-((v - 0.85) / 0.1) ** 2)
            balls.append((x, y0 + 3 * math.sin(v * 7 - sec * 3), w * (0.5 + 0.5 * _ease(sec / 0.15))))
        m = _meta(balls)
        if 0.15 < u < 0.95:
            hole = np.zeros((H_, W_), np.uint8)
            cv2.ellipse(hole, (int(x0 + 0.3 * (x1 - x0)), y0), (int(14 * (1 - u) + 6), 4), 0, 0, 360, 1, -1)
            m &= ~hole.astype(bool)
            d = np.zeros((H_, W_), np.uint8)
            for k in range(4):
                cv2.circle(d, (int(x0 + (0.2 + 0.18 * k) * (x1 - x0)), int(y0 + 18 + 4 * k)), 4, 1, -1)
            m |= d.astype(bool) & (u < 0.8)
        return _boil(m, f, 22), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 23: orbit
def c23_orbita(rng):
    """A little streak on the ground curls into a C and then whirls round into a flat spinning ring, drops thrown off
    it; the ring collapses into a small blob and specks that fade."""
    s = _sim(38)
    cx, cy = 320, 210
    specks = [(rng.uniform(0, 2 * math.pi), rng.uniform(1.0, 1.4)) for _ in range(20)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.3)
        col = _ease((sec - 0.5) / 0.35)
        rx = (40 + 110 * g) * (1 - 0.8 * col)
        ry = rx * 0.25
        span = math.pi * (0.4 + 1.6 * g)
        spin = 7 * sec
        balls = []
        for q in range(140):
            v = q / 139
            a = spin + span * v
            balls.append((cx + rx * math.cos(a) + 30 * col, cy + ry * math.sin(a), (2.0 + 5.0 * v) * (1 - 0.6 * col)))
        for (a, r) in specks:
            if g > 0.4:
                balls.append((cx + rx * r * math.cos(a + spin * 0.5) + 30 * col, cy + ry * r * math.sin(a + spin * 0.5),
                              2.4 * (1 - col)))
        m = _meta(balls)
        if sec > 1.15:
            m[:] = False
        return _boil(m, f, 23), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 24: thrown drop
def c24_gota_lanzada(rng):
    """A drop thrown from the top left: it grows as it comes, stretches into a streak flying down to the right with a
    dotted trail of droplets behind, and ends as a round drop low on the right, the droplets catching up."""
    s = _sim(36)
    trail = [(q / 9, rng.uniform(0.6, 1.2)) for q in range(10)]

    def frame(f):
        sec = f / 30.0
        u = _ease((sec - 0.45) / 0.7) if sec > 0.45 else 0.0
        hx, hy = 113 + 376 * u, 38 + 225 * u ** 1.2
        L = 70 * math.sin(math.pi * min(1.0, u * 1.2)) + 6
        ang = math.atan2(225, 376)
        balls = []
        for q in range(20):
            v = q / 19
            balls.append((hx - L * v * math.cos(ang), hy - L * v * math.sin(ang), (9 * (1 - v) + 3) * min(1.0, sec / 0.2)))
        balls.append((hx, hy, (6 + 10 * min(1.0, sec / 0.45)) * min(1.0, sec / 0.1)))
        for (v, sz) in trail:
            d = L + 20 + 70 * v
            if u > 0.3:
                balls.append((hx - d * math.cos(ang) + 6 * math.sin(v * 9), hy - d * math.sin(ang), 2.6 * sz))
        m = _meta(balls)
        return _boil(m, f, 24), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


# ------------------------------------------------------------------------------------------- 25: streak from the right
def c25_trazo_derecha(rng):
    """A thin streak shoots in from the right, slowing as it goes left; it splits into a strand and a row of drops
    and dissolves into specks on the left."""
    s = _sim(38)
    y0 = 180
    dots = [(q / 13, rng.uniform(-6, 6), rng.uniform(0.6, 1.3)) for q in range(14)]

    def frame(f):
        sec = f / 30.0
        u = _ease(sec / 0.8)
        hx = 602 - 490 * u
        brk = _ease((sec - 0.6) / 0.4)
        balls = []
        L = 60 + 60 * u
        for q in range(26):
            v = q / 25
            balls.append((hx + L * v, y0 + 3 * math.sin(v * 8 + sec * 5), (5 * (1 - v) + 1.5) * (1 - brk)))
        for (v, dy, sz) in dots:
            x = hx + L + 15 + 160 * v * u
            if x < 620:
                balls.append((x, y0 + dy, 3.0 * sz * (1 - 0.5 * brk)))
        if brk > 0:
            for q in range(12):
                balls.append((hx + rng.uniform(-20, 30) * 0 + 4 * q - 20, y0 + 14 * math.sin(q * 1.7), 2.4 * (1 - brk)))
        m = _meta(balls)
        if sec > 1.18:
            m[:] = False
        return _boil(m, f, 25), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


for _n, _fn, _es in (("a36_22", c22_barra, "Agua: barra"), ("a36_23", c23_orbita, "Agua: órbita"), ("a36_24", c24_gota_lanzada, "Agua: gota lanzada"), ("a36_25", c25_trazo_derecha, "Agua: trazo desde la derecha"), ("a36_18", c18_ondas, "Agua: ondas"), ("a36_19", c19_lazos, "Agua: lazos"), ("a36_20", c20_salpicon_chico, "Agua: salpicón chico"), ("a36_21", c21_gota_cuelga, "Agua: gota que cuelga"), ("a36_15", c15_corona_charco, "Agua: corona en charco"), ("a36_16", c16_tiro_diagonal, "Agua: tiro en diagonal"), ("a36_17", c17_monticulo, "Agua: montículo"), ("a36_11", e11_corona_chica, "Agua: corona chica"), ("a36_12", e12_trazo, "Agua: trazo"), ("a36_13", e13_corona_blanca, "Agua: corona brillante"), ("a36_14", e14_latigazo, "Agua: latigazo"), ("a36_09", e09_salpicon_alto, "Agua: salpicón alto"), ("a36_10", e10_palmera, "Agua: palmera"), ("a36_07", e07_arco_rompe, "Agua: arco que se rompe"), ("a36_08", e08_geiser, "Agua: géiser"), ("a36_05", e05_chorro_pared, "Agua: chorro contra la pared"), ("a36_06", e06_ola_cupula, "Agua: ola en cúpula"), ("a36_03", e03_tornado, "Agua: tornado"), ("a36_04", e04_chorro_gota, "Agua: chorro de la gota"), ("a36_01", e01_media_luna, "Agua: media luna"), ("a36_02", e02_estrella, "Agua: estrella")):
    register(_n, _fn, _es)
