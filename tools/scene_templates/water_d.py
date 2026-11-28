"""Section D of the 150 water effects: jets, pours, waterfalls and fountains (docs/estudio-agua/plan-150.md)."""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import BLUE, Sim, _disc_chain, _ease
from vfx_water import Pool, register


# ---------------------------------------------------------------------------------------------- waterfalls
def _falls(rng, W, H, lip_y, top_x, bot_x, bottom_y, N=48, steps=None, mist_on=True, boil=1.0, flare=22):
    """A waterfall (study, part 2 § 7): the lip stays put (a light band); the curtain widens on its way down and goes
    white as it thins; streaks inside it fall accelerating (short and close at the top, long and apart below — a
    curtain that does not speed up looks like a blind coming down); white water boils where it lands and mist rises
    slowly. Everything cycles on the loop."""
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    s.palette = BLUE
    streaks = [(rng.uniform(0, 1), rng.uniform(0, 1), rng.uniform(0.6, 1.4)) for _ in range(46)]
    boils = [(rng.uniform(-1, 1), rng.uniform(0, 1), rng.uniform(0.6, 1.3)) for _ in range(12)]
    mist = [(rng.uniform(-1.2, 1.2), rng.uniform(0, 1), rng.uniform(0.7, 1.4)) for _ in range(10)]
    (tx0, tx1), (bx0, bx1) = top_x, bot_x

    def edges(v):
        return tx0 + (bx0 - tx0) * v ** 1.3, tx1 + (bx1 - tx1) * v ** 1.3

    def frame(f):
        liq = np.zeros((H, W), np.uint8)
        foam = np.zeros((H, W), np.uint8)
        ph = f / N
        left = [edges(v)[0] - flare * v ** 3 + 6 * math.sin(9 * v - 2 * math.pi * 3 * ph) * v
                for v in np.linspace(0, 1, 40)]
        right = [edges(v)[1] + flare * v ** 3 + 6 * math.sin(7 * v - 2 * math.pi * 3 * ph + 1) * v
                 for v in np.linspace(0, 1, 40)]
        ys = [lip_y + (bottom_y - lip_y) * v for v in np.linspace(0, 1, 40)]
        poly = [(x, y) for x, y in zip(left, ys)] + [(x, y) for x, y in zip(right[::-1], ys[::-1])]
        cv2.fillPoly(liq, [np.array(poly, np.int32)], 1)
        # The river above the lip: a flat band running to the edge.
        cv2.rectangle(liq, (int(tx0 - 30), int(lip_y - 16)), (int(tx1 + 30), int(lip_y + 2)), 1, -1)
        # Where it goes over the lip the water bends: rounded shoulders, not corners.
        cv2.ellipse(liq, (int(tx0 + 4), int(lip_y)), (14, 14), 0, 0, 360, 1, -1)
        cv2.ellipse(liq, (int(tx1 - 4), int(lip_y)), (14, 14), 0, 0, 360, 1, -1)
        for (u, p0, sz) in streaks:
            p = (p0 + ph * 2) % 1.0                     # two passes per loop
            v0, v1 = p ** 2, min(1.0, (p + 0.06 * sz) ** 2)
            x0, x1 = edges(v0)
            xa = x0 + (x1 - x0) * u
            x0b, x1b = edges(v1)
            xb = x0b + (x1b - x0b) * u
            ya, yb = lip_y + (bottom_y - lip_y) * v0, lip_y + (bottom_y - lip_y) * v1
            w = 1 + int(3 * v0 * sz)
            if v0 > 0.12:
                cv2.line(foam, (int(xa), int(ya)), (int(xb), int(yb)), 1, w)
        # The bottom third goes white (thin, full of air).
        for v in np.linspace(0.72, 1.0, 10):
            x0, x1 = edges(v)
            for k in range(int(6 + 10 * v)):
                x = x0 + (x1 - x0) * ((k * 0.37 + 0.13 * f * v) % 1.0)
                cv2.circle(foam, (int(x), int(lip_y + (bottom_y - lip_y) * v)), int(2 + 5 * (v - 0.7) * 3), 1, -1)
        # White water boiling at the foot, and mist rising slowly, spreading and fading.
        bx = (bx0 + bx1) / 2
        half = (bx1 - bx0) / 2
        for (u, p0, sz) in boils:
            p = (p0 + ph * 2) % 1.0
            r = (6 + 14 * sz) * math.sin(math.pi * p) * boil
            if r > 1.5:
                cv2.circle(foam, (int(bx + u * half * 1.1), int(bottom_y - 4 - 18 * p)), int(r), 1, -1)
                cv2.circle(liq, (int(bx + u * half * 1.1), int(bottom_y - 4 - 18 * p)), int(r), 1, -1)
        for (u, p0, sz) in (mist if mist_on else []):
            p = (p0 + ph) % 1.0
            r = (10 + 16 * sz) * (0.4 + p) * (1 - p) * 1.6
            if r > 2:
                c = (int(bx + u * half * 0.9), int(bottom_y - 10 - 40 * p * sz))
                cv2.circle(foam, c, int(r), 1, -1)
                cv2.circle(liq, c, int(r), 1, -1)
        cv2.rectangle(liq, (int(bx0 - 40), int(bottom_y - 6)), (int(bx1 + 40), H), 1, -1)
        cv2.rectangle(foam, (int(bx0 - 10), int(bottom_y - 8)), (int(bx1 + 10), int(bottom_y + 4)), 1, -1)
        cv2.line(foam, (int(tx0 - 30), int(lip_y - 1)), (int(tx1), int(lip_y - 1)), 1, 3)
        liq = cv2.GaussianBlur(liq.astype(np.float32), (0, 0), 2.0) > 0.5
        return liq, (foam.astype(bool) & cv2.dilate(liq.astype(np.uint8), np.ones((5, 5), np.uint8)).astype(bool))
    s.raster = frame
    return s


