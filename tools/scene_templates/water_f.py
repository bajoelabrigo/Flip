"""Section F of the 150 water effects: transitions (docs/estudio-agua/plan-150.md, study part 3 § 5c).

Every transition covers the whole picture for a few frames right in the middle — the cut goes there — and lasts
about 1.3 s: the water comes from somewhere (an edge, a drop, a jet), covers, and leaves breaking into drops or foam.
Each design is made for 16:9 and again for 9:16 (re-laid for the format, not cropped)."""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import Sim, _disc_chain, _ease, shift
from vfx_water import register

N = 40
FULL0, FULL1 = 18, 22          # fully covered (the cut)


def edge_shade(liquid: np.ndarray, k: float = 1.0):
    """Volume for a big sheet of water: a dark band along the edges that face down and right (thick rim, away from
    the light), a thin shine just inside the edges that face up and left."""
    m = liquid.astype(np.uint8)
    if m.all() or not m.any():
        return np.zeros_like(liquid), np.zeros_like(liquid)
    dist = cv2.distanceTransform(cv2.copyMakeBorder(m, 1, 1, 1, 1, cv2.BORDER_CONSTANT, 0), cv2.DIST_L2, 3)[1:-1, 1:-1]
    o = int(7 * k)
    dark = liquid & ~shift(liquid, -o, -o) & (dist < 16 * k)
    shine = liquid & ~shift(liquid, int(5 * k), int(5 * k)) & (dist > 3 * k) & (dist < 6.5 * k)
    return dark, shine & ~dark


def _make(rng, W, H, cover, foam=None, physics=None, frames=N):
    """A transition sim: cover(f) -> liquid mask (bool, H x W); fully covered from FULL0 to FULL1 whatever it says."""
    s = Sim(W, H, frames, gravity=0.35, rng=rng)

    def frame(f):
        liq = cover(f)
        if FULL0 <= f <= FULL1:
            liq = np.ones((H, W), bool)
        fo = foam(f) & liq if foam is not None else np.zeros((H, W), bool)
        return liq, fo

    def shade(f, liquid, dark, shine):
        d, sh = edge_shade(liquid)
        return d, sh
    s.raster = frame
    s.shade = shade
    if physics is not None:
        s.hooks.append(physics)
    return s


def _wobble_poly(cx, cy, r, f, lobes, sy=1.0, n=96):
    pts = []
    for a in np.linspace(0, 2 * math.pi, n, endpoint=False):
        w = 1 + sum(m * math.sin(k * a + ph + 0.15 * f) for ph, k, m in lobes)
        pts.append((cx + r * w * math.cos(a), cy + r * w * sy * math.sin(a)))
    return np.array(pts, np.int32)


def _lobes(rng, amp=1.0):
    return [(rng.uniform(0, 2 * math.pi), int(rng.integers(5, 9)), rng.uniform(0.04, 0.09) * amp) for _ in range(3)]


def _burst_drops(sim, rng, pts, speed, size, hold=3, fade=0.84, n=10, foam_part=0.0):
    for _ in range(n):
        x, y, vx, vy = pts()
        e = sim.add(x, y, vx * speed, vy * speed, rng.uniform(*size), born=sim._f, hold=hold, fade=fade, drag=0.03)
        sim.drops[e].foam = rng.random() < foam_part


