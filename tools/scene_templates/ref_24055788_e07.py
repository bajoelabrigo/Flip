"""24055788 E07 (Energia: barrido blanco -- two white bubbles burst out over the ENERGY PACK title, more bubbles
swell until the frame is a white sheet marbled with cyan loops and a few dark pits, the loops thicken, dark holes
open and the sheet breaks into white shards and specks that fade over the volleyball footage), drawing by drawing:
16 drawings on ones at 30 fps (9.0 s on; this wipe is not held like the cel elements), read by eye off the grid
and written by hand. White core list in front of a cyan body list: the cyan loops and bands are holes cut in the
white core (the cyan body shows through), the dark pits are cut in both; cyan halo = GLOW. --box 0,0,640,360 (the
whole frame). The marbling is soft-shaded in the reference: only its main loops and bands are drawn. Sim px."""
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


def RING(cx, cy, rx, ry, ang=0.0, hw=4.0):
    """a cyan loop cut in the white: an HS that closes on itself"""
    a = math.radians(ang)
    pts = []
    for k in range(17):
        t = 2 * math.pi * k / 16
        x, y = rx * math.cos(t), ry * math.sin(t)
        pts.append((round(cx + x * math.cos(a) - y * math.sin(a), 1), round(cy + x * math.sin(a) + y * math.cos(a), 1)))
    return HS(pts, [hw] * len(pts))


FULL = P([(-10, -10), (650, -10), (650, 370), (-10, 370)])

TIMES = [9.0, 9.0333, 9.0667, 9.1, 9.1333, 9.1667, 9.2, 9.2333, 9.2667, 9.3, 9.3333, 9.3667, 9.4, 9.4333, 9.4667,
         9.5]

