"""Reference video 4498638 (a pack of flat liquid elements): our hand-made versions, as close as we can, studied
frame by frame (docs/videos-base.md). Everything drawn by our own code — no pixels taken from the video.

Look of this pack (measured on full-size frames): cel shading. A light sky-blue body (#64c2f8) with a thin darker
edge; inside it a mid-blue core (#4a9acc) shifted down and right, so a wide light band shows on the top-left side and
a narrow one on the bottom-right; sharp tapered white highlights just inside the edges that face the light (top left:
the outer edge's upper side, the lower-right side of each hole), a few white dots. Very fast (about half a second per
element), drawn at 12 drawings a second.
"""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import Sim, _ease
from vfx_water import register
from ref_36189143 import H_, W_, _meta, _soft, _streaks


def _boil(m, f, seed=0, amp=0.0, scale=0.0):
    """This pack has no hand-drawn wobble: each drawing is a clean, smooth curve. Kept as a no-op so the
    elements read the same."""
    return m

PACK = ("#64c2f8", "#4a9acc", "#ffffff", "#2f86c4")     # body, core, highlight, edge
WHITE = ("#f6fbff", "#a9d9f6", "#ffffff", "#7fbfe8")    # the white elements (arcs, curls)
LIGHT = (-0.62, -0.78)                                  # where the light comes from (top left)


def _sim(frames, palette=PACK):
    s = Sim(W_, H_, frames, gravity=0.0)
    s.palette = palette
    s.rim_w = 0.0          # no outline: the edge is the body colour against the background
    s.ss = 4
    return s


_YS, _XS = np.mgrid[0:H_, 0:W_].astype(np.float32)


