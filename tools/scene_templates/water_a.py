"""Section A of the 150 water effects: drops (docs/estudio-agua/plan-150.md)."""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import Sim, _disc_chain, _ease
from vfx_water import Pool, register


def gota_agua_rapida(rng):
    """The drop into water at real speed (study, part 1 § 4: an impact lasts 2–3 frames): it crosses the frame in a
    few frames, the crown and the little jet snap past in a handful of drawings on ones, and the rings — what the eye
    really keeps — run out and fade."""
    s = Sim(420, 330, 54, gravity=0.42, rng=rng)
    p = Pool(s, 210, 220, 196, 30, 12, rng)
    p.impact(0.0, 0.0, 9, 10.0, ts=0.3, fall=7, v0=24.0)
    return s


def gota_agua_doble(rng):
    """Two drops fall one after the other at two points of the pool; the second hits while the first one's rings are
    still running, and the rings cross without bumping into each other (study, part 1 § 6)."""
    s = Sim(460, 330, 96, gravity=0.42, rng=rng)
    p = Pool(s, 230, 225, 212, 34, 12, rng)
    p.impact(-0.38, -0.25, 16, 10.5)
    p.impact(0.42, 0.35, 36, 8.0, ts=0.85)
    return s


def gotera(rng):
    """A leak (a loop): a drop every second falls from above into a puddle; each one opens a small crater and a short
    jet and leaves rings, still running when the next one lands (study, part 1 § 4 and § 6)."""
    period, loop = 30, 60
    s = Sim(360, 320, 60 + loop, gravity=0.42, rng=rng)
    s.skip = 60                                         # the rings of earlier drops already running
    p = Pool(s, 180, 250, 165, 30, 10, rng, ring_life=40)
    for k in range(0, 5):
        p.impact(rng.uniform(-0.02, 0.02), 0.0, 12 + period * k, 7.0, ts=0.6, fall=16, v0=5.5)
    return s


def gota_suelo(rng):
    """A drop hits hard ground (study, part 1 § 2): it flattens into a disc and, at once, a fan of droplets shoots out
    low and almost flat (the prompt splash), falls a little way off and leaves small marks; the wet spot draws in and
    dries."""
    floor = 200.0
    s = Sim(320, 220, 60, gravity=0.55, floor=floor, rng=rng)
    cx = 160.0
    drop = s.add(cx, -20, 0, 14.0, 14.0, drag=0.0)
    state = {"hit": None}

    def spot(f):
        m = np.zeros((s.h, s.w), np.uint8)
        h = state["hit"]
        if h is not None:
            u = f - h
            spread = _ease(u / 3.0)
            dry = _ease((u - 10) / 30.0)
            rx = 40 * spread * (1 - 0.5 * dry)
            if rx > 1 and dry < 0.97:
                cv2.ellipse(m, (int(cx), int(floor - 1)), (int(rx), max(1, int(6 * (1 - dry) * spread))), 0, 0, 360,
                            1, -1)
        return m.astype(bool)

    def hit(sim, f):
        d = sim.drops[drop]
        if state["hit"] is None and d.y + d.r >= floor - 2:
            state["hit"] = f
            d.r = 0.0
            sim.ones_from, sim.ones_until = f, f + 4
            for side in (-1, 1):
                for k in range(int(rng.integers(4, 7))):
                    a = math.radians(rng.uniform(8, 32))
                    sp = rng.uniform(6, 11)
                    sim.add(cx + side * rng.uniform(8, 16), floor - 4, side * sp * math.cos(a), -sp * math.sin(a),
                            rng.uniform(2.4, 4.8), born=f, hold=6, fade=0.9, drag=0.02)
    s.hooks.append(hit)
    s.raster = lambda f: (spot(f), np.zeros((s.h, s.w), bool))
    return s


