"""Section C of the 150 water effects: rain and weather (docs/estudio-agua/plan-150.md)."""

from __future__ import annotations

import math

import cv2
import numpy as np

from vfx_liquid_gen import K, RAIN, Sim
from vfx_water import Pool, register
from water_a import _glass

S = 2   # rain is drawn at twice the resolution: thin streaks stay clean


def _rain(rng, W, H, layers, N=30, ground=True, band=None, gust=0.0, crowns=False, gy_fn=None):
    """Rain as streaks (study, part 1 § 1–2): layers = [(count, cycle frames, length, width, lean°, (ground band))],
    far = many short thin slow ones, near = few long thick fast ones; each lands on its ground line and splashes for
    3 drawings (spot + low droplets, ring, wider ring). gust: how much the lean swings over the loop (a storm).
    band: only show streaks within this many px above their ground (rain seen only near the floor). On ones."""
    W_, H_ = W * S, H * S
    s = Sim(W_, H_, N, gravity=0.0, rng=rng)
    s.k = K / S
    s.palette = RAIN
    s.ones_from, s.ones_until = 0, N
    streaks = []
    for (n, T, L, wdt, lean, gb) in layers:
        for _ in range(n):
            x0 = rng.uniform(-60, W_ + 60)
            gy = rng.uniform(*gb) * H_
            if gy_fn is not None and gy_fn(x0 / S) is not None:
                gy = gy_fn(x0 / S) * S                 # it lands on something (the top of a title)
            streaks.append(dict(x0=x0, gy=gy, T=T, ph=rng.uniform(0, 1),
                                L=2.2 * S * L * rng.uniform(0.75, 1.3), w=S * 0.75 * max(1.1, wdt), lean=lean,
                                sc=S * (0.6 + 0.4 * wdt / 2.2)))

    def frame(f):
        liquid = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        swing = gust * math.sin(2 * math.pi * f / N)
        for st in streaks:
            T = st["T"]
            span = st["gy"] + 20 + st["L"]
            k = (f + st["ph"] * T) % T
            fall = T - 3
            tan = math.tan(math.radians(st["lean"] + swing * (1.3 if st["lean"] > 12 else 1.0)))
            if k < fall:
                y = -st["L"] - 10 + span * (k / fall)
                if y > st["gy"] or (band is not None and y < st["gy"] - band * S):
                    continue
                x = st["x0"] + (y - st["gy"]) * tan
                x1, y1 = x - st["L"] * tan, y - st["L"]
                dx, dy = x - x1, y - y1
                n = math.hypot(dx, dy) or 1.0
                nx, ny = -dy / n * st["w"], dx / n * st["w"]
                poly = np.array([(x1, y1), (x + nx, y + ny), (x - nx, y - ny)], np.float32)
                cv2.fillConvexPoly(liquid, np.round(poly * 4).astype(np.int32), 1, shift=2)
                cv2.circle(liquid, (int(round(x * 4)), int(round(y * 4))), int(round(st["w"] * 4)), 1, -1, shift=2)
            elif ground:
                j = int(k - fall)
                x, y, sc = st["x0"], st["gy"], st["sc"]
                if j == 0:
                    cv2.ellipse(liquid, (int(x), int(y)), (int(4 * sc), max(1, int(1.3 * sc))), 0, 0, 360, 1, -1)
                    for side in (-1, 1):
                        cv2.circle(liquid, (int(x + side * 5 * sc), int(y - 3 * sc)), max(1, int(1.2 * sc)), 1, -1)
                    if crowns and sc > 1.6:
                        for side in (-1, 0, 1):
                            cv2.line(liquid, (int(x + side * 3 * sc), int(y)), (int(x + side * 5 * sc), int(y - 6 * sc)),
                                     1, max(1, int(0.8 * sc)))
                elif j == 1:
                    cv2.ellipse(foam, (int(x), int(y)), (int(6 * sc), max(1, int(1.8 * sc))), 0, 0, 360, 1, 1)
                    for side in (-1, 1):
                        cv2.circle(liquid, (int(x + side * 8 * sc), int(y - 2 * sc)), max(1, int(0.9 * sc)), 1, -1)
                elif sc > 0.8 * S:
                    cv2.ellipse(foam, (int(x), int(y)), (int(8.5 * sc), max(1, int(2.4 * sc))), 0, 0, 360, 1, 1)
        return liquid.astype(bool), foam.astype(bool)

    s.raster = frame
    s.shade = lambda f, liquid, dark, shine: (np.zeros_like(liquid), np.zeros_like(liquid))
    return s


RAIN_LAYERS = ((64, 30, 9.0, 0.9, 17, (0.70, 0.80)), (34, 15, 17.0, 1.3, 13, (0.80, 0.90)),
               (14, 10, 32.0, 2.2, 9, (0.90, 0.99)))


def lluvia_v(rng):
    """Rain in 9:16: the same three depths, the ground lower and closer (a phone held upright)."""
    return _rain(rng, 360, 640, ((60, 30, 9.0, 0.9, 17, (0.78, 0.86)), (32, 15, 17.0, 1.3, 13, (0.86, 0.93)),
                                 (12, 10, 32.0, 2.2, 9, (0.93, 0.99))))


