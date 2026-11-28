"""24055788 E16 (Energia: gran barrido -- a white ball swells over the title and in one drawing covers the frame;
the white sheet churns with cyan rings and bands while dark pools open in it and spread from the top left and the
right, until only white bands and then scattered white chips remain), drawing by drawing: 13 drawings (21.9333 s
on, every frame a drawing), read by eye off the grid and written by hand. White core list in front of a cyan body
list (the core widened; cyan bands are holes cut in the core; the dark pools are cut in both, with a cyan rim);
cyan halo = GLOW. --box 0,0,640,360. Behind it the title leaves and the dark FXBOX studio card shows through (not
drawn). Sim px."""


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


import math


def RING(cx, cy, rx, ry, hw):
    pts = [(round(cx + rx * math.cos(a * math.pi / 8), 1), round(cy + ry * math.sin(a * math.pi / 8), 1))
           for a in range(17)]
    return HS(pts, [hw] * len(pts))


FULL = [(-10, -10), (650, -10), (650, 370), (-10, 370)]

TIMES = [21.9333, 21.9667, 22.0, 22.0333, 22.0667, 22.1, 22.1333, 22.1667, 22.2, 22.2333, 22.2667, 22.3, 22.3333]

# per drawing: (white shapes, cyan cut in the white, dark pools cut in both)
_D = [
    # 0 a white ball over the title
    ([P([(215, 200), (220, 120), (250, 50), (300, 5), (360, -10), (430, -5), (490, 30), (520, 90), (525, 160),
         (510, 240), (470, 295), (410, 320), (340, 322), (280, 305), (235, 265)])],
     [RING(395, 48, 8, 6, 2), HD(292, 252, 12, 8), HD(250, 225, 6, 4)], []),
    # 1 the sheet covers the frame but the left edge and the bottom corners
    ([P([(45, -10), (650, -10), (650, 330), (600, 300), (560, 310), (540, 370), (130, 370), (115, 320), (80, 300),
         (55, 260), (45, 200), (42, 100)])],
     [HS([(130, -10), (145, 30), (180, 50), (215, 35), (215, -10)], [5, 8, 9, 8, 5]),
      HS([(520, -10), (530, 40), (555, 75), (565, 115)], [5, 8, 8, 4]), RING(565, 40, 22, 25, 7),
      HS([(200, 370), (215, 320), (245, 295), (285, 300), (300, 330)], [6, 8, 8, 7, 4]),
      HS([(450, 370), (452, 310), (480, 260), (515, 245), (540, 270), (530, 310)], [6, 8, 8, 8, 7, 4])],
     [D(140, 265, 24, 30)]),
    # 2 all white: a cyan ring top left, a tall ring on the right, a dark pool bottom left
    ([P(FULL)],
     [RING(155, 58, 95, 42, 11), RING(568, 110, 52, 88, 11), HS([(540, 120), (552, 124)], [2, 3]),
      HS([(150, 300), (200, 285), (260, 280), (320, 290), (350, 320), (360, 370)], [5, 8, 8, 8, 8, 6]),
      HS([(400, 370), (420, 320), (460, 290), (520, 262), (570, 245), (640, 245)], [6, 8, 8, 8, 8, 8])],
     [D(95, 270, 50, 60)]),
    # 3 dark pools spread from bottom left and on the right, cyan bands between
    ([P(FULL)],
     [HS([(-10, 140), (40, 120), (80, 110), (140, 90), (180, 60), (200, 20)], [8, 8, 8, 8, 8, 6]),
      HS([(250, -10), (270, 40), (310, 60), (330, 100), (330, 150)], [6, 8, 8, 8, 5]), RING(560, 90, 40, 45, 9),
      HS([(560, 175), (520, 182), (485, 220), (500, 262), (560, 272), (650, 272)], [6, 8, 8, 8, 8, 8]),
      HD(270, 212, 20, 8)],
     [D(70, 275, 65, 60), S([(140, 140), (170, 190), (200, 250), (230, 330), (240, 370)], [6, 14, 14, 12, 10]),
      S([(450, 120), (440, 200), (420, 280), (470, 320)], [5, 12, 12, 8])]),
    # 4 the pools grow, the bands bend round them
    ([P(FULL)],
     [HS([(-10, 150), (60, 120), (120, 100), (170, 60), (190, 20)], [9, 9, 9, 9, 6]),
      HS([(220, -10), (260, 50), (270, 120), (240, 180), (200, 220), (150, 240)], [6, 9, 9, 9, 9, 6]),
      HS([(330, -10), (350, 60), (400, 100), (440, 130)], [6, 8, 8, 5]), RING(570, 110, 25, 42, 9),
      HS([(460, 300), (520, 290), (580, 300), (650, 320)], [6, 8, 8, 8]), HD(240, 215, 25, 10)],
     [D(60, 300, 70, 65), S([(440, 120), (450, 200), (445, 300)], [6, 12, 10]), D(230, 345, 40, 18)]),
    # 5 a dark ribbon across from bottom left to the top, a dark oval on the right
    ([P(FULL)],
     [RING(320, 250, 120, 60, 9), HS([(450, -10), (470, 60), (500, 120), (520, 200), (560, 250), (620, 280)],
                                       [6, 9, 9, 9, 9, 6]),
      RING(590, 130, 42, 85, 8), HS([(160, -10), (170, 60), (150, 110)], [6, 8, 5]),
      HS([(250, 20), (290, 80), (300, 150)], [5, 7, 5])],
     [S([(-10, 300), (60, 270), (120, 220), (190, 170), (240, 120), (270, 60)], [20, 25, 18, 12, 10, 6]),
      D(590, 130, 22, 65), S([(330, -10), (360, 60), (380, 120)], [6, 10, 6])]),
    # 6 more pools: top left, top centre, right, the ribbon on the left
    ([P(FULL)],
     [RING(290, 290, 150, 55, 9), HS([(150, 140), (220, 150), (300, 120)], [5, 8, 5]),
      HS([(420, 40), (470, 100), (520, 170), (560, 240), (650, 250)], [6, 9, 9, 9, 8]), HD(380, 210, 15, 10)],
     [D(100, 25, 40, 35), D(615, 120, 40, 80), S([(-10, 300), (80, 260), (160, 230), (240, 200)], [25, 25, 15, 8]),
      S([(330, -10), (350, 60), (370, 120), (400, 160)], [10, 14, 12, 6])]),
    # 7 the pools top left and right deepen, a C of cyan round the middle
    ([P(FULL)],
     [HS([(240, 90), (320, 80), (420, 100), (470, 140), (480, 200), (460, 270), (400, 290), (320, 300), (260, 300)],
         [5, 8, 8, 8, 8, 8, 8, 8, 5]),
      HD(340, 215, 50, 15), HS([(-10, 330), (60, 325), (140, 330), (200, 350)], [9, 9, 9, 6]),
      HS([(180, -10), (200, 40), (230, 70)], [6, 8, 5])],
     [D(80, 45, 45, 55, -20), D(285, 25, 55, 40), S([(560, -10), (560, 80), (580, 160), (600, 220)], [30, 35, 30, 20]),
      D(590, 330, 60, 45), D(40, 225, 30, 15)]),
    # 8 dark top left, the whole right side and a band across the middle
    ([P(FULL)],
     [HS([(280, -10), (300, 40), (360, 50), (420, 30)], [6, 8, 8, 6]), HS([(-10, 230), (60, 225), (110, 230)], [9, 9, 6])],
     [P([(-10, -10), (250, -10), (255, 40), (230, 90), (180, 130), (130, 150), (70, 150), (20, 140), (-10, 130)]),
      P([(440, -10), (650, -10), (650, 370), (540, 370), (520, 300), (470, 250), (460, 200), (470, 140), (460, 60)]),
      S([(280, 200), (340, 190), (400, 180), (460, 190)], [20, 25, 25, 18]), D(220, 345, 80, 30)]),
    # 9 the dark spreads; white strips left in the right pool
    ([P(FULL)],
     [HS([(270, -10), (300, 50), (370, 60), (430, 40)], [6, 9, 9, 6]), HS([(-10, 230), (60, 220), (120, 230)], [9, 9, 6])],
     [P([(-10, -10), (260, -10), (250, 50), (210, 110), (150, 150), (80, 160), (20, 150), (-10, 140)]),
      P([(470, -10), (650, -10), (650, 370), (560, 370), (560, 300), (520, 270), (480, 230), (470, 170), (490, 100)]),
      S([(270, 200), (330, 185), (400, 180), (460, 195)], [22, 28, 28, 20]),
      S([(100, 370), (200, 320), (300, 330)], [20, 28, 20])]),
    # 10 mostly dark: white bands and chips
    ([P([(290, 20), (310, 30), (305, 60), (285, 90), (260, 95), (265, 70)]),
      S([(370, 55), (400, 60), (425, 65)], [3, 7, 3]),
      S([(210, 290), (240, 250), (280, 200), (330, 170), (400, 150), (420, 150)], [4, 12, 14, 12, 8, 3]),
      S([(470, 140), (485, 175), (500, 195)], [3, 7, 3]), S([(-10, 270), (40, 265), (80, 275), (100, 290)], [8, 10, 8, 3]),
      S([(370, 320), (410, 305), (460, 285)], [5, 10, 4]), D(275, 345, 15, 8)],
     [HS([(250, 240), (300, 190), (360, 165)], [2, 4, 2])], []),
    # 11 white chips scatter
    ([D(295, 65, 6, 14, 30), D(380, 75, 12, 4), D(330, 180, 20, 8, -30), D(475, 175, 5, 10), D(140, 255, 15, 15),
      D(225, 255, 12, 20), D(25, 250, 15, 6, 10), D(250, 300, 5, 10), S([(390, 315), (420, 310), (440, 305)], [2, 5, 2]),
      D(275, 355, 5, 5)],
     [], []),
    # 12 the last chips
    ([D(305, 45, 5, 3), D(360, 50, 4, 2), D(345, 182, 10, 5, -30), D(175, 255, 4, 11), D(210, 262, 4, 9),
      D(260, 345, 4, 3)],
     [], []),
]


def _rim(items, by=4.0):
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


def _dark(it, rim):
    if it[0] == "d":
        return [("hd", it[1], it[2], it[3] + rim, it[4] + rim, it[5])]
    if it[0] == "s":
        return [("hs", it[1], [w + rim for w in it[2]])]
    ring = list(it[1]) + [it[1][0]]
    return [("hp", it[1])] + ([("hs", ring, [rim] * len(ring))] if rim else [])


# white strips left inside a dark pool (drawn after the pools are cut)
_TOP = {9: [S([(510, 160), (515, 220)], [3, 5]), S([(540, 250), (575, 270)], [3, 5])]}

DRAWINGS_core = []
DRAWINGS = []
for k, (white, cyan, dark) in enumerate(_D):
    top = _TOP.get(k, [])
    DRAWINGS_core.append(white + cyan + [x for d in dark for x in _dark(d, 9)] + top)
    DRAWINGS.append(_rim(white) + [x for d in dark for x in _dark(d, 0)] + _rim(top, 3))

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 12, 0.6)