def gota_suelo_grande(rng):
    """A big drop on wet ground: the rim lifts off into a crown sheet (study, part 1 § 4, crown splash on a solid),
    its edge tears into fingers that throw droplets in arcs; the crown sinks, the spot spreads, and the droplets land
    and leave their own small splashes."""
    floor = 270.0
    s = Sim(440, 300, 64, gravity=0.5, floor=floor, rng=rng)
    cx = 220.0
    R = 14.0
    drop = s.add(cx, -30, 0, 15.0, R, drag=0.0)
    s.drops[drop].weight = 1.0
    fingers = sorted((rng.uniform(-1, 1), rng.uniform(0.5, 1.0), rng.uniform(0, 1)) for _ in range(11))
    state = {"hit": None}

    def frame(f):
        m = np.zeros((s.h, s.w), np.uint8)
        foam = np.zeros((s.h, s.w), np.uint8)
        h = state["hit"]
        if h is not None:
            t = f - h
            spread = _ease(t / 5.0)
            dry = _ease((t - 18) / 30.0)
            cv2.ellipse(m, (int(cx), int(floor - 2)), (int((30 + 34 * spread) * (1 - 0.4 * dry)),
                        max(1, int(6 * (1 - dry)))), 0, 0, 360, 1, -1)
            rise, sink = _ease(t / 5.0), _ease((t - 7) / 8.0)
            hgt = 3.0 * R * rise * (1 - sink)
            if hgt > 1.5:
                top_w = 2.2 * R * (1 + 0.6 * rise)
                base_w = 2.0 * R
                ry = 0.22 * top_w
                ytop = floor - hgt
                poly = [(cx - base_w, floor), (cx - top_w, ytop)]
                for a in np.linspace(math.pi, 0, 24):
                    poly.append((cx + top_w * math.cos(a), ytop - ry * math.sin(a)))
                poly.append((cx + base_w, floor))
                cv2.fillPoly(m, [np.array(poly, np.int32)], 1)
                for (u, ln, ph) in fingers:
                    a = math.acos(u)
                    fx, fy = cx + top_w * math.cos(a), ytop - ry * math.sin(a)
                    L = ln * 1.1 * R * _ease((t - 1) / 4.0) * (1 - sink)
                    if L > 1.5:
                        _disc_chain(m, [(fx + math.cos(a) * L * 0.6 * v, fy - L * v,
                                         3.0 * (1 - v) + 1.2 + 2.0 * math.exp(-((1 - v) / 0.15) ** 2))
                                        for v in np.linspace(0, 1, 7)])
                cv2.ellipse(foam, (int(cx), int(floor - 2)), (int(base_w), int(0.2 * base_w)), 0, 0, 180, 1, 2)
        return cv2.GaussianBlur(m.astype(np.float32), (0, 0), 1.2) > 0.5, foam.astype(bool)

    def hit(sim, f):
        d = sim.drops[drop]
        if state["hit"] is None and d.y + d.r >= floor - 3:
            state["hit"] = f
            d.r = 0.0
            sim.ones_from, sim.ones_until = f, f + 5
        h = state["hit"]
        if h is not None and f == h + 5:
            for (u, ln, ph) in fingers:
                if ln < 0.65:
                    continue
                a = math.acos(u)
                sim.add(cx + 2.6 * R * math.cos(a), floor - 3.0 * R - ln * R, math.cos(a) * rng.uniform(2.5, 4.5),
                        rng.uniform(-5.0, -3.0), rng.uniform(2.6, 4.4), born=f, hold=14, fade=0.9, drag=0.01)
    s.hooks.append(hit)
    s.raster = frame
    return s


