"""22809113 E02 (Electricidad: anillo de arcos que se cierra -- two sparks appear at opposite corners of the
(skipped) logo, grow into two arcs that close into a ring of crackling arcs round it, the ring gets rough, breaks
into a dotted ring and fades to specks), drawing by drawing: 18 drawings (5.3333 s on, every frame of the original),
read by eye off the grid and written by hand. White core list in front of a cyan rim list (the core widened); cyan
halo = GLOW. --box 200,70,450,290. Sim px."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def B(pts, w=0.9, a=0.4, b=0.4):
    """a thin arc: centre line, half-width w, tapered ends"""
    return S(pts, [a] + [w] * (len(pts) - 2) + [b])


def ARC(cx, cy, rx, ry, k0, k1, hw=1.0):
    """the part of an ellipse from k0 to k1 of the turn (0 = right, 0.25 = bottom), tapered ends"""
    n = max(3, int(32 * abs(k1 - k0)) + 1)
    pts = []
    for i in range(n):
        t = 2 * math.pi * (k0 + (k1 - k0) * i / (n - 1))
        pts.append((round(cx + rx * math.cos(t), 1), round(cy + ry * math.sin(t), 1)))
    return B(pts, hw)


def RING(cx, cy, rx, ry, segs, hw=1.0):
    return [ARC(cx, cy, rx, ry, k0, k1, hw) for k0, k1 in segs]


def SPECKS(pts, r=0.9):
    return [D(x, y, r, r) for x, y in pts]


TIMES = [5.3333, 5.3667] + [round(5.4 + f / 30.0, 4) for f in range(16)]

DRAWINGS_core = [
    # 0 two small sparks at opposite corners
    [B([(270, 104), (285, 96), (300, 90)], 0.9), B([(340, 258), (360, 252), (385, 244)], 0.9)],
    # 1 they grow
    [B([(300, 88), (284, 103), (272, 122), (266, 140)], 1.0), B([(368, 258), (386, 246), (397, 232), (402, 218)], 1.0)],
    # 2 two arcs, top-left and bottom-right
    [B([(283, 108), (265, 120), (250, 137), (240, 158), (238, 178)], 1.0),
     B([(367, 249), (385, 244), (400, 237), (410, 227), (417, 216)], 1.0)],
    # 3 they swing round
    [B([(279, 108), (262, 125), (250, 145), (254, 160), (258, 170)], 1.0),
     B([(379, 245), (397, 238), (412, 228), (420, 212), (425, 195)], 1.0)],
    # 4 a left and a right arc
    [B([(262, 120), (246, 140), (237, 162), (240, 195), (250, 220), (275, 237)], 1.1),
     B([(408, 145), (420, 165), (425, 187), (420, 210), (412, 228), (383, 241)], 1.1)],
    # 5 the arcs open up and down
    [B([(233, 137), (226, 165), (225, 195), (235, 225), (250, 245)], 1.1),
     B([(404, 112), (415, 135), (421, 162), (418, 195), (412, 220), (392, 237)], 1.1)],
    # 6 a full ring of arcs with gaps
    RING(316, 178, 92, 84, [(0.02, 0.2), (0.24, 0.47), (0.52, 0.72), (0.76, 0.97)], 1.1),
    # 7 the ring slides with the logo
    RING(331, 178, 86, 84, [(0.0, 0.17), (0.22, 0.43), (0.5, 0.68), (0.73, 0.94)], 1.1),
    # 8 it gets rough: shorter crackling arcs
    RING(325, 174, 88, 80, [(0.03, 0.12), (0.15, 0.24), (0.3, 0.4), (0.45, 0.52), (0.55, 0.66), (0.7, 0.78),
                            (0.82, 0.9), (0.93, 0.99)], 1.2)
    + [B([(240, 170), (234, 178), (244, 186), (236, 194)], 0.9), B([(410, 160), (418, 168), (410, 178)], 0.9)],
    # 9
    RING(329, 178, 92, 75, [(0.0, 0.1), (0.13, 0.22), (0.27, 0.38), (0.42, 0.5), (0.54, 0.64), (0.68, 0.76),
                            (0.8, 0.88), (0.91, 0.98)], 1.2)
    + [B([(240, 168), (232, 176), (242, 186), (236, 196)], 1.0), B([(418, 175), (426, 185), (418, 195)], 1.0)],
    # 10 rough and thick
    RING(327, 178, 90, 84, [(0.0, 0.09), (0.12, 0.2), (0.24, 0.34), (0.38, 0.46), (0.5, 0.6), (0.64, 0.72),
                            (0.76, 0.85), (0.88, 0.96)], 1.4)
    + [B([(242, 200), (236, 210), (244, 220)], 1.0), B([(410, 150), (418, 160), (412, 170)], 1.0)],
    # 11 breaking into a dotted ring
    RING(329, 182, 88, 82, [(0.0, 0.05), (0.09, 0.13), (0.18, 0.23), (0.28, 0.32), (0.37, 0.41), (0.46, 0.5),
                            (0.55, 0.59), (0.64, 0.69), (0.74, 0.78), (0.83, 0.87), (0.92, 0.96)], 1.0),
    # 12 dots
    RING(329, 182, 86, 80, [(0.02, 0.05), (0.11, 0.14), (0.2, 0.22), (0.3, 0.33), (0.4, 0.42), (0.5, 0.53),
                            (0.6, 0.62), (0.7, 0.73), (0.8, 0.82), (0.9, 0.93)], 0.9),
    # 13 specks
    SPECKS([(418, 180), (412, 220), (380, 250), (330, 262), (280, 250), (250, 215), (244, 175), (262, 128),
            (300, 105), (350, 100), (395, 120)], 1.0),
    # 14
    SPECKS([(415, 200), (370, 255), (300, 262), (252, 230), (246, 160), (285, 112), (372, 104)], 0.9),
    # 15
    SPECKS([(410, 210), (320, 268), (250, 200), (300, 108)], 0.8),
    # 16
    SPECKS([(412, 190), (262, 240)], 0.7),
    # 17 gone
    [],
]


def _rim(items, by=1.5):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#2ad8e8", "DRAWINGS_core": "#f6ffff"}
STYLE = "flat"
GLOW = ("#18c8e0", 10, 0.55)
