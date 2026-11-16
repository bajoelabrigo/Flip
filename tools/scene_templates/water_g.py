"""Section G of the 150 water effects: text and logos (docs/estudio-agua/plan-150.md, study part 3 § 5a and § 5d).

Templates with an editable title or a slot for the logo. The rule from the study: the text appears in the hit
(cause → splash → text), never before."""

from __future__ import annotations

import math

import cv2
import numpy as np

from scene import Track, centered, fill, keys, shadow, stroke, text_style
from vfx_liquid_gen import K, Sim, _disc_chain, _ease
from vfx_water import Pool, register
from water_b import _ground_wings, _sheet, _with_rasters
from water_c import RAIN_LAYERS, _rain
import water_f

MONT = "Montserrat"


# ---------------------------------------------------------------------------------------------- text and logo
def _track(t, below: bool, name: str):
    tr = Track(type="video", name=name)
    if below:
        t.tracks.insert(0, tr)
    else:
        t.tracks.append(tr)
    return tr


def _appear(t_in, how, H):
    """Layout motion for how a title or logo arrives at t_in."""
    if how == "pop":
        return [(0, {"s": 0.5}, "hold"), (t_in, {"s": 0.5}, "back"), (t_in + 0.35, {"s": 1.0})]
    if how == "rise":
        return [(0, {"dy": 0.32 * H}, "hold"), (t_in, {"dy": 0.32 * H}, "out"), (t_in + 1.0, {"dy": 0.0})]
    if how == "fall":
        return [(0, {"dy": -0.7 * H}, "in"), (t_in, {"dy": 0.0}, "out"), (t_in + 0.15, {"dy": 0.03 * H}, "out"),
                (t_in + 0.45, {"dy": 0.0})]
    return None


def title(t, W, H, text, t_in, cx, cy, size, below=False, how="pop", fade_out=None, motion=None):
    tr = _track(t, below, "Título")
    style = text_style(MONT, int(size), [fill("#ffffff"), stroke(max(2.0, size * 0.05), "#0c4a52"),
                                         shadow("#000000", 0, size * 0.06, size * 0.16, 0.45)], weight=800)
    box = centered(cx, cy, W * 0.86, size * 1.5)
    clip = t.text(tr, text, 0.0, t.duration, box, style, motion if motion is not None else _appear(t_in, how, H),
                  label="Título")
    op = [(0, 0.0, "hold"), (t_in, 1.0)]
    if fade_out is not None:
        op = [(0, 0.0, "hold"), (t_in, 1.0, "hold"), (fade_out, 1.0), (fade_out + 0.2, 0.0)]
    clip["opacity"] = keys(op)
    return clip


def logo(t, W, H, t_in, cx, cy, size, below=False, how="pop", fade_out=None, motion=None):
    tr = _track(t, below, "Logo")
    box = centered(cx, cy, size, size)
    clip = t.photo(tr, "logo-01", 0.0, t.duration, box, motion if motion is not None else _appear(t_in, how, H),
                   label="Tu logo", brandRole="logo")
    op = [(0, 0.0, "hold"), (t_in, 1.0)]
    if fade_out is not None:
        op = [(0, 0.0, "hold"), (t_in, 1.0, "hold"), (fade_out, 1.0), (fade_out + 0.25, 0.0)]
    clip["opacity"] = keys(op)
    return clip


def _fps(f):
    return f / 30.0


# ---------------------------------------------------------------------------------------------- pieces
def _texto_chorro(rng, W, H):
    """A jet comes in from the side and hits where the title goes: the water bursts into a splash and the title
    pops out in the hit; the jet is cut off and its tail falls (study part 3 § 5f)."""
    s = Sim(W, H, 90, gravity=0.32, rng=rng)
    cx, cy = W / 2, H / 2
    horiz = W >= H
    n = 16
    x0, y0 = (-6, cy - 40) if horiz else (-6, cy - 120)
    vx = (cx - 40 - x0) / n
    vy = (cy - y0 - 0.5 * 0.32 * n * n) / n
    state = {"hit": None, "prev": None}

    def jet(sim, f):
        if f < 40:
            j = 1 + rng.uniform(-0.03, 0.03)
            d = sim.add(x0, y0, vx * j, vy * j, 8.0, born=f, hold=40, fade=0.9, drag=0.0)
            if state["prev"] is not None:
                sim.link(state["prev"], d, snap=rng.uniform(1.3, 2.0), pull=0.02, recoil=0.8)
            state["prev"] = d
        for d in sim.drops:
            if sim.live(d, f) and d.vx > 2 and d.x > cx - 40:
                # The water hits the title's place: it bursts out.
                if state["hit"] is None:
                    state["hit"] = f
                    sim.ones_from, sim.ones_until = f, f + 4
                a = math.radians(rng.uniform(100, 260))
                sp = rng.uniform(3, 9)
                d.vx, d.vy = sp * math.cos(a) - 1, sp * math.sin(a) - 2
                d.r *= 0.7
                d.hold = min(d.hold, f - d.born + 3)
    s.hooks.append(jet)

    def decorate(t, tr, Wo, Ho, dur):
        hit = _fps(n + 1)
        title(t, Wo, Ho, "TU TÍTULO", hit, Wo / 2 + (0.08 * Wo if horiz else 0), Ho / 2, 0.11 * min(Wo, Ho) * 1.4)
    s.decorate = decorate
    return s