def gota_rebota(rng):
    """A drop on a water-repellent surface (study, part 1 § 3, lotus effect): it falls, flattens into a squashed
    bead, springs back up as a ball and bounces three times, each lower and quicker, wobbling, until it sits still as a
    round bead."""
    floor = 250.0
    s = Sim(300, 280, 80, gravity=0.6, rng=rng)
    R = 12.0
    x = 150.0
    state = {"y": 20.0, "vy": 4.0, "squash": 0, "bounces": 0, "rest": None}

    def frame(f):
        m = np.zeros((s.h, s.w), np.uint8)
        st = state
        sx, sy = 1.0, 1.0
        if st["squash"] > 0:
            k = st["squash"]
            sq = [0.55, 0.7, 0.88][min(2, 3 - k)]
            sx, sy = 1 / sq ** 0.8, sq
        elif st["rest"] is not None:
            u = f - st["rest"]
            w = 0.08 * math.exp(-u / 8) * math.cos(u * 0.9)
            sx, sy = 1 + w, 1 - w
        else:
            stretch = min(0.25, 0.015 * abs(st["vy"]))
            sx, sy = 1 - 0.5 * stretch, 1 + stretch
        cy = st["y"]
        if st["squash"] > 0 or st["rest"] is not None:
            cy = floor - R * sy
        cv2.ellipse(m, (int(x), int(cy)), (int(R * sx), int(R * sy)), 0, 0, 360, 1, -1)
        return m.astype(bool), np.zeros((s.h, s.w), bool)

    def move(sim, f):
        st = state
        if st["rest"] is not None:
            return
        if st["squash"] > 0:
            st["squash"] -= 1
            if st["squash"] == 0:
                st["bounces"] += 1
                if st["bounces"] >= 4:
                    st["rest"] = f
                else:
                    st["vy"] = -st["impact"] * 0.55
                    st["y"] = floor - R
            return
        st["vy"] += 0.6
        st["y"] += st["vy"]
        if st["y"] + R >= floor:
            st["impact"] = st["vy"]
            st["squash"] = 3
            sim.ones_from, sim.ones_until = f, f + 3
    s.hooks.append(move)
    s.raster = frame
    return s


def gotas_juntan(rng):
    """Two drops on a glass slide toward each other and touch: a bridge forms in a single drawing, the pair becomes a
    peanut that pulls in and wobbles a few times until it is one round drop (study, part 1 § 3, coalescence)."""
    s = Sim(360, 220, 64, gravity=0.0, rng=rng)
    a = dict(x=120.0, y=112.0, r=26.0)
    b = dict(x=250.0, y=106.0, r=19.0)
    state = {"merged": None}

    def frame(f):
        m = np.zeros((s.h, s.w), np.uint8)
        if state["merged"] is None:
            # They creep toward each other, slowing (a slope): the lower one faster.
            u = _ease(f / 26.0)
            ax, bx = a["x"] + 30 * u, b["x"] - 70 * u
            if bx - ax <= a["r"] + b["r"] - 2:
                state["merged"] = (f, ax, bx)
            cv2.circle(m, (int(ax), int(a["y"])), int(a["r"]), 1, -1)
            cv2.circle(m, (int(bx), int(b["y"])), int(b["r"]), 1, -1)
        if state["merged"] is not None:
            t0, ax, bx = state["merged"]
            t = f - t0
            r = math.sqrt(a["r"] ** 2 + b["r"] ** 2)       # the area is kept
            cx = (ax * a["r"] ** 2 + bx * b["r"] ** 2) / (a["r"] ** 2 + b["r"] ** 2)
            cy = (a["y"] * a["r"] ** 2 + b["y"] * b["r"] ** 2) / (a["r"] ** 2 + b["r"] ** 2)
            pull = _ease(t / 7.0)
            if pull < 1:
                # The peanut: two lobes pulled toward the middle, joined by a widening neck.
                for (x0, y0, r0) in ((ax, a["y"], a["r"]), (bx, b["y"], b["r"])):
                    xx = x0 + (cx - x0) * pull
                    yy = y0 + (cy - y0) * pull
                    rr = r0 + (r - r0) * pull
                    cv2.circle(m, (int(xx), int(yy)), int(rr), 1, -1)
                neck = (a["r"] + b["r"]) * 0.35 + r * 0.5 * pull
                cv2.ellipse(m, (int(cx), int(cy)), (int(abs(bx - ax) / 2 * (1 - pull) + 4), int(neck)), 0, 0, 360, 1, -1)
            else:
                w = 0.14 * math.exp(-(t - 7) / 9) * math.cos((t - 7) * 0.8)
                cv2.ellipse(m, (int(cx), int(cy)), (int(r * (1 + w)), int(r * (1 - w))), 0, 0, 360, 1, -1)
        return cv2.GaussianBlur(m.astype(np.float32), (0, 0), 2.0) > 0.5, np.zeros((s.h, s.w), bool)
    s.raster = frame
    return s


