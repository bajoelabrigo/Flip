"""21612734 E06 sparkle dust (17.0-18.2 s, frames 510-546, on ones): a particle emitter, not drawn dot by dot.
What the reference shows (read by eye off the frames): small bursts of 1-3 px white dots that pop at a point and
spread out like a sparkler (16-28 dots each), first one or two at the upper left/right (512-516), then more and
more all round the woman (about 15 bursts on screen by 531), the older ones spreading wider and thinner into loose
dust; from about 528 soft white balls (5-8 px, blurred) float among them; everything fades out by 546.
Our own emitter: burst centres and timings come from a seeded random inside the areas read by eye (mostly away
from the face); nothing is taken from the video's pixels. Sim px.
Lists: DRAWINGS = the dots; DRAWINGS_soft = the soft balls (wide glow)."""
import math
import random


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


F0, F1 = 510, 546
# where bursts pop (x0, y0, x1, y1, weight): left side, top, right side, lower right; a few beside the hair at the bottom
AREAS = [(10, 40, 200, 300, 0.30), (180, 0, 470, 90, 0.18), (440, 20, 635, 300, 0.40), (150, 230, 230, 340, 0.05), (420, 230, 470, 340, 0.04)]


def _rate(f):              # bursts born at frame f
    if f < 512 or f > 532:
        return 0.0
    if f < 518:
        return 1.0
    return 2.6 if f < 530 else 1.6


def _emit(seed=6):
    rnd = random.Random(seed)
    dots, soft = [], []
    acc = 0.0
    for f in range(F0, F1 + 1):
        acc += _rate(f)
        while acc >= 1.0:
            acc -= 1.0
            x0, y0, x1, y1, _w = rnd.choices(AREAS, weights=[a[4] for a in AREAS])[0]
            cx, cy = rnd.uniform(x0, x1), rnd.uniform(y0, y1)
            life = rnd.randint(12, 17)
            for _ in range(rnd.randint(16, 28)):
                a = rnd.uniform(0, 6.283)
                sp = rnd.uniform(0.3, 1.8)
                r0 = rnd.choice((0.7, 0.9, 1.1, 1.1, 1.4, 1.8))
                dots.append((f + rnd.randint(0, 2), life + rnd.randint(-3, 3), cx + rnd.uniform(-3, 3),
                             cy + rnd.uniform(-3, 3), math.cos(a) * sp, math.sin(a) * sp + 0.15, r0,
                             rnd.uniform(0, 6.28)))
        for _k in range(2 if 527 <= f <= 541 else 0):
            x0, y0, x1, y1, _w = rnd.choice(AREAS[:3])
            soft.append((f, rnd.randint(8, 14), rnd.uniform(x0, x1), rnd.uniform(y0, y1),
                         rnd.uniform(-0.5, 0.5), rnd.uniform(-0.6, 0.2), rnd.uniform(3.5, 6.5), 0.0))

    def frames(parts, shrink):
        out = []
        for f in range(F0, F1 + 1):
            cur = []
            for b, life, x, y, vx, vy, r, ph in parts:
                if b <= f < b + life:
                    a = f - b
                    k = 1.0 - 0.5 * a / life          # slows down as it spreads
                    tw = 0.7 + 0.3 * math.sin(ph + a * 1.9)
                    fade = min(1.0, (b + life - f) / 3.0)
                    rr = max(0.45, r * (tw if shrink else 1.0) * fade)
                    cur.append(D(round(x + vx * a * k, 1), round(y + vy * a * k, 1), rr, rr))
            out.append(cur)
        return out

    return frames(dots, True), frames(soft, False)


TIMES = [round(f / 30.0, 4) for f in range(F0, F1 + 1)]
DRAWINGS, DRAWINGS_soft = _emit()
COLOURS = {"DRAWINGS_soft": "#ffffff", "DRAWINGS": "#ffffff"}
STYLE = "flat"
GLOW = ("#ffffff", 4, 0.8)
GLOW_soft = ("#ffffff", 14, 0.9)