# ----------------------------------------------------------------------------------------------- designs
def salpicon(rng, W, H):
    """A blob flies in from below, bursts in the middle, the splash spreads as a lobed sheet until it covers, then
    opens from the middle breaking into drops."""
    cx, cy = W / 2, H / 2
    diag = math.hypot(W / 2, H / 2) + 30
    lobes = _lobes(rng)
    HIT = 6

    def radii(f):
        outer = diag * 1.25 * _ease((f - HIT) / (FULL0 - HIT)) ** 0.8 if f >= HIT else 0.0
        hole = diag * 1.3 * ((f - FULL1) / (N - 3 - FULL1)) ** 1.6 if f > FULL1 else 0.0
        return outer, hole

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        outer, hole = radii(f)
        if f < HIT:
            y = H + 40 - (H / 2 + 40) * f / HIT
            cv2.ellipse(m, (int(cx), int(y)), (int(0.05 * min(W, H) + 14), int(0.07 * min(W, H) + 18)), 0, 0, 360, 1, -1)
        if outer > 2:
            cv2.fillPoly(m, [_wobble_poly(cx, cy, outer, f, lobes, 0.92)], 1)
            if hole > 2:
                cv2.fillPoly(m, [_wobble_poly(cx, cy, hole, f, lobes, 0.92)], 0)
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        outer, hole = radii(f)
        if hole > 2:
            cv2.polylines(m, [_wobble_poly(cx, cy, hole + 4, f, lobes, 0.92)], True, 1, 3)
        elif HIT <= f < FULL0:
            left = 1 - _ease((f - HIT - 3) / 7.0)
            for k in range(7):
                a = 2 * math.pi * k / 7 + 0.3 * k
                rr = (6 + 0.05 * outer) * (0.4 + 0.6 * ((k * 37) % 10) / 10)
                if rr * left > 1:
                    cv2.circle(m, (int(cx + 0.6 * rr * math.cos(a)), int(cy + 0.6 * rr * math.sin(a))), int(rr * left),
                               1, -1)
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        outer, hole = radii(f)
        if f == HIT:
            sim.ones_from, sim.ones_until = HIT, HIT + 6
        if f > FULL1 and f % 2 == 0 and hole < diag:
            def at():
                a = rng.uniform(0, 2 * math.pi)
                r = hole + rng.uniform(4, 14)
                return cx + r * math.cos(a), cy + 0.92 * r * math.sin(a), math.cos(a), 0.92 * math.sin(a)
            _burst_drops(sim, rng, at, rng.uniform(5, 9), (4, 8), hold=2, fade=0.82, n=7)
    return cover, foam, physics


def ola(rng, W, H):
    """A wave sweeps across: its face leans forward with a curling crest and white water along it, droplets thrown
    ahead; it covers; its back passes, trailing foam and drops, and the next picture shows from where it came."""
    horiz = W >= H
    L = W if horiz else H                         # the wave runs along the long side (9:16: from the bottom up)
    across = H if horiz else W

    def front_at(f):
        return -0.25 * L + 1.55 * L * _ease(f / FULL0) if f <= FULL0 else 1.3 * L + 0.4 * L * (f - FULL0) / N

    def back_at(f):
        return -0.3 * L + 1.6 * L * _ease((f - FULL1) / (N - 4 - FULL1)) if f > FULL1 else -1e9

    def profile(base, f, crest):
        # Position of the edge along the run for each point across: the crest (one side) leans ahead and curls.
        u = np.linspace(0, 1, 80)
        lean = crest * (0.18 * L) * u ** 2.2
        wav = 0.025 * L * np.sin(9 * u + 0.4 * f) + 0.012 * L * np.sin(23 * u - 0.7 * f)
        return base + lean + wav, u * across

    def poly_from(run, acr):
        return [(r, a) if horiz else (a, L - r) for r, a in zip(run, acr)]

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        fr, fa = profile(front_at(f), f, 1.0)
        br, ba = profile(back_at(f), f + 7, 0.7)
        if horiz:
            pts = [(min(-10, back_at(f) - 50), 0)] if back_at(f) < -1e8 else []
        front = poly_from(fr, fa)
        if back_at(f) < -1e8:
            far = [(-50, across + 10), (-50, -10)] if horiz else [(across + 10, L + 50), (-10, L + 50)]
            poly = front + far
        else:
            poly = front + poly_from(br, ba)[::-1]
        cv2.fillPoly(m, [np.array(poly, np.int32)], 1)
        # The curl: a lip over the crest end, thrown forward.
        tip_r, tip_a = fr[-1], fa[-1] if not horiz else fa[-1]
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        fr, fa = profile(front_at(f), f, 1.0)
        cv2.polylines(m, [np.array(poly_from(fr - 0.02 * L, fa), np.int32)], False, 1, max(3, int(0.012 * L)))
        if back_at(f) > -1e8:
            br, ba = profile(back_at(f), f + 7, 0.7)
            cv2.polylines(m, [np.array(poly_from(br + 0.015 * L, ba), np.int32)], False, 1, max(3, int(0.016 * L)))
            for k in range(6):
                rr, aa = br[k * 13] + 0.04 * L * (1 + k % 3), ba[k * 13]
                x, y = (rr, aa) if horiz else (aa, L - rr)
                cv2.circle(m, (int(x), int(y)), int(0.012 * L) + 2, 1, -1)
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        if f < FULL0 and f % 2 == 0:
            fr, fa = profile(front_at(f), f, 1.0)

            def at():
                i = int(rng.integers(40, 80))
                r, a = fr[i] + 4, fa[i]
                x, y = (r, a) if horiz else (a, L - r)
                vx, vy = (1.0, -0.3) if horiz else (0.2, -1.0)
                return x, y, vx, vy
            _burst_drops(sim, rng, at, rng.uniform(6, 10), (3, 7), hold=3, n=4)
        if f > FULL1 and f % 2 == 1:
            br, ba = profile(back_at(f), f + 7, 0.7)

            def at2():
                i = int(rng.integers(0, 80))
                r, a = br[i] - 6, ba[i]
                x, y = (r, a) if horiz else (a, L - r)
                vx, vy = (0.5, -0.4) if horiz else (0.3, -0.6)
                return x, y, vx, vy
            _burst_drops(sim, rng, at2, rng.uniform(3, 6), (3, 6), hold=2, fade=0.82, n=4)
    return cover, foam, physics


