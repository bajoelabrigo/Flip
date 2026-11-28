"""Section E of the 150 water effects: waves, sea and river (docs/estudio-agua/plan-150.md, study part 2)."""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import BLUE, Sim, _disc_chain, _ease, shift
from vfx_water import Pool, register
from water_b import _sheet

STORM = ("#3f7f86", "#1d4a52", "#e2f3f4", "#7fb3b8")   # storm water: greyer and darker


# ---------------------------------------------------------------------------------------------- the sea
def _sea_surface(W, base_y, comps, group, f, N):
    """The sea's surface as a Gerstner (trochoidal) profile: each component moves the water in circles, which gives
    sharp crests and flat troughs (study, part 2 § 1); a group envelope travelling at half the waves' speed makes each
    wave grow, peak and fade as it passes. Every frequency is a whole number of cycles per loop, so it closes."""
    x0 = np.linspace(-80, W + 80, 900)
    t = 2 * math.pi * f / N
    env = 1.0 + group * np.cos(2 * math.pi * x0 / W * 1.0 - 1 * t)
    X, Y = x0.copy(), np.full_like(x0, base_y)
    for (amp, nwave, cycles, ph) in comps:
        k = 2 * math.pi * nwave / W
        th = k * x0 - cycles * t + ph
        a = amp * env
        X += a * np.sin(th) * 0.85
        Y -= a * np.cos(th)
    order = np.argsort(X)
    return X[order], Y[order]