def catarata(rng):
    return _falls(rng, 640, 360, 70, (230, 410), (200, 450), 320)


def catarata_v(rng):
    return _falls(rng, 360, 640, 110, (120, 240), (90, 270), 590)


def cascada_escalones(rng):
    """Water falling down three steps: each a short fall with its own white water where it lands, the pool of each
    step spilling over the next one's lip (a loop)."""
    s = Sim(600, 460, 48, gravity=0.0, rng=rng)
    s.palette = BLUE
    steps = [(90, 220, 50, 150), (230, 360, 190, 290), (370, 500, 330, 430)]   # (x0, x1, lip y, landing y)
    subs = [_falls(rng, 600, 460, ly, (x0, x1), (x0 - 6, x1 + 6), by, mist_on=False, boil=0.6, flare=8)
            for (x0, x1, ly, by) in steps]
    for k, sub in enumerate(subs):
        sub._shift = 16 * k

    def frame(f):
        liq = np.zeros((460, 600), bool)
        foam = np.zeros((460, 600), bool)
        for sub in subs:
            a, b = sub.raster((f + sub._shift) % 48)
            liq |= a
            foam |= b
        return liq, foam
    s.raster = frame
    return s


# --------------------------------------------------------------------------------------------- streams of drops
def _stream(s, rng, x, y, vx, vy, r, f_on, f_off, jitter=0.06, every=1, snap=(1.15, 1.7), hold=40, fade=0.9,
            weight=1.0):
    """A jet as a chain of drops leaving a nozzle each frame, each linked to the one before: near the nozzle the
    chain stays a smooth rod; the tiny differences in speed (jitter) grow along it until the threads stretch and
    snap — the jet necks and breaks into beads further out (study, part 1 § 5, Plateau–Rayleigh)."""
    state = {"prev": None}

    def emit(sim, f):
        if f_on <= f < f_off and (f - f_on) % every == 0:
            j = 1 + rng.uniform(-jitter, jitter)
            d = sim.add(x + rng.uniform(-0.5, 0.5), y + rng.uniform(-0.5, 0.5), vx * j, vy * j, r * rng.uniform(0.9, 1.1),
                        born=f, hold=hold, fade=fade, drag=0.004)
            sim.drops[d].weight = weight
            if state["prev"] is not None:
                sim.link(state["prev"], d, snap=rng.uniform(*snap), pull=0.02, recoil=0.8)
            state["prev"] = d
        elif f == f_off:
            state["prev"] = None
    s.hooks.append(emit)


def manguera(rng):
    """A hose opened and closed: the jet shoots out, smooth near the nozzle, wavy further on, beads at its end, curving
    down to splash on the ground; when it is shut off its tail flies on and falls."""
    s = Sim(640, 380, 84, gravity=0.36, floor=360.0, rng=rng)
    _stream(s, rng, -4, 150, 13.0, -3.6, 7.0, 0, 54)
    return s