def sube(rng, W, H):
    """Water rises from the bottom with a rolling surface (two waves out of step) and white water on it, drops thrown
    off the crests; it covers; then it drains back down, bubbles of air coming up through it."""
    def level(f):
        if f <= FULL0:
            return H + 20 - (H + 60) * _ease(f / FULL0)
        if f <= FULL1:
            return -40
        return -40 + (H + 80) * _ease((f - FULL1) / (N - 3 - FULL1)) ** 1.2

    xs = np.arange(W, dtype=np.float32)

    def surface(f):
        amp = 0.05 * min(W, H) * (1.0 if f < FULL0 else 0.7)
        return level(f) + amp * np.sin(xs / W * 2 * math.pi * 1.6 + 0.5 * f) + 0.5 * amp * np.sin(
            xs / W * 2 * math.pi * 3.7 - 0.8 * f)

    def cover(f):
        y = surface(f)
        rows = np.arange(H, dtype=np.float32)[:, None]
        return rows >= y[None, :]

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        y = surface(f)
        pts = np.array([(x, y[x] + 3) for x in range(0, W, 4)], np.int32)
        cv2.polylines(m, [pts], False, 1, max(3, int(0.012 * max(W, H))))
        if f > FULL1:
            for k in range(14):
                bx = (k * 97 + 13 * f) % W
                by = H - ((f - FULL1) * 18 + k * 53) % (H + 40)
                if by > level(f) + 10:
                    cv2.circle(m, (int(bx), int(by)), 3 + k % 4, 1, 1 + (k % 2))
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        if f < FULL0 and f % 2 == 0:
            y = surface(f)

            def at():
                x = float(rng.uniform(0, W))
                return x, y[int(x)] - 3, rng.uniform(-0.3, 0.3), -1.0
            _burst_drops(sim, rng, at, rng.uniform(4, 8), (2.5, 6), hold=3, n=6)
    return cover, foam, physics


def goteo(rng, W, H):
    """Paint-like drips of water run down from the top edge, of different lengths, the round ends leading; they join
    and cover; then the whole sheet slides off the bottom, its drips' tails left hanging from the top, thinning and
    letting go."""
    n = max(9, int(W / 34))
    cols = [(i / (n - 1) * W, rng.uniform(0.7, 1.25), rng.uniform(0.9, 1.3)) for i in range(n)]
    wcol = W / (n - 1) * 0.62

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        if f <= FULL0:
            for (x, sp, wd) in cols:
                L = (H + 60) * _ease(min(1.0, f / FULL0 * sp)) ** 0.9
                w = wcol * wd
                cv2.rectangle(m, (int(x - w), -5), (int(x + w), int(L - w)), 1, -1)
                cv2.circle(m, (int(x), int(L - w)), int(w), 1, -1)
            cv2.rectangle(m, (0, 0), (W, int(0.06 * H * (f / FULL0))), 1, -1)
        else:
            # The whole sheet slides off the bottom, accelerating; its top edge lags in rounded lobes (the water
            # that was highest is still draining down).
            drop = (H + 80) * _ease((f - FULL1) / (N - 3 - FULL1)) ** 1.4 if f > FULL1 else 0.0
            xs = np.arange(W)
            lag = np.zeros(W, np.float32)
            for (x, sp, wd) in cols:
                lag = np.maximum(lag, (0.12 * H * (1.4 - sp)) * np.exp(-((xs - x) / (wcol * 1.3)) ** 2))
            top = drop - lag
            rows = np.arange(H)[:, None]
            m = (rows >= top[None, :]).astype(np.uint8)
        return m.astype(bool)

    def foam(f):
        return np.zeros((H, W), bool)
    return cover, foam, None


