"""32067681 E10 (Energia: arcos de neon -- two thin magenta slivers flash at the sides while a violet cloud with a
glowing blue rim swells up from the bottom of the stage and covers the whole frame; magenta comic starbursts pop at
the top corners and grow; a blue ring opens in the middle of the cloud with a dark core; the stars open holes and turn
into spiky rings, then into rings of magenta crescents that fly outwards and thin away, while the cloud breaks into
blue blobs at the edges and the ring thins to an outline and is gone), drawing by drawing: 10 drawings every 1/30 s
(13.3667 s on), read by eye off a 1.1x full-frame grid and written by hand. Lists back to front: DRAWINGS = blue (the
cloud's rim, the ring, the blue blobs), DRAWINGS_violet = the cloud body, DRAWINGS_magenta = stars, crescents and
slivers. --box 0,0,640,360. Sim px.

Text: none.

Not captured: the soft glow of the blue rim and its fade (drawn as a hard band), the lighter pink inner edge of the
stars and crescents, the semi-transparent dissolve of the cloud over the dancers in 13.50-13.60 (drawn as solid
pieces), the small blue triangles at 13.47, the cyan inner edge of the ring."""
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


def _pull(outline, r):
    """the outline moved r px towards its centre (the violet body inside the blue rim)"""
    cx = sum(p[0] for p in outline) / len(outline)
    cy = sum(p[1] for p in outline) / len(outline)
    out = []
    for x, y in outline:
        d = math.hypot(x - cx, y - cy) or 1.0
        k = max(0.0, (d - r) / d)
        out.append((cx + (x - cx) * k, cy + (y - cy) * k))
    return out


def STAR(cx, cy, rin, tips):
    """a spiky star: the hand-read spike tips (in order round the star) with a valley between each pair at rin"""
    out = []
    n = len(tips)
    for i in range(n):
        x, y = tips[i]
        out.append((x, y))
        x2, y2 = tips[(i + 1) % n]
        a1 = math.atan2(y - cy, x - cx)
        a2 = math.atan2(y2 - cy, x2 - cx)
        da = (a2 - a1 + math.pi) % (2 * math.pi) - math.pi
        am = a1 + da / 2
        out.append((cx + rin * math.cos(am), cy + rin * math.sin(am)))
    return P(out)


def ARC(cx, cy, r, a0, a1, hw, n=9, hs=False):
    """a crescent / ring piece: arc of radius r from a0 to a1 degrees (screen, clockwise), tapered ends"""
    pts = [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * u / (n - 1))),
            cy + r * math.sin(math.radians(a0 + (a1 - a0) * u / (n - 1)))) for u in range(n)]
    hws = [max(0.5, hw * math.sin(math.pi * (0.05 + 0.9 * u / (n - 1))) ** 0.6) for u in range(n)]
    return ("hs" if hs else "s", pts, hws)


def BAND(cx, cy, r, a0, a1, hw, n=13):
    """an even ring band (no taper)"""
    pts = [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * u / (n - 1))),
            cy + r * math.sin(math.radians(a0 + (a1 - a0) * u / (n - 1)))) for u in range(n)]
    return S(pts, [hw] * n)


TIMES = [round(13.3667 + k / 30.0, 4) for k in range(10)]

_C0 = [(178, 330), (176, 310), (182, 292), (195, 282), (205, 262), (215, 248), (232, 238), (250, 232), (275, 228),
       (300, 226), (330, 224), (360, 225), (390, 228), (420, 232), (445, 240), (462, 252), (470, 270), (474, 295),
       (470, 318), (458, 333), (440, 340), (400, 342), (350, 343), (300, 342), (250, 341), (210, 340), (190, 337)]
_C1 = [(95, 345), (86, 325), (84, 300), (90, 280), (100, 265), (115, 255), (125, 235), (135, 220), (150, 205),
       (165, 195), (185, 190), (205, 185), (215, 170), (225, 150), (245, 135), (275, 123), (310, 118), (350, 118),
       (385, 122), (410, 130), (430, 145), (445, 160), (470, 165), (500, 170), (525, 182), (540, 200), (548, 225),
       (560, 245), (570, 265), (573, 290), (568, 318), (555, 338), (530, 348), (480, 350), (400, 350), (345, 350),
       (338, 330), (325, 315), (305, 310), (290, 318), (284, 335), (280, 350), (200, 350), (140, 350), (110, 350)]
_C2 = [(45, 330), (42, 300), (48, 275), (62, 255), (80, 245), (100, 240), (108, 215), (122, 198), (140, 185),
       (165, 178), (190, 175), (205, 155), (220, 120), (240, 90), (265, 72), (295, 60), (330, 58), (360, 62),
       (385, 75), (395, 92), (420, 88), (450, 90), (475, 100), (495, 115), (505, 135), (520, 150), (540, 165),
       (555, 185), (570, 205), (585, 230), (595, 260), (595, 290), (588, 320), (570, 345), (545, 356), (480, 358),
       (400, 358), (240, 358), (120, 358), (70, 352), (52, 342)]