def manguera_ciclo(rng):
    s = Sim(640, 380, 60 + 60, gravity=0.36, floor=360.0, rng=rng)
    s.skip = 60
    _stream(s, rng, -4, 150, 13.0, -3.6, 7.0, 0, 10**6)
    return s


def chorro_arco(rng):
    """A thick arc of water from one side to the other, landing in a splash (a loop)."""
    s = Sim(720, 380, 60 + 60, gravity=0.4, floor=360.0, rng=rng)
    s.skip = 60
    _stream(s, rng, -4, 330, 12.6, -11.0, 9.0, 0, 10**6, jitter=0.045)
    return s


def chorro_pared(rng):
    """A jet hitting a wall (the right edge): it flattens and fans out on the wall, drops bouncing back, the water
    running down the wall in streaks (a loop)."""
    s = Sim(560, 400, 60 + 60, gravity=0.3, rng=rng)
    s.skip = 60
    _stream(s, rng, -4, 170, 15.0, -2.0, 7.0, 0, 10**6)
    wx = 540
    streaks = [(rng.uniform(-1, 1), rng.uniform(0.6, 1.4), rng.uniform(0, 1)) for _ in range(7)]

    def wall(sim, f):
        for d in sim.drops:
            if sim.live(d, f) and d.x + d.r >= wx and d.vx > 0:
                d.vx = -abs(d.vx) * 0.25
                d.vy += rng.uniform(-2.5, 2.5)
                d.r *= 0.7
    s.hooks.append(wall)

    def frame(f):
        m = np.zeros((400, 560), np.uint8)
        cv2.ellipse(m, (wx + 14, 175), (24, 70 + int(6 * math.sin(f * 0.6))), 0, 0, 360, 1, -1)
        for (u, sp, ph) in streaks:
            L = 200 * ((ph + f / 60 * sp) % 1.0) + 60
            _disc_chain(m, [(wx + 4, 175 + u * 50, 6.0), (wx + 6, 175 + u * 50 + L, 3.0)])
        return m.astype(bool), np.zeros((400, 560), bool)
    s.raster = frame
    return s


def _fountain(s, rng, x, base_y, height, width, pulse=0.0, phase=0.0, N=60):
    """A fountain jet (study, part 2 § 8): the column is a shape that thins as it rises (it slows), its height
    breathing; at the top it opens into an umbrella — drops let go of the crown and fall in arcs all round."""
    def h_at(f):
        return height * (1 + pulse * math.sin(2 * math.pi * f / N + phase))

    def column(f, m, foam):
        h = h_at(f)
        ys = np.linspace(base_y, base_y - h, 30)
        pl, pr = [], []
        for k, y in enumerate(ys):
            u = k / 29
            w = width * (1 - 0.55 * u) + 1.5 * math.sin(f * 0.8 + 9 * u)
            pl.append((x - w, y))
            pr.append((x + w, y))
        cv2.fillPoly(m, [np.array(pl + pr[::-1], np.int32)], 1)
        cv2.ellipse(m, (int(x), int(base_y - h)), (int(width * 0.9), int(width * 0.6)), 0, 0, 360, 1, -1)
        for k in range(4):
            y = base_y - ((f * 11 + k * 31) % max(1, int(h)))
            cv2.line(foam, (int(x - 1), int(y)), (int(x - 1), int(y - 10)), 1, 2)

    def crown(sim, f):
        h = h_at(f)
        for _ in range(3):
            a = rng.uniform(0, math.pi)
            sp = rng.uniform(1.5, 3.8)
            sim.add(x + width * 0.8 * math.cos(a), base_y - h + rng.uniform(-3, 3), sp * math.cos(a) * 1.4,
                    -rng.uniform(0.5, 2.5), rng.uniform(2.6, 4.2), born=f, hold=60, fade=0.85, drag=0.004)
        for d in sim.drops:
            if sim.live(d, f) and d.vy > 0 and d.y > base_y - 4:
                d.r *= 0.4
    s.hooks.append(crown)
    return column


def fuente(rng):
    """A fountain: a column shoots up from the pool, thinning as it slows, opens at the top into an umbrella and falls
    back around it in curtains of drops that splash into the pool (a loop)."""
    s = Sim(460, 520, 60 + 60, gravity=0.42, rng=rng)
    s.skip = 60
    p = Pool(s, 230, 460, 215, 28, 14, rng, ring_life=20)
    s.hooks.remove(p.physics)
    col = _fountain(s, rng, 230, 458, 300, 11, pulse=0.04)
    base = p.frame

    def frame(f):
        liq, foam = base(f)
        m, fo = liq.astype(np.uint8), foam.astype(np.uint8)
        col(f, m, fo)
        return m.astype(bool), fo.astype(bool)
    s.raster = frame
    return s