def _noise(f, scale=26.0, seed=0):
    rs = np.random.default_rng(seed * 997 + f // 2)
    g = rs.uniform(-1, 1, (H_ // int(scale) + 2, W_ // int(scale) + 2)).astype(np.float32)
    return cv2.resize(g, (W_, H_), interpolation=cv2.INTER_CUBIC)


def _dist(m):
    return cv2.distanceTransform(cv2.copyMakeBorder(m.astype(np.uint8), 1, 1, 1, 1, cv2.BORDER_CONSTANT, 0),
                                 cv2.DIST_L2, 5)[1:-1, 1:-1]


def _shift(m, dx, dy):
    M = np.float32([[1, 0, dx], [0, 1, dy]])
    return cv2.warpAffine(m.astype(np.float32), M, (W_, H_), flags=cv2.INTER_LINEAR) > 0.5


def _highlights(liquid, rng, band=3.0, wmax=1.9, dots=True):
    """Sharp white strokes just inside the edges that face the light, as vector shapes: each a thin crescent that
    tapers to points at both ends, in dashes along the edge; a white dot now and then beside one."""
    m = liquid.astype(np.uint8)
    cs, _ = cv2.findContours(m, cv2.RETR_CCOMP, cv2.CHAIN_APPROX_NONE)
    dist = _dist(liquid)
    polys = []
    for c in cs:
        pts = c.reshape(-1, 2).astype(np.float32)
        n = len(pts)
        if n < 16:
            continue
        # smooth the pixel contour, then its outward normals
        k = 5
        pad = np.concatenate([pts[-k:], pts, pts[:k]])
        ker = np.ones(2 * k + 1, np.float32) / (2 * k + 1)
        sm = np.stack([np.convolve(pad[:, 0], ker, "valid"), np.convolve(pad[:, 1], ker, "valid")], 1)
        tan = np.roll(sm, -2, 0) - np.roll(sm, 2, 0)
        tl = np.maximum(1e-6, np.hypot(tan[:, 0], tan[:, 1]))
        nx, ny = tan[:, 1] / tl, -tan[:, 0] / tl
        # which side is outside: step out along the normal and look
        px = np.clip((sm[:, 0] + 2 * nx).astype(int), 0, W_ - 1)
        py = np.clip((sm[:, 1] + 2 * ny).astype(int), 0, H_ - 1)
        flip = m[py, px] > 0
        nx[flip], ny[flip] = -nx[flip], -ny[flip]
        facing = nx * LIGHT[0] + ny * LIGHT[1]
        i = int(rng.integers(0, 6))
        while i < n:
            if facing[i] < 0.3:
                i += 1
                continue
            L = int(rng.integers(10, 34))
            j = i
            while j < min(n, i + L) and facing[j] >= 0.15:
                j += 1
            if j - i >= 6:
                seg = range(i, j)
                left, right = [], []
                for q, t in enumerate(seg):
                    v = q / max(1, j - i - 1)
                    ix, iy = sm[t, 0] - band * nx[t], sm[t, 1] - band * ny[t]
                    if dist[int(np.clip(iy, 0, H_ - 1)), int(np.clip(ix, 0, W_ - 1))] < band * 0.8:
                        continue
                    w = wmax * min(1.0, facing[t] + 0.3) * math.sin(math.pi * v) ** 0.8
                    left.append((ix + w * nx[t], iy + w * ny[t]))
                    right.append((ix - w * nx[t], iy - w * ny[t]))
                if len(left) >= 4:
                    polys.append((left + right[::-1], []))
                    if dots and rng.random() < 0.25:
                        t = j + 3 if j + 3 < n else i
                        dx, dy = sm[t % n, 0] - (band + 0.4) * nx[t % n], sm[t % n, 1] - (band + 0.4) * ny[t % n]
                        r = rng.uniform(0.7, 1.1)
                        polys.append(([(dx + r * math.cos(a), dy + r * math.sin(a)) for a in np.linspace(0, 6.28, 9)[:-1]], []))
            i = j + int(rng.integers(4, 16))
    return polys


def _ribbon(pts, widths, m=None):
    """A strip of the given half-widths along a centre line: the union of discs swept along it (sub-pixel). Unlike an
    offset polygon it never folds over itself where it bends tighter than it is wide, so the edge stays round."""
    if m is None:
        m = np.zeros((H_, W_), np.uint8)
    P = np.array(pts, np.float32)
    Wd = np.array(widths, np.float32)
    if len(P) == 0:
        return m
    for i in range(len(P)):
        a, wa = P[i], Wd[i]
        b, wb = (P[i + 1], Wd[i + 1]) if i + 1 < len(P) else (P[i], Wd[i])
        L = float(np.hypot(*(b - a)))
        steps = max(1, int(L / max(0.35, 0.25 * min(wa, wb))))
        for t in np.linspace(0, 1, steps, endpoint=False) if i + 1 < len(P) else [0.0]:
            x, y = a + (b - a) * t
            w = wa + (wb - wa) * t
            if w > 0.15:
                cv2.circle(m, (int(round(x * 8)), int(round(y * 8))), max(1, int(round(w * 8))), 1, -1,
                           lineType=cv2.LINE_8, shift=3)
    return m


def _shadow_strokes(liquid, f, seed, inset=(1.6, 4.6)):
    """Dark strokes just inside the edges that face away from the light (the cloud's style): long pieces, not crumbs."""
    dist = _dist(liquid)
    gx = cv2.Sobel(dist, cv2.CV_32F, 1, 0, ksize=5)
    gy = cv2.Sobel(dist, cv2.CV_32F, 0, 1, ksize=5)
    gl = np.maximum(1e-3, np.hypot(gx, gy))
    toward = (gx * LIGHT[0] + gy * LIGHT[1]) / gl          # inward normal pointing at the light = a shadow edge
    band = liquid & (dist > inset[0]) & (dist < inset[1]) & (toward > 0.35)
    return band & (_noise(f, 70.0, seed + 9) > -0.35)


def _cel_shade(sim, seed, band=1.8, off=8.0, style="core"):
    """The core: the body pulled in by `band` and shifted down-right by `off` (a wide light rim on the lit side, a
    narrow one on the other); pieces too thin for it stay light. Highlights go to the vector shine layer."""
    def shade(f, liquid, dark, shine):
        z = np.zeros_like(liquid)
        if not liquid.any():
            return z, z
        if style == "strokes":
            core = _shadow_strokes(liquid, f, seed)
        else:
            # the shadow: a crescent along the lower-right side — the part the body does not cover when it is moved
            # up and to the left — kept a little off the edge so a thin light line stays round it
            moved = _shift(liquid, -off, -off * 1.1)
            dsm = cv2.GaussianBlur(_dist(liquid), (0, 0), 1.2)
            core = liquid & ~moved & (dsm > band)
        rng = np.random.default_rng(seed * 7919 + f // 2)
        sim.shine_polys[f] = _highlights(liquid, rng)
        return core, z
    return shade


def _finish(s, seed, frame, style="core"):
    s.raster = frame
    s.shade = _cel_shade(s, seed, style=style)
    return s


SAT = ("#28b4f8", "#2384c4", "#ffffff", "#1d7ec2")      # the saturated blue of the cloud


def _title(t, W, H, text, ops, colour="#ffffff", below=False, size=150):
    """This pack's title: heavy italic white with a thin dark outline, no shadow. ops = opacity keys."""
    from scene import centered, fill, keys, stroke, text_style
    from water_g import _track
    tr = _track(t, below, "Título")
    style = text_style("Montserrat", size, [fill(colour), stroke(3.0, "#0b2236")], weight=800, italic=True, line=1.0)
    clip = t.text(tr, text, 0.0, t.duration, centered(W * 0.49, H * 0.49, W * 0.8, size * 2.4), style, label="Título")
    clip["opacity"] = keys(ops)
    return clip


# ------------------------------------------------------------------------------------------- M1: pinwheel
def m01_remolino(rng):
    """A thin S-shaped streak lashes in on the diagonal, bunches up into nested wavy bands, which open into two thick
    hooks (an S, each hook with a band nested inside it) that spin fast about a little vortex, drops thrown round
    them; it bursts into curly fragments that are drawn back onto the diagonal as a thin line, which thins to dashes
    and is gone. Drawn on ones, like the original (hd-m1.png, hd-m1b.png)."""
    s = _sim(23)
    s.ones_until = 23
    C = np.array([330.0, 185.0])
    d = np.array([0.686, -0.728])                 # the diagonal, lower left to upper right
    pn = np.array([0.728, 0.686])                 # across it
    drops = [(rng.uniform(0, 2 * math.pi), rng.uniform(95, 150), rng.uniform(0.7, 1.3)) for _ in range(9)]
    frags = [(rng.uniform(0, 2 * math.pi), rng.uniform(25, 140), rng.uniform(0.6, 1.4), rng.uniform(-1, 1))
             for _ in range(30)]
    dots = [(rng.uniform(-1, 1), rng.uniform(-30, 30), rng.uniform(0.6, 1.3)) for _ in range(22)]

    def streak(v0, v1, L, bend, w, n=40, wob=0.0, ph=0.0):
        pts, ws = [], []
        for q in range(n):
            u = q / (n - 1)
            v = v0 + (v1 - v0) * u
            p = C + d * (v - 0.5) * L + pn * (bend * math.sin(2 * math.pi * v) + wob * math.sin(v * 25 + ph))
            pts.append((p[0], p[1]))
            ws.append(w * math.sin(math.pi * u) ** 0.7 + 0.5)
        return pts, ws

    def arc(cx, cy, r, a0, a1, w0, w1, n=30, squash=1.0, ph=0.0, lump=0.0):
        pts, ws = [], []
        for u in np.linspace(0, 1, n):
            a = a0 + (a1 - a0) * u
            rr = r * (1 + lump * 0.5 * math.sin(3.1 * u * math.pi + ph))
            pts.append((cx + rr * math.cos(a), cy + squash * rr * math.sin(a)))
            ww = (w0 + (w1 - w0) * u) * (1 + lump * math.sin(5.3 * u * math.pi + 2 * ph))
            ws.append(ww * math.sin(math.pi * min(1.0, 0.08 + u)) ** 0.35 + 0.4)
        return pts, ws

    def frame(f):
        sec = f / 30.0
        m = np.zeros((H_, W_), np.uint8)
        balls = []
        if sec < 0.08:
            g = 0.6 + 0.4 * _ease(sec / 0.04)
            _ribbon(*streak(0.5 - 0.5 * g, 0.5 + 0.5 * g, 300, 22, 6), m)
        elif sec < 0.15:
            # bunched up: nested wavy bands in two heaps on the diagonal, the upper one a swoosh opening up-right
            k = (sec - 0.08) / 0.07
            for (c0, sgn) in ((C + np.array([28, -48]), 1), (C + np.array([-24, 46]), -1)):
                for j in range(4):
                    r = 30 + 16 * j + 34 * k
                    a0 = (-2.7 if sgn > 0 else 0.4) + 0.22 * j
                    _ribbon(*arc(c0[0], c0[1], r, a0, a0 + 2.1 + 0.6 * k, 9 - 1.5 * j, 4, squash=0.55, ph=j + f,
                                 lump=0.2), m)
        elif sec < 0.34:
            # the S: two thick hooks, each with a band nested inside, spinning fast about the middle
            k = (sec - 0.15) / 0.19
            sc = 0.9 + 0.4 * _ease(k)
            spin = -2.35 + 19.0 * (sec - 0.15)
            breathe = 0.15 * math.sin(sec * 40)
            for i in range(2):
                th = spin + math.pi * i
                hx, hy = C[0] + 82 * sc * math.cos(th), C[1] + 0.85 * 82 * sc * math.sin(th)
                R = (50 + 8 * breathe) * sc
                ph = f * 0.9 + i * 2
                _ribbon(*arc(hx, hy, R, th - 2.0, th + 1.8, 15 * sc, 23 * sc, squash=0.92, ph=ph, lump=0.22), m)
                cut = np.zeros((H_, W_), np.uint8)
                _ribbon(*arc(hx, hy, R * 1.02, th - 1.1, th + 1.3, 2.2, 3.4, squash=0.92, ph=ph, lump=0.15), cut)
                m &= 1 - cut
                # a fat lobe off the hook's tip, reaching for the corner
                tip = th + 1.8
                _ribbon(*arc(hx, hy, R * 1.15, tip - 0.3, tip + 0.6 + 0.3 * breathe, 18 * sc, 11 * sc, n=14,
                             ph=ph, lump=0.25), m)
            # the middle: fat curled blobs swirling round a small hole
            for q in range(7):
                a0 = spin * 1.4 + q * 0.9
                rr = (16 + 6 * q) * sc
                _ribbon(*arc(C[0], C[1], rr, a0, a0 + 0.9 + 0.15 * (q % 3), (3.5 + 0.7 * q) * sc, (2 + 0.4 * q) * sc,
                             n=12, ph=q + f, lump=0.3), m)
            hole = np.zeros((H_, W_), np.uint8)
            cv2.circle(hole, (int(C[0]), int(C[1])), int(8 * sc), 1, -1)
            m &= 1 - hole
            for (a, r, sz) in drops:
                balls.append((C[0] + r * sc * math.cos(a + 0.3 * spin), C[1] + 0.85 * r * sc * math.sin(a + 0.3 * spin),
                              10 * sz * sc, 1.4, 0.85, a + 0.3 * spin + 1.5))
        elif sec < 0.5:
            # the burst: curly fragments thrown out, then drawn in toward the diagonal
            k = (sec - 0.34) / 0.16
            for (a, r, sz, cw) in frags:
                rr = r * (1.1 + 0.35 * k)
                aa = a + 0.9 * k * np.sign(cw)                     # still turning as they fly
                x, y = C[0] + rr * math.cos(aa), C[1] + 0.85 * rr * math.sin(aa)
                along = (x - C[0]) * d[0] + (y - C[1]) * d[1]
                x += -(x - C[0] - along * d[0]) * 0.65 * k ** 2   # drawn in toward the diagonal
                y += -(y - C[1] - along * d[1]) * 0.65 * k ** 2
                L = (13 + 16 * sz) * (1 - 0.3 * k)
                a0 = aa + cw + 3.0 * k * np.sign(cw)
                _ribbon(*arc(x, y, L, a0, a0 + (1.2 + 0.8 * k) * np.sign(cw), 10.0 * sz * (1 - 0.5 * k), 3.5 * (1 - 0.5 * k),
                             n=10, ph=a + f, lump=0.3), m)
        if sec >= 0.46:
            k = (sec - 0.46) / 0.28
            if k < 1:
                for (v0, v1) in ((0.0, 0.3), (0.36, 0.62), (0.68, 1.0)):
                    pts, ws = streak(v0, v1, 340, 10 * (1 - k), 6.5 * (1 - k) ** 1.2 + 0.2, n=24, wob=4 * (1 - k),
                                     ph=sec * 9)
                    if k > 0.55:
                        for j0 in range(0, 24, 7):
                            _ribbon(pts[j0:j0 + 4], ws[j0:j0 + 4], m)
                    else:
                        _ribbon(pts, ws, m)
                if k < 0.5:
                    for end, sg in ((C - d * 165, -1), (C + d * 165, 1)):
                        _ribbon(*arc(end[0], end[1], 16, -0.8 + (0 if sg > 0 else math.pi), 1.2 + (0 if sg > 0 else math.pi),
                                     7 * (1 - 2 * k), 3, n=10, ph=f), m)
                for (v, off, sz) in dots:
                    p = C + d * v * 150 + pn * off
                    balls.append((p[0], p[1], 2.4 * sz * (1 - k) + 0.3))
        out = m.astype(bool)
        if balls:
            out |= _meta(balls)
        return out, np.zeros((H_, W_), bool)
    return _finish(s, 1, frame)


# ------------------------------------------------------------------------------------------- M2: holey cloud
def m02_nube(rng):
    """A drop pops into a puffy cloud of water that swells; holes open in it and grow until only a thick lumpy rim is
    left; the rim splits into pieces that drift outward, thin to dashes and specks, and are gone (hd-m2.png)."""
    s = _sim(17, SAT)
    cx, cy = 330, 186
    harm = [(k, rng.uniform(0.035, 0.07) * (5 / k) ** 0.6, rng.uniform(0, 6.28)) for k in (2, 3, 4, 5, 6, 7)]
    holes = [(-0.32, -0.05, 1.0), (0.22, -0.28, 1.1), (0.05, 0.3, 0.9)]
    cuts = [(2 * math.pi * k / 14 + rng.uniform(-0.12, 0.12), rng.uniform(0.75, 1.5), rng.uniform(0.6, 1.35),
             rng.uniform(-0.06, 0.06)) for k in range(14)]

    def blob(R, f, scale=1.0, ph=0.0):
        """A lumpy round outline: the radius wobbles with a few bumps of different sizes (no metaballs: they melt
        into a plain disc)."""
        pts = []
        for th in np.linspace(0, 2 * math.pi, 120, endpoint=False):
            rr = 1.0 + sum(amp * math.sin(k * th + p0 + ph + 0.15 * (f // 2)) for (k, amp, p0) in harm)
            pts.append((cx + R * scale * rr * math.cos(th), cy + 0.86 * R * scale * rr * math.sin(th)))
        m = np.zeros((H_, W_), np.uint8)
        cv2.fillPoly(m, [np.round(np.array(pts) * 8).astype(np.int32)], 1, shift=3)
        return m.astype(bool)

    def frame(f):
        sec = f / 30.0
        if sec < 0.06:
            return np.zeros((H_, W_), bool), np.zeros((H_, W_), bool)
        g = _ease((sec - 0.06) / 0.14)
        R = 32 + 96 * g + 22 * _ease((sec - 0.2) / 0.28)
        m = blob(R, f)
        op = _ease((sec - 0.1) / 0.18)                       # the holes open
        if op > 0:
            hole = np.zeros((H_, W_), np.uint8)
            for (dx, dy, sz) in holes:
                rx = R * sz * (0.14 + 0.42 * op)
                cv2.ellipse(hole, (int(cx + dx * R), int(cy + dy * R)), (int(rx), int(0.75 * rx)), 15, 0, 360, 1, -1)
            hole = cv2.dilate(hole, np.ones((3, 3), np.uint8)) if op > 0.7 else hole
            if op > 0.85:                                     # by now the holes have run together: a rim is left
                hole |= blob(R, f, 0.78, ph=0.7).astype(np.uint8)
            m &= ~hole.astype(bool)
        brk = _ease((sec - 0.28) / 0.26)
        if brk > 0:
            # the rim comes apart into pieces: tapered strips along the middle of the rim, shrinking as they go
            m = np.zeros((H_, W_), np.uint8)
            for (c, ln, wd, dr) in cuts:
                span = (2 * math.pi / 14) * ln * (0.95 - 0.65 * brk)
                n = 14
                pts, ws = [], []
                for u in np.linspace(0, 1, n):
                    th = c + span * u
                    rr = 1.0 + sum(amp * math.sin(k * th + p0 + 0.15 * (f // 2)) for (k, amp, p0) in harm)
                    rad = R * (0.9 + dr) * rr * (1 + 0.1 * brk)
                    pts.append((cx + rad * math.cos(th), cy + 0.86 * rad * math.sin(th)))
                    ws.append(R * 0.07 * wd * (1 - 0.7 * brk) * math.sin(math.pi * u) ** 0.45 + 0.3)
                _ribbon(pts, ws, m)
            m = m.astype(bool)
        if sec > 0.55:
            m[:] = False
        return _boil(m, f, 102, amp=1.6), np.zeros((H_, W_), bool)
    return _finish(s, 2, frame, style="strokes")


# ------------------------------------------------------------------------------------------- M3: bowl slosh
def m03_taza(rng):
    """Water drops in at the top left as a zigzag of folds, falls down the left side in strands, hits the floor and
    runs right along it in nested bands, climbs the right wall and throws curls off the top, which break into drops
    that fall and are gone (hd-m3.png)."""
    s = _sim(25)
    # the U it runs along: down the left wall, along the floor, up the right wall (arc length in sim px)
    path = [(200, 50 + 250 * v) for v in np.linspace(0, 1, 50)] +            [(200 + 240 * v, 300 + 6 * math.sin(math.pi * v)) for v in np.linspace(0, 1, 48)][1:] +            [(440, 300 - 220 * v) for v in np.linspace(0, 1, 44)][1:]
    P = np.array(path, np.float32)
    seg = np.hypot(*np.diff(P, axis=0).T)
    S = np.concatenate([[0], np.cumsum(seg)])
    drops = [(rng.uniform(380, 450), rng.uniform(40, 90), rng.uniform(0.6, 1.3), rng.uniform(-1, 1)) for _ in range(16)]
    curls = [(rng.uniform(370, 450), rng.uniform(35, 75), rng.uniform(0, 6.28), rng.uniform(0.7, 1.2)) for _ in range(6)]

    def along(s0, s1, off, wob, ph):
        """The path from arc length s0 to s1, pushed `off` px into the U, with a wobble."""
        idx = np.where((S >= s0) & (S <= s1))[0]
        if len(idx) < 3:
            return []
        Q = P[idx]
        T = np.gradient(Q, axis=0)
        T /= np.maximum(1e-6, np.hypot(T[:, 0], T[:, 1]))[:, None]
        N = np.stack([T[:, 1], -T[:, 0]], 1)        # pointing into the U (left wall: right, floor: up)
        k = np.arange(len(Q))
        return [tuple(q + n * (off + wob * math.sin(j * 0.45 + ph))) for j, (q, n) in zip(k, zip(Q, N))]

    def frame(f):
        sec = f / 30.0
        m = np.zeros((H_, W_), np.uint8)
        if 0.08 <= sec < 0.22:
            k = (sec - 0.08) / 0.14
            nk = 1 + int(3 * min(1.0, k * 1.6))
            for j in range(nk):
                y0 = 45 + 22 * j + 10 * k
                pts = [(200 + 8 * j + 85 * (1 - abs(((u * 2.4) % 2) - 1)) * (0.6 + 0.4 * k),
                        y0 + 75 * u * (0.3 + 0.7 * k)) for u in np.linspace(0, 1, 36)]
                _ribbon(pts, [6.0 * math.sin(math.pi * u) ** 0.4 + 1.0 for u in np.linspace(0, 1, 36)], m)
        if 0.22 <= sec < 0.6:
            k = sec - 0.22
            head = min(S[-1], 250 + 2300 * k)
            tail = max(0.0, -60 + 1700 * max(0.0, k - 0.06))
            for j, (off, w) in enumerate(((6, 4.8), (19, 4.2), (32, 3.6), (45, 2.8))):
                h_j = head - 40 * j
                t_j = tail + 30 * j
                if h_j - t_j < 20:
                    continue
                pts = along(t_j, h_j, off, 1.6, j * 1.3)
                if len(pts) > 2:
                    n = len(pts)
                    _ribbon(pts, [w * math.sin(math.pi * (q / (n - 1))) ** 0.35 + 0.6 for q in range(n)], m)
            if sec > 0.47:
                # the wall of water tears: cut it into pieces
                tear = _noise(f, 22.0, 33) > -0.8 + 2.6 * (sec - 0.47)
                m &= tear.astype(np.uint8)
        if 0.4 <= sec < 0.62:
            k = (sec - 0.4) / 0.22
            for j, (off, w) in enumerate(((6, 5.5), (19, 4.5), (32, 3.5))):
                cx_, cy_ = 440 - off - 22, 85 - 12 * k
                a0 = -0.2
                pts = [(cx_ + (24 - 4 * j) * math.cos(a0 - 3.4 * u * (0.4 + 0.6 * k)),
                        cy_ - 10 * j * 0 + (20 - 3 * j) * math.sin(a0 - 3.4 * u * (0.4 + 0.6 * k))) for u in np.linspace(0, 1, 18)]
                ws = [w * (1 - 0.5 * u) * (1 - 0.6 * max(0.0, k - 0.6) / 0.4) + 0.4 for u in np.linspace(0, 1, 18)]
                _ribbon(pts, ws, m)
        if sec >= 0.55:
            k = (sec - 0.55) / 0.27
            if k < 1:
                for (x, y, a, sz) in curls:
                    pts = [(x + 14 * sz * math.cos(a + 3.5 * u), y - 30 * k + 10 * sz * math.sin(a + 3.5 * u))
                           for u in np.linspace(0, 1, 16)]
                    _ribbon(pts, [3.2 * sz * (1 - k) * math.sin(math.pi * u) ** 0.5 + 0.4 for u in np.linspace(0, 1, 16)], m)
                balls = [(x + 20 * dx * k, y - 40 * k + 230 * k * k * sz, 3.0 * sz * (1 - k) + 0.5, 1.0, 1.8, math.pi / 2)
                         for (x, y, sz, dx) in drops]
                m |= _meta(balls).astype(np.uint8)
        if sec > 0.8:
            m[:] = 0
        return _boil(m.astype(bool), f, 103, amp=1.2), np.zeros((H_, W_), bool)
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


# ------------------------------------------------------------------------------------------- M6: flat ring
def m06_anillo(rng):
    """A thin flat ring of water flashes open across the middle (a ripple seen from the side), widens fast, then
    snaps into short arcs that are gone."""
    s = _sim(10)
    cx, cy = 318, 170
    cuts = sorted(rng.uniform(0, 2 * math.pi, 7))

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.12)
        brk = _ease((sec - 0.17) / 0.12)
        rx = 120 + 145 * g
        ry = 0.075 * rx
        th = 5.5 - 2.5 * g
        m = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(m, (int(cx), int(cy)), (int(rx), int(ry)), 0, 0, 360, 1, max(1, int(th)))
        m = m.astype(bool)
        if brk > 0:
            keep = np.zeros((H_, W_), np.uint8)
            for i, c in enumerate(cuts):
                span = math.degrees(0.5 * (1 - brk) + 0.05)
                a = math.degrees(c)
                cv2.ellipse(keep, (int(cx), int(cy + 6 * brk)), (int(rx + 10 * brk), int(ry + 6)), 0, a, a + span, 1, 12)
            m &= keep.astype(bool)
        if sec > 0.3:
            m[:] = False
        white = m & (np.roll(m, 2, 0) == False)
        return _boil(m, f, 106, amp=1.2), white
    return _finish(s, 6, frame)


# ------------------------------------------------------------------------------------------- M7: dripping dome
def m07_cupula(rng):
    """A dome of water drops in from the top like a jellyfish, swells, its rim starts to drip, the drips stretch down
    and the whole dome melts into streaks that fall apart as rain and fade."""
    s = _sim(42)
    cx = 318
    drips = [(rng.uniform(-1, 1), rng.uniform(0.7, 1.3), rng.uniform(0.0, 0.15)) for _ in range(13)]
    rain = [(rng.uniform(-1.05, 1.05), rng.uniform(-0.6, 1.0), rng.uniform(0.6, 1.4), rng.uniform(0.6, 1.3))
            for _ in range(70)]
    holes = [(rng.uniform(-0.6, 0.6), rng.uniform(-0.5, 0.4), rng.uniform(0.5, 1.1)) for _ in range(6)]

    colx = [(rng.uniform(-1, 1), rng.uniform(0.5, 1.0)) for _ in range(16)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.4)
        R = 88
        cy = -60 + 175 * g             # the ball slides down out of a line at the top
        top_cut = 38
        melt = _ease((sec - 0.5) / 0.4)
        fall = max(0.0, sec - 0.68)
        balls = []
        m = np.zeros((H_, W_), np.uint8)
        white = np.zeros((H_, W_), np.uint8)
        if melt < 1:
            cv2.ellipse(m, (cx, int(cy)), (int(R), int(R * 0.9)), 0, 0, 360, 1, -1)
            # white: a band across the top and veins that sag across the ball
            cv2.ellipse(white, (cx, int(cy)), (int(R - 3), int(R * 0.9 - 3)), 0, 200, 340, 1, 9)
            for k in range(3):
                yy = cy - 30 + 32 * k
                pts = [(cx - R + 2 * R * v, yy + 14 * math.sin(v * 7 + k * 2 + sec * 4) + 10 * v * (1 - v))
                       for v in np.linspace(0.05, 0.95, 18)]
                cv2.polylines(white, [np.array(pts, np.int32)], False, 1, 4)
            for (dx, dy, sz) in holes:
                if sec > 0.2:
                    cv2.ellipse(m, (int(cx + dx * R), int(cy + dy * R)), (int(10 * sz * (0.5 + 1.6 * melt)),
                                int(7 * sz * (0.7 + 3 * melt))), 0, 0, 360, 0, -1)
            for (u, ln, t0) in drips:
                k = _ease((sec - 0.22 - t0) / 0.4)
                if k <= 0:
                    continue
                x = cx + u * R * 0.9
                y = cy + math.sqrt(max(0.0, 1 - u * u)) * R * 0.8
                L = 80 * ln * k
                for q in range(10):
                    v = q / 9
                    balls.append((x + 2 * math.sin(v * 5 + u * 9), y + L * v, (7 - 3 * v) * (1 - 0.5 * melt) + 1))
            if melt > 0:
                # the ball melts into ragged hanging strands that thin out from the top down
                keep = np.zeros((H_, W_), np.uint8)
                for (u, w) in colx:
                    x = int(cx + u * R)
                    y0 = int(cy - R * 0.9 + 1.8 * R * melt * (0.6 + 0.4 * w))
                    cv2.line(keep, (x, y0), (x + int(6 * u), int(cy + R + 60 * melt)), 1, max(1, int(9 * w * (1 - melt)) + 2))
                m &= keep
                white &= keep
        m[:top_cut] = 0
        white[:top_cut] = 0
        mm = m.astype(bool) | _meta(balls)
        if fall > 0:
            d = []
            for (u, v0, sp, sz) in rain:
                y = cy + v0 * 90 + 220 * sp * fall + 220 * fall * fall
                op = 1 - fall / 0.7
                if op > 0:
                    d.append((cx + u * 95 * (1 + 0.4 * fall), y, 3.2 * sz * op + 0.6, 1.0, 2.4, math.pi / 2))
            mm |= _meta(d)
        if sec > 1.38:
            mm[:] = False
        mm = _boil(mm, f, 107, amp=1.6)
        return mm, white.astype(bool) & mm
    return _finish(s, 7, frame)
# ------------------------------------------------------------------------------------------- M8: thrown V
def m08_uve(rng):
    """Two little drops are tossed up from below, meet in the middle and burst into a V of two long streaks that fly
    up and out, which crumble into specks drifting up and fading."""
    s = _sim(34)
    specks = [(side, rng.uniform(0.2, 1.0), rng.uniform(-14, 14), rng.uniform(0.6, 1.3))
              for side in (-1, 1) for _ in range(10)]

    def frame(f):
        sec = f / 30.0
        balls = []
        if sec < 0.4:
            k = _ease(sec / 0.4)
            for side, x0 in ((-1, 285), (1, 365)):
                x = x0 + (327 - x0) * k
                y = 330 - 88 * k
                balls.append((x, y, 2.2 + 0.8 * k, 1.0, 2.0, -math.pi / 2 + 0.4 * side))
        elif sec < 0.62:
            u = _ease((sec - 0.4) / 0.2)
            for side in (-1, 1):
                L = 25 + 55 * u
                hx, hy = 327 + side * (5 + 120 * u), 242 - 80 * u
                for q in range(14):
                    v = q / 13
                    balls.append((hx - side * L * v * 0.82, hy + L * v * 0.57, (3.4 * (1 - v) + 1.2)))
        if sec > 0.55:
            k = (sec - 0.55) / 0.55
            for (side, v, dy, sz) in specks:
                x = 327 + side * (130 + 150 * v * k + 40 * v)
                y = 160 - 150 * k * (0.5 + v) + dy
                if k < 1:
                    balls.append((x, y, 2.0 * sz * (1 - k) + 0.6))
        m = _meta(balls)
        return _boil(m, f, 108, amp=1.0), np.zeros((H_, W_), bool)
    return _finish(s, 8, frame)


# ------------------------------------------------------------------------------------------- M9: falling drop
def m09_gota(rng):
    """A drop forms at the top, swells, lets go and falls, stretching into a long streak; it hits the floor in a
    little crown and lies there as a flat puddle that shrinks away."""
    s = _sim(24)
    x = 310

    def frame(f):
        sec = f / 30.0
        balls = []
        if sec < 0.17:
            k = _ease(sec / 0.17)
            balls.append((x, 56, 4 + 10 * k))
            if k > 0.6:
                balls.append((x + 2, 56 + 20 * (k - 0.6) / 0.4, 7))
        elif sec < 0.45:
            k = (sec - 0.17) / 0.28
            y = 70 + 230 * k * k
            L = 30 + 80 * math.sin(math.pi * min(1.0, k * 1.1))
            w = 9 - 4 * k
            for q in range(12):
                v = q / 11
                balls.append((x + 1.5 * math.sin(v * 5), y - L * v, w * (1 - 0.6 * v) + 1))
        elif sec < 0.55:
            k = (sec - 0.45) / 0.1
            balls.append((x, 312, 6 * (1 - 0.4 * k)))
            for side in (-1, 1):
                for q in range(4):
                    v = q / 3
                    balls.append((x + side * (6 + 10 * v) * (0.5 + k), 312 - 14 * v * math.sin(math.pi * (0.3 + 0.7 * k)),
                                  2.5 * (1 - v) + 1))
        else:
            k = (sec - 0.55) / 0.25
            if k < 1:
                for q in range(5):
                    v = q / 4 - 0.5
                    balls.append((x + 4 + 26 * v * (1 - 0.6 * k), 313, 3.6 * (1 - k) + 0.6, 2.0, 0.8, 0.0))
        m = _meta(balls)
        return _boil(m, f, 109, amp=1.0), np.zeros((H_, W_), bool)
    return _finish(s, 9, frame)


# ------------------------------------------------------------------------------------------- M10: white curl
def m10_rizo(rng):
    """A white flick on the left curls into a hook, throws itself right as a curling wave, which rolls into a ring;
    the ring winds tighter and comes apart in dashes flung out to the right that fade."""
    s = _sim(30, WHITE)
    specks = [(rng.uniform(0, 1), rng.uniform(-30, 30), rng.uniform(0.6, 1.3)) for _ in range(14)]

    def ring(cx, cy, r, a0, span, w, n=36):
        out = []
        for q in range(n):
            v = q / (n - 1)
            a = a0 + span * v
            rr = r * (1 - 0.25 * v)
            out.append((cx + rr * math.cos(a), cy + rr * math.sin(a), w * (0.4 + 0.6 * math.sin(math.pi * v)) + 1))
        return out

    def frame(f):
        sec = f / 30.0
        balls = []
        if sec < 0.1:
            k = sec / 0.1
            balls += ring(150, 230, 40, math.radians(110), math.radians(60 + 60 * k), 4)
        elif sec < 0.3:
            k = (sec - 0.1) / 0.2
            cx = 150 + 50 * k
            balls += ring(cx, 165 + 15 * k, 70, math.radians(-80 + 120 * k), math.radians(200 + 60 * k), 9)
        elif sec < 0.4:
            k = (sec - 0.3) / 0.1
            # the wave: a fat crest thrown up and right, a trail of drops behind on the left
            for q in range(30):
                v = q / 29
                x = 240 + 220 * v
                y = 230 - 120 * math.sin(math.pi * v * 0.9) * (0.7 + 0.3 * k) + 30 * v * v
                balls.append((x + 30 * k, y, 10 * math.sin(math.pi * v) + 3))
            for q in range(6):
                balls.append((80 + 30 * q, 240 + 6 * math.sin(q * 2), 4))
        elif sec < 0.62:
            k = (sec - 0.4) / 0.22
            balls += ring(405 - 10 * k, 185 + 15 * k, 80 * (1 - 0.35 * k), math.radians(-60 + 300 * k),
                          math.radians(300 - 40 * k), 10 * (1 - 0.3 * k))
        if 0.55 < sec < 0.98:
            k = (sec - 0.55) / 0.43
            for (v, dy, sz) in specks:
                balls.append((390 + 200 * v * k + 40 * v, 150 + dy - 80 * k * v, 5 * sz * (1 - k) + 0.7,
                              2.2, 0.8, -0.3))
        m = _meta(balls)
        return _boil(m, f, 110, amp=1.4), np.zeros((H_, W_), bool)
    return _finish(s, 10, frame)


# ------------------------------------------------------------------------------------------- M11: thin arc
def m11_arco_fino(rng):
    """A thin white line draws itself clockwise round a big oval — over the top, down the right side, along the
    bottom — and breaks into short dashes there that are gone."""
    s = _sim(20, WHITE)
    cx, cy, rx, ry = 340, 195, 135, 118

    def frame(f):
        sec = f / 30.0
        balls = []
        head = math.radians(-150 + 260 * _ease(sec / 0.45))
        tail = math.radians(-160 + 260 * _ease((sec - 0.12) / 0.45))
        brk = _ease((sec - 0.45) / 0.15)
        n = 40
        for q in range(n):
            v = q / (n - 1)
            a = tail + (head - tail) * v
            if brk > 0 and (q // 4) % 2 == 1:
                continue
            w = (2.6 * math.sin(math.pi * v) + 0.8) * (1 - brk)
            balls.append((cx + rx * math.cos(a), cy + ry * math.sin(a), w))
        m = _meta(balls)
        if sec > 0.62:
            m[:] = False
        return _boil(m, f, 111, amp=0.8), np.zeros((H_, W_), bool)
    return _finish(s, 11, frame)


# ------------------------------------------------------------------------------------------- M12: gradient wipe
def m12_barrido(rng):
    """A transition: a sheet of liquid (cyan at the top right to blue at the bottom left) pours in from the top-right
    corner with a curved edge and floods the screen; then a notch cuts in from the right, opening like an arrowhead,
    and the sheet withdraws to the left corners and is gone."""
    from scene import gradient
    s = _sim(46)
    s.body_paint = gradient([(0, "#3a62c6"), (1, "#2ff6ec")], angle=-35)
    s.rim_w = 0.0
    big = np.zeros((H_, W_), np.uint8)

    def frame(f):
        sec = f / 30.0
        m = np.zeros((H_, W_), np.uint8)
        if sec < 0.75:
            u = min(1.0, sec / 0.62)
            k = 1 - (1 - u) ** 2
            # a tongue of liquid pours from the top-right corner down the diagonal, a second lobe fills behind it
            r = 1150 * k
            cv2.ellipse(m, (700, -60), (int(r), int(0.42 * r)), 152, 0, 360, 1, -1)
            r2 = 900 * _ease((sec - 0.08) / 0.6)
            cv2.ellipse(m, (720, 100), (int(r2), int(0.7 * r2)), 160, 0, 360, 1, -1)
        else:
            k = _ease((sec - 0.78) / 0.68)
            r1 = 900 * (1 - k)
            r2 = 760 * (1 - _ease((sec - 0.8) / 0.62))
            if r1 > 1:
                cv2.ellipse(m, (int(-220 + 40 * k), -330), (int(r1), int(r1 * 0.95)), 0, 0, 360, 1, -1)
            if r2 > 1:
                cv2.ellipse(m, (-260, 690), (int(r2), int(r2 * 0.95)), 0, 0, 360, 1, -1)
        return m.astype(bool), np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        z = np.zeros_like(liquid)
        return z, z
    s.raster = frame
    s.shade = shade
    return s


# ------------------------------------------------------------------------------------------- M13: title crash
def m13_titulo_choque(rng):
    """Two blobs of water shoot in from both sides like comets, crash in the middle into a splash that throws a
    plume up and whips out sideways; the title pops out of the crash and the water crumbles away round it."""
    s = _sim(40)
    cx, cy = 314, 176
    bits = [(rng.uniform(-1, 1), rng.uniform(-1, 1), rng.uniform(0.6, 1.3)) for _ in range(40)]

    def comet(side, k):
        out = []
        x0 = 110 if side < 0 else 516
        hx = x0 + (cx - 28 * side * (1 - k) - x0) * k
        out.append((hx, cy, 22 + 10 * k, 1.5, 0.9, 0.0))
        L = 60 + 200 * k
        for lane, dy in ((0, 0), (1, -9), (2, 9)):
            for q in range(14):
                v = q / 13
                out.append((hx + side * L * v * (1.0 - 0.15 * lane), cy + dy * v * 1.5 + 3 * math.sin(v * 7 + lane),
                            (12 - 3 * lane) * (1 - v) + 1.5))
        return out

    def frame(f):
        sec = f / 30.0
        balls = []
        if sec < 0.12:
            k = _ease(sec / 0.12)
            balls += comet(-1, k) + comet(1, k)
        elif sec < 0.32:
            u = _ease((sec - 0.12) / 0.15)
            # the crash: a body in the middle, a plume up, curls down, whips out to the sides
            balls.append((cx, cy, 20 * (1 - 0.6 * u)))
            for q in range(14):
                v = q / 13
                balls.append((cx + 8 * math.sin(v * 7 + u * 3), cy - 85 * u * v, 9 * (1 - 0.5 * v) + 2))
            balls.append((cx, cy - 85 * u, 10))
            for side in (-1, 1):
                for q in range(16):
                    v = q / 15
                    a = math.pi / 2 - side * (0.3 + 2.0 * v * u)
                    balls.append((cx + side * 15 + 30 * u * v * side + 25 * math.cos(a) * v,
                                  cy + 10 + 75 * u * v * math.sin(math.pi * 0.6 * v), 6 * (1 - v) + 1.5))
                for lane, dy in ((0, -18), (1, 22), (2, -40)):
                    for q in range(16):
                        v = q / 15
                        balls.append((cx + side * (40 + (120 + 100 * u) * v), cy + dy + 6 * math.sin(v * 9 + lane),
                                      (4.5 - lane) * (1 - v) + 1.2))
        if sec > 0.25:
            k = (sec - 0.25) / 0.25
            for (dx, dy, sz) in bits:
                if k < 1:
                    balls.append((cx + dx * 180 * (0.5 + 0.5 * k), cy + dy * 90 * (0.5 + 0.4 * k), 3.2 * sz * (1 - k) + 0.6,
                                  1.8, 0.7, math.atan2(dy, dx * 2)))
        m = _meta(balls)
        if sec > 0.5:
            m[:] = False
        return _boil(m, f, 113, amp=1.4), np.zeros((H_, W_), bool)

    def deco(t, tr, W, H, dur):
        _title(t, W, H, "CHECK OUT\nOUR PORTFOLIO", [(0, 0.0, "hold"), (0.16, 1.0, "hold")])
    s.decorate = deco
    return _finish(s, 13, frame)


# ------------------------------------------------------------------------------------------- M14: splash recolour
def m14_estallido(rng):
    """A white blob with a blue skin swells over the title, bursts open into blue curls and white swirls flung out to
    the edges and fades — and the title it hit has changed colour (white to yellow)."""
    s = _sim(22, ("#1f88c6", "#17689a", "#ffffff", "#1f88c6"))
    cx, cy = 300, 179
    lobes = [(2 * math.pi * k / 10 + rng.uniform(-0.15, 0.15), rng.uniform(0.85, 1.15)) for k in range(10)]
    curls = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.8, 1.3)) for _ in range(14)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.15)
        brk = _ease((sec - 0.17) / 0.28)
        m = np.zeros((H_, W_), bool)
        white = np.zeros((H_, W_), bool)
        if brk < 1:
            R = 15 + 105 * g + 70 * brk
            outer = _meta([(cx + 0.8 * R * r * math.cos(a), cy + 0.72 * R * r * math.sin(a), 0.3 * R) for (a, r) in lobes] +
                          [(cx, cy, 0.5 * R)])
            inner = _meta([(cx + 0.35 * R * r * math.cos(a + 0.5), cy + 0.3 * R * r * math.sin(a + 0.5), 0.24 * R)
                           for (a, r) in lobes[::2]])
            if brk > 0:
                # bursting: the skin tears into curls, the white into swirls, both thinning as they fly
                tear = _noise(f, 30.0, 14) > -0.9 + 1.6 * brk
                hollow = _meta([(cx, cy, (0.3 + 0.5 * brk) * R)])
                outer &= tear & ~hollow
                inner &= _noise(f, 14.0, 15) > -0.4 + 1.4 * brk
            m = outer | inner
            white = inner if g > 0.3 else m
        if brk > 0:
            for (a, sz) in curls:
                r = 160 + 160 * brk * sz
                if brk < 1:
                    m |= _meta([(cx + r * math.cos(a), cy + 0.8 * r * math.sin(a), 6 * sz * (1 - brk) + 0.8, 2.0, 0.7, a + 1.3)])
        m = _boil(m, f, 114, amp=1.8)
        return m, white & m

    def deco(t, tr, W, H, dur):
        _title(t, W, H, "CHECK OUT\nOUR PORTFOLIO", [(0, 1.0, "hold"), (0.2, 0.0, "hold")], below=True)
        _title(t, W, H, "CHECK OUT\nOUR PORTFOLIO", [(0, 0.0, "hold"), (0.2, 1.0, "hold")], "#ffe600", below=True)
    s.decorate = deco
    return _finish(s, 14, frame)
# =========================================================================== over the footage (7-24 s of the video)
PINK = ("#ff5ad0", "#d02fa6", "#ffffff", "#ffd2f2")
PINK_GLOW = ("#ff3fbf", 34, 0.75)
YELLOW = ("#ffe81f", "#e0b400", "#ffffff", "#fff3a0")


def _glow_sim(frames, palette, glow):
    s = _sim(frames, palette)
    s.glow = glow
    return s


# ------------------------------------------------------------------------------------------- V1: ground fans
def v01_abanicos(rng):
    """Two fans of glowing liquid burst out of the floor on both sides, their streaks curling at the tips, and crumble
    into specks."""
    s = _glow_sim(14, PINK, PINK_GLOW)
    rays = [(math.radians(a + rng.uniform(-6, 6)), rng.uniform(0.75, 1.2)) for a in range(165, 240, 11)]
    specks = [(rng.uniform(0, 1), rng.uniform(-1, 1)) for _ in range(24)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.12)
        brk = _ease((sec - 0.18) / 0.22)
        balls, lines = [], []
        for side in (-1, 1):
            ox, oy = 320 + side * 95, 318
            if brk < 1:
                for (a, ln) in rays:
                    L = 140 * ln * g
                    pts = []
                    for q in range(14):
                        v = q / 13
                        bend = 0.9 * v * v * g
                        aa = a + bend
                        x = ox - side * math.cos(aa) * L * v
                        y = oy + math.sin(aa) * L * v * 0.8
                        balls.append((x, y, (8 * (1 - v) + 2) * (1 - brk)))
                        pts.append((x, y))
                    lines.append(pts[2:10])
            if brk > 0:
                for (u, d) in specks:
                    x = ox - side * (40 + 150 * u * (0.6 + brk))
                    y = oy - 60 * u * (0.5 + brk) + 20 * d
                    balls.append((x, y, 3.0 * (1 - brk) + 0.6))
        m = _meta(balls)
        m = _boil(m, f, 201, amp=1.4)
        return m, _streaks(lines, 1.2) & m
    return _finish(s, 21, frame)


# ------------------------------------------------------------------------------------------- V2: ring transition
def v02_anillos(rng):
    """A transition: wobbly rings of liquid sweep in from the edges and close over the picture, then open again from
    the middle like ripples running out, showing the next shot."""
    s = _sim(20, ("#e6f53b", "#b9c81e", "#ffffff", "#ff7ad9"))
    s.rim_w = 1.6
    s.foam_palette = ("#ffffff", "#ff7ad9")
    cx, cy = 320, 180
    d0 = np.hypot(_XS - cx, (_YS - cy) / 0.75)

    def frame(f):
        sec = f / 30.0
        d = d0 + 14 * _noise(f, 40.0, 31) + 10 * np.sin(np.arctan2(_YS - cy, _XS - cx) * 5 + sec * 6)
        close = 800 * (1 - _ease(sec / 0.2))
        hole = 820 * _ease((sec - 0.24) / 0.4)
        liquid = (d > close) & (d > hole) if sec > 0.24 else (d > close)
        band = np.sin(d / 9.0 + sec * 30) > 0.35
        return liquid, liquid & band
    s.raster = frame
    s.shade = lambda f, l, d, sh: (np.zeros_like(l), np.zeros_like(l))
    return s


# ------------------------------------------------------------------------------------------- V3: dripping title
def v03_titulo_gotea(rng):
    """A title made of paint: blobs splash onto the letters, the letters are left wet and drips run down from their
    bottoms, swelling at the tips, and hang there."""
    s = _sim(60, YELLOW)
    lines_ = ((135, 70, 570, 52), (228, 95, 545, 40))   # (centre y, x0, x1, half height) of each line in sim px
    drips = [(rng.uniform(x0, x1), cy + hh, rng.uniform(0.4, 1.2), rng.uniform(0, 0.5)) for (cy, x0, x1, hh) in lines_
             for _ in range(18)]
    splats = [(rng.uniform(110, 530), rng.uniform(95, 250), rng.uniform(0.6, 1.4)) for _ in range(22)]

    def frame(f):
        sec = f / 30.0
        balls = []
        if sec < 0.35:
            k = sec / 0.35
            for (x, y, sz) in splats:
                balls.append((x + 10 * math.sin(x), y, 16 * sz * math.sin(math.pi * min(1.0, k * 1.3))))
        for (x, y0, ln, t0) in drips:
            k = _ease((sec - 0.15 - t0) / 1.0)
            if k <= 0:
                continue
            L = 60 * ln * k
            for q in range(9):
                v = q / 8
                balls.append((x + 1.5 * math.sin(v * 4 + sec * 3), y0 - 6 + L * v, 5.0 - 1.8 * v))
            balls.append((x, y0 - 6 + L, 5.5 * k))
        m = _meta(balls)
        return _boil(m, f, 203, amp=1.0), np.zeros((H_, W_), bool)

    def deco(t, tr, W, H, dur):
        from scene import centered, fill, keys, stroke, text_style
        from water_g import _track
        trk = _track(t, True, "Título")
        for txt, cy, size in (("LIQUID", 135, 390), ("ELEMENTS", 228, 290)):
            st = text_style("Montserrat", size, [fill("#ffe81f"), stroke(4.0, "#1a1400")], weight=900, line=1.0)
            c = t.text(trk, txt, 0.0, t.duration, centered(W * 0.5, cy * 3.0, W * 0.9, size * 1.3), st, label=txt)
            c["opacity"] = keys([(0, 0.0, "hold"), (0.12, 1.0, "hold")])
    s.decorate = deco
    return _finish(s, 23, frame)


# ------------------------------------------------------------------------------------------- V4: strand wipe
def v04_hebras(rng):
    """A transition: thick wavy strands of yellow paint rush in slanting from the top-right and pile up until the
    screen is covered; a pink blob swells in the middle, bursts open into a ring, and the ring flies out, wiping the
    paint off the next shot."""
    s = _sim(20, YELLOW)
    s.foam_palette = ("#ff6fd8", "#ffd0f2")
    strands = [(o, rng.uniform(0.85, 1.25), rng.uniform(0, 6)) for o in np.linspace(-420, 760, 22)]
    lobes = [(2 * math.pi * k / 9 + rng.uniform(-0.2, 0.2), rng.uniform(0.85, 1.15)) for k in range(9)]
    dx, dy = -0.5, 0.866          # along each strand (down-left)
    nx, ny = 0.866, 0.5

    def frame(f):
        sec = f / 30.0
        foam = np.zeros((H_, W_), bool)
        if sec < 0.27:
            front = 40 + 900 * (sec / 0.27) ** 0.8       # how far down-left the strands have run, from the corner
            balls = []
            for (o, w, ph) in strands:
                for q in range(80):
                    v = q / 79
                    along = -300 + 900 * v
                    x = 640 + o * nx + along * dx - 420 + 10 * math.sin(v * 9 + ph)
                    y = -40 + o * ny + along * dy
                    # the paint has run as far as `front` from the top-right corner (a ragged front)
                    if (640 - x) * 0.6 + y * 0.8 > front + 60 * math.sin(o * 0.05 + ph):
                        continue
                    balls.append((x, y, 11 * w))
            m = _meta(balls)
        else:
            m = np.ones((H_, W_), bool)
            k = (sec - 0.27) / 0.33
            g = _ease(k / 0.25)
            R = 20 + 75 * g + 700 * _ease((k - 0.3) / 0.7)
            ring = _meta([(300 + R * 0.55 * r * math.cos(a), 180 + R * 0.5 * r * math.sin(a), 0.32 * R) for (a, r) in lobes])
            if k < 0.3:
                ring &= _noise(f, 16.0, 43) > -0.55
            hr = max(0.0, R * 0.62 - 60 * (1 - _ease((k - 0.3) / 0.2)) - 20)
            hole = _meta([(300, 180, hr)]) if k > 0.3 else np.zeros((H_, W_), bool)
            foam = ring & ~hole
            if k > 0.3:
                foam &= _meta([(300, 180, hr * 1.12 + 22)])     # only a pink rim is left round the opening
            m &= ~hole
            if k > 0.35:
                m &= _noise(f, 30.0, 41) > -1.2 + 4.0 * (k - 0.35)
                foam &= m
        return _boil(m, f, 204, amp=1.8), foam
    s = _finish(s, 24, frame)
    s.shade = lambda f, l, d, sh: (np.zeros_like(l), np.zeros_like(l))
    return s


# ------------------------------------------------------------------------------------------- V5: petal transition
def v05_petalos(rng):
    """A transition: petals of liquid — pink fading to yellow, a white one on top — sweep in from the left and cover
    the picture; a dark lens with a white rim opens from the left and pushes them off to the right."""
    from scene import gradient
    s = _sim(22)
    s.body_paint = gradient([(0, "#ff1f8e"), (0.55, "#ff7a3d"), (1, "#ffd400")], angle=0)
    s.rim_w = 0.0
    s.foam_palette = ("#ffffff", "#ffe0ef")

    def lens(m, cx, cy, rx, ry, ang):
        cv2.ellipse(m, (int(cx), int(cy)), (max(1, int(rx)), max(1, int(ry))), ang, 0, 360, 1, -1)

    def frame(f):
        sec = f / 30.0
        m = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        if sec < 0.32:
            u = _ease(sec / 0.3)
            for (cy, ang, lag) in ((90, -22, 0.0), (270, 22, 0.08), (180, 0, 0.15)):
                v = _ease((sec - lag) / 0.25)
                lens(m, -380 + 700 * v, cy, 560 * (0.4 + 0.6 * v), 170 + 120 * v, ang)
            lens(foam, -420 + 560 * u, 180, 360, 70, -8)
        else:
            k = _ease((sec - 0.36) / 0.34)
            m[:] = 1
            rx = 40 + 900 * k
            dark = np.zeros((H_, W_), np.uint8)
            lens(dark, -60 + 200 * k, 180, rx, 0.48 * rx, 0)
            lens(foam, -60 + 200 * k, 180, rx + 14, 0.48 * rx + 12, 0)
            m &= 1 - dark
            foam &= 1 - dark
        return m.astype(bool), foam.astype(bool)
    s.raster = frame
    s.shade = lambda f, l, d, sh: (np.zeros_like(l), np.zeros_like(l))
    return s


# ------------------------------------------------------------------------------------------- V7: poured over
def v07_chorreado(rng):
    """Paint is poured over a round thing (a head, a ball): it lands on top, wraps over the crown, runs down the sides
    in drips that stretch and thin, and dries away."""
    s = _glow_sim(26, YELLOW, ("#ffd21f", 26, 0.6))
    cx, cy, R = 315, 175, 100
    drips = [(rng.uniform(-0.95, 0.95), rng.uniform(0.6, 1.3), rng.uniform(0, 0.12)) for _ in range(16)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.15)
        dry = _ease((sec - 0.55) / 0.3)
        balls = []
        for q in range(30):
            v = q / 29
            a = math.pi + math.pi * v
            if abs(v - 0.5) > 0.5 * g:
                continue
            balls.append((cx + R * math.cos(a), cy + R * math.sin(a) * 0.95 + 6, (11 + 4 * math.sin(v * 13)) * (1 - dry)))
        for (u, ln, t0) in drips:
            k = _ease((sec - 0.1 - t0) / 0.4)
            if k <= 0:
                continue
            x = cx + u * R
            y = cy - math.sqrt(max(0.0, 1 - u * u)) * R * 0.4
            L = 130 * ln * k
            for q in range(10):
                v = q / 9
                balls.append((x + u * 18 * v, y + L * v, (6 - 3 * v) * (1 - dry) + 0.8 * (1 - dry)))
            balls.append((x + u * 18, y + L, 4.5 * (1 - dry)))
        m = _meta(balls)
        if sec > 0.85:
            m[:] = False
        return _boil(m, f, 207, amp=1.3), np.zeros((H_, W_), bool)
    return _finish(s, 27, frame)


# ------------------------------------------------------------------------------------------- V9: drips to title
def v09_titulo_gotas(rng):
    """Glowing drops rain down and splash on a line that flashes across; the big word stands up out of the splash,
    a swirl of liquid sweeps over the top and wraps round the small word, writing it, and breaks into sparks."""
    s = _glow_sim(56, PINK, PINK_GLOW)
    drops = [(x, rng.uniform(0.85, 1.2), rng.uniform(0, 0.08)) for x in np.linspace(70, 570, 10)]
    sparks = [(rng.uniform(150, 500), rng.uniform(60, 300), rng.uniform(0.6, 1.3), rng.uniform(1.4, 1.8))
              for _ in range(14)]

    def frame(f):
        sec = f / 30.0
        balls, lines = [], []
        if sec < 0.32:
            for (x, sp, t0) in drops:
                k = (sec - t0) / 0.24
                if k <= 0:
                    continue
                y = -40 + 185 * min(1.0, k) * sp
                L = 60 * (1 - max(0.0, k - 1) * 3)
                if L > 0:
                    for q in range(8):
                        v = q / 7
                        balls.append((x, y - L * v, 7 * (1 - 0.6 * v) * min(1.0, 1.3 - 0.3 * k)))
        if 0.22 < sec < 0.36:
            k = (sec - 0.22) / 0.14
            lines.append([(30 + 540 * k * v, 144) for v in np.linspace(0, 1, 20)])
            balls += [(30 + 540 * k * v, 144, 2.2) for v in np.linspace(0, 1, 40)]
        if 0.7 < sec < 1.4:
            k = (sec - 0.7) / 0.5
            # the swirl writing the small word: in from the right over the top, round it, off as a tail
            pts = []
            for q in range(40):
                v = q / 39
                a = math.radians(-20 + 400 * min(1.0, k) * v)
                rr = 95 - 20 * v
                pts.append((300 + rr * math.cos(a) * 1.3 * (1 - 0.2 * max(0.0, k - 1)), 112 + rr * 0.45 * math.sin(a)))
            for j, (x, y) in enumerate(pts):
                v = j / 39
                balls.append((x, y, (20 * math.sin(math.pi * v) + 3) * (1 - _ease((k - 0.8) / 0.4))))
            lines.append(pts[6:34])
        if sec > 1.25:
            k = (sec - 1.25) / 0.6
            for (x, y, sz, t) in sparks:
                if k < 1:
                    balls.append((x, y, 2.6 * sz * math.sin(math.pi * k) + 0.4))
        m = _meta(balls)
        if sec > 1.85:
            m[:] = False
        m = _boil(m, f, 209, amp=1.2)
        return m, _streaks(lines, 1.6) & m

    def deco(t, tr, W, H, dur):
        from scene import centered, fill, keys, stroke, glow, text_style
        from water_g import _track
        trk = _track(t, True, "Título")
        st = text_style("Montserrat", 330, [glow("#ff2f86", 26, 0.6), fill("#ff2f79"), stroke(5.0, "#ffffff")],
                        weight=900, italic=True, line=1.0)
        c = t.text(trk, "ELEMENTS", 0.0, t.duration, centered(W * 0.5, 640, W * 1.25, 440), st, label="ELEMENTS")
        c["opacity"] = keys([(0, 0.0, "hold"), (0.36, 1.0, "hold")])
        st2 = text_style("Montserrat", 130, [fill("#ffffff")], weight=800, italic=True, line=1.0)
        c2 = t.text(trk, "LIQUID", 0.0, t.duration, centered(W * 0.47, 340, W * 0.6, 170), st2, label="LIQUID")
        c2["opacity"] = keys([(0, 0.0, "hold"), (0.85, 1.0, "hold")])
    s.decorate = deco
    return _finish(s, 29, frame)


# ------------------------------------------------------------------------------------------- V11: colour flood
def v11_multicolor(rng):
    """A transition: fat swirling blobs of colour (yellow, pink, violet) pour in from the corners and swirl together
    over the whole picture, holes open in them, and they burst apart into flying pieces, showing the next shot."""
    from scene import gradient
    s = _sim(18)
    s.body_paint = gradient([(0, "#ffe51f"), (0.45, "#ff3fc8"), (1, "#5b3df0")], angle=-40)
    s.rim_w = 0.0
    blobs = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.2, 1.1), rng.uniform(0.7, 1.3), rng.choice([-1, 1]))
             for _ in range(34)]
    frags = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.3, 1.0), rng.uniform(0.6, 1.4)) for _ in range(40)]

    def frame(f):
        sec = f / 30.0
        g = _ease(sec / 0.2)
        brk = _ease((sec - 0.26) / 0.25)
        balls = []
        if brk < 1:
            for (a, r, sz, sp) in blobs:
                ang = a + sp * 2.5 * sec
                rr = (r * 380) * (2.2 - 1.2 * g)
                balls.append((320 + rr * math.cos(ang), 180 + 0.7 * rr * math.sin(ang), 70 * sz * (0.5 + 0.5 * g) * (1 - brk)))
        if brk > 0:
            for (a, r, sz) in frags:
                rr = 60 + 420 * r * brk
                balls.append((320 + rr * math.cos(a), 180 + 0.65 * rr * math.sin(a), 14 * sz * (1 - brk) + 1,
                              1.8, 0.7, a + 1.2))
        m = _meta(balls)
        if sec > 0.1:
            m &= _noise(f, 60.0, 51) > -0.55 + 0.9 * brk
        if sec > 0.6:
            m[:] = False
        return _boil(m, f, 211, amp=2.0), np.zeros((H_, W_), bool)
    s.raster = frame
    s.shade = lambda f, l, d, sh: (np.zeros_like(l), np.zeros_like(l))
    return s
for _n, _fn, _es in (("b44_15", v01_abanicos, "Líquido: abanicos del suelo"), ("b44_16", v02_anillos, "Transición: anillos"), ("b44_17", v03_titulo_gotea, "Título: pintura que gotea"), ("b44_18", v04_hebras, "Transición: hebras de pintura"), ("b44_19", v05_petalos, "Transición: pétalos"), ("b44_20", v07_chorreado, "Líquido: chorreado"), ("b44_21", v09_titulo_gotas, "Título: gotas y remolino"), ("b44_22", v11_multicolor, "Transición: multicolor"), ("b44_08", m08_uve, "Líquido: uve lanzada"), ("b44_09", m09_gota, "Líquido: gota que cae"), ("b44_10", m10_rizo, "Líquido: rizo blanco"), ("b44_11", m11_arco_fino, "Líquido: arco fino"), ("b44_12", m12_barrido, "Transición: barrido líquido"), ("b44_13", m13_titulo_choque, "Título: choque de líquido"), ("b44_14", m14_estallido, "Título: estallido de color"), ("b44_06", m06_anillo, "Líquido: anillo plano"), ("b44_07", m07_cupula, "Líquido: cúpula que gotea"), ("b44_01", m01_remolino, "Líquido: remolino"), ("b44_02", m02_nube, "Líquido: nube"),
                     ("b44_03", m03_taza, "Líquido: taza"), ("b44_04", m04_cometa, "Líquido: cometa"),
                     ("b44_05", m05_arco, "Líquido: arco blanco")):
    register(_n, _fn, _es)
