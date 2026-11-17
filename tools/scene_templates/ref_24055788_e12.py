"""24055788 E12 (Energia: anillo ovalado -- a white oval flashes over the front wheel, opens into a thick white ring
that grows, bursts into a white column and a thin circle that wipes to the next shot, where a tall oval ring sits
on the right, thins to cyan and leaves two thin arcs that fade), drawing by drawing: 10 drawings (16.0667 s on, one
per frame of the original), read by eye off the grid and written by hand. White core list in front of a cyan rim
list (+ a cyan arc in drawing 3); cyan halo = GLOW. The rings are drawn as ellipses (the original is a little
bean-shaped). --box 0,0,640,360. Sim px."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


def B(pts, w, a=0.6, b=0.6):
    return S(pts, [a] + [w] * (len(pts) - 2) + [b])


def RW(cx, cy, rx, ry, ang=0.0, hw=3.0, k0=0.0, k1=1.0):
    """a ring (a closed stroke round an ellipse), or the part of it from k0 to k1 of the turn"""
    a = math.radians(ang)
    n = max(3, int(24 * (k1 - k0)) + 1)
    pts = []
    for i in range(n):
        t = 2 * math.pi * (k0 + (k1 - k0) * i / (n - 1))
        x, y = rx * math.cos(t), ry * math.sin(t)
        pts.append((round(cx + x * math.cos(a) - y * math.sin(a), 1), round(cy + x * math.sin(a) + y * math.cos(a), 1)))
    full = k1 - k0 >= 0.999
    return S(pts, [hw] * n if full else [0.6] + [hw] * (n - 2) + [0.6])


TIMES = [16.0667, 16.1, 16.1333, 16.1667, 16.2, 16.2333, 16.2667, 16.3, 16.3333, 16.3667]

DRAWINGS_core = [
    # 0 a tall white oval flashes over the front wheel
    [D(208, 200, 40, 92)],
    # 1 it opens into a thick white ring
    [D(197, 183, 83, 158), HD(211, 183, 39, 117)],
    # 2 the ring grows
    [D(214, 192, 96, 150), HD(227, 183, 50, 108)],
    # 3 it bursts: a white column through the frame and a thin circle round it
    [P([(292, 15), (330, 15), (335, 100), (325, 200), (330, 300), (320, 350), (295, 350), (300, 250), (290, 150)]),
     RW(298, 183, 200, 175, 0, 1.5)],
    # 4 (new shot) a tall oval ring on the right
    [D(427, 180, 82, 170, -5), HD(429, 183, 54, 133, -5)],
    # 5 it thins
    [RW(428, 180, 74, 136, -5, 3.5)],
    # 6 one thin arc is left on its right side
    [B([(443, 60), (475, 110), (493, 175), (485, 240), (468, 285)], 1.5), B([(365, 140), (368, 165), (366, 195)], 1.0)],
    # 7 two arcs
    [B([(352, 70), (362, 110), (365, 160), (360, 185)], 1.2), B([(448, 77), (478, 120), (490, 185), (480, 240), (468, 270)], 1.5)],
    # 8 fading
    [B([(378, 80), (390, 130), (385, 200)], 1.0), B([(478, 72), (495, 130), (497, 190), (485, 237)], 1.2)],
    # 9 gone
    [],
]


def _rim(items, by=2.5):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        elif it[0] == "hd":
            out.append(("hd", it[1], it[2], max(0.5, it[3] - by), max(0.5, it[4] - by), it[5]))
        elif it[0] == "p":
            out.append(it)
            ring = list(it[1]) + [it[1][0]]
            out.append(("s", ring, [by] * len(ring)))
        else:
            out.append(it)
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]
DRAWINGS[3] = DRAWINGS[3] + [RW(380, 90, 35, 75, 0, 4, 0.25, 0.75)]

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 12, 0.6)