def llovizna(rng):
    """Drizzle: drops under half a millimetre fall slowly (2 m/s) and the least wind lays them over — very many short,
    thin, faint streaks at a steep slant, and almost no splashes (study, part 1 § 1)."""
    return _rain(rng, 640, 360, ((150, 30, 4.0, 0.7, 34, (0.72, 0.86)), (70, 30, 6.0, 0.8, 30, (0.84, 0.99))),
                 ground=False)


AGUACERO = ((110, 30, 12.0, 1.0, 20, (0.68, 0.80)), (70, 15, 22.0, 1.5, 12, (0.78, 0.90)),
            (30, 10, 40.0, 2.4, 6, (0.88, 0.99)))


def llovizna_v(rng):
    return _rain(rng, 360, 640, ((140, 30, 4.0, 0.7, 34, (0.80, 0.90)), (64, 30, 6.0, 0.8, 30, (0.88, 0.99))),
                 ground=False)


def aguacero(rng):
    """A downpour: big drops (2–5 mm) fall fast and nearly straight, the small ones lean more — two slants mixed; the
    ground boils with splashes and little crowns (study, part 1 § 1)."""
    return _rain(rng, 640, 360, AGUACERO, crowns=True)


def aguacero_v(rng):
    return _rain(rng, 360, 640, ((90, 30, 12.0, 1.0, 20, (0.76, 0.86)), (56, 15, 22.0, 1.5, 12, (0.85, 0.93)),
                                 (24, 10, 40.0, 2.4, 6, (0.92, 0.99))), crowns=True)


def tormenta(rng):
    """A storm: a downpour whose wind comes in gusts — the whole rain swings over and back over the loop, the small
    drops more than the big ones (study, part 1 § 1 and part 2 § 2)."""
    return _rain(rng, 640, 360, AGUACERO, N=60, crowns=True, gust=14.0)


def lluvia_suelo(rng):
    """Only the ground in the rain: the last of each streak and its splash, a band to lay under a title or across the
    bottom of a picture (a loop)."""
    return _rain(rng, 640, 360, ((90, 30, 9.0, 0.9, 15, (0.80, 0.86)), (60, 15, 17.0, 1.3, 12, (0.86, 0.93)),
                                 (26, 10, 32.0, 2.2, 8, (0.93, 0.99))), band=70, crowns=True)


def lluvia_charco(rng):
    """Rain on a puddle, seen from above (a loop): drops land all over it — small ones only make rings, big ones a
    tiny crown first; the rings cross without bumping (study, part 1 § 2 and § 6)."""
    N = 60
    s = Sim(560, 320, 60 + N, gravity=0.0, rng=rng)
    s.skip = 60
    p = Pool(s, 280, 175, 262, 128, 0, rng, ring_life=26)
    hits = [(rng.uniform(-0.92, 0.92), rng.uniform(-0.9, 0.9), int(rng.integers(0, N)), rng.uniform(2.5, 6.0))
            for _ in range(46)]
    for (u, z, t0, R) in hits:
        for rep in range(3):
            big = R > 5.2
            p.impact(u, z, t0 + rep * N, R, ts=0.45, crown=big, jet=False, drop=False, rings=2 if big else 1,
                     height=0.5)
    return s


def lluvia_vidrio(rng):
    """Rain on a window (a loop): beads all over the pane, several running down in jerks, eating others and leaving
    trails (study, part 1 § 2)."""
    return _glass(rng, 640, 360, 150, 150, 2.0, 12.0, [(90, 0, 8.0), (260, 40, 10.0), (420, 85, 7.0), (560, 120, 9.0)],
                  regrow=90)


def lluvia_v_vidrio(rng):
    return _glass(rng, 360, 640, 150, 140, 2.0, 12.0, [(80, 0, 8.0), (200, 55, 10.0), (300, 105, 7.0)], regrow=90)


def lluvia_lente(rng):
    """Drops on the lens: few, big and of different sizes, almost still; one slides slowly down (a loop)."""
    return _glass(rng, 640, 360, 180, 13, 12.0, 34.0, [(380, 30, 16.0)], regrow=170)


register("lluvia_v", lluvia_v, "Lluvia (vertical)")
register("llovizna", llovizna, "Llovizna")
register("llovizna_v", llovizna_v, "Llovizna (vertical)")
register("aguacero", aguacero, "Aguacero")
register("aguacero_v", aguacero_v, "Aguacero (vertical)")
register("tormenta", tormenta, "Tormenta")
register("lluvia_suelo", lluvia_suelo, "Lluvia en el suelo")
register("lluvia_charco", lluvia_charco, "Lluvia en un charco")
register("lluvia_vidrio", lluvia_vidrio, "Lluvia en la ventana")
register("lluvia_v_vidrio", lluvia_v_vidrio, "Lluvia en la ventana (vertical)")
register("lluvia_lente", lluvia_lente, "Gotas en la lente")
