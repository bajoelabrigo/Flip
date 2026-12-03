"""50287364 E12 (the closing wipe: grey puffs with white cores pop up over the picture and swell until the screen is
white, then black ink splats burst in the white, spread and flood it, leaving white flecks that fade into the logo
card), drawing by drawing: 22 drawings (32.0667 s on, on twos), read by eye off the grid and written by hand as drops
(the puff lobes) and outlines. Sim px. Flat colours, no shading.
Lists (they never overlap): DRAWINGS_grey (puff rims), DRAWINGS (white: puff cores, then the white screen), DRAWINGS_black
(the ink). The dark that the ink reveals is the logo card (FX BOX), not drawn.
FOOTAGE AUDIT (2026-12-02): DRAWINGS_black is not ink: the splats are windows onto the logo card (the next shot; its
«FX BOX» watermark shows inside them in the reference), growing until the card fills the frame. Over a real clip they
painted black over the user's video, so the list is in IGNORE; the white already has them as holes, so the splats now
open onto the user's footage."""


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


STYLE = "flat"

COLOURS = {"DRAWINGS_grey": "#dcdcdc", "DRAWINGS": "#ffffff", "DRAWINGS_black": "#050505"}
IGNORE = ("DRAWINGS_black",)   # stand-in for footage, not liquid: see the docstring

TIMES = [round((962 + 2 * k) / 30, 4) for k in range(22)]

SCREEN = [(-10, -10), (650, -10), (650, 370), (-10, 370)]


def puff(cx, cy, r):
    """a puff read as its lobes: a round body with five bumps (positions read off the grid, scaled per puff; r is the
    radius of the body read on the grid, the bumps make the outline reach about 1.4 r)"""
    r *= 1.35
    return [D(cx, cy, r, r * 0.92), D(cx - r * 0.6, cy - r * 0.55, r * 0.5, r * 0.45), D(cx + r * 0.55, cy - r * 0.6, r * 0.5, r * 0.45),
            D(cx + r * 0.85, cy + r * 0.2, r * 0.45, r * 0.45), D(cx - r * 0.85, cy + r * 0.25, r * 0.45, r * 0.45),
            D(cx, cy + r * 0.8, r * 0.55, r * 0.35)]


G, W, B = [], [], []
# 0  small grey puffs pop up over the picture
G.append(puff(115, 102, 27) + puff(300, 165, 20) + puff(520, 75, 21) + puff(512, 295, 23))
W.append([D(135, 88, 5, 4)])
B.append([])
# 1  they swell
G.append(puff(128, 100, 31) + puff(325, 165, 31) + puff(545, 68, 28) + puff(552, 300, 34))
W.append([D(115, 295, 8, 7), D(150, 295, 4, 4)])
B.append([])
# 2  white cores appear
G.append(puff(95, 105, 58) + puff(300, 172, 58) + puff(530, 72, 55) + puff(520, 318, 55))
W.append([D(95, 85, 15, 13), D(330, 168, 14, 12), D(528, 100, 24, 18), D(120, 290, 18, 16)])
B.append([])
# 3  big puffs cover most of the screen
G.append(puff(110, 100, 80) + puff(360, 182, 82) + puff(578, 105, 78) + puff(588, 325, 70))
W.append([D(105, 85, 33, 30), D(360, 165, 35, 28), D(575, 110, 35, 30), puff(140, 312, 30)[0]] + puff(140, 312, 30)[1:])
B.append([])
# 4  the puffs merge; only a few gaps of the picture are left
G.append([P(SCREEN), HP([(-10, 220), (40, 240), (80, 250), (100, 280), (130, 305), (190, 315), (250, 320), (300, 315), (325, 340),
                          (330, 370), (-10, 370)]),
          HP([(110, -10), (240, -10), (230, 20), (200, 40), (160, 30), (120, 15)]), HD(232, 175, 8, 10)])