def chorro(rng, W, H):
    """A thick jet bursts in from one edge, its head a round bulb that spreads as it hits the far side, the jet
    widening until it covers; then it is cut off at the source: its tail runs across and breaks into beads."""
    horiz = W >= H
    L, A = (W, H) if horiz else (H, W)

    def head(f):
        return -0.1 * L + 1.4 * L * _ease(f / (FULL0 - 2))

    def tail(f):
        return -0.1 * L + 1.5 * L * _ease((f - FULL1) / (N - 4 - FULL1)) ** 1.1 if f > FULL1 else -1e9

    def width(f):
        return 0.18 * A + 1.0 * A * _ease((f - 4) / (FULL0 - 4)) if f >= 4 else 0.18 * A

    def to_xy(r, a):
        return (r, a) if horiz else (a, L - r)

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        hd, tl, wd = head(f), tail(f), width(f)
        mid = A / 2 + 0.03 * A * math.sin(0.4 * f)
        r0 = max(-20.0, tl)
        if hd > r0:
            pts = [to_xy(r0, mid - wd / 2), to_xy(hd, mid - wd / 2 * 1.15), to_xy(hd, mid + wd / 2 * 1.15),
                   to_xy(r0, mid + wd / 2)]
            cv2.fillPoly(m, [np.array(pts, np.int32)], 1)
            x, y = to_xy(hd, mid)
            cv2.ellipse(m, (int(x), int(y)), (int(wd * 0.35), int(wd * 0.62)) if horiz else
                        (int(wd * 0.62), int(wd * 0.35)), 0, 0, 360, 1, -1)
            if tl > -1e8:
                x, y = to_xy(tl, mid)
                cv2.ellipse(m, (int(x), int(y)), (int(wd * 0.25), int(wd * 0.5)) if horiz else
                            (int(wd * 0.5), int(wd * 0.25)), 0, 0, 360, 0, -1)
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        if f < FULL0:
            x, y = to_xy(head(f) + 0.02 * L, A / 2)
            cv2.circle(m, (int(x), int(y)), int(0.035 * A * (0.5 + f / FULL0)), 1, -1)
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        if f < FULL0:
            def at():
                r = head(f) + 6
                a = A / 2 + rng.uniform(-0.5, 0.5) * width(f)
                x, y = to_xy(r, a)
                vx, vy = (1.0, rng.uniform(-0.8, 0.8)) if horiz else (rng.uniform(-0.8, 0.8), -1.0)
                return x, y, vx, vy
            _burst_drops(sim, rng, at, rng.uniform(5, 9), (3, 7), hold=3, n=4)
        if f > FULL1:
            def at2():
                r = tail(f) - 4
                a = A / 2 + rng.uniform(-0.45, 0.45) * width(f)
                x, y = to_xy(r, a)
                vx, vy = (0.6, 0.0) if horiz else (0.0, -0.6)
                return x, y, vx, vy
            _burst_drops(sim, rng, at2, rng.uniform(3, 6), (4, 8), hold=2, fade=0.82, n=6)
    return cover, foam, physics


def burbujas(rng, W, H):
    """Bubbles come up from below, growing as they rise and merging into one mass until it covers; then they pop one
    by one (each a quick ring of droplets) and the picture shows through the holes."""
    bs = [(rng.uniform(0, W), rng.uniform(0, 1), rng.uniform(0.7, 1.3), rng.uniform(FULL1, N - 4)) for _ in range(46)]
    R = 0.11 * min(W, H)

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        for (x, d, sz, pop) in bs:
            if f >= pop:
                continue
            u = _ease((f - 10 * d) / (FULL0 - 10 * d)) if f < FULL0 else 1.0
            y = H + R - (H * (0.15 + 0.85 * (1 - d))) * u
            r = R * sz * (0.4 + 1.3 * u)
            cv2.circle(m, (int(x), int(y)), int(r), 1, -1)
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        for (x, d, sz, pop) in bs:
            if pop <= f < pop + 2:
                u = 1.0
                y = H + R - (H * (0.15 + 0.85 * (1 - d))) * u
                cv2.circle(m, (int(x), int(y)), int(R * sz * 1.7), 1, 3)
        return m.astype(bool)
    return cover, foam, None