register("gota_agua_rapida", gota_agua_rapida, "Gota al agua (velocidad real)")
register("gota_agua_doble", gota_agua_doble, "Dos gotas al agua")
register("gotera", gotera, "Gotera")
register("gota_suelo", gota_suelo, "Gota contra el suelo")
register("gota_suelo_grande", gota_suelo_grande, "Gota grande contra el suelo")
register("gota_rebota", gota_rebota, "Gota que rebota")
register("gotas_juntan", gotas_juntan, "Gotas que se juntan")
def goteo_borde(rng):
    """Water gathering under a wet ledge (study, part 1 § 3): three drops fill up at different places, each hanging
    lower as it grows, necks, lets go with a satellite while the rest springs back up and trembles; they fall one
    after the other and splash on the floor."""
    floor = 330.0
    s = Sim(400, 350, 96, gravity=0.55, floor=floor, rng=rng)
    film = [s.add(x, 26, 0, 0, 7.0 + rng.uniform(-0.5, 0.5), pinned=True, hold=10**6) for x in range(20, 400, 14)]
    for a_, b_ in zip(film, film[1:]):
        s.link(a_, b_, snap=99, pull=0.0, satellite=False)
    bulbs = []
    for x, start, grow_for in ((118, 0, 34), (212, 10, 52), (300, 4, 70)):
        anchor = min(film, key=lambda i: abs(s.drops[i].x - x))
        b = s.add(x, 30, 0, 0, 3.0, pinned=True, hold=10**6, born=start)
        s.link(anchor, b, snap=99, pull=0.05, recoil=1.6)
        bulbs.append((b, anchor, start, grow_for, len(s.threads) - 1))

    def grow(sim, f):
        for (b, anchor, start, grow_for, ti) in bulbs:
            d = sim.drops[b]
            u = (f - start) / grow_for
            if 0 <= u < 1:
                # Filling up: bigger and hanging lower, slowly at first.
                d.r = 3.0 + 9.5 * _ease(u)
                d.y = 30 + 24 * u ** 1.6
            elif f == start + grow_for:
                # It lets go: the thread snaps as it falls (a satellite in the neck, the film springs back).
                d.pinned = False
                d.vy = 1.0
                t = sim.threads[ti]
                t.rest = max(1.0, math.dist((d.x, d.y), (sim.drops[anchor].x, sim.drops[anchor].y)))
                t.snap = 1.25
                sim.ones_from, sim.ones_until = f, f + 3
    s.hooks.append(grow)
    return s


