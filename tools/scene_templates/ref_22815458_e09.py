"""22815458 E09 (Explosión: chispa en estrella -- seven four-point star sparks pop one after another along the text row
and each one reveals letters of «AMAZING ELEMENTS»: a thin small star, a big star with a pinwheel of curved blades
(held two frames, the second a bit bigger), a burst of loose shards over the new letters, then the shards thin out
to specks), drawing by drawing: 24 drawings at 24 drawings/s (27.1333 s on; frame 816 is a hold of 815), read by eye
off the grid and written by hand. Each spark has the same four stages; the stage outlines were read off the first
spark (centre 183, 257, zoomed) and the centre of every spark, its stage in each drawing and a small turn were read
off the row. White body; the cyan list is the white one fattened (the cyan rim); cyan glow. --box 130,225,530,290.
Sim px.

Text (a text clip, not drawn): «AMAZING ELEMENTS», white with a cyan glow, heavy sans caps, one line centred on
(300, 260), about 22 px tall (y 249-271), x 157-460. Letters appear where each spark bursts: AM (27.23 s), EL (27.33),
NG (27.40), EN (27.50), AZI (27.63), ME (27.73), TS (27.87); whole line from 27.93 s. The same sparks and text come
again at 30.0 s. The drifting outlined shards (E08 debris) behind are not drawn."""
import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


FR = [814, 815] + list(range(817, 839))
TIMES = [round(f / 30.0, 4) for f in FR]


def _blade(tip, w, bend=0.18):
    """A curved blade from the centre to tip, bent clockwise (the pinwheel)."""
    tx, ty = tip
    mx, my = tx * 0.5 - ty * bend, ty * 0.5 + tx * bend
    return ((0, 0), (mx, my), (tx, ty)), w


# stage outlines relative to the centre (read off spark 1, x right, y down)
A = [S([(1.5, -12), (0.5, -3), (-1.5, 9)], [0.5, 1.3, 0.5]),
     S([(-10, -1.5), (0, 0), (11, 1)], [0.5, 1.3, 0.5]),
     S([(-5, -6), (0, 0), (5, 4)], [0.4, 1.0, 0.4]),
     S([(4, -5), (0, 0), (-4, 5)], [0.4, 0.9, 0.4]),
     D(0, 0, 2, 2)]

B1_ARMS = [S([(0, -6), (-1.5, -14), (1, -25)], [5, 3, 0.6]),
           S([(0, 6), (-1, 14), (1, 22)], [5, 3, 0.6]),
           S([(-6, 0), (-14, 1), (-23, 0)], [5, 2.5, 0.5]),
           S([(6, 0), (14, -1), (24, -2)], [5, 2.5, 0.5])]
B1_TIPS = [(-8, -15), (6, -14), (15, -9), (13, 9), (5, 13), (-7, 14), (-13, 8), (-15, -5)]
B1 = [D(0, 0, 8, 8)] + B1_ARMS + [S(*_blade(t, [3.5, 2, 0.5])) for t in B1_TIPS]

B2_ARMS = [S([(0, -7), (-1.5, -16), (1, -27)], [5.5, 3, 0.6]),
           S([(0, 7), (-1, 16), (0, 25)], [5.5, 3, 0.6]),
           S([(-7, 0), (-16, 1), (-26, 1)], [5, 2.5, 0.5]),
           S([(7, 0), (16, -1), (27, -3)], [5, 2.5, 0.5])]
B2_TIPS = [(-10, -19), (7, -16), (18, -12), (18, 10), (12, 16), (-5, 17), (-16, 11), (-17, -6)]
B2 = [D(0, 0, 10, 10)] + B2_ARMS + [S(*_blade(t, [4, 2, 0.5])) for t in B2_TIPS]

C_SHARDS = [((0, -25), (0, -20)), ((0, 21), (1, 27)), ((-26, 2), (-18, 0)), ((20, -2), (28, -3)),
            ((-10, -15), (-6, -10)), ((-3, -19), (-1, -12)), ((5, -17), (3, -11)), ((12, -13), (7, -8)),
            ((17, -9), (10, -5)), ((-10, 13), (-6, 8)), ((-2, 15), (-1, 10)), ((8, 14), (5, 9)),
            ((14, 10), (9, 6)), ((-4, -6), (-1, -2)), ((5, 4), (2, 1)), ((-6, 3), (-2, 1))]
C = [S([a, ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2), b], [0.5, 1.5, 0.5]) for a, b in C_SHARDS]