def fuente_tres(rng):
    """Three jets rising out of step, their heights breathing (a loop)."""
    s = Sim(560, 480, 60 + 60, gravity=0.42, rng=rng)
    s.skip = 60
    p = Pool(s, 280, 430, 265, 26, 12, rng, ring_life=20)
    s.hooks.remove(p.physics)
    cols = [_fountain(s, rng, x, 428, 220 + 40 * (k == 1), 8, pulse=0.15, phase=2.1 * k)
            for k, x in enumerate((150, 280, 410))]
    base = p.frame

    def frame(f):
        liq, foam = base(f)
        m, fo = liq.astype(np.uint8), foam.astype(np.uint8)
        for c in cols:
            c(f, m, fo)
        return m.astype(bool), fo.astype(bool)
    s.raster = frame
    return s


def geiser(rng):
    """A geyser (study, part 2 § 8): the pool bubbles and spits a little; then the column shoots up fast, holds,
    chugging; the water falls back around it as rain while the column turns to steam, which rises slowly, spreads and
    fades — the last thing to go."""
    s = Sim(460, 600, 150, gravity=0.4, rng=rng)
    p = Pool(s, 230, 550, 200, 26, 12, rng, ring_life=24)
    for k in range(5):
        p.impact(rng.uniform(-0.3, 0.3), rng.uniform(-0.3, 0.3), 6 + 7 * k, 5.0, ts=0.4, crown=False, jet=True,
                 drop=False, rings=1, crater=False)
    steam = [(rng.uniform(-1, 1), rng.uniform(0, 1), rng.uniform(0.7, 1.4)) for _ in range(16)]

    def emit(sim, f):
        if 40 <= f < 100:
            k = 3 if f < 46 else 2
            for _ in range(k):
                a = math.radians(90 + rng.uniform(-4, 4))
                sp = (18 if f < 46 else 15.5 + 2.5 * math.sin(f * 0.9)) * rng.uniform(0.95, 1.05)
                d = sim.add(230 + rng.uniform(-8, 8), 540, sp * math.cos(a), -sp * math.sin(a), rng.uniform(7, 10),
                            born=f, hold=30, fade=0.88, drag=0.006)
                sim.drops[d].foam = rng.random() < 0.5
        for d in sim.drops:
            if sim.live(d, f) and d.vy > 0 and d.y > 540:
                d.r *= 0.4
    s.hooks.append(emit)

    def steam_mask(f):
        m = np.zeros((600, 460), np.uint8)
        for (u, p0, sz) in steam:
            t = (f - 70) / 80.0 - 0.3 * p0
            if 0 < t < 1:
                r = (16 + 24 * sz) * (0.4 + t) * (1 - t) * 1.8
                cv2.circle(m, (int(230 + u * 50 * (1 + 2 * t)), int(330 - 230 * t * sz)), int(r), 1, -1)
        return m.astype(bool)
    base = s.raster
    s.raster = lambda f: (lambda a: (a[0], a[1] | steam_mask(f)))(base(f))
    return s


def aspersor(rng):
    """A garden sprinkler: it swings its spray from side to side, a fan of drops that rise and fall in arcs, the
    swing slowing at each end (a loop)."""
    s = Sim(640, 380, 60 + 60, gravity=0.4, rng=rng)
    s.skip = 60

    def emit(sim, f):
        ang = 90 + 55 * math.sin(2 * math.pi * f / 60)
        for _ in range(4):
            a = math.radians(ang + rng.uniform(-6, 6))
            sp = rng.uniform(11, 14)
            sim.add(320, 370, sp * math.cos(a), -sp * math.sin(a), rng.uniform(2.5, 4.5), born=f, hold=40, fade=0.85,
                    drag=0.01)
    s.hooks.append(emit)
    return s


def regadera(rng):
    """A watering can: many thin streams from the rose fall in a soft fan and land as small splashes on the ground (a
    loop)."""
    s = Sim(560, 400, 60 + 60, gravity=0.4, floor=380.0, rng=rng)
    s.skip = 60

    def emit(sim, f):
        if f % 2:
            return
        for k in range(9):
            a = math.radians(-10 - k * 9 + rng.uniform(-2, 2))
            sp = rng.uniform(5.0, 6.5)
            sim.add(60 + k * 9, 60 + k * 7, sp * math.cos(a), -sp * math.sin(a), rng.uniform(1.6, 2.4), born=f, hold=60,
                    fade=0.85, drag=0.005)
    s.hooks.append(emit)
    return s


