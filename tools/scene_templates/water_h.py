"""Section H of the 150 water effects: frames, lower thirds and buttons (docs/estudio-agua/plan-150.md,
study part 3 § 5b and § 5e)."""

from __future__ import annotations

import math

import cv2
import numpy as np

from scene import centered
from vfx_liquid_gen import K, Sim, _disc_chain, _ease
from vfx_water import register
from water_b import _sheet, _with_rasters
from water_e import CALM, _sea
from water_g import _fps, title

MONT = "Montserrat"


def _marco(rng, W, H):
    """A frame of water round the picture (a loop): a band along every edge whose inner edge rolls in slow waves,
    white water running along it; the middle stays free (in 9:16 the band is thicker top and bottom, where the app's
    own buttons sit)."""
    N = 90
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    vert = H > W
    bt = (52, 70) if vert else (36, 36)      # band: sides, top/bottom

    def inner(f):
        pts = []
        per = 2 * (W + H)
        for k in range(240):
            u = k / 240
            d = u * per
            if d < W:
                x, y, nx, ny = d, bt[1], 0, 1
            elif d < W + H:
                x, y, nx, ny = W - bt[0], d - W, -1, 0
            elif d < 2 * W + H:
                x, y, nx, ny = W - (d - W - H), H - bt[1], 0, -1
            else:
                x, y, nx, ny = bt[0], H - (d - 2 * W - H), 1, 0
            w = 9 * math.sin(2 * math.pi * (u * 12 - f / N * 2)) + 5 * math.sin(2 * math.pi * (u * 29 + f / N * 3))
            pts.append((x + nx * w, y + ny * w))
        return np.array(pts, np.int32)

    def frame(f):
        m = np.ones((H, W), np.uint8)
        poly = inner(f)
        cv2.fillPoly(m, [poly], 0)
        foam = np.zeros((H, W), np.uint8)
        cv2.polylines(foam, [poly], True, 1, 4)
        return m.astype(bool), foam.astype(bool) & m.astype(bool)
    s.raster = frame
    return s


def _lower_third(rng, kind):
    """A name's lower third made of water (study part 3 § 5e): the box comes in as water, rocks gently while it is
    on screen (never dead still), and leaves as water. kind: 'ola' (a wave runs in from the left and settles into the
    box), 'gota' (a drop falls and flattens into the box, which drains down at the end), 'chorro' (a jet draws the
    line under the name)."""
    W, H = 640, 360
    N = 150
    s = Sim(W, H, N, gravity=0.5, rng=rng)
    x0, x1, y0, y1 = 40, 360, 262, 312
    IN, OUT = 24, 120
    xs = np.arange(W, dtype=np.float32)

    def box_mask(f, reach=1.0, drain=0.0):
        m = np.zeros((H, W), np.uint8)
        right = x0 + (x1 - x0) * reach
        top = y0 + 3 * np.sin(xs / 30 + f * 0.25) + (y1 - y0) * drain
        rows = np.arange(H)[:, None]
        m = ((rows >= top[None, :]) & (rows <= y1) & (xs[None, :] >= x0) & (xs[None, :] <= right)).astype(np.uint8)
        if reach > 0.02:
            cv2.ellipse(m, (int(right), int((y0 + y1) / 2 + (y1 - y0) * drain / 2)),
                        (14, max(2, int((y1 - y0) * (1 - drain) / 2))), 0, 0, 360, 1, -1)
        return m

    if kind == "ola":
        def frame(f):
            if f < IN:
                u = _ease(f / IN)
                m = box_mask(f, u)
                # The crest leading it, curling over.
                cx = x0 + (x1 - x0) * u
                cv2.ellipse(m, (int(cx), y0 - 6), (22, 14), 0, 180, 360, 1, 8)
            elif f < OUT:
                m = box_mask(f, 1.0)
            else:
                u = _ease((f - OUT) / 24.0)
                m = box_mask(f, 1.0)
                m[:, : int(x0 + (x1 - x0 + 60) * u)] = 0
            return m.astype(bool), np.zeros((H, W), bool)
    elif kind == "gota":
        HIT = 16
        drop = s.add((x0 + x1) / 2, -30, 0, 10.0, 22.0, drag=0.0)

        def frame(f):
            if f < HIT:
                return np.zeros((H, W), bool), np.zeros((H, W), bool)
            if f < OUT:
                u = _ease((f - HIT) / 10.0)
                m = np.zeros((H, W), np.uint8)
                cx = (x0 + x1) / 2
                half = (x1 - x0) / 2 * u + 20
                cv2.ellipse(m, (int(cx), int((y0 + y1) / 2)), (int(half), int((y1 - y0) / 2 * (1.6 - 0.6 * u))), 0, 0,
                            360, 1, -1)
                if u > 0.9:
                    m |= box_mask(f, 1.0)
            else:
                m = box_mask(f, 1.0, drain=_ease((f - OUT) / 24.0))
            return m.astype(bool), np.zeros((H, W), bool)

        def hit(sim, f):
            if f == HIT:
                sim.drops[drop].r = 0.0
                sim.ones_from, sim.ones_until = f, f + 4
            if f > OUT and f % 3 == 0 and f < OUT + 22:
                sim.add(rng.uniform(x0, x1), y1, 0, 2.0, rng.uniform(4, 7), born=f, hold=12, fade=0.9, drag=0.0)
        s.hooks.append(hit)
    else:
        def frame(f):
            m = np.zeros((H, W), np.uint8)
            if f < OUT:
                head = x0 + (x1 - x0) * _ease(f / IN)
                for x in range(x0, int(head), 3):
                    y = y1 + 2 * math.sin(x / 20 + f * 0.3)
                    cv2.circle(m, (x, int(y)), 5, 1, -1)
                cv2.circle(m, (int(head), y1), 8, 1, -1)
            else:
                u = _ease((f - OUT) / 20.0)
                for x in range(int(x0 + (x1 - x0) * u), x1, 3):
                    cv2.circle(m, (x, int(y1 + 2 * math.sin(x / 20 + f * 0.3))), 5, 1, -1)
            return m.astype(bool), np.zeros((H, W), bool)

        def spray(sim, f):
            if f < IN:
                head = x0 + (x1 - x0) * _ease(f / IN)
                for _ in range(2):
                    sim.add(head + 6, y1, rng.uniform(1, 4), -rng.uniform(1, 4), rng.uniform(2, 3.5), born=f, hold=4,
                            fade=0.86, drag=0.03)
        s.hooks.append(spray)
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        on = _fps(IN if kind != "gota" else 26)
        title(t, Wo, Ho, "Nombre Apellido", on, (x0 + x1) / 2 * K, ((y0 + y1) / 2 if kind != "chorro" else y1 - 22) * K,
              0.07 * Ho, how="pop", fade_out=_fps(OUT))
    s.decorate = decorate
    return s