def _logo_gota(rng, W, H):
    """A drop falls into the middle and bursts; the logo appears in the burst while the droplets fly out and fall."""
    s = Sim(W, H, 75, gravity=0.3, rng=rng)
    cx, cy = W / 2, H / 2
    HIT = 16
    drop = s.add(cx, cy - 16 * 9 - 0.15 * 16 * 17, 0, 9.0, 16.0, drag=0.0)
    rs = [_sheet(s, rng, (cx, cy), 60 * k + 15, 24, 11.0, 0.6, 7, cols=12, rows=7, holes=2, fingers=4, r_drop=4.4,
                 start=HIT, life=12) for k in range(6)]

    def hit(sim, f):
        if f == HIT:
            sim.drops[drop].r = 0.0
            sim.ones_from, sim.ones_until = f, f + 5
    s.hooks.append(hit)
    _with_rasters(s, rs)

    def decorate(t, tr, Wo, Ho, dur):
        logo(t, Wo, Ho, _fps(HIT + 1), Wo / 2, Ho / 2, 0.42 * min(Wo, Ho))
    s.decorate = decorate
    return s


def texto_gotea(rng):
    """Water drips from the bottom of the title: drops gather under the letters, hang lower as they fill, let go one
    after another and fall (a loop)."""
    W, H = 640, 360
    N = 90
    s = Sim(W, H, 60 + N, gravity=0.5, rng=rng)
    s.skip = 60
    base = 205
    spots = [(x, int(rng.integers(0, N)), int(rng.integers(30, 50))) for x in np.linspace(150, 490, 7)]

    def drips(sim, f):
        for (x, t0, period) in spots:
            u = ((f - t0) % period) / period
            if (f - t0) % period == 0:
                sim.add(x, base + 10, 0, 1.5, 8.5, born=f, hold=30, fade=0.9, drag=0.0)
    s.hooks.append(drips)

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        cv2.rectangle(m, (140, base - 6), (500, base + 2), 1, -1)
        for (x, t0, period) in spots:
            u = ((f - t0) % period) / period
            r = 3 + 6 * _ease(u)
            cv2.ellipse(m, (int(x), int(base + 2 + 8 * u ** 1.5)), (int(r * 0.9), int(r * 1.15)), 0, 0, 360, 1, -1)
        return m.astype(bool), np.zeros((H, W), bool)
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "TU TÍTULO", 0.0, Wo / 2, (base - 30) * K, 0.2 * Ho, how=None,
              motion=[(0, {"s": 1.0})])
    s.decorate = decorate
    return s


def texto_sale_agua(rng):
    """The title rises out of water: the surface bulges up around it as it comes through, then water runs off its
    bottom edge in streams and drops back."""
    W, H = 640, 360
    s = Sim(W, H, 90, gravity=0.45, rng=rng)
    surf = 250
    xs = np.arange(W, dtype=np.float32)
    RISE = 12
    streams = [(x, rng.uniform(0.7, 1.3)) for x in np.linspace(180, 460, 8)]

    def frame(f):
        u = _ease((f - RISE) / 26.0)
        bulge = 40 * u * (1 - _ease((f - RISE - 26) / 20.0))
        top = surf - bulge * np.exp(-((xs - 320) / 150) ** 4) + 4 * np.sin(xs / 40 + f * 0.3)
        m = (np.arange(H)[:, None] >= top[None, :]).astype(np.uint8)
        if f > RISE + 18:
            for (x, sp) in streams:
                L = min(80.0, (f - RISE - 18) * 5 * sp)
                y0 = 170 + 0.6 * (L - 80) if L < 80 else 170
                _disc_chain(m, [(x, 172, 5.0 * sp), (x, 172 + L * (1 - _ease((f - RISE - 50) / 20.0)), 3.5 * sp)])
        return m.astype(bool), np.zeros((H, W), bool)
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "TU TÍTULO", _fps(RISE), Wo / 2, 150 * K, 0.2 * Ho, below=True, how="rise")
    s.decorate = decorate
    return s