D1_SHARDS = [((-7, -22), (-5, -18)), ((1, -27), (1, -22)), ((7, -20), (5, -16)), ((-4, -14), (-3, -11)),
             ((18, -6), (15, -5)), ((-1, 22), (-1, 28)), ((5, 18), (4, 22)), ((-6, 16), (-5, 13)),
             ((22, 4), (18, 4)), ((-21, 1), (-17, 1)), ((3, 30), (3, 33))]
D1 = [S([a, ((a[0] + b[0]) / 2, (a[1] + b[1]) / 2), b], [0.4, 1.0, 0.4]) for a, b in D1_SHARDS]
D2 = [D(x, y, 0.9, 0.9) for x, y in [(-6, -24), (2, -29), (8, -21), (-3, -15), (-1, 26), (5, 21), (-5, 18), (21, 3), (3, 32)]]
D3 = [D(x, y, 0.6, 0.6) for x, y in [(-6, -25), (2, -30), (-1, 28), (4, 33)]]

C2 = [S([(a[0] * 1.15, a[1] * 1.15), ((a[0] + b[0]) * 0.575, (a[1] + b[1]) * 0.575), (b[0] * 1.15, b[1] * 1.15)],
        [0.5, 1.4, 0.5]) for a, b in C_SHARDS]

STAGES = {"A": A, "B1": B1, "B2": B2, "C": C, "C2": C2, "D1": D1, "D2": D2, "D3": D3}

# spark: centre and turn (deg), read off the row
SPARKS = {1: (183, 257, 0), 2: (342, 258, 6), 3: (282, 258, -6), 4: (424, 258, 4), 5: (233, 258, -8),
          6: (380, 258, 8), 7: (463, 258, 0)}


def _place(items, cx, cy, deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))

    def tr(p):
        return (round(cx + p[0] * c - p[1] * s, 2), round(cy + p[0] * s + p[1] * c, 2))
    out = []
    for it in items:
        if it[0] == "s":
            out.append(S([tr(p) for p in it[1]], it[2]))
        else:
            x, y = tr((it[1], it[2]))
            out.append(D(x, y, it[3], it[4], it[5]))
    return out


def ST(*pairs):
    """One drawing: (spark, stage) pairs."""
    out = []
    for k, st in pairs:
        cx, cy, deg = SPARKS[k]
        out += _place(STAGES[st], cx, cy, deg)
    return out


DRAWINGS_white = [
    # 0  spark 1 pops small (left)
    ST((1, "A")),
    # 1  spark 1 big star
    ST((1, "B1")),
    # 2  spark 1 a bit bigger
    ST((1, "B2")),
    # 3  spark 1 bursts over AM, spark 2 pops small
    ST((1, "C"), (2, "A")),
    # 4
    ST((1, "D1"), (2, "B1")),
    # 5  spark 3 pops small
    ST((1, "D2"), (2, "B2"), (3, "A")),
    # 6  spark 2 bursts over EL
    ST((1, "D3"), (2, "C"), (3, "B1")),
    # 7
    ST((2, "D1"), (3, "B2")),
    # 8  spark 3 bursts over NG, spark 4 pops small
    ST((2, "D2"), (3, "C"), (4, "A")),
    # 9
    ST((2, "D3"), (3, "D1"), (4, "B1")),
    # 10
    ST((3, "D2"), (4, "B2")),
    # 11 spark 4 bursts over EN
    ST((3, "D3"), (4, "C")),
    # 12 spark 5 pops small
    ST((4, "D1"), (5, "A")),
    # 13
    ST((4, "D2"), (5, "B1")),
    # 14
    ST((4, "D3"), (5, "B2")),
    # 15 spark 5 bursts over AZI, spark 6 pops small
    ST((5, "C"), (6, "A")),
    # 16
    ST((5, "D1"), (6, "B1")),
    # 17
    ST((5, "D2"), (6, "B2")),
    # 18 spark 6 bursts over ME
    ST((5, "D3"), (6, "C")),
    # 19 spark 7 pops small
    ST((6, "D1"), (7, "A")),
    # 20
    ST((6, "D2"), (7, "B1")),
    # 21
    ST((6, "D3"), (7, "B2")),
    # 22 spark 7 bursts over TS
    ST((7, "C")),
    # 23 spark 7's shards spread a little
    ST((7, "C2")),
]


def _cyan(items):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w * 1.5 + 0.8 for w in it[2]]))
        else:
            g = 2.5 if it[3] > 3 else 0.6
            out.append(("d", it[1], it[2], it[3] + g, it[4] + g, it[5]))
    return out


DRAWINGS = [_cyan(d) for d in DRAWINGS_white]

COLOURS = {"DRAWINGS": "#22d6e2", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
GLOW = ("#14c4d8", 10, 0.7)