def boton_suscribete(rng):
    """A subscribe button that fills with water: the pill fills from the bottom, its surface rocking; at the 'click'
    the water jumps out of the top in a little splash; the label sits on it."""
    W, H = 480, 240
    N = 75
    s = Sim(W, H, N, gravity=0.5, rng=rng)
    x0, x1, y0, y1 = 110, 370, 85, 155
    CLICK = 46
    xs = np.arange(W, dtype=np.float32)
    rs = [_sheet(s, rng, ((x0 + x1) / 2, y0 + 4), 90, 40, 9.0, 0.6, 5, cols=12, rows=8, holes=1, fingers=5, r_drop=3.4,
                 start=CLICK, life=8)]

    def frame(f):
        pill = np.zeros((H, W), np.uint8)
        r = (y1 - y0) // 2
        cv2.rectangle(pill, (x0 + r, y0), (x1 - r, y1), 1, -1)
        cv2.circle(pill, (x0 + r, y0 + r), r, 1, -1)
        cv2.circle(pill, (x1 - r, y0 + r), r, 1, -1)
        fill_ = _ease(f / 36.0)
        level = y1 - (y1 - y0 + 6) * fill_ + 4 * np.sin(xs / 22 + f * 0.4) * (1 - fill_ * 0.6)
        water = (np.arange(H)[:, None] >= level[None, :]) & pill.astype(bool)
        outline = (cv2.dilate(pill, np.ones((7, 7), np.uint8)) - pill).astype(bool)
        m = water | outline
        for r_ in rs:
            m |= r_(f)
        return m, np.zeros((H, W), bool)
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "SUSCRÍBETE", 0.0, Wo / 2, (y0 + y1) / 2 * K, 0.13 * Ho, how=None,
              motion=[(0, {"s": 1.0}, "hold"), (_fps(CLICK), {"s": 0.9}, "back"), (_fps(CLICK) + 0.3, {"s": 1.0})])
    s.decorate = decorate
    return s