# --------------------------------------------------------------------------------------------- pours (drawn)
def _pour(rng, W, H, x_top, width_top, y_hit, on, off, glass=None, pool=None):
    """A pour drawn as a shape (study, part 1 § 8): the stream is widest where it leaves and thins as it falls (it
    speeds up), wobbling a little, light streaks running down it; where it lands it digs in and white water spreads.
    When it is shut off, its tail falls."""
    def stream(f, m, foam):
        if f < on:
            return
        head = min(y_hit, (f - on) * 22.0)
        tail = 0.0 if f < off else min(y_hit + 40, (f - off) ** 1.6 * 4.0)
        if head <= tail:
            return
        ys = np.linspace(tail, head, 40)
        pts_l, pts_r = [], []
        for y in ys:
            w = width_top * (1 + y / 60.0) ** -0.25
            wob = 2.0 * math.sin(y * 0.05 - f * 0.9)
            pts_l.append((x_top - w + wob, y))
            pts_r.append((x_top + w + wob, y))
        cv2.fillPoly(m, [np.array(pts_l + pts_r[::-1], np.int32)], 1)
        cv2.circle(m, (int(x_top + 2.0 * math.sin(head * 0.05 - f * 0.9)), int(head)),
                   int(width_top * (1 + head / 60.0) ** -0.25), 1, -1)
        for k in range(5):
            y = (f * 14 + k * 47) % max(1, int(head - tail)) + tail
            cv2.line(foam, (int(x_top - 2), int(y)), (int(x_top - 3), int(y + 14)), 1, 2)
    return stream


def vertido_vaso(rng):
    """Water poured into a glass: the stream thins as it falls, a white cloud of air forms where it lands, the level
    rises with little steps; the pour stops, the cloud clears and the surface rocks a few times and settles."""
    W, H = 360, 480
    s = Sim(W, H, 110, gravity=0.0, rng=rng)
    gx0, gx1, gbot = 110, 250, 450
    stream = _pour(rng, W, H, 180, 13, 450, 4, 70)

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        foam = np.zeros((H, W), np.uint8)
        filled = min(1.0, max(0.0, (f - 20) / 50.0))
        level = gbot - 20 - 200 * filled
        tilt = 8 * math.exp(-max(0, f - 70) / 12) * math.sin(max(0, f - 70) * 0.6) if f > 70 else 0
        poly = [(gx0, level - tilt), (gx1, level + tilt), (gx1, gbot), (gx0, gbot)]
        if f > 20:
            cv2.fillPoly(m, [np.array(poly, np.int32)], 1)
        stream(f, m, foam)
        # Where it lands: a white cloud under the surface, gone a while after the pour stops.
        cloud = 1.0 if f < 70 else max(0.0, 1 - (f - 70) / 30)
        if f > 20 and cloud > 0:
            cv2.ellipse(foam, (180, int(level + 30)), (int(40 * cloud), int(26 * cloud)), 0, 0, 360, 1, -1)
            cv2.ellipse(foam, (180, int(level + 2)), (int(30 * cloud), 6), 0, 0, 360, 1, -1)
        return m.astype(bool), (foam & m).astype(bool)
    s.raster = frame
    return s


def vertido_ciclo(rng):
    """A pour that does not stop (a loop): the stream comes down from the top, thinning, and splashes at the bottom,
    white water spreading and drops thrown out."""
    W, H = 360, 520
    s = Sim(W, H, 60 + 60, gravity=0.45, rng=rng)
    s.skip = 60
    stream = _pour(rng, W, H, 180, 16, 480, -200, 10**6)

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        foam = np.zeros((H, W), np.uint8)
        stream(f, m, foam)
        cv2.ellipse(m, (180, 486), (90, 14), 0, 0, 360, 1, -1)
        for k in range(6):
            a = 2 * math.pi * k / 6 + f * 0.3
            cv2.circle(foam, (int(180 + 22 * math.cos(a)), int(484 + 5 * math.sin(a))), 7 + (k + f) % 4, 1, -1)
        return m.astype(bool), (foam & cv2.dilate(m, np.ones((7, 7), np.uint8))).astype(bool)

    def splash(sim, f):
        for _ in range(2):
            a = math.radians(rng.uniform(30, 150))
            sp = rng.uniform(4, 8)
            sim.add(180 + rng.uniform(-10, 10), 476, sp * math.cos(a), -sp * math.sin(a), rng.uniform(2.5, 5), born=f,
                    hold=6, fade=0.86, drag=0.02)
    s.hooks.append(splash)
    s.raster = frame
    return s