W.append(puff(105, 72, 38) + puff(325, 170, 45) + puff(525, 105, 42) + puff(120, 295, 40))
B.append([])
# 5  white spreads
G.append([P(SCREEN), HP([(-10, 300), (15, 320), (30, 370), (-10, 370)]), HP([(210, 345), (250, 340), (310, 345), (330, 370), (200, 370)])])
W.append(puff(85, 85, 58) + puff(370, 190, 68) + puff(560, 115, 60) + puff(115, 300, 55))
B.append([])
# 6
G.append([P(SCREEN)])
W.append(puff(70, 85, 70) + puff(300, 205, 85) + puff(520, 120, 80) + puff(85, 310, 60))
B.append([])
# 7  the screen is white; grey left only at the edges
G.append([P([(220, -10), (300, 10), (360, 0), (420, -10)]), P([(270, 370), (350, 345), (450, 335), (560, 325), (650, 310), (650, 370)])])
W.append([P(SCREEN)])
B.append([])
# 8
G.append([P([(330, 370), (400, 355), (460, 340), (560, 335), (610, 325), (650, 300), (650, 370)])])
W.append([P(SCREEN)])
B.append([])
# 9
G.append([P([(410, 370), (470, 345), (520, 350), (580, 340), (650, 325), (650, 370)])])
W.append([P(SCREEN)])
B.append([])
# 10  white
G.append([])
W.append([P(SCREEN)])
B.append([])
# 11  white
G.append([])
W.append([P(SCREEN)])
B.append([])
# 12  the first ink splats
G.append([])
W.append([P(SCREEN)])
B.append([P([(150, 108), (160, 112), (172, 108), (170, 118), (176, 128), (165, 126), (160, 133), (152, 124), (145, 120)]),
          P([(300, 178), (312, 176), (322, 172), (320, 185), (324, 196), (312, 192), (302, 196), (304, 186)]),
          P([(515, 108), (522, 98), (528, 105), (540, 108), (532, 118), (535, 130), (522, 126), (512, 118)])])
# 13  they grow, spiky
G.append([])
W.append([P(SCREEN)])
B.append([P([(140, 108), (150, 98), (162, 92), (172, 100), (185, 103), (180, 115), (180, 130), (170, 138), (158, 132), (148, 130),
             (150, 118)]),
          P([(270, 180), (285, 170), (290, 150), (300, 165), (320, 160), (315, 175), (322, 190), (305, 195), (295, 210), (285, 195),
             (272, 192)]),
          P([(530, 110), (540, 98), (548, 82), (555, 95), (570, 90), (565, 110), (575, 125), (560, 128), (552, 142), (545, 130),
             (530, 125)]),
          D(65, 285, 4, 3), D(508, 268, 5, 4)])
# 14  big black splats
G.append([])
W.append([P(SCREEN)])
B.append([P([(110, 85), (125, 75), (140, 80), (155, 72), (165, 85), (175, 95), (168, 108), (172, 125), (160, 138), (155, 148),
             (145, 140), (130, 145), (115, 152), (122, 130), (112, 120), (118, 105)]),
          P([(260, 180), (282, 170), (290, 150), (300, 165), (325, 160), (340, 162), (330, 180), (352, 200), (340, 205), (330, 222),
             (315, 210), (300, 215), (285, 225), (285, 205), (262, 200)]),
          P([(490, 120), (502, 105), (515, 100), (530, 90), (550, 98), (565, 110), (570, 130), (560, 150), (550, 165), (530, 160),
             (515, 150), (500, 140)]),
          P([(60, 285), (72, 280), (78, 290), (70, 300), (60, 298)]),
          P([(500, 280), (510, 270), (522, 275), (525, 290), (512, 298), (500, 292)])])
# 15  black covers most; white edges and flecks
G.append([])
W.append([P([(-10, -10), (650, -10), (650, 370), (-10, 370)])])
B.append([P([(10, 15), (60, 5), (110, 0), (170, 10), (210, 0), (250, 15), (300, 5), (340, 10), (380, -5), (430, 10), (480, -5),
             (520, 10), (560, 5), (600, 10), (630, 20), (640, 80), (630, 140), (640, 200), (615, 230), (600, 270), (580, 300),
             (560, 330), (520, 335), (470, 340), (420, 320), (380, 310), (320, 300), (270, 330), (230, 335), (200, 300), (190, 260),
             (150, 245), (120, 220), (60, 225), (40, 200), (20, 160), (35, 120), (20, 60)])]
         + [HD(x, y, rx, ry) for (x, y, rx, ry) in ((215, 75, 3, 4), (230, 115, 5, 8), (380, 80, 4, 3), (420, 130, 3, 10), (440, 175, 5, 8),
                                                     (100, 190, 3, 3), (300, 290, 4, 3), (245, 260, 6, 18))])