def gotaza(rng, W, H):
    """A giant drop falls into the picture and bursts at the bottom: its crown rises and spreads up the whole screen;
    then it all falls back down and drains out at the bottom."""
    cx = W / 2
    R = 0.16 * min(W, H)
    HIT = 7
    lobes = _lobes(rng, 1.4)

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        if f < HIT:
            y = -R + (H - 0 + R) * (f / HIT) ** 1.4
            cv2.ellipse(m, (int(cx), int(y)), (int(R * 0.92), int(R * 1.12)), 0, 0, 360, 1, -1)
        elif f <= FULL1:
            u = _ease((f - HIT) / (FULL0 - HIT))
            r = (H * 1.35 + W * 0.3) * u
            cv2.fillPoly(m, [_wobble_poly(cx, H + 0.1 * r, r, f, lobes, 1.15)], 1)
        else:
            u = _ease((f - FULL1) / (N - 3 - FULL1)) ** 1.3
            top = -20 + (H + 60) * u
            rows = np.arange(H)[:, None]
            xs = np.arange(W)[None, :]
            m = (rows >= top + 0.04 * H * np.sin(xs / W * 7 + f)).astype(np.uint8)
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        if HIT <= f < FULL0:
            cv2.ellipse(m, (int(cx), int(H)), (int(0.4 * W * _ease((f - HIT) / 6)), int(0.06 * H)), 0, 180, 360, 1, -1)
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        if f == HIT:
            sim.ones_from, sim.ones_until = f, f + 5
        if HIT <= f < FULL0 and f % 2 == 1:
            def at():
                a = rng.uniform(math.pi * 1.05, math.pi * 1.95)
                r = (H * 1.35 + W * 0.3) * _ease((f - HIT) / (FULL0 - HIT)) * 1.15 + 6
                return cx + r * math.cos(a), H + 1.15 * r * math.sin(a) + 0.1 * r, math.cos(a), math.sin(a)
            _burst_drops(sim, rng, at, rng.uniform(6, 10), (4, 8), hold=3, n=6)
    return cover, foam, physics


def cortina(rng, W, H):
    """A waterfall's curtain drops over the picture (study, part 2 § 7): its lip appears at the top and the falling
    front comes down accelerating, ragged into fingers, white where it gets thin; it covers; then the water stops
    and the curtain's top falls away down the screen, foam boiling where it lands."""
    n = max(10, int(W / 26))
    fingers = [(i / (n - 1), rng.uniform(0.82, 1.18)) for i in range(n)]
    xs = np.arange(W, dtype=np.float32)

    def front(f):
        base = (H + 0.25 * H) * (f / FULL0) ** 1.7 if f <= FULL0 else 2 * H
        y = np.full(W, base, np.float32)
        for (u, sp) in fingers:
            y = np.maximum(y, base * sp * np.exp(-((xs - u * W) / (W / n * 0.45)) ** 2))
        return y

    def top(f):
        return (H + 60) * ((f - FULL1) / (N - 3 - FULL1)) ** 1.7 - 20 if f > FULL1 else -50.0

    def cover(f):
        rows = np.arange(H, dtype=np.float32)[:, None]
        return (rows <= front(f)[None, :]) & (rows >= top(f))

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        if f < FULL0:
            # White where the curtain is thin: along its ragged front.
            fy = front(f)
            pts = np.array([(x, fy[x] - 6) for x in range(0, W, 3)], np.int32)
            cv2.polylines(m, [pts], False, 1, max(3, int(0.014 * H)))
            # Streaks running down inside it (they move faster further down).
            for k in range(14):
                x = int((k + 0.5) / 14 * W + 6 * math.sin(k))
                y0 = (f * 9 + k * 37) % max(1, int(fy[x]) + 1)
                cv2.line(m, (x, int(y0)), (x, int(min(fy[x] - 10, y0 + 18 + y0 * 0.15))), 1, 2)
        else:
            t = top(f)
            if t > 0:
                cv2.line(m, (0, int(t + 5)), (W, int(t + 5)), 1, max(3, int(0.012 * H)))
        return m.astype(bool)
    return cover, foam, None


def remolino(rng, W, H):
    """A whirlpool: spiral arms of water wind in from the edges toward the middle, the inner part turning much faster
    (study, part 2 § 9: it is not a turning disc), thickening until they cover; then they unwind and thin out from
    the middle, white lines of foam spinning off."""
    cx, cy = W / 2, H / 2
    R = math.hypot(W, H) / 2 + 20
    arms = 4

    def mask(f, thick):
        m = np.zeros((H, W), np.uint8)
        for a in range(arms):
            pts = []
            for r in np.linspace(8, R, 90):
                ang = 2 * math.pi * a / arms + 0.9 * f * (60 / (r + 30)) * 0.15 + 2.2 * math.log(r / 8 + 1)
                pts.append((cx + r * math.cos(ang), cy + r * math.sin(ang) * (H / W if W > H else 1.0)))
            for (x, y), r in zip(pts, np.linspace(8, R, 90)):
                w = thick * (0.3 + 0.7 * r / R)
                if w > 0.8:
                    cv2.circle(m, (int(x), int(y)), int(w), 1, -1)
        return m

    def thick(f):
        if f <= FULL0:
            return 0.32 * min(W, H) * _ease(f / FULL0)
        if f <= FULL1:
            return 0.4 * min(W, H)
        return 0.32 * min(W, H) * (1 - _ease((f - FULL1) / (N - 3 - FULL1)))

    def cover(f):
        return mask(f, thick(f)).astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        th = thick(f)
        if th > 4:
            inner = mask(f + 1.5, max(1.0, th * 0.045))
            m |= inner
        return m.astype(bool)
    return cover, foam, None