def boton_like(rng):
    """A drop falls on a heart made of water: the heart squashes, swells and throws a ring of droplets."""
    W, H = 360, 360
    N = 60
    s = Sim(W, H, N, gravity=0.45, rng=rng)
    HIT = 16
    drop = s.add(180, -20, 0, 9.0, 11.0, drag=0.0)
    rs = [_sheet(s, rng, (180, 160), 72 * k + 18, 22, 9.0, 0.6, 5, cols=10, rows=6, holes=1, fingers=3, r_drop=3.0,
                 start=HIT, life=8, grav=0.2) for k in range(5)]

    def heart(f):
        m = np.zeros((H, W), np.uint8)
        t = f - HIT
        k = 1.0 if t < 0 else 1 + 0.18 * math.exp(-t / 6) * math.cos(t * 0.9)
        sq = 1.0 if t < 0 else 1 - 0.1 * math.exp(-t / 5)
        c, r = (180, 190), 52 * k
        cv2.circle(m, (int(c[0] - r * 0.62), int(c[1] - r * 0.25 * sq)), int(r * 0.66), 1, -1)
        cv2.circle(m, (int(c[0] + r * 0.62), int(c[1] - r * 0.25 * sq)), int(r * 0.66), 1, -1)
        tri = np.array([(c[0] - r * 1.25, c[1] - r * 0.05), (c[0] + r * 1.25, c[1] - r * 0.05), (c[0], c[1] + r * 1.2 * sq)],
                       np.int32)
        cv2.fillConvexPoly(m, tri, 1)
        return m.astype(bool)

    def hit(sim, f):
        if f == HIT:
            sim.drops[drop].r = 0.0
            sim.ones_from, sim.ones_until = f, f + 4
    s.hooks.append(hit)
    _with_rasters(s, rs + [heart])
    return s


def separador_ola(rng):
    """A divider: a thin line of little waves running along, a curl at each crest (a loop)."""
    W, H = 640, 120
    N = 40
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    xs = np.arange(W, dtype=np.float32)

    def frame(f):
        ph = 2 * math.pi * f / N
        y = 70 - 14 * np.maximum(0, np.sin(xs / W * 2 * math.pi * 6 - ph)) ** 2.5
        m = ((np.arange(H)[:, None] >= y[None, :]) & (np.arange(H)[:, None] <= 82)).astype(np.uint8)
        foam = np.zeros((H, W), np.uint8)
        for k in range(6):
            cx = ((k + 0.25) / 6 + f / N / 6) % 1.0 * W
            cv2.ellipse(m, (int(cx + 6), 57), (9, 7), 0, 180, 360, 1, 4)
        return m.astype(bool), foam.astype(bool)
    s.raster = frame
    return s


def borde_mar(rng):
    """A strip of sea along the bottom of the picture (a loop): small swell in groups, a white line where the crests
    catch the light."""
    return _sea(rng, 640, 360, 300, ((5.0, 4, 2, 0.0), (2.5, 7, 3, 1.3), (1.0, 13, 5, 2.1)), glints=16)


def borde_mar_v(rng):
    return _sea(rng, 360, 640, 560, ((5.0, 3, 2, 0.0), (2.5, 5, 3, 1.3), (1.0, 9, 5, 2.1)), glints=12)


def _gotea(rng, W, H, corner):
    """Water clinging to an edge (or a corner) of the screen, dripping: drops gather, hang, let go and fall away (a
    loop)."""
    N = 90
    s = Sim(W, H, 60 + N, gravity=0.5, rng=rng)
    s.skip = 60
    if corner:
        spots = [(W - 30, 70, 0, 44), (W - 70, 30, 20, 52), (W - 16, 120, 35, 60)]
    else:
        spots = [(x, 34, int(rng.integers(0, N)), int(rng.integers(36, 60))) for x in np.linspace(30, W - 30, 6)]

    def drips(sim, f):
        for (x, y, t0, period) in spots:
            if (f - t0) % period == 0:
                sim.add(x, y + 12, 0, 1.5, 7.5, born=f, hold=40, fade=0.92, drag=0.0)
    s.hooks.append(drips)

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        if corner:
            cv2.ellipse(m, (W, 0), (110, 90), 0, 90, 180, 1, -1)
        else:
            xs = np.arange(W, dtype=np.float32)
            top = 26 + 5 * np.sin(xs / 31 + f * 0.1)
            m = (np.arange(H)[:, None] <= top[None, :]).astype(np.uint8)
        for (x, y, t0, period) in spots:
            u = ((f - t0) % period) / period
            r = 3 + 6 * _ease(u)
            cv2.ellipse(m, (int(x), int(y + 8 * u ** 1.5)), (int(r * 0.9), int(r * 1.2)), 0, 0, 360, 1, -1)
        return m.astype(bool), np.zeros((H, W), bool)
    s.raster = frame
    return s