def _glass(rng, W_, H_, N, n_beads, rmin, rmax, runners, regrow):
    """Beads on a pane of glass (study, part 1 § 2): they sit still; a runner starts at the top, goes down in jerks
    (fast, slow, fast) and zigzags, eats every bead it meets, and leaves a trail of small beads; eaten beads grow back
    slowly. Everything is a function of the time in the loop, so it closes exactly."""
    s = Sim(W_, H_, N, gravity=0.0, rng=rng)
    beads = [dict(x=rng.uniform(0, W_), y=rng.uniform(0, H_), r=rmin + (rmax - rmin) * rng.random() ** 2.2)
             for _ in range(n_beads)]
    paths = []
    for (x0, t0, r0) in runners:
        # A path down the pane: hops of 14-34 px with pauses, a sideways step now and then.
        pts, x, y, t = [], x0, -20.0, 0.0
        while y < H_ + 30:
            pts.append((t, x, y))
            hold = rng.uniform(4, 10)
            pts.append((t + hold, x, y))
            dy = rng.uniform(14, 34)
            x += rng.uniform(-9, 9)
            y += dy
            t += hold + dy / rng.uniform(5, 9)
        paths.append(dict(pts=pts, t0=t0, span=t, r0=r0))

    def runner_at(pth, f):
        u = (f - pth["t0"]) % N
        if u > pth["span"]:
            return None
        pts = pth["pts"]
        for (ta, xa, ya), (tb, xb, yb) in zip(pts, pts[1:]):
            if ta <= u <= tb:
                k = 0 if tb == ta else _ease((u - ta) / (tb - ta))
                return xa + (xb - xa) * k, ya + (yb - ya) * k, u
        return None

    # When each bead is eaten (time in the loop): walk each runner down its path.
    for b in beads:
        b["eaten"] = []
    for pth in paths:
        for step in range(0, int(pth["span"]) + 1):
            pos = runner_at(dict(pth, t0=0), step)
            if pos is None:
                continue
            x, y, _ = pos
            for b in beads:
                when = (pth["t0"] + step) % N
                if math.hypot(b["x"] - x, b["y"] - y) < b["r"] + pth["r0"] and not any(
                        abs(when - e) < 2 for e in b["eaten"]):
                    b["eaten"].append(when)

    def frame(f):
        m = np.zeros((H_, W_), np.uint8)
        for b in beads:
            r = b["r"]
            for e in b["eaten"]:
                age = (f - e) % N
                if age < regrow:
                    r = min(r, b["r"] * (age / regrow) ** 0.6)
            if r > 0.8:
                cv2.circle(m, (int(b["x"]), int(b["y"])), int(round(r)), 1, -1)
        for pth in paths:
            pos = runner_at(pth, f)
            # The trail it leaves: small beads along where it went, drying slowly.
            for (tt, x, y) in pth["pts"][::2]:
                age = ((f - pth["t0"]) % N) - tt
                if 0 < age < N * 0.8:
                    rr = 2.4 * (1 - age / (N * 0.8))
                    if rr > 0.8:
                        cv2.circle(m, (int(x + 2), int(y - 6)), int(round(rr)), 1, -1)
            if pos is not None:
                x, y, u = pos
                r = pth["r0"] * (1 + 0.5 * u / pth["span"])
                cv2.ellipse(m, (int(x), int(y)), (int(r), int(r * 1.25)), 0, 0, 360, 1, -1)
                cv2.ellipse(m, (int(x), int(y - r * 1.2)), (max(1, int(r * 0.45)), int(r * 0.9)), 0, 0, 360, 1, -1)
        return m.astype(bool), np.zeros((H_, W_), bool)
    s.raster = frame
    return s


def gotas_vidrio(rng):
    return _glass(rng, 640, 360, 150, 90, 2.5, 11.0, [(220, 0, 9.0), (470, 70, 7.5)], regrow=110)


def condensacion(rng):
    """Condensation on something cold: a dense fog of tiny beads; now and then one grows heavy enough to run down,
    collecting the others on its way (a loop)."""
    return _glass(rng, 640, 360, 180, 420, 1.2, 5.0, [(160, 10, 6.0), (420, 95, 5.0)], regrow=150)