_HOLE2 = [(245, 362), (248, 300), (260, 265), (285, 240), (320, 225), (355, 228), (380, 245), (395, 270), (400, 300),
          (398, 362)]
_FULL = [(-10, 25), (60, 20), (120, 30), (175, 28), (230, 18), (300, 10), (380, 12), (450, 22), (520, 25), (580, 20),
         (650, 25), (650, 370), (-10, 370)]
_V4 = [(-10, -10), (650, -10), (650, 190), (600, 195), (560, 190), (520, 195), (480, 190), (452, 205), (442, 240),
       (450, 300), (470, 370), (-10, 370)]
_V5 = [(-10, -10), (650, -10), (650, 370), (600, 370), (590, 300), (600, 200), (560, 160), (470, 130), (400, 120),
       (300, 120), (220, 140), (180, 200), (170, 280), (180, 370), (-10, 370)]

_RIM = 6.0

DRAWINGS = [
    # 0  the cloud rises at the bottom of the stage
    [P(_C0)],
    # 1  it swells, a bay at the bottom middle
    [P(_C1)],
    # 2  it covers most of the frame, a dark hole with a blue ring at the bottom middle
    [P(_C2), BAND(322, 318, 62, 180, 360, 7), D(323, 335, 32, 30)],
    # 3  full cover; the blue ring opens in the middle with a blue disc and a dark core
    [P(_FULL), HD(320, 255, 124, 124), D(330, 322, 100, 100), D(170, 175, 9, 11), D(490, 256, 11, 9),
     HD(325, 318, 23, 22)],
    # 4  the cloud opens round the ring; thick blue ring (C), outer arc at the top, thin arc at the right
    [D(312, 280, 145, 128), HD(322, 278, 56, 55), ARC(325, 285, 165, 220, 320, 7),
     ARC(420, 270, 50, -60, 60, 4)],
    # 5  the band thins, open at the bottom left; the outer arc above
    [BAND(335, 300, 120, 110, 410, 22), ARC(330, 290, 175, 235, 300, 5)],
    # 6  the cloud is blue blobs at the edges; the ring is a thin outline
    [D(30, 200, 45, 95), D(60, 330, 70, 40), D(320, 25, 150, 28), D(610, 220, 40, 110), D(560, 340, 80, 30),
     ARC(335, 315, 155, 150, 390, 6, n=15)],
    # 7  fewer blobs, the ring fades
    [D(20, 230, 30, 90), D(60, 80, 55, 30), D(615, 200, 28, 60), ARC(335, 320, 150, 170, 370, 3, n=15)],
    # 8  only a blue sliver of the ring at the left and a streak at the top
    [S([(240, 180), (228, 230), (232, 280)], [0.5, 4, 0.5]), S([(330, 150), (350, 145), (372, 140)], [0.5, 2, 0.5])],
    # 9
    [],
]

DRAWINGS_violet = [
    [P(_pull(_C0, _RIM))],
    [P(_pull(_C1, _RIM))],
    [P(_pull(_C2, _RIM)), HP(_HOLE2)],
    [P(_FULL), HD(320, 255, 136, 136)],
    [P(_V4), HD(325, 285, 140, 125)],
    [],
    [], [], [], [],
]

# QA 2026-12-03: at 13.533 the cloud is already dissolving -- see-through over the dancers (13.50 is still solid). Drawn
# solid it painted a flat lavender sheet over the user's video; that drawing is now its own see-through list.
DRAWINGS_veil = [[] for _ in range(10)]
DRAWINGS_veil[5] = [P(_V5)]
OPACITY_veil = 0.45

