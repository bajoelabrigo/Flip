"""26206919 E37 (white puffy blobs cover the screen at the very end): four light-grey cloud puffs (top left, centre,
top right, bottom right) pop up over the pack collage, a small white puff at the bottom left joins them; they swell,
their white cores grow, they merge into one sheet that covers the screen, and the last grey shadows slide off the
bottom right, leaving a plain white screen (48.10 s to the end, 48.27 s). Drawing by drawing on ones at 30 fps from
47.533 s, read by eye off the grid. Sim px (640x360).

Each puff is a lobed cloud outline: `cloud(cx, cy, rx, ry, phase)` puts scalloped bumps round an ellipse whose centre
and size were read by eye for each drawing (the bumps are the cartoon puff style, not traced). Once the puffs merge
(47.80 s on) the grey is a full sheet with holes (HP) where the dark collage still shows, and the white is the cores
(later a full sheet with holes where grey still shows).

Lists back to front: DRAWINGS = grey body (#e0e0e0), DRAWINGS_white = the white cores (#ffffff)."""

import math


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


def cloud(cx, cy, rx, ry, phase=0.0, lobes=7, bump=0.09):
    pts = []
    n = lobes * 6
    for i in range(n):
        a = 2 * math.pi * i / n + phase
        k = 1.0 + bump * abs(math.sin(lobes * (a - phase) / 2)) - bump * 0.5
        pts.append((round(cx + rx * k * math.cos(a), 1), round(cy + ry * k * math.sin(a), 1)))
    return P(pts)


def hcloud(cx, cy, rx, ry, phase=0.0, lobes=7, bump=0.09):
    return ("hp", cloud(cx, cy, rx, ry, phase, lobes, bump)[1])


N = 18
TIMES = [round(47.5333 + k / 30, 4) for k in range(N)]
FULL = [(-4, -4), (644, -4), (644, 364), (-4, 364)]

G = [
    # 0  four small puffs pop up
    [cloud(113, 103, 37, 33, 0.3), cloud(307, 166, 35, 26, 1.1), cloud(531, 70, 29, 34, 0.7),
     cloud(518, 299, 31, 31, 0.2)],
    # 1  they swell; a small white puff appears at the bottom left (in the white list)
    [cloud(114, 100, 44, 45, 0.3), cloud(308, 170, 46, 35, 1.1), cloud(530, 70, 38, 42, 0.7),
     cloud(520, 298, 43, 43, 0.2)],
]
G.append(G[1])                                          # 2 held
G += [
    # 3
    [cloud(110, 110, 62, 65, 0.3), cloud(310, 172, 68, 58, 1.1), cloud(532, 70, 60, 58, 0.7),
     cloud(517, 297, 63, 58, 0.2)],
    # 4
    [cloud(105, 112, 85, 80, 0.3), cloud(312, 175, 83, 75, 1.1), cloud(530, 75, 72, 70, 0.7),
     cloud(520, 288, 83, 75, 0.2)],
    # 5
    [cloud(103, 115, 105, 95, 0.3), cloud(315, 170, 100, 95, 1.1), cloud(535, 85, 92, 85, 0.7),
     cloud(525, 300, 95, 90, 0.2)],
    # 6  A and B touch; C and D touch
    [cloud(108, 115, 117, 110, 0.3), cloud(320, 170, 112, 105, 1.1), cloud(540, 95, 105, 95, 0.7),
     cloud(530, 300, 107, 100, 0.2)],
]
G.append(G[6])                                          # 7 held
G += [
    # 8  one grey sheet; the dark collage shows only in gaps at the top and bottom
    [P(FULL),
     HP([(200, -4), (420, -4), (408, 15), (395, 50), (392, 65), (375, 55), (340, 48), (300, 50), (265, 55), (240, 55),
         (225, 62), (205, 30)]),
     HP([(-4, 240), (20, 248), (45, 250), (60, 245), (60, 300), (62, 360), (70, 364), (-4, 364)]),
     HP([(165, 250), (180, 245), (195, 268), (210, 285), (240, 290), (270, 292), (300, 290), (320, 300), (322, 364),
         (182, 364), (180, 330), (178, 300), (172, 270)]),
     HP([(322, 295), (360, 300), (395, 297), (390, 330), (395, 364), (322, 364)]),
     HP([(445, 165), (460, 168), (470, 185), (445, 182), (440, 210), (442, 175)]),
     HP([(585, 200), (640, 182), (644, 270), (630, 255), (622, 225), (590, 205)])],
    # 9
    [P(FULL),
     HP([(215, -4), (420, -4), (408, 8), (390, 20), (375, 40), (360, 45), (330, 32), (300, 30), (270, 33), (245, 38),
         (238, 30)]),
     HP([(-4, 248), (20, 260), (38, 275), (40, 300), (55, 315), (70, 340), (75, 364), (-4, 364)]),
     HP([(185, 272), (205, 292), (240, 305), (280, 312), (320, 318), (360, 322), (370, 340), (378, 364), (192, 364),
         (190, 320)]),
     HP([(620, 195), (644, 185), (644, 228), (622, 210)])],
    # 10
    [P(FULL),
     HP([(250, -4), (385, -4), (375, 8), (360, 13), (330, 8), (300, 4), (270, 2)]),
     HP([(-4, 278), (10, 285), (20, 300), (28, 320), (50, 335), (55, 350), (58, 364), (-4, 364)]),
     HP([(205, 322), (240, 328), (270, 335), (300, 340), (325, 342), (338, 364), (198, 364), (200, 340)]),
     HP([(635, 208), (644, 205), (644, 213)])],
]
G.append(G[10])                                         # 11 held
G += [
    # 12  all grey now except a dark corner at the bottom left and a sliver at the bottom
    [P(FULL), HP([(-4, 290), (12, 305), (28, 322), (32, 345), (35, 364), (-4, 364)]),
     HP([(220, 338), (250, 345), (280, 350), (300, 358), (302, 364), (215, 364)])],
    # 13
    [P(FULL), HP([(-4, 338), (15, 338), (18, 364), (-4, 364)])],
]
G.append(G[13])                                         # 14 held
G += [[P(FULL)], [P(FULL)], [P(FULL)]]                  # 15-17 (the white sheet covers it)