def mancha(rng, W, H):
    """Splashes of water land here and there and spread, joining into one sheet (they melt into each other) until
    they cover; then holes open in the sheet, grow and join, and it dries away."""
    spots = [(rng.uniform(0.05, 0.95) * W, rng.uniform(0.05, 0.95) * H, rng.uniform(0, 8), rng.uniform(0.7, 1.3))
             for _ in range(9)]
    holes = [(rng.uniform(0, W), rng.uniform(0, H), rng.uniform(0, 6), rng.uniform(0.7, 1.3)) for _ in range(9)]
    D = math.hypot(W, H)
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)

    def field(items, f, start, span):
        fld = np.zeros((H, W), np.float32)
        for (x, y, t0, sz) in items:
            u = _ease((f - start - t0) / span)
            r = 0.3 * D * sz * u
            if r > 1:
                fld += r * r / ((xs - x) ** 2 + (ys - y) ** 2 + 1)
        return fld

    def cover(f):
        if f <= FULL1:
            return field(spots, f, 0, FULL0 - 4) > 1.0
        return ~(field(holes, f, FULL1, N - 2 - FULL1) > 1.0)

    def physics(sim, f):
        sim._f = f
        for (x, y, t0, sz) in spots:
            if int(t0) == f:
                sim.ones_from, sim.ones_until = f, f + 3

                def at(x=x, y=y):
                    a = rng.uniform(0, 2 * math.pi)
                    return x + 20 * math.cos(a), y + 20 * math.sin(a), math.cos(a), math.sin(a)
                _burst_drops(sim, rng, at, rng.uniform(5, 9), (3, 7), hold=3, n=7)
    return cover, None, physics


def choque(rng, W, H):
    """Two waves come in from both sides, their faces leaning in with curling crests; they meet in the middle and the
    water shoots up into a wall that covers; then the waves draw back out to both sides, foam left where they met."""
    horiz = W >= H
    L, A = (W, H) if horiz else (H, W)
    acr = np.linspace(0, 1, 90)

    def fronts(f):
        if f <= FULL0:
            u = _ease(f / (FULL0 - 4))
            pos = -0.12 * L + 0.66 * L * u
        else:
            u = _ease((f - FULL1) / (N - 3 - FULL1))
            pos = 0.54 * L - 0.7 * L * u
        lean = 0.14 * L * acr ** 2.0                                   # the crest (far side) leans in
        wav = 0.02 * L * np.sin(8 * acr + 0.5 * f)
        return pos + lean + wav

    def to_xy(run, a):
        return (run, A - a) if horiz else (a, run)

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        fr = fronts(f)
        for side in (0, 1):
            run = fr if side == 0 else L - fr
            edge = [to_xy(r, a * A * 1.02) for r, a in zip(run, acr)]
            far = [to_xy(-40 if side == 0 else L + 40, A * 1.05), to_xy(-40 if side == 0 else L + 40, -10)]
            cv2.fillPoly(m, [np.array(edge[::-1] + far[::-1] if False else edge + far[::-1][::-1], np.int32)], 1)
        if 10 <= f <= FULL0:
            # Where they meet the water climbs into a wall.
            k = _ease((f - 10) / (FULL0 - 10))
            w = 0.25 * L * k + 0.05 * L
            x0, x1 = L / 2 - w, L / 2 + w
            pts = [to_xy(x0, 0), to_xy(x1, 0), to_xy(x1, A * 1.1), to_xy(x0, A * 1.1)]
            cv2.fillPoly(m, [np.array(pts, np.int32)], 1)
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        fr = fronts(f)
        for side in (0, 1):
            run = fr - 0.015 * L if side == 0 else L - fr + 0.015 * L
            pts = [to_xy(r, a * A) for r, a in zip(run, acr)]
            cv2.polylines(m, [np.array(pts, np.int32)], False, 1, max(3, int(0.012 * L)))
        if f > FULL1:
            u = _ease((f - FULL1) / (N - 3 - FULL1))
            for k in range(9):
                r = L / 2 + (k - 4) * 0.03 * L
                a = (k * 0.11 + 0.05) * A
                x, y = to_xy(r, a)
                cv2.circle(m, (int(x), int(y)), max(1, int(0.03 * A * (1 - u))), 1, -1)
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        if 10 <= f < FULL0:
            def at():
                x, y = to_xy(L / 2 + rng.uniform(-0.05, 0.05) * L, A * rng.uniform(0.4, 0.9))
                vx, vy = (rng.uniform(-0.5, 0.5), -1.0) if horiz else (1.0, rng.uniform(-0.5, 0.5))
                return x, y, vx, vy
            _burst_drops(sim, rng, at, rng.uniform(7, 11), (3, 7), hold=3, n=5)
    return cover, foam, physics