DRAWINGS_magenta = [
    # 0  two thin slivers at the sides
    [S([(70, 200), (68, 250), (70, 305)], [0.5, 4, 0.5]), S([(526, 205), (524, 255), (520, 305)], [0.5, 4, 0.5])],
    # 1  small stars pop at the top corners
    [STAR(56, 50, 16, [(56, 5), (85, 15), (100, 40), (90, 70), (70, 100), (45, 95), (20, 80), (10, 50), (25, 15)]),
     STAR(525, 45, 18, [(520, 0), (555, 15), (575, 40), (560, 65), (545, 100), (515, 95), (490, 75), (480, 45),
                        (500, 15)])],
    # 2  they grow
    [STAR(68, 55, 35, [(70, 0), (110, 10), (150, 30), (120, 60), (140, 100), (95, 95), (80, 125), (55, 100),
                       (20, 125), (25, 85), (0, 70), (15, 40), (25, 5)]),
     STAR(536, 64, 33, [(530, 0), (580, 10), (640, 25), (600, 60), (640, 100), (590, 100), (570, 130), (540, 110),
                        (500, 135), (500, 95), (460, 85), (490, 55), (470, 20)])],
    # 3  big stars
    [STAR(75, 73, 55, [(75, -20), (150, 0), (190, 30), (160, 80), (185, 140), (130, 130), (110, 180), (80, 150),
                       (35, 210), (30, 140), (0, 120), (0, 60), (10, 10)]),
     STAR(529, 73, 55, [(500, -10), (590, 0), (640, 20), (620, 80), (640, 130), (590, 130), (580, 190), (540, 150),
                        (500, 200), (480, 140), (420, 110), (460, 70), (430, 20)])],
    # 4  the stars open a hole in the middle
    [STAR(60, 75, 45, [(60, -20), (130, 0), (190, 40), (150, 100), (190, 190), (110, 150), (60, 170), (20, 200),
                       (10, 140), (0, 100), (-10, 40)]), HD(60, 70, 28, 28),
     STAR(530, 75, 45, [(470, -10), (560, -10), (640, 30), (600, 100), (640, 190), (560, 160), (480, 190),
                        (490, 120), (430, 90), (470, 40)]), HD(540, 70, 28, 28)],
    # 5  spiky rings with long spikes
    [STAR(75, 95, 40, [(20, 0), (110, 0), (175, 30), (140, 110), (210, 195), (100, 150), (50, 230), (40, 150),
                       (0, 140), (0, 60)]), HD(75, 75, 35, 30),
     STAR(540, 95, 40, [(440, 10), (520, 0), (640, 0), (600, 80), (640, 180), (590, 150), (560, 210), (510, 160),
                        (470, 210), (480, 130), (430, 100)]), HD(545, 80, 30, 30)],
    # 6  rings of crescents round the two corners, slivers
    [ARC(95, 90, 72, 110, 250, 8), ARC(95, 90, 72, -70, 40, 7), ARC(95, 90, 60, 250, 290, 3),
     ARC(545, 90, 65, 120, 230, 8), ARC(545, 90, 65, 250, 320, 5), ARC(545, 90, 65, 330, 400, 5),
     S([(200, 180), (225, 225), (250, 270)], [0.5, 4, 0.5]), S([(112, 168), (118, 190), (125, 210)], [0.5, 3, 0.5]),
     S([(290, 62), (355, 56), (425, 48)], [0.5, 3, 0.5]), S([(262, 140), (280, 150), (300, 160)], [0.5, 2, 0.5]),
     S([(495, 165), (500, 200), (496, 235)], [0.5, 3.5, 0.5])],
    # 7  the crescents thin and spread
    [ARC(95, 95, 80, 115, 245, 7), ARC(95, 95, 80, -75, 35, 6), ARC(545, 95, 72, 120, 225, 7),
     ARC(545, 95, 72, 255, 315, 4), ARC(545, 95, 72, 335, 390, 4),
     S([(300, 58), (370, 52), (440, 45)], [0.5, 2.5, 0.5]), S([(240, 200), (265, 245), (290, 290)], [0.5, 3.5, 0.5]),
     S([(140, 170), (148, 200), (150, 225)], [0.5, 2.5, 0.5])],
    # 8  thin crescents further out
    [S([(10, 95), (30, 120), (60, 135), (90, 138)], [0.5, 4, 5, 0.5]), S([(60, 15), (95, 10), (125, 22)], [0.5, 3, 0.5]),
     S([(185, 0), (200, 30), (190, 60)], [0.5, 4, 0.5]), S([(178, 62), (170, 80), (160, 95)], [0.5, 3, 0.5]),
     S([(265, 58), (310, 55), (352, 50)], [0.5, 2.5, 0.5]), S([(125, 200), (128, 212), (130, 225)], [0.5, 1.5, 0.5]),
     S([(440, 230), (438, 265), (435, 300)], [0.5, 2.5, 0.5]),
     S([(462, 90), (480, 115), (500, 128), (525, 130)], [0.5, 4, 4, 0.5]), S([(468, 35), (480, 28)], [1, 1]),
     S([(610, 30), (605, 60), (585, 90)], [0.5, 4, 0.5]), S([(520, 72), (528, 78), (535, 85)], [0.5, 1.5, 0.5])],
    # 9  the last thin crescents
    [S([(5, 108), (30, 130), (65, 143)], [0.5, 3, 0.5]), S([(80, 8), (100, 4), (120, 8)], [0.5, 2, 0.5]),
     S([(210, 5), (212, 30), (200, 58)], [0.5, 3, 0.5]), S([(183, 62), (179, 76), (175, 90)], [0.5, 2, 0.5]),
     S([(265, 60), (292, 56), (320, 52)], [0.5, 2, 0.5]), S([(455, 108), (470, 130), (490, 143)], [0.5, 3, 0.5]),
     S([(620, 30), (622, 55), (612, 78)], [0.5, 3, 0.5]), S([(438, 260), (436, 280), (432, 300)], [0.5, 2, 0.5])],
]

COLOURS = {"DRAWINGS": "#2a32f2", "DRAWINGS_violet": "#9a6af2", "DRAWINGS_veil": "#9a6af2",
           "DRAWINGS_magenta": "#f21ee8"}
STYLE = "flat"
GLOW = ("#3a3cff", 8, 0.6)
