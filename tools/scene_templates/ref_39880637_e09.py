"""39880637 E09 (Tercio inferior: mancha roja con anillos blancos, lower left over the older woman), drawing by drawing,
read by eye off the grid and written by hand. Sim px. 30 fps.
STATUS: in progress -- drawn 1069-1074 (entries 0-2, on twos: 1069, 1071, 1073); resume at frame 1075 (entry 3).
Cadence seen on per-frame sheets: 1069-1074 on twos, then ON ONES from 1075 to about 1110 (every frame differs: the red
blob balls up at 1075-1079, white rings and splashes swirl round it 1080-1091, red strokes and dots over the white bar
1092-1110); the bars stand by about 1112 (red rounded bar about x 86-305, y 203-251 over a white rounded bar about
x 86-305, y 257-307, from the LIST -- read them again at the hold). Exit about 1218-1229, not checked yet.
Lists: DRAWINGS_red (#e3203c), DRAWINGS (#ffffff), DRAWINGS_front (#e3203c, red over the white); the red bar's
gradient still to be made with _bands() once the hold is read."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(pts):
    return ("p", pts)


def HP(pts):
    return ("hp", pts)


def RR(x0, y0, x1, y1, r, hole=False):
    """A rounded bar: the four corners (read off the grid) with arcs of radius r."""
    import math
    corners = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        corners.append([(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30)))
                        for k in range(4)])
    pts = []
    step = max(1.0, r * math.pi / 6)   # straight edges get points as close as the arc's, so the smoothing keeps corners
    for i, c in enumerate(corners):
        pts += c
        (ax, ay), (bx, by) = c[-1], corners[(i + 1) % 4][0]
        n = int(math.hypot(bx - ax, by - ay) / step)
        pts += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


FRAMES = [1069, 1071, 1073]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS_red = [
    # 0  (1069-1070) a slanted red drop falls in over the vase
    [P([(45, 125), (52, 124), (70, 130), (90, 142), (107, 160), (120, 177), (126, 195), (125, 210), (117, 217), (110, 214),
        (97, 195), (85, 175), (67, 155), (52, 140), (45, 132)])],
    # 1  (1071-1072) the drop stretches down to the right
    [P([(50, 127), (70, 132), (95, 150), (115, 170), (125, 188), (130, 200), (137, 220), (139, 240), (135, 250), (122, 247),
        (105, 235), (90, 220), (82, 197), (70, 175), (60, 158), (52, 142), (46, 133)])],
    # 2  (1073-1074) the drop's foot kicks up to the right
    [P([(48, 128), (55, 127), (70, 138), (90, 150), (110, 165), (125, 178), (140, 184), (155, 181), (165, 185), (162, 193),
        (152, 200), (147, 215), (145, 230), (135, 247), (120, 250), (100, 240), (85, 220), (77, 195), (70, 165), (58, 145),
        (48, 135)])],
] # end DRAWINGS_red

DRAWINGS = [
    # 0  (1069)
    [],
    # 1  (1071)
    [],
    # 2  (1073)
    [],
] # end DRAWINGS

DRAWINGS_front = [
    # 0  (1069)
    [],
    # 1  (1071)
    [],
    # 2  (1073)
    [],
] # end DRAWINGS_front

def _bands(lst, a, b, first=12):
    """The purple bar's soft gradient as flat bands: the same bars (from entry `first` on) cut to the x band from a to b
    (fractions of each bar's own width)."""
    out = []
    for i, d in enumerate(lst):
        e = []
        if i >= first:
            for it in d:
                if it[0] == "p":
                    xs = [x for x, _ in it[1]]
                    x0, x1 = min(xs), max(xs)
                    e.append(it)
                    if a > 0:
                        e.append(RR(x0 - 20, 0, x0 + a * (x1 - x0), 360, 1, hole=True))
                    if b < 1:
                        e.append(RR(x0 + b * (x1 - x0), 0, x1 + 20, 360, 1, hole=True))
        out.append(e)
    return out




ORDER = ["DRAWINGS_red", "DRAWINGS", "DRAWINGS_front"]   # back to front
COLOURS = {"DRAWINGS_red": "#e3203c", "DRAWINGS": "#ffffff", "DRAWINGS_front": "#e3203c"}
STYLE = "flat"
TITLES = []