W = [
    # 0
    [],
    # 1  a small white puff at the bottom left
    [cloud(113, 292, 9, 9, 0.5, 5)],
]
W.append(W[1])                                          # 2 held
W += [
    # 3  white cores appear
    [cloud(120, 293, 17, 15, 0.5, 5), cloud(105, 70, 12, 12, 0.2, 5), cloud(333, 165, 10, 8, 0.4, 5),
     cloud(523, 100, 13, 12, 0.9, 5)],
    # 4
    [cloud(122, 293, 21, 18, 0.5, 5), cloud(100, 65, 17, 20, 0.2, 5), cloud(330, 165, 20, 15, 0.4, 5),
     cloud(520, 95, 20, 22, 0.9, 5)],
    # 5
    [cloud(120, 298, 33, 27, 0.5, 6), cloud(102, 70, 25, 25, 0.2, 6), cloud(330, 162, 30, 22, 0.4, 6),
     cloud(525, 105, 28, 27, 0.9, 6)],
    # 6
    [cloud(120, 298, 42, 42, 0.5, 6), cloud(108, 70, 37, 37, 0.2, 6), cloud(330, 168, 47, 35, 0.4, 6),
     cloud(528, 100, 43, 42, 0.9, 6)],
]
W.append(W[6])                                          # 7 held
W += [
    # 8
    [cloud(122, 300, 65, 50, 0.5), cloud(105, 75, 58, 55, 0.2), cloud(330, 172, 68, 55, 0.4),
     cloud(525, 110, 63, 60, 0.9)],
    # 9
    [cloud(122, 300, 80, 65, 0.5), cloud(105, 78, 78, 70, 0.2), cloud(328, 170, 82, 72, 0.4),
     cloud(530, 110, 85, 78, 0.9)],
    # 10  the cores fill most of the screen
    [cloud(115, 300, 100, 90, 0.5), cloud(103, 85, 100, 87, 0.2), cloud(325, 172, 110, 92, 0.4),
     cloud(540, 115, 108, 100, 0.9)],
]
W.append(W[10])                                         # 11 held
W += [
    # 12  a white sheet with grey bands left between the cores
    [P(FULL),
     HP([(195, -4), (225, -4), (230, 30), (232, 55), (225, 75), (210, 95), (195, 112), (180, 125), (160, 140),
         (140, 152), (115, 165), (90, 178), (65, 192), (40, 205), (18, 220), (-4, 232), (-4, 205), (20, 196),
         (50, 186), (80, 172), (110, 155), (135, 138), (158, 120), (178, 100), (195, 75), (205, 45)]),
     HP([(225, 55), (260, 45), (300, 38), (340, 36), (375, 42), (400, 55), (415, 75), (418, 110), (405, 90),
         (380, 70), (340, 62), (300, 66), (260, 78), (232, 92)]),
     HP([(-4, 140), (5, 150), (5, 175), (-4, 180)]),
     HP([(605, -4), (644, -4), (644, 30), (625, 25), (610, 10)]),
     HP([(175, 185), (200, 210), (220, 230), (235, 250), (240, 300), (232, 340), (225, 364), (215, 364), (220, 320),
         (225, 280), (220, 245), (200, 215), (180, 200)]),
     HP([(225, 345), (240, 335), (260, 320), (285, 312), (330, 310), (380, 305), (420, 290), (445, 260), (450, 228),
         (480, 235), (520, 240), (560, 238), (600, 230), (630, 215), (644, 200), (644, 364), (225, 364)])],
    # 13  only a few grey patches left
    [P(FULL),
     HP([(205, -4), (440, -4), (420, 20), (412, 50), (412, 65), (395, 55), (365, 45), (330, 50), (290, 55), (255, 58),
         (245, 68), (230, 50)]),
     HP([(610, -4), (644, -4), (644, 20), (625, 15)]),
     HP([(155, 180), (170, 162), (182, 175), (190, 195), (198, 210), (190, 205), (175, 195)]),
     HP([(-4, 175), (20, 192), (50, 202), (25, 215), (10, 230), (-4, 245)]),
     HP([(245, 295), (270, 300), (300, 300), (330, 290), (360, 290), (395, 292), (420, 285), (440, 270), (450, 245),
         (480, 250), (520, 255), (560, 250), (600, 235), (630, 220), (644, 205), (644, 364), (245, 364), (243, 335),
         (247, 320)])],
]
W.append(W[13])                                         # 14 held
W += [
    # 15  the last grey slides off the bottom right
    [P(FULL), HP([(250, -4), (390, -4), (370, 5), (300, 0), (270, 12)]),
     HP([(300, 345), (330, 340), (360, 330), (390, 325), (420, 322), (440, 310), (455, 292), (475, 292), (500, 297),
         (540, 302), (580, 300), (610, 290), (644, 270), (644, 364), (300, 364)])],
    # 16
    [P(FULL), HP([(340, 364), (360, 355), (390, 348), (410, 345), (430, 335), (450, 322), (465, 315), (500, 320),
                  (540, 320), (580, 315), (610, 305), (644, 288), (644, 364)])],
    # 17  plain white
    [P(FULL)],
]

DRAWINGS = G
DRAWINGS_white = W

COLOURS = {"DRAWINGS": "#e0e0e0", "DRAWINGS_white": "#ffffff"}