# per drawing: (white, cyan cut in the white, dark pits (cut in both lists))
_D = [
    # 0 two bubbles over the title
    ([D(335, 170, 62, 72), D(465, 255, 95, 93), D(408, 203, 6, 7), D(530, 212, 5, 6)],
     [HD(300, 128, 7, 7), HD(505, 312, 5, 6), HD(395, 300, 5, 5)],
     []),
    # 1 a big bubble left, a mass of bubbles in the middle, dark pits between
    ([D(105, 262, 85, 85),
      P([(205, 170), (215, 120), (245, 85), (290, 62), (350, 58), (410, 72), (450, 95), (500, 100), (540, 128),
         (560, 175), (555, 210), (600, 230), (620, 280), (610, 330), (580, 370), (240, 370), (255, 330), (250, 280),
         (225, 240), (205, 210)])],
     [RING(355, 172, 18, 22), RING(258, 110, 14, 12), RING(398, 343, 22, 18), RING(125, 328, 10, 8),
      HD(190, 272, 6, 6), HD(420, 92, 6, 5), HD(532, 282, 6, 6), HS([(500, 210), (520, 230), (545, 245)], [2, 4, 2])],
     [D(327, 330, 24, 28), D(247, 283, 15, 20)]),
    # 2 the frame is nearly white: dark bands top left and top right, big cyan loops
    ([FULL],
     [RING(288, 105, 28, 30), RING(346, 185, 68, 62, 0, 5), RING(490, 315, 34, 24), RING(550, 120, 30, 28),
      RING(330, 320, 22, 20), RING(30, 262, 22, 30), RING(520, 230, 95, 100, 0, 4)],
     [D(100, 128, 110, 18), P([(330, -10), (650, -10), (650, 170), (615, 165), (600, 110), (560, 85), (500, 82),
                               (440, 60), (380, 35)]),
      D(215, 285, 15, 32), D(290, 335, 16, 18), D(165, 110, 20, 16)]),
    # 3 white sheet: dark gap on top, loops everywhere, a cyan band down the middle
    ([FULL],
     [RING(195, 158, 40, 38), RING(50, 156, 25, 25), RING(248, 276, 40, 55), RING(455, 276, 42, 48),
      RING(560, 160, 48, 52), RING(350, 140, 45, 55), RING(460, 345, 30, 20), RING(525, 46, 35, 35),
      HS([(305, 60), (300, 150), (315, 240), (305, 360)], [5, 6, 6, 5]), HS([(25, 230), (30, 280), (25, 330)], [3, 5, 3])],
     [P([(300, -10), (500, -10), (490, 40), (440, 70), (380, 75), (330, 50)]),
      P([(590, -10), (650, -10), (650, 196), (620, 190), (600, 120), (595, 60)]),
      S([(320, 240), (318, 290), (322, 336)], [6, 8, 6]), D(250, 326, 10, 8)]),
    # 4 more loops, a dark gap top right
    ([FULL],
     [RING(60, 190, 35, 40), RING(180, 180, 45, 70), RING(340, 205, 42, 48), RING(450, 190, 30, 35),
      RING(555, 186, 48, 48), RING(560, 300, 40, 30), RING(420, 320, 30, 25), RING(110, 300, 40, 35),
      HS([(280, -10), (270, 100), (285, 200), (275, 300), (280, 370)], [5, 6, 6, 6, 5])],
     [P([(336, -10), (486, -10), (470, 40), (420, 56), (360, 45)]), D(285, 305, 22, 28)]),
    # 5 white marbled with cyan loops
    ([FULL],
     [RING(75, 85, 35, 25), RING(165, 180, 50, 55), RING(275, 165, 35, 55), RING(410, 55, 40, 45),
      RING(400, 190, 50, 45), RING(560, 165, 45, 40), RING(345, 290, 45, 40), RING(110, 300, 40, 35),
      RING(500, 300, 40, 35), RING(220, 320, 30, 20), HS([(300, -10), (310, 100), (300, 200), (320, 370)], [6, 6, 6, 6])],
     [D(408, 30, 12, 12), D(576, 350, 10, 8), D(15, 200, 10, 25)]),
    # 6 the loops shift, small dark pits
    ([FULL],
     [RING(60, 150, 45, 50), RING(195, 165, 60, 45), RING(345, 150, 35, 60), RING(485, 120, 45, 40),
      RING(565, 190, 45, 40), RING(230, 300, 50, 40), RING(450, 280, 40, 40), RING(110, 320, 40, 35),
      RING(600, 330, 30, 25)],
     [D(340, 130, 12, 15), D(580, 180, 12, 10), D(30, 270, 10, 30), D(200, 270, 15, 12), D(560, 40, 10, 10)]),
    # 7 darker pits open
    ([FULL],
     [RING(100, 120, 50, 40), RING(230, 155, 50, 50), RING(450, 90, 45, 45), RING(560, 190, 50, 45),
      RING(130, 290, 50, 45), RING(330, 230, 35, 40), RING(450, 280, 40, 45), RING(590, 330, 30, 25)],
     [D(370, 40, 18, 20), D(575, 175, 15, 15), D(55, 30, 15, 25), D(200, 250, 12, 12), D(290, 90, 10, 12),
      D(340, 260, 12, 10), D(560, 280, 8, 8)]),
    # 8 a denser cyan web, more pits
    ([FULL],
     [RING(60, 100, 45, 40), RING(200, 140, 55, 45), RING(330, 100, 40, 50), RING(470, 170, 50, 55),
      RING(580, 130, 40, 40), RING(120, 250, 40, 40), RING(300, 260, 45, 40), RING(430, 300, 45, 40),
      RING(570, 280, 45, 45), RING(170, 330, 40, 25)],
     [D(200, 40, 14, 14), D(75, 230, 14, 18), D(440, 300, 18, 18), D(540, 300, 12, 14), D(300, 20, 12, 12),
      D(400, 240, 10, 10)]),
    # 9 dark pits widen
    ([FULL],
     [RING(70, 90, 45, 40), RING(200, 130, 55, 50), RING(460, 160, 50, 50), RING(580, 120, 40, 45),
      RING(130, 260, 45, 40), RING(320, 270, 50, 45), RING(510, 300, 50, 40), RING(200, 330, 35, 25)],
     [S([(322, 50), (318, 120), (322, 200)], [12, 18, 12]), D(86, 240, 14, 14), D(486, 90, 20, 20), D(240, 285, 15, 14),
      D(430, 305, 25, 25), D(590, 260, 15, 30), D(360, 340, 15, 12), D(270, 70, 10, 10)]),
    # 10 the sheet is torn by dark holes; the footage shows through
    ([FULL],
     [RING(80, 100, 45, 40), RING(190, 130, 45, 45), RING(560, 120, 45, 40), RING(120, 280, 45, 40),
      RING(450, 280, 45, 45), RING(580, 300, 40, 35)],
     [D(295, 66, 35, 50), D(345, 160, 20, 25), D(440, 72, 30, 35), D(535, 196, 35, 40), D(320, 320, 30, 30),
      D(270, 250, 20, 20), D(120, 300, 15, 15), D(90, 240, 12, 12)]),
    # 11 big dark holes, the white is a web of bands
    ([FULL],
     [RING(70, 120, 45, 50), RING(450, 200, 40, 40), RING(600, 280, 30, 40), RING(200, 200, 40, 35)],
     [P([(256, 36), (300, 20), (356, 40), (360, 120), (350, 196), (300, 210), (260, 180), (250, 110)]),
      D(450, 76, 35, 40), D(551, 176, 45, 30), D(161, 66, 25, 30),
      P([(150, 370), (160, 280), (220, 240), (300, 235), (380, 250), (450, 240), (520, 250), (560, 290), (560, 370)]),
      D(560, 60, 20, 25), D(30, 290, 20, 40)]),
    # 12 shards: a big white crook top right round a dark pit, blobs top left, chips low
    ([P([(370, -10), (470, -10), (540, 15), (600, 10), (650, -10), (650, 140), (620, 200), (580, 235), (530, 245),
         (470, 240), (430, 210), (410, 170), (405, 130), (390, 90), (370, 50)]),
      P([(90, -10), (130, -10), (125, 40), (110, 80), (95, 60)]), D(35, 150, 15, 20), D(205, 60, 22, 15, -20),
      D(250, 85, 6, 10), D(160, 148, 15, 8), D(205, 195, 10, 5, -30), D(40, 300, 12, 5, 20),
      S([(140, 295), (160, 290), (180, 280)], [2, 4, 2]), D(240, 300, 8, 6), D(510, 300, 6, 8), D(560, 270, 8, 6),
      D(330, 250, 5, 8), D(430, 270, 8, 4), D(100, 240, 6, 10), D(380, 300, 6, 4)],
     [RING(505, 178, 58, 58, 0, 6), HS([(440, 30), (470, 60), (520, 70), (580, 60)], [3, 6, 6, 3])],
     [D(505, 180, 45, 45), D(430, 70, 25, 30)]),
    # 13 the crook breaks into blobs
    ([D(130, 42, 12, 10), D(118, 108, 12, 15), D(42, 150, 12, 12), D(205, 68, 6, 10), D(290, 85, 4, 8),
      D(368, 40, 4, 12),
      P([(530, 40), (560, 45), (575, 80), (560, 120), (540, 140), (520, 120), (525, 80)]), D(600, 35, 12, 8),
      D(600, 88, 10, 12), S([(430, 155), (460, 150), (495, 140)], [2, 6, 3]), D(445, 195, 6, 10), D(186, 190, 10, 6),
      D(565, 180, 8, 10), D(615, 145, 6, 8), D(90, 300, 6, 3), S([(150, 300), (165, 296), (180, 290)], [1.5, 3, 1.5])],
     [], []),
    # 14 specks
    ([D(112, 40, 5, 10), D(70, 120, 6, 10, -20), D(55, 148, 5, 6), D(215, 75, 2, 4), D(262, 84, 3, 6),
      D(368, 42, 2, 6), D(490, 30, 6, 12), D(545, 68, 5, 10), D(600, 40, 4, 6), D(486, 132, 10, 8), D(520, 160, 6, 4),
      D(605, 118, 8, 4), D(440, 152, 8, 4), D(375, 180, 3, 6), D(190, 190, 5, 3), D(440, 182, 2, 5), D(585, 185, 6, 4),
      D(172, 295, 6, 2), D(550, 243, 8, 2)],
     [], []),
    # 15 last specks
    ([D(365, 42, 2, 4), D(515, 32, 2, 5), D(546, 68, 2, 5), D(497, 130, 3, 2), D(520, 120, 4, 8, -20),
      D(440, 150, 2, 2), D(580, 175, 4, 2), D(290, 60, 1, 2)],
     [], []),
]


def _rim(items, by=8.0):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        elif it[0] == "p":
            out.append(it)
            ring = list(it[1]) + [it[1][0]]
            out.append(("s", ring, [by] * len(ring)))
    return out


def _pit(it, by):
    if it[0] == "d":
        return ("hd", it[1], it[2], it[3] + by, it[4] + by, it[5])
    if it[0] == "s":
        return ("hs", it[1], [w + by for w in it[2]])
    return ("hp", it[1])


DRAWINGS_core = []
DRAWINGS = []
for white, cyan, dark in _D:
    DRAWINGS_core.append(white + cyan + [_pit(d, 6) for d in dark])
    DRAWINGS.append(_rim(white) + [_pit(d, 0) for d in dark])

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 12, 0.6)