def lateral(rng, W, H):
    """A splash thrown in from one side: the water crosses as a fan that opens out with a lobed front, droplets flying
    ahead, until it covers; then its back edge runs across after it, breaking up into drops."""
    horiz = W >= H
    lobes = _lobes(rng, 1.3)
    ox, oy = (-0.15 * W, 0.55 * H) if horiz else (0.5 * W, 1.15 * H)
    D = math.hypot(W, H) * 1.35

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        r = D * _ease(f / FULL0) ** 0.85 if f <= FULL1 else D * 1.2
        cv2.fillPoly(m, [_wobble_poly(ox, oy, r, f, lobes, 0.9)], 1)
        if f > FULL1:
            rh = D * 1.15 * _ease((f - FULL1) / (N - 3 - FULL1)) ** 1.3
            cv2.fillPoly(m, [_wobble_poly(ox, oy, rh, f, lobes, 0.9)], 0)
        return m.astype(bool)

    def physics(sim, f):
        sim._f = f
        if f < FULL0 and f % 2 == 0:
            r = D * _ease(f / FULL0) ** 0.85

            def at():
                a = math.atan2(H / 2 - oy, W / 2 - ox) + rng.uniform(-0.9, 0.9)
                return ox + r * math.cos(a), oy + 0.9 * r * math.sin(a), math.cos(a), math.sin(a)
            _burst_drops(sim, rng, at, rng.uniform(6, 10), (3, 7), hold=3, n=6)
        if f > FULL1 and f % 2 == 1:
            rh = D * 1.15 * _ease((f - FULL1) / (N - 3 - FULL1)) ** 1.3

            def at2():
                a = math.atan2(H / 2 - oy, W / 2 - ox) + rng.uniform(-0.9, 0.9)
                return ox + (rh + 10) * math.cos(a), oy + 0.9 * (rh + 10) * math.sin(a), math.cos(a), math.sin(a)
            _burst_drops(sim, rng, at2, rng.uniform(3, 6), (4, 8), hold=2, fade=0.82, n=6)
    return cover, None, physics


def charco(rng, W, H):
    """Seen from above, water spills from a point and spreads in lobes (the front catches on the floor, study part 1
    § 6), slowing as it goes, until it covers; then it dries — the thin parts first, in patches that open and join."""
    cx, cy = W * 0.35, H * 0.4
    lobes = _lobes(rng, 2.2)
    dry = [(rng.uniform(0, W), rng.uniform(0, H), rng.uniform(0, 7), rng.uniform(0.6, 1.4)) for _ in range(11)]
    D = math.hypot(W, H) * 1.1
    ys, xs = np.mgrid[0:H, 0:W].astype(np.float32)

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        r = D * _ease(f / FULL0) ** 0.85
        cv2.fillPoly(m, [_wobble_poly(cx, cy, r, 0.0, lobes, 1.0, n=140)], 1)
        if f > FULL1:
            fld = np.zeros((H, W), np.float32)
            for (x, y, t0, sz) in dry:
                rr = 0.42 * math.hypot(W, H) * sz * _ease((f - FULL1 - t0) / (N - 6 - FULL1))
                if rr > 1:
                    fld += rr * rr / ((xs - x) ** 2 + (ys - y) ** 2 + 1)
            m[fld > 1.0] = 0
        return m.astype(bool)
    return cover, None, None