def grifo(rng):
    """A tap: it drips, then opens into a thin stream that falls into the basin, digging a little crater with white
    water around it and rings (a loop once open)."""
    W, H = 360, 480
    s = Sim(W, H, 60 + 60, gravity=0.42, rng=rng)
    s.skip = 60
    p = Pool(s, 180, 410, 160, 30, 12, rng, ring_life=22)
    stream = _pour(rng, W, H, 180, 7, 404, -200, 10**6)
    for k in range(12):
        p.impact(rng.uniform(-0.02, 0.02), 0, k * 10, 4.0, ts=0.4, crown=False, jet=False, drop=False, rings=1,
                 crater=False)
    base = p.frame

    def frame(f):
        liq, foam = base(f)
        m = liq.astype(np.uint8)
        fo = foam.astype(np.uint8)
        stream(f, m, fo)
        cv2.ellipse(fo, (180, 410), (16, 5), 0, 0, 360, 1, -1)
        return m.astype(bool), fo.astype(bool)
    s.raster = frame
    return s


def jarra(rng):
    """Pouring from a jug (its spout just off the top left): the stream comes out wide and curved, sweeps down,
    thins and splashes; then it stops, the last of it falling as drops."""
    s = Sim(560, 460, 90, gravity=0.42, floor=440.0, rng=rng)
    _stream(s, rng, -6, 60, 6.0, 0.5, 9.0, 0, 50, jitter=0.02, snap=(1.6, 2.6))
    return s


def desague(rng):
    """Water going down a drain, seen from above: the surface turns, the middle much faster than the edge, foam lines
    winding in; a dimple opens in the middle and deepens into a funnel; the water level drops until it is gone."""
    W, H = 460, 340
    s = Sim(W, H, 110, gravity=0.0, rng=rng)
    lines = [(rng.uniform(0, 2 * math.pi), rng.uniform(0.3, 1.0)) for _ in range(9)]

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        foam = np.zeros((H, W), np.uint8)
        left = 1 - _ease((f - 30) / 80.0)
        rx, ry = 210 * (0.3 + 0.7 * left), 140 * (0.3 + 0.7 * left)
        if left > 0.02:
            cv2.ellipse(m, (230, 170), (int(rx), int(ry)), 0, 0, 360, 1, -1)
            for (a0, r0) in lines:
                pts = []
                for k in range(16):
                    r = r0 * (1 - k / 18)
                    a = a0 + 0.08 * f / (r + 0.15) + 2.4 * k / 16
                    pts.append((230 + rx * r * math.cos(a), 170 + ry * r * math.sin(a)))
                cv2.polylines(foam, [np.array(pts, np.int32)], False, 1, 2)
            hole = 8 + 26 * _ease(f / 40.0) * left
            cv2.ellipse(m, (230, 170), (int(hole), int(hole * 0.7)), 0, 0, 360, 0, -1)
        return m.astype(bool), (foam & m).astype(bool)
    s.raster = frame
    return s


for _name, _fn, _es in (
        ("catarata", catarata, "Catarata"), ("catarata_v", catarata_v, "Catarata (vertical)"),
        ("cascada_escalones", cascada_escalones, "Cascada en escalones"), ("manguera", manguera, "Manguera"),
        ("manguera_ciclo", manguera_ciclo, "Chorro de manguera"), ("chorro_arco", chorro_arco, "Chorro en arco"),
        ("chorro_pared", chorro_pared, "Chorro contra la pared"), ("fuente", fuente, "Fuente"),
        ("fuente_tres", fuente_tres, "Fuente de tres chorros"), ("geiser", geiser, "Géiser"),
        ("aspersor", aspersor, "Aspersor"), ("regadera", regadera, "Regadera"),
        ("vertido_vaso", vertido_vaso, "Vaso que se llena"), ("vertido_ciclo", vertido_ciclo, "Chorro que cae"),
        ("grifo", grifo, "Grifo"), ("jarra", jarra, "Jarra que vierte"), ("desague", desague, "Desagüe")):
    register(_name, _fn, _es)
