"""Section B of the 150 water effects: splashes and thrown water (docs/estudio-agua/plan-150.md)."""

from __future__ import annotations

import math

import cv2
import numpy as np

import vfx_liquid_gen as g
from vfx_liquid_gen import Sim, _disc_chain, _ease, _splash_sheets
from vfx_water import Pool, register


# --------------------------------------------------------------------------------------- a flying sheet of water
def _sheet(s: Sim, rng, origin, base_deg, spread_deg, v0, v_spread, t_break, cols=22, rows=14, grav=None,
           holes=5, fingers=7, start=0, r_drop=5.5, thick_rim=1.25, life=16, fade=0.9):
    """Water thrown as a sheet (study, part 1 § 5: sheet → thick rim → threads → drops). Each point of the sheet is a
    piece of water launched at `start` from `origin`: s along the throw (0 tail … 1 head, the head faster), a across
    (-1 … 1, the fan widening toward the head). Until t_break the sheet is drawn as a mesh (holes open in it, the
    head's rim pulls into fingers); then every point becomes a drop linked to its neighbours, and the threads snap by
    themselves into strands and beads. Returns the raster contribution f -> mask."""
    gv = s.gravity if grav is None else grav
    ox, oy = origin
    hole_list = [(rng.uniform(0.25, 0.9), rng.uniform(-0.8, 0.8), rng.uniform(0.07, 0.14), rng.uniform(0.35, 0.7))
                 for _ in range(holes)]
    fing = [(rng.uniform(-0.95, 0.95), rng.uniform(0.08, 0.2)) for _ in range(fingers)]

    def vel(sv, av):
        ang = math.radians(base_deg + spread_deg * av * (0.35 + 0.65 * sv))
        sp = v0 * (1 - v_spread + v_spread * sv)
        for (fa, fl) in fing:                              # fingers: a little faster than the rim around them
            if abs(av - fa) < 0.06:
                sp *= 1 + fl * sv ** 4
        return sp * math.cos(ang), -sp * math.sin(ang)

    def pos(sv, av, t):
        vx, vy = vel(sv, av)
        return ox + vx * t, oy + vy * t + 0.5 * gv * t * t

    S = np.linspace(0, 1, cols)
    A = np.linspace(-1, 1, rows)
    state = {"done": False}

    def in_hole(sv, av, t):
        for (hs, ha, hr, h0) in hole_list:
            grow = max(0.0, (t / t_break - h0) / (1 - h0))
            if grow > 0 and ((sv - hs) / hr) ** 2 + ((av - ha) / (hr * 2.2)) ** 2 < grow ** 1.5:
                return True
        return False

    def raster(f):
        m = np.zeros((s.h, s.w), np.uint8)
        t = f - start
        if t <= 0 or t > t_break:
            return m.astype(bool)
        grid = [[pos(sv, av, t) for av in A] for sv in S]
        for i in range(cols - 1):
            for j in range(rows - 1):
                sv, av = (S[i] + S[i + 1]) / 2, (A[j] + A[j + 1]) / 2
                if in_hole(sv, av, t):
                    continue
                q = np.array([grid[i][j], grid[i + 1][j], grid[i + 1][j + 1], grid[i][j + 1]], np.int32)
                cv2.fillConvexPoly(m, q, 1)
        # The thick rim at the head: a rounded bead line along it.
        rim = [grid[-1][j] for j in range(rows)]
        for (x, y) in rim:
            cv2.circle(m, (int(x), int(y)), int(r_drop * thick_rim * min(1.0, t / 4 + 0.3)), 1, -1)
        return cv2.GaussianBlur(m.astype(np.float32), (0, 0), 1.2) > 0.5

    def breakup(sim, f):
        t = f - start
        if state["done"] or t != t_break:
            return
        state["done"] = True
        idx = {}
        for i, sv in enumerate(S[::2]):
            for j, av in enumerate(A[::2]):
                if in_hole(sv, av, t):
                    continue
                x, y = pos(sv, av, t)
                vx, vy = vel(sv, av)
                rim = sv > 0.95 or abs(av) > 0.95
                k = sim.add(x, y, vx, vy + gv * t, r_drop * (thick_rim if rim else 1.0) * rng.uniform(0.85, 1.15),
                            born=f, hold=life + int(rng.integers(0, max(2, life * 3 // 4))), fade=fade, drag=0.012)
                idx[i, j] = k
        for (i, j), k in idx.items():
            for di, dj in ((1, 0), (0, 1)):
                n = idx.get((i + di, j + dj))
                if n is None:
                    continue
                along = di == 1
                # Across, the thin sheet tears at once (no rungs left between the strands); along, the strands
                # hold a while and neck into beads.
                sim.link(k, n, snap=rng.uniform(1.2, 1.8) if along else rng.uniform(1.0, 1.08), pull=0.02,
                         recoil=0.6, satellite=along)
                # Linked at their present distance: they only have to stretch a little more to tear.
        sim.ones_from, sim.ones_until = f, f + 3

    s.hooks.append(breakup)
    return raster


def _with_rasters(s: Sim, rasters):
    def frame(f):
        m = np.zeros((s.h, s.w), bool)
        for r in rasters:
            m |= r(f)
        return m, np.zeros((s.h, s.w), bool)
    s.raster = frame


def lanzada(rng):
    """Water thrown from a glass: it comes in from the left as a sheet fanning out, holes open, the head's rim pulls
    into fingers; the sheet becomes strands of beads that snap into drops flying on in arcs and fading."""
    s = Sim(680, 400, 70, gravity=0.34, rng=rng)
    r = _sheet(s, rng, (-20, 330), 36, 40, 18.0, 0.5, 19, cols=24, rows=16)
    _with_rasters(s, [r])
    return s


def lanzada_balde(rng):
    """A bucket thrown: much more water, a wide heavy sheet that opens slower, sags sooner and breaks into bigger
    pieces."""
    s = Sim(680, 400, 70, gravity=0.5, rng=rng)
    r = _sheet(s, rng, (-40, 340), 42, 44, 16.0, 0.5, 19, cols=26, rows=18, holes=8, fingers=9, r_drop=7.5)
    _with_rasters(s, [r])
    return s


def sacudida(rng):
    """Water shaken off the fingers (study, part 1 § 5): a few short threads fly out in a fan, one from each finger,
    break into 2–6 drops each, and a fine mist goes with them."""
    s = Sim(460, 340, 50, gravity=0.5, rng=rng)
    ox, oy = 60, 250
    for k in range(5):
        ang = math.radians(15 + 14 * k + rng.uniform(-4, 4))
        sp = rng.uniform(11, 14)
        prev = None
        for j in range(6):
            u = j / 5
            d = s.add(ox + 6 * k, oy - 4 * k, sp * (1 - 0.35 * u) * math.cos(ang), -sp * (1 - 0.35 * u) * math.sin(ang),
                      5.0 - 2.2 * u + rng.uniform(-0.4, 0.4), born=0, hold=14, fade=0.9, drag=0.01)
            if prev is not None:
                s.link(prev, d, snap=rng.uniform(1.6, 2.6), pull=0.03, recoil=1.0)
            prev = d
    for _ in range(40):
        ang = math.radians(rng.uniform(10, 80))
        sp = rng.uniform(6, 13)
        s.add(ox, oy, sp * math.cos(ang), -sp * math.sin(ang), rng.uniform(0.9, 1.7), hold=4, fade=0.86, drag=0.05)
    return s


def salpicon_lateral(rng):
    """A blow from the side: for a drawing or two the water is a long smear, then it opens as a fan thrown up and
    forward from where it was hit, breaking into drops."""
    s = Sim(560, 340, 50, gravity=0.55, rng=rng)
    r = _sheet(s, rng, (120, 300), 48, 26, 17.0, 0.55, 9, cols=18, rows=12, holes=4, fingers=8, r_drop=5.0, start=2)

    def smear(f):
        m = np.zeros((s.h, s.w), np.uint8)
        if f < 3:
            cv2.ellipse(m, (int(40 + 35 * f), 300), (int(60 + 20 * f), 9), 0, 0, 360, 1, -1)
        return m.astype(bool)
    _with_rasters(s, [r, smear])
    return s


def chapuzon(rng):
    """Something big plunges into the water: a tall thick crown with heavy fingers, a thick jet, big drops thrown
    out, and rings that run to the edges of the pool."""
    s = Sim(520, 400, 96, gravity=0.42, rng=rng)
    p = Pool(s, 260, 300, 245, 42, 16, rng, ring_life=56)
    p.impact(0, 0, 18, 21.0, height=1.15, fall=18, v0=7.0)
    return s


def globo_agua(rng):
    """A water balloon bursts in the air: the skin is gone in a drawing and for an instant the water keeps the ball's
    shape; then it falls, sagging, tearing into strands and drops."""
    s = Sim(420, 460, 62, gravity=0.5, rng=rng)
    cx, cy, R = 210, 150, 64
    POP = 10
    pts = {}

    def ball(f):
        m = np.zeros((s.h, s.w), np.uint8)
        if f < POP:
            # The balloon: round, a little heavier at the bottom, wobbling as it flies in.
            w = 0.04 * math.sin(f * 1.3)
            cv2.ellipse(m, (cx, int(cy - 6 + f)), (int(R * (1 + w)), int(R * (1.05 - w))), 0, 0, 360, 1, -1)
            cv2.ellipse(m, (cx, int(cy - R - 4 + f)), (7, 9), 0, 0, 360, 1, -1)
        return m.astype(bool)

    def burst(sim, f):
        if f != POP:
            return
        sim.ones_from, sim.ones_until = f, f + 4
        step = 13
        for x in range(cx - R, cx + R + 1, step):
            for y in range(cy - R, cy + R + 1, step):
                d = math.hypot(x - cx, y - cy)
                if d > R - 4:
                    continue
                k = sim.add(x + rng.uniform(-2, 2), y + POP - 6 + rng.uniform(-2, 2),
                            (x - cx) * 0.06 + rng.uniform(-0.5, 0.5), (y - cy) * 0.035 + 0.6 + rng.uniform(-0.5, 0.5), 9.5, born=f, hold=26 + int(rng.integers(0, 12)), fade=0.9,
                            drag=0.01)
                pts[x, y] = k
        for (x, y), k in pts.items():
            for dx, dy in ((step, 0), (0, step)):
                n = pts.get((x + dx, y + dy))
                if n is not None:
                    sim.link(k, n, snap=rng.uniform(1.2, 1.7), pull=0.03, recoil=0.7)
        for k in range(18):
            a = 2 * math.pi * k / 18
            sim.add(cx + R * math.cos(a), cy + POP - 6 + R * math.sin(a), 4 * math.cos(a), 4 * math.sin(a) - 1,
                    rng.uniform(2.0, 3.0), born=f, hold=3, fade=0.84, drag=0.03)
    s.hooks.append(burst)
    s.raster = lambda f: (ball(f), np.zeros((s.h, s.w), bool))
    return s


def salpicon_pared(rng):
    """Water thrown against a wall (the right edge): it flattens and spreads up and down the wall as a sheet, a fan of
    drops bouncing back off it; then it runs down the wall in streaks that thin and drip."""
    s = Sim(520, 420, 72, gravity=0.5, rng=rng)
    HIT = 8
    wx, wy = 505, 190
    streams = [(rng.uniform(-1, 1), rng.uniform(0.7, 1.3)) for _ in range(7)]
    blob = s.add(30, 230, 59.0 / 1.0 * 0.0 + 59.0, -2.0, 22.0, drag=0.0)
    s.drops[blob].weight = 0.2

    def wall(f):
        m = np.zeros((s.h, s.w), np.uint8)
        t = f - HIT
        if t >= 0:
            spread = _ease(t / 6.0)
            shrink = _ease((t - 10) / 30.0)
            h = 150 * spread * (1 - 0.5 * shrink)
            w = 44 * spread * (1 - shrink) + 8
            cv2.ellipse(m, (wx + 12, wy), (int(w), int(h)), 0, 0, 360, 1, -1)
            for (u, sp) in streams:
                L = (t - 6) * 7 * sp if t > 6 else 0
                if L > 0:
                    x = wx + 2 - 4 * (1 - abs(u))
                    y0 = wy + u * h * 0.8
                    wd = 8.0 * (1 - shrink) + 2.5
                    _disc_chain(m, [(x, y0, wd), (x, min(s.h + 20, y0 + L), wd * 0.6)])
        return m.astype(bool)

    def hit(sim, f):
        if f == HIT:
            sim.drops[blob].r = 0.0
            sim.ones_from, sim.ones_until = f, f + 4
            for _ in range(16):
                a = math.radians(rng.uniform(110, 250))
                sp = rng.uniform(4, 9)
                sim.add(wx - 6, wy + rng.uniform(-40, 40), sp * math.cos(a), sp * math.sin(a) - 1.5,
                        rng.uniform(2.5, 6.0), born=f, hold=8, fade=0.88, drag=0.02)
    s.hooks.append(hit)
    s.raster = lambda f: (wall(f), np.zeros((s.h, s.w), bool))
    return s


def salpicon_arriba(rng):
    """A plume shoots up from below: several columns side by side, the middle ones tallest, they slow, hang at the top,
    their tops break into drops, and it all comes down as rain and fades."""
    s = Sim(420, 520, 70, gravity=0.42, rng=rng)
    for k in range(7):
        x = 210 + (k - 3) * 22 + rng.uniform(-4, 4)
        top = 1 - abs(k - 3) / 4
        prev = None
        for j in range(10):
            u = j / 9
            v = (13.0 + 6.0 * top) * (1 - 0.55 * u)
            d = s.add(x + rng.uniform(-2, 2), 540 + 4 * j, rng.uniform(-0.4, 0.4) + (k - 3) * 0.25, -v,
                      8.0 - 3.0 * u + rng.uniform(-0.5, 0.5), born=int(j / 3), hold=26 + int(rng.integers(0, 10)),
                      fade=0.92, drag=0.008)
            if prev is not None:
                s.link(prev, d, snap=rng.uniform(1.8, 2.8), pull=0.02, recoil=0.8)
            prev = d
    return s


def _ground_wings(s, rng, x, y, f0, power=1.0, low=True, t_break=9, life=16, fade=0.9):
    """Two wings of water thrown out low to both sides from a point on the ground (a step in a puddle)."""
    rs = []
    for side in (-1, 1):
        base = 90 - side * (64 if low else 42)
        rs.append(_sheet(s, rng, (x + side * 8, y - 4), base, 16, 11.0 * power, 0.5, t_break, cols=14, rows=8, holes=3,
                         fingers=5, r_drop=3.2 * power, start=f0, life=life, fade=fade))
    return rs


def charco_pisada(rng):
    """A foot comes down in a puddle: the water is pushed out in two low wings to both sides, their rims breaking
    into drops; the puddle shudders and settles."""
    s = Sim(560, 300, 50, gravity=0.55, rng=rng)
    y = 250

    def puddle(f):
        m = np.zeros((s.h, s.w), np.uint8)
        dip = 0.35 if 4 <= f < 9 else 1.0
        cv2.ellipse(m, (280, y), (int(170 + 6 * math.sin(f * 0.7) * math.exp(-f / 20)), max(2, int(9 * dip))), 0, 0,
                    360, 1, -1)
        return m.astype(bool)
    rs = _ground_wings(s, rng, 280, y, 4)
    _with_rasters(s, rs + [puddle])
    return s


def cubeta_suelo(rng):
    """Water thrown down onto the floor: the mass lands, flattens and runs out along the floor in lobes, slowing; its
    edge throws a few low drops; then it stops, a thin puddle with a rounded rim."""
    s = Sim(620, 300, 60, gravity=0.6, rng=rng)
    floor = 268
    lobes = [(rng.uniform(-1, 1), rng.uniform(0.6, 1.2)) for _ in range(6)]
    HIT = 7
    mass = s.add(120, 40, 10.0, 6.0, 30.0, drag=0.0)

    def run(f):
        m = np.zeros((s.h, s.w), np.uint8)
        t = f - HIT
        if t >= 0:
            L = 260 * _ease(t / 20.0) ** 0.7
            hgt = 26 * (1 - _ease(t / 14.0)) + 6
            cx = 200 + 0.45 * L
            cv2.ellipse(m, (int(cx), floor - 2), (int(40 + L * 0.55), int(hgt)), 0, 180, 360, 1, -1)
            cv2.rectangle(m, (int(cx - 40 - L * 0.55), floor - 3), (int(cx + 40 + L * 0.55), floor + 2), 1, -1)
            for (u, sp) in lobes:
                lx = cx + (40 + L * 0.55) * (0.9 if u > 0 else -0.9) + u * 14
                cv2.ellipse(m, (int(lx), floor - 2), (int(14 * sp + 4), int(7 + hgt * 0.4)), 0, 180, 360, 1, -1)
        return m.astype(bool)

    def hit(sim, f):
        if f == HIT:
            sim.drops[mass].r = 0.0
            sim.ones_from, sim.ones_until = f, f + 4
            for side in (-1, 1):
                for _ in range(7):
                    a = math.radians(rng.uniform(15, 50))
                    sp = rng.uniform(5, 10)
                    sim.add(200 + side * 40, floor - 10, side * sp * math.cos(a) + 3, -sp * math.sin(a),
                            rng.uniform(2.5, 5.5), born=f, hold=8, fade=0.88, drag=0.02)
    s.hooks.append(hit)
    s.raster = lambda f: (run(f), np.zeros((s.h, s.w), bool))
    return s


def rocio_spray(rng):
    """A spray bottle: each squeeze throws a cone of very fine droplets that barely fall — they drift on with the air,
    spreading, and fade (study, part 1 § 5: spray is a cloud, not falling drops)."""
    s = Sim(560, 320, 64, gravity=0.05, rng=rng)
    for burst in (0, 30):
        for _ in range(130):
            a = math.radians(rng.uniform(-22, 22))
            sp = rng.uniform(8, 17)
            d0 = rng.uniform(0, 40)
            s.add(20 + d0 * math.cos(a), 170 + d0 * math.sin(a), sp * math.cos(a), sp * math.sin(a),
                  rng.uniform(1.3, 3.0), born=burst + int(rng.integers(0, 8)), hold=int(rng.integers(10, 22)), fade=0.9,
                  drag=0.07)
    return s


def estallido_radial(rng):
    """A burst in all directions from one point (to mark something): a ring sheet thrown out, its rim breaking into a
    crown of drops that fly out and fall a little, fading."""
    s = Sim(460, 460, 48, gravity=0.18, rng=rng)
    rs = []
    for k in range(6):
        rs.append(_sheet(s, rng, (230, 230), 60 * k + rng.uniform(-6, 6), 26, 12.0, 0.6, 8, cols=12, rows=8, holes=2,
                         fingers=4, r_drop=4.2, grav=0.18, start=1))
    _with_rasters(s, rs)
    s.ones_from, s.ones_until = 0, 4
    return s


def doble_salpicon(rng):
    """Two drops fall one after the other on the same spot: the second lands in the first one's splash, which throws
    a bigger, messier one."""
    floor = 300.0
    s = Sim(460, 330, 70, gravity=0.7, floor=floor, rng=rng)
    cx = 230.0
    d1 = s.add(cx, -40, 0, 9.0, 12.0, drag=0.0)
    d2 = s.add(cx + 3, -40, 0, 9.0, 15.0, born=16, drag=0.0)
    state = {1: False, 2: False}

    def hit(sim, f):
        for key, d in ((1, d1), (2, d2)):
            dr = sim.drops[d]
            if not state[key] and sim.live(dr, f) and dr.y + dr.r * dr.sy >= floor - 4:
                state[key] = True
                dr.r = 0.0
                sim.ones_from, sim.ones_until = f, f + 4
                _splash_sheets(sim, cx, floor, f, rng, power=0.8 if key == 1 else 1.2)
    s.hooks.append(hit)
    return s


def salpicon_vaso(rng):
    """Something drops into a full glass (the water shows its shape): it hits, the water jumps up out of the top in a
    crown, spills over the rim and runs down the outside in streams."""
    s = Sim(360, 480, 70, gravity=0.55, rng=rng)
    gx0, gx1, gtop, gbot = 110, 250, 220, 450
    HIT = 10
    drop = s.add(180, -30, 0, 14.0, 18.0, drag=0.0)
    streams = [(-1, rng.uniform(0.8, 1.2)), (-1, rng.uniform(0.6, 1.0)), (1, rng.uniform(0.8, 1.2)),
               (1, rng.uniform(0.6, 1.0))]

    def glass(f):
        m = np.zeros((s.h, s.w), np.uint8)
        t = f - HIT
        level = gtop + (8 if 0 <= t < 6 else 0)
        cv2.rectangle(m, (gx0, int(level)), (gx1, gbot), 1, -1)
        if t >= 0:
            rise = _ease(t / 5.0)
            sink = _ease((t - 7) / 9.0)
            h = 70 * rise * (1 - sink)
            if h > 2:
                for k in range(9):
                    x = gx0 + 10 + k * (gx1 - gx0 - 20) / 8
                    hh = h * (0.6 + 0.4 * math.sin(k * 1.7) ** 2)
                    lean = (x - 180) * 0.25 * rise
                    _disc_chain(m, [(x, gtop + 4, 9), (x + lean, gtop - hh, 4.0)])
            for (side, sp) in streams:
                L = (t - 6) * 9 * sp if t > 6 else 0
                if L > 0:
                    x = (gx0 - 4) if side < 0 else (gx1 + 4)
                    wd = 5.0 * (1 - _ease((t - 20) / 30.0)) + 1.0
                    _disc_chain(m, [(x, gtop - 2, wd + 2), (x, min(gbot + 10, gtop + L), wd)])
        return m.astype(bool)

    def hit(sim, f):
        if f == HIT:
            sim.drops[drop].r = 0.0
            sim.ones_from, sim.ones_until = f, f + 4
            for _ in range(12):
                a = math.radians(rng.uniform(40, 140))
                sp = rng.uniform(5, 10)
                sim.add(180 + rng.uniform(-50, 50), gtop - 20, sp * math.cos(a), -sp * math.sin(a),
                        rng.uniform(2.5, 5.0), born=f + 3, hold=8, fade=0.88, drag=0.02)
    s.hooks.append(hit)
    s.raster = lambda f: (glass(f), np.zeros((s.h, s.w), bool))
    return s


# The beat splashes: six short ones (0.3–0.6 s) to put on each beat of the music, each another shape.
def ritmo_1(rng):   # a small round burst
    s = Sim(300, 300, 18, gravity=0.2, rng=rng)
    rs = [_sheet(s, rng, (150, 150), 60 * k + 20, 22, 10.0, 0.6, 4, cols=10, rows=6, holes=1, fingers=3, r_drop=3.6,
                 grav=0.2, life=4, fade=0.8) for k in range(6)]
    _with_rasters(s, rs)
    s.ones_from, s.ones_until = 0, 16
    return s


def ritmo_2(rng):   # a crown from the ground
    s = Sim(320, 260, 18, gravity=0.6, rng=rng)
    rs = _ground_wings(s, rng, 160, 230, 0, power=1.1, low=False, t_break=4, life=5, fade=0.8)
    _with_rasters(s, rs)
    s.ones_from, s.ones_until = 0, 18
    return s


def ritmo_3(rng):   # a fan thrown to the side
    s = Sim(380, 260, 18, gravity=0.5, rng=rng)
    _with_rasters(s, [_sheet(s, rng, (40, 220), 30, 24, 16.0, 0.5, 4, cols=14, rows=9, holes=2, fingers=5, r_drop=4.0,
                             life=5, fade=0.8)])
    s.ones_from, s.ones_until = 0, 16
    return s


def ritmo_4(rng):   # a plume straight up
    s = Sim(260, 380, 18, gravity=0.6, rng=rng)
    _with_rasters(s, [_sheet(s, rng, (130, 380), 90, 10, 17.0, 0.6, 5, cols=14, rows=8, holes=1, fingers=5,
                             r_drop=4.5, life=5, fade=0.8)])
    s.ones_from, s.ones_until = 0, 18
    return s


def ritmo_5(rng):   # two low wings on the ground
    s = Sim(420, 220, 16, gravity=0.6, rng=rng)
    _with_rasters(s, _ground_wings(s, rng, 210, 200, 0, power=1.0, t_break=4, life=5, fade=0.8))
    s.ones_from, s.ones_until = 0, 16
    return s


def ritmo_6(rng):   # a burst that throws drops in an arc up
    s = Sim(380, 300, 18, gravity=0.5, rng=rng)
    rs = [_sheet(s, rng, (190, 270), 55 + 35 * k, 12, 14.0, 0.55, 4, cols=10, rows=6, holes=1, fingers=3, r_drop=3.6,
                 life=5, fade=0.8) for k in range(3)]
    _with_rasters(s, rs)
    s.ones_from, s.ones_until = 0, 18
    return s


for _name, _fn, _es in (
        ("lanzada", lanzada, "Agua lanzada"), ("lanzada_balde", lanzada_balde, "Balde de agua"),
        ("sacudida", sacudida, "Agua sacudida"), ("salpicon_lateral", salpicon_lateral, "Salpicón de costado"),
        ("chapuzon", chapuzon, "Chapuzón"), ("globo_agua", globo_agua, "Globo de agua"),
        ("salpicon_pared", salpicon_pared, "Agua contra la pared"), ("salpicon_arriba", salpicon_arriba, "Penacho"),
        ("charco_pisada", charco_pisada, "Pisada en un charco"), ("cubeta_suelo", cubeta_suelo, "Agua tirada al suelo"),
        ("rocio_spray", rocio_spray, "Rociador"), ("estallido_radial", estallido_radial, "Estallido"),
        ("doble_salpicon", doble_salpicon, "Doble salpicón"), ("salpicon_vaso", salpicon_vaso, "Salpicón en un vaso"),
        ("ritmo_1", ritmo_1, "Salpicón al ritmo 1"), ("ritmo_2", ritmo_2, "Salpicón al ritmo 2"),
        ("ritmo_3", ritmo_3, "Salpicón al ritmo 3"), ("ritmo_4", ritmo_4, "Salpicón al ritmo 4"),
        ("ritmo_5", ritmo_5, "Salpicón al ritmo 5"), ("ritmo_6", ritmo_6, "Salpicón al ritmo 6")):
    register(_name, _fn, _es)