def texto_cae_agua(rng):
    """The title drops into water: it falls, the surface takes it with a splash to both sides, and it bobs a few
    times, half in the water, until it floats still."""
    W, H = 640, 360
    s = Sim(W, H, 96, gravity=0.55, rng=rng)
    surf = 230
    HIT = 14
    xs = np.arange(W, dtype=np.float32)

    def frame(f):
        t = f - HIT
        dip = 0 if t < 0 else 14 * math.exp(-t / 14) * math.cos(t * 0.45)
        top = surf + dip * np.exp(-((xs - 320) / 220) ** 2) + 3 * np.sin(xs / 37 + f * 0.25)
        return np.arange(H)[:, None] >= top[None, :], np.zeros((H, W), bool)
    rs = _ground_wings(s, rng, 320, surf, HIT, power=1.6, low=False, t_break=8, life=14)

    def both(f):
        liq, foam = frame(f)
        for r in rs:
            liq = liq | r(f)
        return liq, foam
    s.raster = both

    def decorate(t, tr, Wo, Ho, dur):
        hit = _fps(HIT)
        bob = [(0, {"dy": -0.8 * Ho}, "in"), (hit, {"dy": 0.0})]
        for k in range(1, 7):
            bob.append((hit + 0.2 * k, {"dy": (0.05 * Ho if k % 2 else -0.02 * Ho) * math.exp(-k / 2.5)}, "smooth"))
        bob.append((hit + 1.6, {"dy": 0.0}))
        title(t, Wo, Ho, "TU TÍTULO", 0.0, Wo / 2, 215 * K, 0.2 * Ho, below=True, how=None, motion=bob)
    s.decorate = decorate
    return s


def _texto_ola(rng, W, H):
    """A wave runs across and leaves the title behind it (the title is under the water while it passes)."""
    horiz = W >= H
    cover, foam, physics = water_f.ola(rng, W, H)
    s = water_f._make(rng, W, H, cover, foam, physics)

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "TU TÍTULO", _fps(water_f.FULL0), Wo / 2, Ho / 2, 0.11 * min(Wo, Ho) * 1.4, below=True,
              how=None, motion=[(0, {"s": 1.0})])
    s.decorate = decorate
    s.frames = water_f.N + 20
    return s


def logo_remolino(rng):
    """A whirlpool winds into the middle, turning faster and faster inside, and as it closes the logo opens out of
    its eye and settles."""
    W, H = 640, 360
    N = 75
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    arms = 5

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        u = _ease(f / 40.0)
        R = 300 * (1 - 0.92 * u)
        thick = 26 * (1 - _ease((f - 34) / 12.0))
        if thick > 1:
            for a in range(arms):
                for r in np.linspace(10, R, 70):
                    ang = 2 * math.pi * a / arms + 0.04 * f * (300 / (r + 30)) + 1.8 * math.log(r / 10 + 1)
                    w = thick * (0.3 + 0.7 * r / max(R, 1))
                    if w > 0.8:
                        cv2.circle(m, (int(320 + r * math.cos(ang)), int(180 + 0.7 * r * math.sin(ang))), int(w), 1, -1)
        return m.astype(bool), np.zeros((H, W), bool)
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        logo(t, Wo, Ho, _fps(38), Wo / 2, Ho / 2, 0.45 * Ho)
    s.decorate = decorate
    return s