def _bubbles(rng, W_, H_, N, n):
    """Bubbles rising in water (study, part 1 § 7): small ones are spheres going straight up, middling ones are
    flattened and wobble up in a zigzag, tilting, big ones are caps (round on top, flat below) with a wobbling skirt;
    they grow a little as they rise. Each one's cycle divides the loop, so it closes exactly."""
    s = Sim(W_, H_, N, gravity=0.0, rng=rng)
    bs = []
    for _ in range(n):
        kind = str(rng.choice(["small", "mid", "big"], p=[0.55, 0.35, 0.10]))
        r = {"small": rng.uniform(3.5, 6.5), "mid": rng.uniform(9.0, 15.0), "big": rng.uniform(20.0, 30.0)}[kind]
        T = int(rng.choice([N, N // 2] if kind != "small" else [N, N // 2, N // 3]))
        bs.append(dict(kind=kind, r=r, T=T, x0=rng.uniform(10, W_ - 10), ph=rng.uniform(0, 1),
                       zig=int(rng.integers(1, 3)), A=rng.uniform(3, 9)))

    def place(b, f):
        u = ((f / b["T"]) + b["ph"]) % 1.0
        y = H_ + 3 * b["r"] - u * (H_ + 6 * b["r"])
        r = b["r"] * (1 + 0.2 * u)
        x = b["x0"]
        if b["kind"] == "mid":
            x += b["A"] * math.sin(2 * math.pi * b["zig"] * u)
        elif b["kind"] == "big":
            x += 2 * math.sin(2 * math.pi * 2 * u)
        return u, x, y, r

    def frame(f):
        m = np.zeros((H_, W_), np.uint8)
        for b in bs:
            u, x, y, r = place(b, f)
            if b["kind"] == "mid":
                tilt = 25 * math.cos(2 * math.pi * b["zig"] * u)
                cv2.ellipse(m, (int(x), int(y)), (int(r * 1.2), int(r * 0.8)), tilt, 0, 360, 1, max(1, int(r * 0.28)))
            elif b["kind"] == "big":
                cv2.ellipse(m, (int(x), int(y)), (int(r * 1.15), int(r * 0.9)), 0, 180, 360, 1, max(2, int(r * 0.2)))
                wob = 0.12 * math.sin(2 * math.pi * 4 * u)
                cv2.ellipse(m, (int(x), int(y)), (int(r * 1.15), int(r * (0.32 + wob))), 0, 0, 180, 1,
                            max(2, int(r * 0.2)))
            else:
                cv2.circle(m, (int(x), int(y)), max(1, int(round(r))), 1, max(1, int(r * 0.4)))
        return m.astype(bool), np.zeros((H_, W_), bool)

    def shade(f, liquid, dark, shine):
        # A bubble is a thin skin: a light ring with a small shine up and left, no dark inside.
        sh = np.zeros((H_, W_), np.uint8)
        for b in bs:
            u, x, y, r = place(b, f)
            if r > 4:
                cv2.circle(sh, (int(x - 0.45 * r), int(y - 0.45 * r)), max(1, int(0.22 * r)), 1, -1)
        return np.zeros_like(liquid), sh.astype(bool)
    s.raster = frame
    s.shade = shade
    return s


def burbujas_suben(rng):
    return _bubbles(rng, 640, 360, 60, 34)


def burbujas_suben_v(rng):
    return _bubbles(rng, 360, 640, 60, 38)


def burbuja_revienta(rng):
    """A bubble pops on the surface (study, part 1 § 7): it floats as a dome of thin skin, rocking a little; the skin
    breaks and turns into a ring of tiny droplets in one drawing; the hole closes and shoots a little jet that lets go
    of a drop; a ring runs out."""
    s = Sim(340, 260, 66, gravity=0.42, rng=rng)
    p = Pool(s, 170, 200, 158, 18, 10, rng, ring_life=30)
    x, y = p.at(0, 0)
    POP = 24
    R = 34.0

    def dome(f):
        m = np.zeros((s.h, s.w), np.uint8)
        if f < POP:
            rock = 1.5 * math.sin(f * 0.5)
            cv2.ellipse(m, (int(x + rock), int(y - 2)), (int(R), int(R * 0.85)), 0, 180, 360, 1, 3)
            cv2.ellipse(m, (int(x + rock), int(y - 2)), (int(R), int(R * 0.22)), 0, 0, 180, 1, 2)
        return m
    p.extra_liquid.append(dome)
    p.impact(0, 0, POP, 6.0, ts=0.32, crown=False, jet=True, drop=False, rings=2, crater=False)

    def pop(sim, f):
        if f == POP:
            sim.ones_from, sim.ones_until = f, f + 4
            for k in range(16):
                a = math.pi + math.pi * k / 15
                sim.add(x + R * math.cos(a), y - 2 + R * 0.85 * math.sin(a), 3.2 * math.cos(a), 2.4 * math.sin(a) - 1.0,
                        rng.uniform(1.0, 1.8), born=f, hold=2, fade=0.8, drag=0.05)
    s.hooks.append(pop)
    return s


register("goteo_borde", goteo_borde, "Goteo de un borde")
register("gotas_vidrio", gotas_vidrio, "Gotas en el vidrio")
register("condensacion", condensacion, "Condensación")
register("burbujas_suben", burbujas_suben, "Burbujas que suben")
register("burbujas_suben_v", burbujas_suben_v, "Burbujas que suben (vertical)")
register("burbuja_revienta", burbuja_revienta, "Burbuja que revienta")