def lluvia(rng, W, H):
    """It starts to rain, harder and harder, until the water runs down the screen in a sheet that covers; then the
    sheet washes down and off, the last of the rain thinning out."""
    streaks = [(rng.uniform(0, W), rng.uniform(0, 1), rng.uniform(0.7, 1.3), rng.uniform(0, 1)) for _ in range(220)]

    def cover(f):
        m = np.zeros((H, W), np.uint8)
        dens = _ease(f / (FULL0 - 6)) if f <= FULL1 else 1 - _ease((f - FULL1) / (N - 6 - FULL1))
        for (x, ph, sz, order) in streaks:
            if order > dens:
                continue
            L = 0.08 * H * sz
            y = ((f * 0.09 * sz + ph) % 1.0) * (H + L) - L
            cv2.line(m, (int(x), int(y)), (int(x - 0.12 * L), int(y + L)), 1, max(1, int(1.6 * sz)))
        # The running sheet: comes down from the top, then washes down and off.
        if f > 8:
            if f <= FULL1:
                sheet = (H + 40) * _ease((f - 8) / (FULL0 - 8)) ** 1.3
                top = -10
            else:
                sheet = H + 60
                top = (H + 60) * _ease((f - FULL1) / (N - 4 - FULL1)) ** 1.4
            xs = np.arange(W)
            edge = sheet + 0.04 * H * np.sin(xs / W * 13 + f)
            rows = np.arange(H)[:, None]
            m |= ((rows <= edge[None, :]) & (rows >= top)).astype(np.uint8)
        return m.astype(bool)
    return cover, None, None


def tubo(rng, W, H):
    """Through the barrel of a wave: the water closes in from the edges as a ring, spinning (streaks of foam running
    round it), until the opening shuts; then it opens again from the middle and the ring slides away past the
    edges, as if coming out of the tube."""
    cx, cy = W / 2, H / 2
    R = math.hypot(W, H) / 2 + 10
    lobes = _lobes(rng, 0.8)

    def hole(f):
        if f <= FULL0:
            return R * (1 - _ease(f / FULL0)) + 0.0
        if f <= FULL1:
            return 0.0
        return R * 1.2 * _ease((f - FULL1) / (N - 3 - FULL1)) ** 1.2

    def cover(f):
        m = np.ones((H, W), np.uint8)
        h = hole(f)
        if h > 2:
            cv2.fillPoly(m, [_wobble_poly(cx, cy, h, f * 2, lobes, H / W if W > H else W / H * 1.0, n=120)], 0)
        if f < 6:
            # It begins as a ring just at the edges.
            m &= ~(_ring_inside(W, H, R * (1.0 + 0.05 * (6 - f)))).astype(np.uint8) | m
        return m.astype(bool)

    def foam(f):
        m = np.zeros((H, W), np.uint8)
        h = hole(f)
        for k in range(10):
            a0 = 2 * math.pi * k / 10 + 0.35 * f
            r0 = h + 14 + 18 * (k % 3)
            pts = [(cx + (r0 + 3 * j) * math.cos(a0 + 0.05 * j), cy + (r0 + 3 * j) * math.sin(a0 + 0.05 * j) *
                    (H / W if W > H else 1.0)) for j in range(8)]
            cv2.polylines(m, [np.array(pts, np.int32)], False, 1, 3)
        return m.astype(bool)
    return cover, foam, None


def _ring_inside(W, H, r):
    m = np.zeros((H, W), np.uint8)
    cv2.ellipse(m, (W // 2, H // 2), (int(r), int(r * (H / W if W > H else 1.0))), 0, 0, 360, 1, -1)
    return m.astype(bool)


DESIGNS = {"salpicon": (salpicon, "salpicón que cubre"), "ola": (ola, "ola que barre"), "sube": (sube, "agua que sube"),
           "goteo": (goteo, "goteo que baja"), "chorro": (chorro, "chorro que cruza"),
           "burbujas": (burbujas, "burbujas"), "gotaza": (gotaza, "gota gigante"),
           "cortina": (cortina, "cortina de agua"), "remolino": (remolino, "remolino"), "mancha": (mancha, "manchas de agua"),
           "choque": (choque, "olas que chocan"), "lateral": (lateral, "salpicón de costado"),
           "charco": (charco, "charco que se extiende"), "lluvia": (lluvia, "lluvia que tapa"), "tubo": (tubo, "tubo de ola")}


def _register_all():
    for key, (fn, es) in DESIGNS.items():
        for suffix, (W, H), label in (("", (640, 360), ""), ("_v", (360, 640), " (vertical)")):
            def make(rng, fn=fn, W=W, H=H):
                cover, foam, physics = fn(rng, W, H)
                return _make(rng, W, H, cover, foam, physics)
            register(f"tr_{key}{suffix}", make, f"Transición: {es}{label}")


_register_all()