def _logo_salpica(rng, W, H):
    """The logo drops onto a puddle: it lands, two wings of water fly out to both sides, and it bounces once."""
    s = Sim(W, H, 70, gravity=0.55, rng=rng)
    cx = W / 2
    ground = H * 0.66 + 0.18 * min(W, H)
    HIT = 14
    rs = _ground_wings(s, rng, cx, ground, HIT, power=1.5, t_break=8, life=14)

    def puddle(f):
        m = np.zeros((H, W), np.uint8)
        k = 1.0 if f < HIT else 1.0 + 0.4 * _ease((f - HIT) / 5.0)
        cv2.ellipse(m, (int(cx), int(ground)), (int(0.3 * W * k), 8), 0, 0, 360, 1, -1)
        return m.astype(bool)
    _with_rasters(s, rs + [puddle])

    def decorate(t, tr, Wo, Ho, dur):
        hit = _fps(HIT)
        size = 0.36 * min(Wo, Ho)
        cy = ground * K - size * 0.5
        mo = [(0, {"dy": -Ho}, "in"), (hit, {"dy": 0.0, "sy": 0.82, "sx": 1.12}, "out"),
              (hit + 0.12, {"dy": -0.06 * Ho}, "smooth"), (hit + 0.4, {"dy": 0.0})]
        logo(t, Wo, Ho, 0.0, Wo / 2, cy, size, how=None, motion=mo)
    s.decorate = decorate
    return s


def texto_lluvia(rng):
    """Rain over the title, the drops that hit its top edge splashing on it (a loop)."""
    def top_of_title(x):
        return 152 if 150 < x < 490 else None
    s = _rain(rng, 640, 360, RAIN_LAYERS, gy_fn=top_of_title)

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "TU TÍTULO", 0.0, Wo / 2, 185 * K, 0.2 * Ho, below=True, how=None, motion=[(0, {"s": 1.0})])
    s.decorate = decorate
    return s


def titulo_burbujas(rng):
    """Bubbles rise from below and gather where the title goes; they pop one after another (each a ring of
    droplets) and the title is there where they were."""
    W, H = 640, 360
    N = 80
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    bs = [(rng.uniform(0, W), rng.uniform(150, 490), rng.uniform(150, 215), rng.uniform(8, 22), rng.uniform(0, 12),
           rng.uniform(34, 46)) for _ in range(38)]

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        foam = np.zeros((H, W), np.uint8)
        for (x0, x1, y1, r, t0, pop) in bs:
            if f < pop:
                u = _ease((f - t0) / (pop - t0 - 4))
                x = x0 + (x1 - x0) * u + 4 * math.sin(f * 0.4 + x0)
                y = H + 30 + (y1 - H - 30) * u
                cv2.circle(m, (int(x), int(y)), int(r * (0.5 + 0.5 * u)), 1, max(2, int(r * 0.25)))
            elif f < pop + 3:
                cv2.circle(foam, (int(x1), int(y1)), int(r * (1.2 + 0.3 * (f - pop))), 1, 2)
                m[int(y1) - 1:int(y1) + 1, int(x1) - 1:int(x1) + 1] = 1
        return m.astype(bool), foam.astype(bool)
    s.raster = frame
    s.shade = lambda f, liquid, dark, shine: (np.zeros_like(liquid), np.zeros_like(liquid))

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "TU TÍTULO", _fps(40), Wo / 2, 182 * K, 0.2 * Ho, below=True, how="pop")
    s.decorate = decorate
    return s


def cierre_goteo(rng):
    """A closing: the logo is on screen; drips run down from the top over it and cover the screen, and when the water
    slides away the logo is gone."""
    W, H = 640, 360
    cover, _, _ = water_f.goteo(rng, W, H)
    off = 20

    def shifted(f):
        return cover(f - off) if f >= off else np.zeros((H, W), bool)
    s = water_f._make(rng, W, H, shifted, None, None, frames=water_f.N + off)
    base = s.raster

    def frame(f):
        liq, fo = base(f)
        if not (water_f.FULL0 + off <= f <= water_f.FULL1 + off):
            liq = shifted(f)
        return liq, fo
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        logo(t, Wo, Ho, 0.0, Wo / 2, Ho / 2, 0.45 * Ho, below=True, how=None, motion=[(0, {"s": 1.0})],
             fade_out=_fps(water_f.FULL0 + off))
    s.decorate = decorate
    return s


def intro_cascada(rng):
    """An opening: a curtain of water falls over the screen and, when it has gone by, the title is there."""
    W, H = 640, 360
    cover, foam, physics = water_f.cortina(rng, W, H)
    s = water_f._make(rng, W, H, cover, foam, physics, frames=water_f.N + 25)

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "TU TÍTULO", _fps(water_f.FULL0), Wo / 2, Ho / 2, 0.2 * Ho, below=True, how=None,
              motion=[(0, {"s": 1.0})])
    s.decorate = decorate
    return s