def _sea(rng, W, H, base_y, comps, N=96, group=0.45, caps=0.0, wind=1, glints=26, palette=None, spray=0.0,
         streaks=0):
    s = Sim(W, H, N, gravity=0.42, rng=rng)
    if palette:
        s.palette = palette
    gl = [(rng.uniform(0, W), rng.uniform(0, 1), int(rng.integers(0, N))) for _ in range(glints)]
    st = [(rng.uniform(0, 1), rng.uniform(0, 1), rng.uniform(0.6, 1.4)) for _ in range(streaks)]

    def surf(f):
        X, Y = _sea_surface(W, base_y, comps, group, f, N)
        return np.interp(np.arange(W), X, Y)

    def frame(f):
        y = surf(f)
        rows = np.arange(H, dtype=np.float32)[:, None]
        liq = rows >= y[None, :]
        foam = np.zeros((H, W), np.uint8)
        if caps > 0:
            # Whitecaps: where a crest is high and steep its top spills white down the front (downwind).
            slope = np.gradient(y)
            top = np.percentile(y, 6)
            for x in range(2, W - 2, 3):
                if y[x] < top + 6 * caps and slope[x] * wind > 0.25:
                    cv2.ellipse(foam, (x, int(y[x] + 4)), (int(5 + 6 * caps), int(3 + 3 * caps)), 0, 0, 360, 1, -1)
        # Foam streaks lying along the wind, drifting slower than the waves.
        for (u, v, sz) in st:
            x = ((u + 0.5 * wind * f / N) % 1.0) * (W + 80) - 40
            yy = base_y + 30 + v * (H - base_y - 30)
            if yy < H:
                cv2.line(foam, (int(x), int(yy)), (int(x + 40 * sz * wind), int(yy + 2)), 1, 2)
        return liq, foam.astype(bool) & liq

    def shade(f, liquid, dark, shine):
        y = surf(f)
        rows = np.arange(H, dtype=np.float32)[:, None]
        # Deeper is darker: a band below the troughs; the faces turned away from the light (back of each crest).
        d = rows >= (np.max(y) + 0.45 * (H - np.max(y)))
        slope = np.gradient(y)
        face = (rows >= y[None, :]) & (rows <= y[None, :] + 12) & (slope[None, :] * wind < -0.35)
        sh = np.zeros((H, W), np.uint8)
        for (x, v, t0) in gl:
            # Sun glints: each lives 3 frames, then jumps elsewhere.
            age = (f - t0) % 12
            if age < 3:
                xx = int((x + 97 * ((f - t0) // 12)) % W)
                yy = int(y[xx] + 6 + v * 40)
                if yy < H:
                    cv2.ellipse(sh, (xx, yy), (int(5 - age), 1), 0, 0, 360, 1, -1)
        return (d | face) & liquid, sh.astype(bool) & liquid

    def spray_hook(sim, f):
        if spray <= 0:
            return
        y = surf(f)
        top = np.percentile(y, 4)
        for x in range(0, W, 7):
            if y[x] < top + 3 and rng.random() < 0.18 * spray:
                sim.add(x, y[x], wind * rng.uniform(3, 7), -rng.uniform(1.5, 4), rng.uniform(1.5, 3.2), born=f, hold=4,
                        fade=0.85, drag=0.03)
    s.raster = frame
    s.shade = shade
    s.hooks.append(spray_hook)
    return s


CALM = ((7.0, 3, 2, 0.0), (3.0, 5, 3, 1.3), (1.2, 11, 5, 2.1))
CHOP = ((13.0, 4, 4, 0.0), (6.0, 7, 6, 1.0), (2.5, 13, 9, 2.4))
STORMY = ((24.0, 3, 4, 0.0), (10.0, 6, 7, 1.7), (4.0, 11, 10, 0.5))


def mar_calma(rng):
    """A calm sea (a loop): long smooth swell in groups, sharp crests over flat troughs, sun glints jumping."""
    return _sea(rng, 640, 360, 170, CALM, glints=34)


def mar_calma_v(rng):
    return _sea(rng, 360, 640, 360, ((7.0, 2, 2, 0.0), (3.0, 4, 3, 1.3), (1.2, 7, 5, 2.1)), glints=26)


def mar_picado(rng):
    """A choppy sea (Beaufort 5–6): short steep waves, whitecaps spilling down their fronts, foam streaks lying along
    the wind, some spray off the crests (a loop)."""
    return _sea(rng, 640, 360, 170, CHOP, N=72, caps=1.0, glints=16, spray=0.6, streaks=10)


def mar_tormenta(rng):
    """A storm sea (Beaufort 8–9): high waves, grey water, crests torn into spray, long streaks of foam (a loop)."""
    s = _sea(rng, 640, 360, 175, STORMY, N=72, caps=2.0, glints=0, palette=STORM, spray=1.6, streaks=26)
    s.skip = 20
    s.frames += 20
    return s


# ---------------------------------------------------------------------------------------------- a single breaker
def _breaker(rng, W, H, floor, cx, size, N, start=6):
    """One wave breaking (study, part 2 § 3, plunging): it builds out of the sheet with a steep front and long back,
    the front goes vertical, the lip runs ahead and falls into the trough in front; where it lands the water splashes
    up and white water rolls on, while the crest behind it flattens. The tube under the lip is dark."""
    s = Sim(W, H, N, gravity=0.42, rng=rng)
    xs = np.arange(W, dtype=np.float32)
    ker = np.exp(-0.5 * (np.arange(-18, 19) / 6.0) ** 2)
    ker /= ker.sum()
    HIT = start + 22
    geo = {}

    def crest(f):
        u = (f - start) / 22.0
        build = _ease(u / 0.8)
        after = max(0.0, (f - HIT) / (N - HIT))
        h = size * (40 + 150 * build) * (1 - 0.85 * after ** 0.7)
        pk = cx + size * (-30 + 60 * build + 80 * after)
        return h, pk, build, after

    def frame(f):
        h, pk, build, after = crest(f)
        back = np.clip(1 - np.maximum(0, pk - xs) / (300 * size), 0, 1) ** 1.3
        front = np.clip(1 - np.maximum(0, xs - pk) / max(8.0, size * (90 - 70 * build + 120 * after)), 0, 1) ** 0.8
        prof = np.maximum(20.0 * np.ones_like(xs), h * np.minimum(back, front))
        prof = np.convolve(prof, ker, mode="same")
        liq = (np.arange(H)[:, None] >= (floor - prof)[None, :]).astype(np.uint8)
        foam = np.zeros((H, W), np.uint8)
        lip_pts = []
        fall = _ease((f - start - 8) / 14.0)
        if fall > 0:
            n = 30
            L = size * 150 * (0.35 + 0.65 * fall)
            x, y = pk - 10 * size, floor - h + 18 * size
            for i in range(n + 1):
                v = i / n
                wdt = size * (26 * (1 - v) ** 0.7 + 4) + 6 * size * math.exp(-((1 - v) / 0.09) ** 2)
                lip_pts.append([x, y, wdt])
                ang = math.radians(75 - 180 * fall * v ** 1.25)
                x += math.cos(ang) * L / n
                y -= math.sin(ang) * L / n
            tx = int(min(W - 1, max(0, lip_pts[-1][0])))
            drop = max(0.0, (floor - prof[tx] - 2) - lip_pts[-1][1]) * fall ** 1.6
            for i, pt in enumerate(lip_pts):
                pt[1] += drop * (i / n) ** 1.5
            cut = int(len(lip_pts) * min(1.0, after * 3.0))
            for i, (x, y, wdt) in enumerate(lip_pts):
                if i >= cut:
                    w2 = wdt * max(0.0, 1 - 2.2 * after) ** 1.2
                    if w2 > 0.8:
                        cv2.circle(liq, (int(x), int(y + 40 * after * size * (i / n) ** 0.5)), int(w2), 1, -1)
            # The tube: the hollow under the lip, dark.
            if 0.3 < fall and after < 0.4:
                mid = lip_pts[n // 2]
                geo[f] = (int((pk + mid[0]) / 2 + 8 * size), int((floor - prof[int(min(W - 1, pk))] + mid[1]) / 2 + 20 * size),
                          int(28 * size * fall), int(34 * size * fall))
        if after > 0:
            # White water rolling on from where the lip landed.
            ix = lip_pts[-1][0] if lip_pts else pk
            for j in range(6):
                fx = ix + (j - 1.5) * size * (16 + 40 * after ** 0.7) + 60 * size * after
                fxi = int(min(W - 1, max(0, fx)))
                rad = size * (24 - 3 * j) * (1 - after) ** 0.8 + 1
                cv2.ellipse(foam, (fxi, int(floor - prof[fxi] + 2)), (int(rad * 1.6), int(rad * 0.8)), 0, 0, 360, 1, -1)
        liq = cv2.GaussianBlur(liq.astype(np.float32), (0, 0), 2.5) > 0.5
        return liq, foam.astype(bool) & cv2.dilate(liq.astype(np.uint8), np.ones((9, 9), np.uint8)).astype(bool)

    def shade(f, liquid, dark, shine):
        d = np.zeros(liquid.shape, np.uint8)
        if f in geo:
            x, y, rx, ry = geo[f]
            cv2.ellipse(d, (x, y), (max(1, rx), max(1, ry)), 0, 0, 360, 1, -1)
        return (dark | d.astype(bool)) & liquid, shine & ~d.astype(bool)

    state = {"done": False}

    def splash(sim, f):
        if f == HIT and not state["done"]:
            state["done"] = True
            h, pk, build, after = crest(f)
            sim.ones_from, sim.ones_until = f, f + 5
            for _ in range(int(16 * size) + 6):
                a = math.radians(rng.uniform(55, 120))
                sp = rng.uniform(8, 15) * size + 2
                e = sim.add(pk + 150 * size * 0.6, floor - 30 * size, sp * math.cos(a) + 2, -sp * math.sin(a),
                            rng.uniform(3, 8) * size + 1, born=f, hold=8, fade=0.88, drag=0.02)
                sim.drops[e].foam = rng.random() < 0.5
        for d in sim.drops:
            if sim.live(d, f) and d.vy > 0 and d.y > floor - 30:
                d.r *= 0.6
    s.raster = frame
    s.shade = shade
    s.hooks.append(splash)
    return s


def ola_tubo(rng):
    return _breaker(rng, 720, 400, 380, 260, 1.0, 72)


def ola_v(rng):
    return _breaker(rng, 360, 640, 610, 70, 1.45, 72)


def ola_gigante(rng):
    """A giant wave (study, part 2 § 2): first the water in front draws back (the trough deepens), then a wall rises,
    steep, and breaks heavily; white water everywhere after."""
    s = _breaker(rng, 720, 460, 440, 300, 1.45, 84, start=14)
    base = s.raster

    def frame(f):
        liq, foam = base(f)
        if f < 20:
            # The draw-back: the water in front of it sinks.
            k = _ease(f / 14.0) * (1 - _ease((f - 14) / 6.0))
            cut = np.zeros_like(liq)
            cut[int(420 - 40 * k):, 420:] = False
            liq = liq & ~((np.arange(liq.shape[0])[:, None] < 440 - 0) & (np.arange(liq.shape[1])[None, :] > 440) &
                          (np.arange(liq.shape[0])[:, None] < 440 - 20 + 40 * k))
        return liq, foam
    s.raster = frame
    return s


def ola_roca(rng):
    """A wave against a sea wall (the right edge): it runs in, slams, and the water shoots up the wall as a sheet that
    opens into fingers; it hangs a moment at the top, falls back as rain and curtains, and the foam drains away."""
    W, H = 560, 520
    s = Sim(W, H, 90, gravity=0.42, rng=rng)
    floor = 480
    HIT = 16
    xs = np.arange(W, dtype=np.float32)

    def frame(f):
        u = _ease(f / HIT)
        cx = -100 + (W - 20 + 100) * u
        hh = 90 * (1 - _ease((f - HIT) / 20.0))
        prof = 26 + hh * np.exp(-((xs - cx) / 70) ** 2)
        liq = (np.arange(H)[:, None] >= (floor - prof)[None, :]).astype(np.uint8)
        foam = np.zeros((H, W), np.uint8)
        if f > HIT:
            dr = _ease((f - HIT - 20) / 40.0)
            for k in range(7):
                L = 60 + 260 * min(1.0, (f - HIT) / 14) * (1 - dr) ** 0.5 * (0.6 + 0.4 * math.sin(k * 1.3) ** 2)
                y0 = floor - 30 - L * (1 - dr)
                x = W - 10 - 4 * (k % 3)
                cv2.line(foam, (x, int(y0)), (x, floor), 1, 4)
            cv2.ellipse(foam, (W - 40, floor - 20), (int(80 * (1 - dr) + 10), 18), 0, 0, 360, 1, -1)
        return cv2.GaussianBlur(liq.astype(np.float32), (0, 0), 2.0) > 0.5, foam.astype(bool) & liq.astype(bool)
    rs = [_sheet(s, rng, (W - 20, floor - 40), 100, 14, 22.0, 0.55, 12, cols=18, rows=12, holes=4, fingers=8, r_drop=6.0,
                 start=HIT, life=20)]

    def both(f):
        liq, foam = frame(f)
        for r in rs:
            liq = liq | r(f)
        return liq, foam
    s.raster = both
    return s


def olas_choque(rng):
    """Two waves meet from both sides: as they run into each other the water climbs into a sharp peak that throws a
    column of spray up, then collapses into white water spreading both ways."""
    W, H = 640, 420
    s = Sim(W, H, 70, gravity=0.42, rng=rng)
    floor = 400
    MEET = 18
    xs = np.arange(W, dtype=np.float32)

    def frame(f):
        u = _ease(f / MEET)
        a = -60 + (W / 2 + 60) * u
        b = W + 60 - (W / 2 + 60) * u
        h = 70 * (1 - _ease((f - MEET) / 18.0))
        prof = 24 + h * (np.exp(-((xs - a) / 60) ** 2) + np.exp(-((xs - b) / 60) ** 2))
        peak = 200 * _ease((f - MEET + 4) / 7.0) * (1 - _ease((f - MEET - 4) / 16.0))
        prof = np.maximum(prof, peak * np.exp(-((xs - W / 2) / 34) ** 2))
        liq = (np.arange(H)[:, None] >= (floor - prof)[None, :]).astype(np.uint8)
        foam = np.zeros((H, W), np.uint8)
        if f > MEET:
            sp = _ease((f - MEET) / 30.0)
            for side in (-1, 1):
                cx = W / 2 + side * 200 * sp
                cv2.ellipse(foam, (int(cx), floor - 20), (int(70 * (1 - sp) + 14), 14), 0, 0, 360, 1, -1)
        return cv2.GaussianBlur(liq.astype(np.float32), (0, 0), 2.0) > 0.5, foam.astype(bool) & liq.astype(bool)
    rs = [_sheet(s, rng, (W / 2, floor - 120), 90, 10, 15.0, 0.6, 9, cols=14, rows=8, holes=2, fingers=6, r_drop=5.0,
                 start=MEET - 2, life=16)]

    def both(f):
        liq, foam = frame(f)
        for r in rs:
            liq = liq | r(f)
        return liq, foam
    s.raster = both
    return s


# ---------------------------------------------------------------------------------------------- shore, river, lake
def orilla(rng):
    """The shore seen from above (study, part 2 § 3): a tongue of water runs up the sand fast, slows, stops, and slides
    back slower, leaving a lace of foam that opens and fades; the next tongue comes before the lace is gone (a loop)."""
    W, H = 640, 360
    N = 90
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    xs = np.arange(W, dtype=np.float32)
    lace = [(rng.uniform(0, W), rng.uniform(0, 1), rng.uniform(0.6, 1.4)) for _ in range(70)]

    def reach(f):
        u = (f % N) / N
        if u < 0.35:
            return _ease(u / 0.35) ** 0.7               # up fast, slowing
        return 1 - _ease((u - 0.35) / 0.65) ** 1.4       # back down, slower

    def edge(f):
        r = reach(f)
        return 90 + 170 * r + 14 * np.sin(xs / W * 2 * math.pi * 3 + f * 0.05) + 8 * np.sin(xs / 37.0)

    def frame(f):
        y = edge(f)
        liq = np.arange(H)[:, None] <= y[None, :]
        foam = np.zeros((H, W), np.uint8)
        pts = np.array([(x, y[x]) for x in range(0, W, 4)], np.int32)
        cv2.polylines(foam, [pts], False, 1, 6)
        # The lace left behind as it draws back: holes of foam that open and fade.
        u = (f % N) / N
        if u > 0.3:
            k = (u - 0.3) / 0.7
            for (x, v, sz) in lace:
                yy = 90 + 170 * (v * 0.9 + 0.1)
                if yy > y[int(x) % W] and yy < 90 + 170 + 10:
                    r = int(4 + 7 * sz * (0.5 + k))
                    if r > 1 and k < 0.9:
                        cv2.circle(foam, (int(x), int(yy)), r, 1, max(1, int(3 * (1 - k))))
        return liq, foam.astype(bool)
    s.raster = frame
    s.shade = lambda f, liquid, dark, shine: ((np.arange(H)[:, None] < 70) & liquid, np.zeros_like(liquid))
    return s


def rio_tranquilo(rng):
    """A calm river seen from above (study, part 2 § 5): almost nothing moves — thin light lines drift downstream,
    faster in the middle than near the banks; behind a stone a V opens downstream (its shape stays, the ripples
    along it run); now and then a boil swells up and spreads (a loop)."""
    W, H = 640, 360
    N = 120
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    lines = [(rng.uniform(0, 1), rng.uniform(0.08, 0.92), rng.uniform(0.6, 1.4)) for _ in range(40)]
    sx, sy = 260, 170

    def frame(f):
        liq = np.zeros((H, W), np.uint8)
        top = 40 + 6 * np.sin(np.arange(W) / 90.0)
        bot = 320 + 6 * np.sin(np.arange(W) / 70.0 + 1)
        rows = np.arange(H)[:, None]
        liq = (rows >= top[None, :]) & (rows <= bot[None, :])
        foam = np.zeros((H, W), np.uint8)
        for (u, v, sz) in lines:
            speed = 0.6 + 0.8 * math.sin(math.pi * v)   # faster in the middle
            k = int(round(speed * 2))                  # whole cycles per loop
            x = ((u + max(1, k) * f / N) % 1.0) * (W + 80) - 40
            y = 40 + v * 280
            cv2.line(foam, (int(x), int(y)), (int(x + 26 * sz), int(y)), 1, 1)
        # The stone: a hole with a cushion upstream and a V downstream.
        cv2.ellipse(liq.view(np.uint8), (sx, sy), (14, 9), 0, 0, 360, 0, -1)
        cv2.ellipse(foam, (sx - 14, sy), (6, 10), 0, 90, 270, 1, 2)
        for side in (-1, 1):
            for j in range(5):
                d = (j * 26 + 2.0 * f) % 130
                x = sx + 14 + d
                y = sy + side * (9 + d * math.tan(math.radians(19.5)))
                cv2.line(foam, (int(x), int(y)), (int(x + 10), int(y + side * 3)), 1, 2)
        # A boil: swells and spreads, once per loop.
        u = (f % N) / N
        if 0.2 < u < 0.6:
            k = (u - 0.2) / 0.4
            cv2.circle(foam, (420, 230), int(8 + 40 * k), 1, max(1, int(3 * (1 - k))))
        return liq.astype(bool), foam.astype(bool) & liq.astype(bool)
    s.raster = frame
    s.shade = lambda f, liquid, dark, shine: (liquid & ~shift(liquid, 0, 14), np.zeros_like(liquid))
    return s


def rapidos(rng):
    """Rapids seen from above (study, part 2 § 6): the shapes stay — rows of standing waves with white tops
    (haystacks), a hole whose foam rolls back upstream — while the texture and foam trains rush downstream (a loop)."""
    W, H = 640, 360
    N = 32
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    bits = [(rng.uniform(0, 1), rng.uniform(0.1, 0.9), rng.uniform(0.6, 1.4)) for _ in range(70)]

    def frame(f):
        rows = np.arange(H)[:, None]
        liq = (rows >= 30) & (rows <= 330)
        foam = np.zeros((H, W), np.uint8)
        # Standing waves: fixed crests across the flow (each a wavy line), white where they break, trembling a
        # little; smaller one after another downstream.
        for k, x0 in enumerate((170, 235, 295, 350)):
            pts = [(x0 + 10 * math.sin(y / 40.0 + k) + 2 * math.sin(f * 1.3 + y * 0.1), y) for y in range(40, 322, 6)]
            cv2.polylines(foam, [np.array(pts, np.int32)], False, 1, max(2, 7 - 2 * k))
            for y in (90 + 30 * k, 200 - 20 * k, 270):
                j = 3 * math.sin(f * 1.7 + y)
                cv2.ellipse(foam, (int(x0 + 10 * math.sin(y / 40.0 + k) + j), y), (12 - 2 * k, 18 - 3 * k), 0, 0, 360, 1, -1)
        # The hole: a roller of foam whose bits move upstream (against the flow).
        for i in range(8):
            a = 2 * math.pi * (i / 8 - f / N)
            cv2.circle(foam, (int(480 + 14 * math.cos(a)), int(180 + 60 * math.sin(a) * 0.9)), 6, 1, -1)
        # Texture rushing downstream.
        for (u, v, sz) in bits:
            x = ((u + 2 * f / N) % 1.0) * (W + 60) - 30
            cv2.line(foam, (int(x), int(30 + v * 300)), (int(x + 18 * sz), int(30 + v * 300)), 1, 2)
        return liq, foam.astype(bool)
    s.raster = frame
    s.shade = lambda f, liquid, dark, shine: (liquid & ~shift(liquid, 0, 16), np.zeros_like(liquid))
    return s


def remolino(rng):
    """A whirlpool seen from above (study, part 2 § 9): spiral lines of foam winding in, the inner ones much faster
    (it is not a turning disc), a dark eye in the middle; new lines come in from the edge as old ones vanish (a loop)."""
    W, H = 480, 360
    N = 90
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    arms = [(2 * math.pi * k / 7 + rng.uniform(-0.2, 0.2), rng.uniform(0.7, 1.3)) for k in range(7)]

    def frame(f):
        liq = np.zeros((H, W), np.uint8)
        cv2.ellipse(liq, (240, 180), (230, 170), 0, 0, 360, 1, -1)
        foam = np.zeros((H, W), np.uint8)
        for (a0, sz) in arms:
            pts = []
            for k in range(30):
                r = 1 - k / 32
                a = a0 + 2 * math.pi * f / N * (1 / (r + 0.25)) * 0.5 + 3.0 * (1 - r)
                pts.append((240 + 220 * r * math.cos(a), 180 + 160 * r * math.sin(a)))
            cv2.polylines(foam, [np.array(pts, np.int32)], False, 1, max(1, int(2 * sz)))
        return liq.astype(bool), foam.astype(bool)

    def shade(f, liquid, dark, shine):
        d = np.zeros(liquid.shape, np.uint8)
        cv2.ellipse(d, (240, 180), (26, 20), 0, 0, 360, 1, -1)
        cv2.ellipse(d, (240, 180), (90, 66), 0, 0, 360, 1, 4)
        return d.astype(bool) & liquid, np.zeros_like(liquid)
    s.raster = frame
    s.shade = shade
    return s


def remolino_lado(rng):
    """A whirlpool from the side: the surface dips into a funnel whose walls curve and turn nearly vertical at the
    bottom (study, part 2 § 9), foam lines spiralling round its walls (a loop)."""
    W, H = 560, 380
    N = 60
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    xs = np.arange(W, dtype=np.float32)

    def frame(f):
        dist = np.abs(xs - W / 2) + 6
        dip = np.minimum(220.0, 2600.0 / dist)
        top = 120 + dip
        liq = np.arange(H)[:, None] >= top[None, :]
        foam = np.zeros((H, W), np.uint8)
        for k in range(10):
            ph = (k / 10 + f / N) % 1.0
            r = 230 * (1 - ph) + 12
            for side in (-1, 1):
                x = W / 2 + side * r * (0.6 + 0.4 * math.cos(2 * math.pi * (k / 10 + f / N * 3)))
                xi = int(min(W - 1, max(0, x)))
                cv2.ellipse(foam, (xi, int(top[xi] + 6)), (int(6 + r * 0.05), 2), 0, 0, 360, 1, -1)
        return liq, foam.astype(bool) & liq

    def shade(f, liquid, dark, shine):
        # Deep water is dark; the funnel's walls darken as they go down.
        rows = np.arange(H)[:, None]
        dist = np.abs(xs - W / 2)[None, :]
        return liquid & (rows > 270), np.zeros_like(liquid)
    s.raster = frame
    s.shade = shade
    return s


def vaso_mece(rng):
    """Water in a glass that is knocked: the surface tilts to one side, rocks back and forth fast (about three times
    a second in a glass) and less each time until it is still (study, part 2 § 10). Drawn on ones."""
    W, H = 300, 420
    N = 70
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.ones_from, s.ones_until = 0, N
    x0, x1, lev, bot = 80, 220, 190, 390

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        t = f - 8
        tilt = 0.0 if t < 0 else 34 * math.exp(-t / 16) * math.sin(t * 2 * math.pi / 8)
        mid = (x0 + x1) / 2
        xs = np.arange(x0, x1 + 1)
        surf = lev + tilt * (xs - mid) / (x1 - x0) * 2 + 3 * math.sin(f * 0.9) * (t > 0) * math.exp(-max(0, t) / 16)
        pts = [(x, y) for x, y in zip(xs, surf)] + [(x1, bot), (x0, bot)]
        cv2.fillPoly(m, [np.array(pts, np.int32)], 1)
        return m.astype(bool), np.zeros((H, W), bool)
    s.raster = frame
    return s


def lago(rng):
    """A lake almost still (a loop): reflections lie in bands that tremble a little; now and then a drop or a fish
    breaks the surface and rings spread and fade."""
    W, H = 640, 300
    N = 120
    s = Sim(W, H, 60 + N, gravity=0.42, rng=rng)
    s.skip = 60
    p = Pool(s, 320, 170, 300, 70, 10, rng, ring_life=60)
    for k in range(4):
        u, z = rng.uniform(-0.6, 0.6), rng.uniform(-0.5, 0.5)
        p.impact(u, z, 20 + 60 * k, 3.5, ts=0.5, crown=False, jet=False, drop=False, rings=3, crater=False)
        p.impact(u, z, 20 + 60 * k + N, 3.5, ts=0.5, crown=False, jet=False, drop=False, rings=3, crater=False)
    base = p.shade
    bands = [(rng.uniform(-0.8, 0.8), rng.uniform(0.2, 0.9)) for _ in range(9)]

    def shade(f, liquid, dark, shine):
        d, sh = base(f, liquid, dark, shine)
        m = np.zeros(liquid.shape, np.uint8)
        for (z, wl) in bands:
            y = int(170 + z * 60)
            w = int(300 * math.sqrt(max(0.0, 1 - z * z)) * wl)
            j = int(4 * math.sin(f * 2 * math.pi / 30 + z * 5))
            cv2.line(m, (320 - w // 2 + j, y), (320 + w // 2 + j, y), 1, 2)
        return d, sh | (m.astype(bool) & liquid)
    s.shade = shade
    return s


def estela_bote(rng):
    """A wake seen from above (study, part 2 § 5): behind something moving across, two arms open in a V of about
    39° (19.5° each side, whatever the speed), little crests running along them; white water just behind (a loop)."""
    W, H = 640, 360
    N = 40
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    bx, by = 470, 180

    def frame(f):
        liq = np.ones((H, W), bool)
        foam = np.zeros((H, W), np.uint8)
        for side in (-1, 1):
            for j in range(14):
                d = (j * 34 + 34 * f / N * 2) % (34 * 14)
                x = bx - 20 - d
                y = by + side * (12 + d * math.tan(math.radians(19.5)))
                cv2.line(foam, (int(x), int(y)), (int(x - 12), int(y + side * 9)), 1, 3)
        for j in range(8):
            d = (j * 18 + 18 * f / N * 2) % (18 * 8)
            cv2.ellipse(foam, (int(bx - 30 - d), by), (int(10 + d * 0.1), int(7 + d * 0.06)), 0, 0, 360, 1, 2)
        return liq, foam.astype(bool)
    s.raster = frame
    s.shade = lambda f, liquid, dark, shine: (np.zeros_like(liquid), np.zeros_like(liquid))
    return s


for _name, _fn, _es in (
        ("mar_calma", mar_calma, "Mar en calma"), ("mar_calma_v", mar_calma_v, "Mar en calma (vertical)"),
        ("mar_picado", mar_picado, "Mar picado"), ("mar_tormenta", mar_tormenta, "Mar en tormenta"),
        ("ola_tubo", ola_tubo, "Ola de tubo"), ("ola_v", ola_v, "Ola que rompe (vertical)"),
        ("ola_gigante", ola_gigante, "Ola gigante"), ("ola_roca", ola_roca, "Ola contra el muro"),
        ("olas_choque", olas_choque, "Olas que chocan"), ("orilla", orilla, "Orilla"),
        ("rio_tranquilo", rio_tranquilo, "Río tranquilo"), ("rapidos", rapidos, "Rápidos"),
        ("remolino", remolino, "Remolino"), ("remolino_lado", remolino_lado, "Remolino de costado"),
        ("vaso_mece", vaso_mece, "Agua que se mece en un vaso"), ("lago", lago, "Lago"),
        ("estela_bote", estela_bote, "Estela")):
    register(_name, _fn, _es)