# 16  the ink floods; a white rim is left round the edges
G.append([])
W.append([P(SCREEN)])
B.append([P([(30, 10), (100, 25), (150, 40), (210, 35), (250, 30), (300, 20), (360, 25), (420, 15), (480, 20), (540, 15), (600, 30),
             (625, 60), (630, 120), (620, 180), (600, 210), (580, 230), (600, 250), (590, 280), (560, 300), (520, 310), (460, 310),
             (420, 300), (370, 300), (330, 290), (290, 300), (260, 310), (220, 330), (180, 350), (130, 360), (80, 350), (60, 310),
             (50, 260), (30, 240), (35, 200), (20, 160), (35, 110), (20, 60)])]
         + [HD(x, y, rx, ry) for (x, y, rx, ry) in ((210, 90, 3, 5), (225, 160, 2, 3), (380, 70, 3, 3), (415, 105, 3, 12), (435, 180, 4, 6),
                                                     (450, 230, 3, 3), (225, 265, 5, 12), (300, 295, 8, 6), (90, 190, 4, 3), (40, 230, 6, 4))])
# 17  black floods the screen; white flecks only
G.append([])
W.append([D(5, 30, 10, 25), D(5, 200, 12, 30), D(5, 330, 10, 20), D(640, 60, 10, 30), D(640, 290, 10, 30),
          D(410, 120, 3, 12), D(432, 170, 3, 6), D(452, 230, 3, 4), D(380, 55, 3, 3), D(310, 300, 10, 6), D(400, 340, 25, 8),
          D(250, 135, 3, 4), D(210, 80, 2, 3), D(225, 240, 2, 2), D(30, 235, 6, 3), D(220, 300, 4, 3), D(360, 10, 40, 8)])
B.append([P(SCREEN)] + [HD(it[1], it[2], it[3], it[4]) for it in W[-1]])
# 18
G.append([])
W.append([D(5, 100, 4, 8), D(5, 270, 3, 6), D(410, 115, 2, 8), D(430, 162, 3, 5), D(452, 200, 2, 3), D(415, 35, 2, 3),
          D(255, 135, 3, 2), D(270, 140, 2, 4), D(225, 295, 2, 3), D(340, 340, 3, 2), D(35, 230, 3, 2), D(320, 10, 20, 5)])
B.append([P(SCREEN)] + [HD(it[1], it[2], it[3], it[4]) for it in W[-1]])
# 19
G.append([])
W.append([D(410, 105, 2, 4), D(428, 160, 2, 3), D(450, 195, 1.5, 2), D(415, 30, 2, 2), D(255, 98, 3, 2), D(255, 135, 2, 1.5),
          D(220, 300, 1.5, 2), D(30, 225, 2, 1), D(340, 360, 15, 5)])
B.append([P(SCREEN)] + [HD(it[1], it[2], it[3], it[4]) for it in W[-1]])
# 20  the last flecks
G.append([])
W.append([D(412, 100, 1.5, 2), D(428, 158, 1, 2), D(255, 95, 1.5, 1.5), D(340, 362, 10, 3)])
B.append([P(SCREEN)] + [HD(it[1], it[2], it[3], it[4]) for it in W[-1]])
# 21  the ink fades to the logo card
G.append([])
W.append([])
B.append([])


def _holes(items):
    return [("h" + it[0],) + tuple(it[1:]) for it in items if it[0] in ("s", "d", "p")]


# puffs: white cores lie on the grey; ink: black lies on the white. Cut what lies above so the lists never overlap.
DRAWINGS_grey = [g + _holes(w) for g, w in zip(G, W)]
DRAWINGS = [w + _holes(b) if not b or b[0] != ("p", SCREEN) else w for w, b in zip(W, B)]
DRAWINGS_black = B