def texto_gotas_golpean(rng):
    """Drops fall on the title one by one; each lands on the top edge of the letters and splashes, and the title gives
    a little under the hit."""
    W, H = 640, 360
    N = 90
    s = Sim(W, H, N, gravity=0.6, rng=rng)
    top = 150
    hits = [(rng.uniform(170, 470), int(t)) for t in (14, 30, 41, 58, 70)]
    drops = []
    for (x, t) in hits:
        fall = 14
        y0 = top - 9 - fall * 6 - 0.6 * fall * (fall + 1) / 2
        drops.append((s.add(x, y0, 0, 6.0, 9.0, born=t - fall, drag=0.0), x, t))
    rs = []
    for (d, x, t) in drops:
        rs += _ground_wings(s, rng, x, top, t, power=0.75, low=False, t_break=5, life=6, fade=0.84)

    def land(sim, f):
        for (d, x, t) in drops:
            if f == t:
                sim.drops[d].r = 0.0
                sim.ones_from, sim.ones_until = f, f + 3
    s.hooks.append(land)
    _with_rasters(s, rs)

    def decorate(t, tr, Wo, Ho, dur):
        mo = [(0, {"dy": 0.0})]
        for (_, _, tt) in drops:
            mo += [(_fps(tt), {"dy": 0.0}, "snap"), (_fps(tt) + 0.06, {"dy": 0.012 * Ho}, "out"),
                   (_fps(tt) + 0.3, {"dy": 0.0})]
        title(t, Wo, Ho, "TU TÍTULO", 0.0, Wo / 2, (top + 34) * K, 0.2 * Ho, below=True, how=None, motion=mo)
    s.decorate = decorate
    return s


def logo_charco(rng):
    """Seen from above, a puddle spreads out from a point and the logo rises out of the middle of it, rings running
    out around it."""
    W, H = 640, 360
    s = Sim(W, H, 80, gravity=0.0, rng=rng)
    p = Pool(s, 320, 185, 10, 5, 0, rng, ring_life=40)
    lobes = water_f._lobes(rng, 1.6)
    for k in range(3):
        p.impact(0, 0, 14 + 9 * k, 9.0, ts=0.6, crown=False, jet=False, drop=False, rings=1, crater=False)
    base = p.frame

    def frame(f):
        r = 240 * _ease(f / 26.0) ** 0.8 + 10
        p.rx, p.ry = r, r * 0.55
        liq, foam = base(f)
        m = np.zeros((H, W), np.uint8)
        cv2.fillPoly(m, [water_f._wobble_poly(320, 185, r, 0.0, lobes, 0.55, n=140)], 1)
        return m.astype(bool) | liq, foam
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        logo(t, Wo, Ho, _fps(16), Wo / 2, 185 * K, 0.45 * Ho, how="pop")
    s.decorate = decorate
    return s


for _name, _fn, _es in (
        ("texto_chorro", lambda rng: _texto_chorro(rng, 640, 360), "Título con chorro"),
        ("texto_chorro_v", lambda rng: _texto_chorro(rng, 360, 640), "Título con chorro (vertical)"),
        ("logo_gota", lambda rng: _logo_gota(rng, 640, 360), "Logo con gota"),
        ("logo_gota_v", lambda rng: _logo_gota(rng, 360, 640), "Logo con gota (vertical)"),
        ("texto_gotea", texto_gotea, "Título que gotea"), ("texto_sale_agua", texto_sale_agua, "Título que sale del agua"),
        ("texto_cae_agua", texto_cae_agua, "Título que cae al agua"),
        ("texto_ola", lambda rng: _texto_ola(rng, 640, 360), "Título con ola"),
        ("texto_ola_v", lambda rng: _texto_ola(rng, 360, 640), "Título con ola (vertical)"),
        ("logo_remolino", logo_remolino, "Logo con remolino"),
        ("logo_salpica", lambda rng: _logo_salpica(rng, 640, 360), "Logo que salpica"),
        ("logo_salpica_v", lambda rng: _logo_salpica(rng, 360, 640), "Logo que salpica (vertical)"),
        ("texto_lluvia", texto_lluvia, "Título bajo la lluvia"), ("titulo_burbujas", titulo_burbujas, "Título con burbujas"),
        ("cierre_goteo", cierre_goteo, "Cierre con goteo"), ("intro_cascada", intro_cascada, "Intro con cascada"),
        ("texto_gotas_golpean", texto_gotas_golpean, "Gotas que golpean el título"),
        ("logo_charco", logo_charco, "Logo en un charco")):
    register(_name, _fn, _es)
