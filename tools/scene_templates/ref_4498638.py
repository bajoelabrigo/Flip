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
    return cv2.distanceTransform(cv2.copyMakeBorder(m.astype(np.uint8), 1, 1, 1, 1, cv2.BORDER_REPLICATE),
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
        if not liquid.any() or style == "flat":     # flat: one plain colour, no shadow and no highlights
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


def _drawn(module, palette=PACK, seed=0, style="core", glow=None, second=None, fat=1.0, extras=(), paint=None,
           decorate=None):
    """An element drawn by hand, drawing by drawing (ref_draw format): `module` has DRAWINGS (and TIMES, the time of
    each drawing in the reference, so held drawings stay held); `second` names another list of the module drawn as
    the second-colour layer (Sim.foam_palette); `extras` are more lists, each its own flat colour
    ({"list", "name", "colour", "front", "glow", "paint", "opacity"}, see Sim.extra_layers); `paint` fills the body
    with a gradient instead of the flat colour."""
    import importlib
    from ref_draw import render
    mod = importlib.import_module(module)
    D = mod.DRAWINGS
    T = list(getattr(mod, "TIMES", [k / 30.0 for k in range(len(D))]))
    t0 = T[0]
    n = int(round((T[-1] - t0) * 30)) + 2
    s = _glow_sim(n, palette, glow) if glow else _sim(n, palette)
    s.ones_until = n
    L2 = getattr(mod, second) if second else None

    def pick(f):
        t = t0 + f / 30.0 + 1e-3
        return max(0, min(len(D) - 1, sum(1 for tt in T if tt <= t) - 1))

    def frame(f):
        i = pick(f)
        z = np.zeros((H_, W_), bool)
        liq = render(D[i], fat=fat) if f < n - 1 else z
        two = render(L2[i], fat=fat) if L2 is not None and f < n - 1 else z
        return liq | two, two

    for e in extras:
        lst = getattr(mod, e["list"])
        L = {k: v for k, v in e.items() if k != "list"}
        L["mask"] = (lambda lst: lambda f: render(lst[pick(f)], fat=fat) if f < n - 1 else np.zeros((H_, W_), bool))(lst)
        s.extra_layers.append(L)
    if paint is not None:
        s.body_paint = paint
    if decorate is not None:
        s.decorate = decorate
    return _finish(s, seed, frame, style=style)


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
    """A thin S-shaped streak lashes in on the diagonal, splits into strands that bunch up, opens into two thick hooks
    with bands nested in them, which turn about a little vortex (an X, an S, the hooks again), comes apart into
    pieces that gather back onto the diagonal as a broken line, thins to dashes and is gone. 23 drawings on ones,
    each placed by hand from the grid (ref_4498638_m1.py)."""
    from ref_4498638_m1 import DRAWINGS
    from ref_draw import render
    s = _sim(len(DRAWINGS))
    s.ones_until = len(DRAWINGS)

    def frame(f):
        fat = 1.0 + 0.5 * min(1.0, max(0.0, (f - 2) / 2)) * min(1.0, max(0.0, (14 - f) / 2))
        return render(DRAWINGS[f], fat=fat), np.zeros((H_, W_), bool)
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
    """Water drops in at the top left as a squiggle that folds into nested bands, falls down the left side as a column
    of strands, hits the floor and runs right along it in nested bands, climbs the right wall and throws a crest off
    the top, which curls over and breaks into drops that fade. 26 drawings on ones, each placed by hand from the grid
    (ref_4498638_m3.py)."""
    from ref_4498638_m3 import DRAWINGS
    from ref_draw import render
    s = _sim(len(DRAWINGS))
    s.ones_until = len(DRAWINGS)

    def frame(f):
        fat = 1.0 + 0.3 * min(1.0, max(0.0, (f - 3) / 2)) * min(1.0, max(0.0, (16 - f) / 2))
        return render(DRAWINGS[f], fat=fat), np.zeros((H_, W_), bool)
    return _finish(s, 3, frame)


# ------------------------------------------------------------------------------------------- M4: comet
def m04_cometa(rng):
    """A blob shoots down from the top right like a comet, streaks trailing behind, and bursts on the left into a
    cloud of curly fragments that fade."""
    return _drawn("ref_4498638_m04", seed=4)


# ------------------------------------------------------------------------------------------- M5: white arc
def m05_arco(rng):
    """A white drop on the left springs up into a curve that sweeps over as an arc across the top, then falls down the
    right side and breaks into drops that fall and fade."""
    return _drawn("ref_4498638_m05", seed=5, palette=WHITE)


# ------------------------------------------------------------------------------------------- M6: flat ring
def m06_anillo(rng):
    """A thin flat ring of water flashes open across the middle (a ripple seen from the side), widens fast, then
    snaps into short arcs that are gone."""
    return _drawn("ref_4498638_m06", seed=6)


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
    return _drawn("ref_4498638_m08", seed=8)


# ------------------------------------------------------------------------------------------- M9: falling drop
def m09_gota(rng):
    """A drop forms at the top, swells and sags into two lobes, lets go and falls as a long column that sheds two
    specks, hits the floor in a little crown, settles into a mound and a puddle that shrinks away. 20 drawings placed
    by hand from the grid (ref_4498638_m09.py; two of them held a drawing longer, as in the original)."""
    return _drawn("ref_4498638_m09", seed=9)


# ------------------------------------------------------------------------------------------- M10: white curl
def m10_rizo(rng):
    """A white flick on the left curls into a hook, throws itself right as a curling wave, which rolls into a ring;
    the ring winds tighter and comes apart in dashes flung out to the right that fade."""
    return _drawn("ref_4498638_m10", seed=10, palette=WHITE)


# ------------------------------------------------------------------------------------------- M11: thin arc
def m11_arco_fino(rng):
    """A thin white line draws itself clockwise round a big oval — over the top, down the right side, along the
    bottom — and breaks into short dashes there that are gone."""
    return _drawn("ref_4498638_m11", seed=11, palette=WHITE)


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
    """Eight glowing pink bars rain down with drips and a white comet; they land in crowns along a white line that
    flashes across, the big word stands up out of them while drips run down inside its letters; a magenta swirl
    pours over the top and writes the small word, a second pink swirl wraps round the title as a ring, breaks into
    blobs and petals, and white sparks and specks are left. 55 drawings placed by hand from the grid
    (ref_4498638_v09.py), in three colours: pink, magenta and glowing white."""
    def deco(t, tr, W, H, dur):
        from scene import centered, fill, keys, stroke, glow, text_style
        from water_g import _track
        trk = _track(t, True, "Título")
        st = text_style("Montserrat", 330, [glow("#ff2f86", 26, 0.6), fill("#e8005a"), stroke(5.0, "#ffffff")],
                        weight=900, italic=True, line=1.0)
        c = t.text(trk, "ELEMENTS", 0.0, t.duration, centered(W * 0.5, H * 0.61, W * 1.25, 440), st, label="ELEMENTS")
        c["opacity"] = keys([(0, 0.0, "hold"), (0.30, 1.0, "hold")])
        st2 = text_style("Montserrat", 150, [fill("#ffffff"), stroke(3.0, "#e0004a")], weight=600, italic=True, line=1.0)
        c2 = t.text(trk, "LIQUID", 0.0, t.duration, centered(W * 0.47, H * 0.34, W * 0.6, 190), st2, label="LIQUID")
        c2["opacity"] = keys([(0, 0.0, "hold"), (0.77, 0.35, "linear"), (1.17, 1.0, "hold")])
    return _drawn("ref_4498638_v09", PINK, seed=29, glow=PINK_GLOW, decorate=deco, extras=(
        {"list": "DRAWINGS_magenta", "name": "Remolino magenta", "colour": "#f03cb4", "front": True},
        {"list": "DRAWINGS_white", "name": "Blanco", "colour": "#ffffff", "front": True,
         "glow": ("#ff3fbf", 26, 0.75)}))


# ------------------------------------------------------------------------------------------- V11: colour flood
def v11_multicolor(rng):
    """A transition: two streams of colour (yellow to coral to magenta to violet, over a dusky see-through layer)
    pour in from the top right and the bottom left, swing wide and flood the frame in a swirl round a dark eye, then
    burst into blobs and strands that thin to diagonal threads, showing the next shot. 20 drawings placed by hand
    from the grid (ref_4498638_v11.py)."""
    from scene import gradient
    return _drawn("ref_4498638_v11", ("#ff6a6a", "#d04a7a", "#ffffff", "#ff6a6a"), seed=31, fat=1.3,
                  paint=gradient([(0, "#ffff30"), (0.4, "#ff6a6a"), (0.7, "#f020f0"), (1, "#3a20ff")], angle=-40),
                  extras=({"list": "DRAWINGS_back", "name": "Fondo", "colour": "#b8708a", "front": False,
                           "paint": gradient([(0, "#c8806a"), (0.5, "#b8708a"), (1, "#9a5ab0")], angle=-40),
                           "opacity": 0.75},))


for _n, _fn, _es in (("b44_15", v01_abanicos, "Líquido: abanicos del suelo"), ("b44_16", v02_anillos, "Transición: anillos"), ("b44_17", v03_titulo_gotea, "Título: pintura que gotea"), ("b44_18", v04_hebras, "Transición: hebras de pintura"), ("b44_19", v05_petalos, "Transición: pétalos"), ("b44_20", v07_chorreado, "Líquido: chorreado"), ("b44_21", v09_titulo_gotas, "Título: gotas y remolino"), ("b44_22", v11_multicolor, "Transición: multicolor"), ("b44_08", m08_uve, "Líquido: uve lanzada"), ("b44_09", m09_gota, "Líquido: gota que cae"), ("b44_10", m10_rizo, "Líquido: rizo blanco"), ("b44_11", m11_arco_fino, "Líquido: arco fino"), ("b44_12", m12_barrido, "Transición: barrido líquido"), ("b44_13", m13_titulo_choque, "Título: choque de líquido"), ("b44_14", m14_estallido, "Título: estallido de color"), ("b44_06", m06_anillo, "Líquido: anillo plano"), ("b44_07", m07_cupula, "Líquido: cúpula que gotea"), ("b44_01", m01_remolino, "Líquido: remolino"), ("b44_02", m02_nube, "Líquido: nube"),
                     ("b44_03", m03_taza, "Líquido: taza"), ("b44_04", m04_cometa, "Líquido: cometa"),
                     ("b44_05", m05_arco, "Líquido: arco blanco")):
    register(_n, _fn, _es)