def globo_dialogo(rng):
    """A speech bubble made of water: it swells up out of a drop, wobbles, the words appear in it; then it pops into
    drops that fall away."""
    W, H = 520, 360
    N = 90
    s = Sim(W, H, N, gravity=0.45, rng=rng)
    POP = 66
    cx, cy = 260, 160

    def frame(f):
        m = np.zeros((H, W), np.uint8)
        if f < POP:
            u = _ease(f / 14.0)
            w = 0.05 * math.sin(f * 0.6) * math.exp(-f / 30)
            cv2.ellipse(m, (cx, cy), (int(180 * u * (1 + w)), int(90 * u * (1 - w))), 0, 0, 360, 1, -1)
            if u > 0.6:
                tri = np.array([(cx - 70, cy + 60), (cx - 20, cy + 70), (cx - 110, cy + 130)], np.int32)
                cv2.fillConvexPoly(m, tri, 1)
        return m.astype(bool), np.zeros((H, W), bool)

    def pop(sim, f):
        if f == POP:
            sim.ones_from, sim.ones_until = f, f + 4
            for k in range(40):
                a = 2 * math.pi * k / 40
                x, y = cx + 180 * math.cos(a) * rng.uniform(0.3, 1.0), cy + 90 * math.sin(a) * rng.uniform(0.3, 1.0)
                sim.add(x, y, 2.5 * math.cos(a), 1.5 * math.sin(a) - 1, rng.uniform(5, 10), born=f, hold=12, fade=0.88,
                        drag=0.02)
    s.hooks.append(pop)
    s.raster = frame

    def decorate(t, tr, Wo, Ho, dur):
        title(t, Wo, Ho, "¡Hola!", _fps(14), cx * K, cy * K, 0.17 * Ho, how="pop", fade_out=_fps(POP - 6))
    s.decorate = decorate
    return s


def barra_progreso(rng):
    """A progress bar that fills with water: the water runs in from the left, its front a rolling wave, bubbles inside;
    when full, the surface settles."""
    W, H = 640, 200
    N = 120
    s = Sim(W, H, N, gravity=0.0, rng=rng)
    x0, x1, y0, y1 = 60, 580, 80, 120
    bub = [(rng.uniform(0, 1), rng.uniform(0, 1), rng.uniform(2, 4)) for _ in range(14)]

    def frame(f):
        frame_ = np.zeros((H, W), np.uint8)
        cv2.rectangle(frame_, (x0 - 6, y0 - 6), (x1 + 6, y1 + 6), 1, 3)
        u = _ease(f / 96.0)
        front = x0 + (x1 - x0) * u
        rows = np.arange(H, dtype=np.float32)[:, None]
        cols = np.arange(W, dtype=np.float32)[None, :]
        lean = (y1 - rows) * 0.25 * (1 - u)
        water = (cols >= x0) & (cols <= np.minimum(front + lean, x1)) & (rows >= y0) & (rows <= y1)
        m = frame_.astype(bool) | water
        foam = np.zeros((H, W), np.uint8)
        for (bx, by, r) in bub:
            x = x0 + bx * (front - x0)
            y = y1 - ((by + f / 40) % 1.0) * (y1 - y0)
            if x < front - 6:
                cv2.circle(foam, (int(x), int(y)), int(r), 1, 1)
        return m, foam.astype(bool) & water
    s.raster = frame
    return s


for _name, _fn, _es in (
        ("marco_agua", lambda rng: _marco(rng, 640, 360), "Marco de agua"),
        ("marco_agua_v", lambda rng: _marco(rng, 360, 640), "Marco de agua (vertical)"),
        ("tercio_ola", lambda rng: _lower_third(rng, "ola"), "Tercio inferior con ola"),
        ("tercio_gota", lambda rng: _lower_third(rng, "gota"), "Tercio inferior con gota"),
        ("tercio_chorro", lambda rng: _lower_third(rng, "chorro"), "Tercio inferior con chorro"),
        ("boton_suscribete", boton_suscribete, "Botón Suscríbete de agua"), ("boton_like", boton_like, "Me gusta de agua"),
        ("separador_ola", separador_ola, "Separador de olas"), ("borde_mar", borde_mar, "Franja de mar"),
        ("borde_mar_v", borde_mar_v, "Franja de mar (vertical)"),
        ("esquina_gotea", lambda rng: _gotea(rng, 640, 360, True), "Esquina que gotea"),
        ("borde_gotea_v", lambda rng: _gotea(rng, 360, 640, False), "Borde que gotea (vertical)"),
        ("globo_dialogo", globo_dialogo, "Globo de diálogo de agua"), ("barra_progreso", barra_progreso, "Barra de agua")):
    register(_name, _fn, _es)
