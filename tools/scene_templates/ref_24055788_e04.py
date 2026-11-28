"""24055788 E04 (Energia: barrido -- a white capsule shoots out from behind the logo, swells into a sheet that covers
the whole frame with cyan streaks across it, two dark holes open in it (a wedge of white left between them), the
holes grow until only white edges remain at the sides, and the last tongue of the sheet sweeps down to the lower
left and away), drawing by drawing: 19 drawings at 24 drawings/s inside 30 fps (2.7 s on), read by eye off the grid
and written by hand. White core list in front of a thick solid cyan body list (the core widened ~14 px: the white
edge of every hole is the cyan edge pushed out); cyan halo = GLOW. --box 0,0,640,360 (the whole frame). Behind the
FXBOX logo; from 3.0 s on the ENERGY PACK title and the catalogue grid show through the holes (not drawn). Sim px."""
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


def _grow(outline, d):
    """push a hand-read outline out from its centre by d px (the white edge round a hole's cyan edge)"""
    cx = sum(p[0] for p in outline) / len(outline)
    cy = sum(p[1] for p in outline) / len(outline)
    out = []
    for x, y in outline:
        dx, dy = x - cx, y - cy
        r = math.hypot(dx, dy) or 1.0
        out.append((round(x + dx / r * d, 1), round(y + dy / r * d, 1)))
    return out


FULL = [(-10, -10), (650, -10), (650, 370), (-10, 370)]

TIMES = [2.7, 2.7333, 2.8, 2.8667, 2.9, 2.9667, 3.0, 3.0667, 3.1333, 3.1667, 3.2333, 3.2667, 3.3333, 3.4, 3.4333, 3.5,
         3.5333, 3.6, 3.6667]

# per drawing: (white sheets (P outlines or strokes), cyan streaks cut in the white, holes = their dark (black) outline)
_D = [
    # 0 a short capsule under the logo
    ([S([(318, 185), (305, 222), (294, 256)], [9, 11, 8])], [], []),
    # 1 the capsule stretches down-left
    ([S([(322, 165), (300, 210), (280, 248), (268, 270)], [12, 18, 18, 12])], [], []),
    # 2 a big sheet from the lower left up to the top right, a notch cut out lower right
    ([P([(270, 160), (300, 130), (360, 95), (420, 72), (480, 64), (525, 75), (555, 100), (572, 140), (578, 190),
         (570, 235), (552, 262), (500, 262), (420, 260), (360, 262), (345, 290), (338, 325), (325, 342), (250, 344),
         (185, 342), (155, 330), (148, 300), (175, 255), (225, 205)])],
     [HS([(312, 168), (322, 215), (332, 255)], [2, 6, 9])], []),
    # 3 the sheet covers the frame: a V notch on top, a cyan streak with a knot across the middle
    ([P([(60, 300), (56, 200), (70, 110), (110, 60), (160, 42), (230, 40), (270, 55), (300, 100), (320, 60), (345, 15),
         (360, -10), (560, -10), (565, 40), (568, 120), (568, 220), (565, 300), (570, 370), (100, 370), (85, 330)])],
     [HS([(116, 298), (140, 262), (175, 228), (220, 208), (270, 196), (310, 190), (340, 186)],
         [2, 7, 12, 14, 13, 12, 10]),
      HP([(320, 168), (350, 162), (380, 165), (400, 180), (410, 235), (400, 248), (385, 215), (365, 230), (360, 280),
          (350, 282), (342, 240), (330, 215), (318, 195)])],
     []),
    # 4 a dark hole opens right of centre; a cyan wedge streak top left
    ([P(FULL)],
     [HP([(-10, -10), (60, -10), (130, -10), (60, 60), (25, 110), (-10, 120)]),
      HP([(82, 98), (120, 70), (160, 58), (220, 80), (270, 105), (310, 125), (310, 152), (260, 140), (200, 125),
          (140, 108)])],
     [[(400, -10), (520, -10), (565, 50), (575, 120), (570, 200), (560, 260), (550, 310), (546, 370), (216, 370),
       (250, 300), (290, 250), (320, 200), (345, 140), (365, 60), (380, -10)]]),
    # 5 the hole splits into two lobes round a white wedge from the top
    ([P(FULL)],
     [HP([(-10, -10), (40, -10), (-10, 40)])],
     [[(60, 370), (45, 300), (50, 220), (70, 160), (95, 150), (150, 122), (220, 135), (280, 165), (305, 195),
       (325, 170), (338, 110), (352, 40), (365, -10), (540, -10), (570, 40), (585, 120), (585, 200), (575, 280),
       (565, 370)]]),
    # 6 the lobes grow: white only at the edges and in the thin wedge
    ([P(FULL)],
     [],
     [[(65, 370), (55, 280), (62, 180), (90, 100), (140, 45), (200, 20), (255, 25), (285, 70), (300, 170),
       (308, 200), (318, 170), (340, 100), (370, 30), (400, -10), (560, -10), (585, 60), (595, 150), (590, 260),
       (580, 370)]]),
    # 7 only edges left: a strip on the left, the top right and a tongue reaching in from the right
    ([P([(-10, -10), (70, -10), (40, 20), (20, 60), (12, 150), (12, 250), (18, 370), (-10, 370)]),
      P([(500, -10), (650, -10), (650, 370), (630, 370), (625, 260), (615, 200), (600, 190), (520, 186), (440, 184),
         (360, 183), (318, 181), (330, 172), (400, 162), (480, 150), (560, 132), (585, 110), (560, 95), (520, 60),
         (495, 25)])], [], []),
    # 8 the tongue tilts down to the right
    ([P([(-10, -10), (50, -10), (25, 30), (12, 120), (10, 250), (15, 370), (-10, 370)]),
      P([(590, -10), (650, -10), (650, 370), (610, 370), (600, 300), (590, 250), (540, 240), (470, 225), (400, 205),
         (340, 190), (318, 180), (340, 175), (420, 160), (500, 145), (570, 128), (590, 100), (585, 40)])], [], []),
    # 9 the tongue widens into the lower right, an arm of dark cuts the corner
    ([P([(-10, -10), (30, -10), (15, 60), (8, 200), (10, 370), (-10, 370)]),
      P([(330, 190), (400, 192), (500, 192), (570, 185), (590, 150), (595, 60), (600, -10), (650, -10), (650, 370),
         (620, 370), (615, 320), (600, 290), (575, 275), (545, 290), (520, 330), (505, 370), (440, 370), (400, 320),
         (360, 270), (320, 225), (310, 200)])], [], []),
    # 10 the lower sheet slides down
    ([P([(-10, -10), (20, -10), (10, 100), (8, 250), (12, 370), (-10, 370)]),
      P([(320, 205), (400, 215), (480, 225), (555, 235), (590, 215), (600, 150), (600, 60), (605, -10), (650, -10),
         (650, 370), (630, 370), (625, 320), (605, 290), (575, 300), (555, 330), (545, 370), (365, 370), (340, 300),
         (315, 240)])], [], []),
    # 11 a sheet along the bottom, a hanging tongue, the right edge
    ([P([(-10, -10), (15, -10), (8, 120), (8, 250), (12, 370), (-10, 370)]),
      P([(600, -10), (650, -10), (650, 370), (620, 370), (615, 300), (605, 200), (600, 100)]),
      P([(150, 370), (175, 310), (215, 262), (265, 225), (300, 200), (350, 190), (420, 190), (490, 205), (545, 225),
         (570, 260), (575, 310), (570, 370)]),
      P([(320, 205), (360, 200), (400, 215), (415, 240), (400, 250), (370, 235), (340, 225)])], [], []),
    # 12 the bottom sheet splits in two round a dark arm
    ([P([(-10, -10), (12, -10), (6, 150), (10, 370), (-10, 370)]),
      P([(605, -10), (650, -10), (650, 370), (625, 370), (615, 250), (608, 100)]),
      P([(150, 370), (180, 300), (220, 255), (270, 225), (300, 215), (320, 230), (300, 260), (290, 300), (300, 370)]),
      P([(380, 370), (390, 330), (420, 280), (450, 240), (500, 225), (560, 230), (595, 250), (600, 300), (600, 370)])],
     [], []),
    # 13 one tongue left, lower middle; a sliver at the right edge and a chip at the bottom
    ([P([(160, 370), (160, 335), (185, 290), (215, 258), (250, 238), (282, 226), (292, 240), (286, 280), (292, 320),
         (305, 370)]),
      P([(615, -10), (650, -10), (650, 330), (625, 330), (615, 250), (612, 150), (612, 50)]),
      P([(410, 330), (425, 320), (440, 345), (445, 370), (420, 370)])], [], []),
    # 14 the tongue swings up to the left
    ([P([(130, 362), (120, 325), (130, 285), (160, 245), (210, 218), (268, 197), (260, 225), (245, 265), (225, 305),
         (205, 340), (180, 362)]),
      P([(622, -10), (650, -10), (650, 330), (630, 330), (622, 200), (620, 60)])], [], []),
    # 15 a fat tongue pointing up right
    ([P([(100, 300), (112, 272), (155, 240), (210, 215), (268, 193), (272, 207), (255, 240), (230, 270), (195, 295),
         (150, 312), (112, 314)]),
      D(5, 346, 8, 10)], [], []),
    # 16 the tongue thins with a long tip
    ([P([(100, 262), (110, 235), (150, 212), (200, 197), (250, 185), (300, 170), (328, 160), (295, 182), (250, 210),
         (215, 240), (180, 258), (140, 270), (110, 272)]),
      P([(600, -10), (650, -10), (650, 40), (625, 30)])], [], []),
    # 17 the tongue rises; a chip bottom left, slivers at the right edge
    ([P([(98, 222), (110, 200), (150, 185), (200, 175), (250, 168), (292, 160), (260, 178), (225, 200), (190, 220),
         (150, 232), (112, 236)]),
      P([(8, 370), (15, 340), (28, 328), (40, 338), (35, 370)]),
      S([(602, 292), (612, 315), (622, 337)], [2, 4, 2]), S([(618, 12), (628, 37), (638, 62)], [2, 4, 2])], [], []),
    # 18 a thin wedge
    ([P([(108, 200), (118, 183), (165, 170), (225, 163), (278, 157), (250, 172), (215, 190), (175, 203), (130, 210)]),
      P([(15, 370), (18, 345), (28, 330), (36, 345), (32, 370)]),
      S([(626, 7), (633, 27), (641, 47)], [2, 4, 2])], [], []),
]


GROW = [14, 14, 20, 20, 32, 30, 30, 26, 26, 26, 26, 24, 24, 22, 22, 20, 20, 18, 16]   # cyan band width


def _rim(items, by=14.0):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "p":
            out.append(it)
            ring = list(it[1]) + [it[1][0]]
            out.append(("s", ring, [by] * len(ring)))
        elif it[0] == "d":
            out.append(("d", it[1], it[2], it[3] + by, it[4] + by, it[5]))
        else:
            out.append(it)
    return out


DRAWINGS_core = []
DRAWINGS = []
for white, streaks, holes in _D:
    g = GROW[len(DRAWINGS_core)]
    DRAWINGS_core.append(white + streaks + [HP(_grow(h, g)) for h in holes])
    DRAWINGS.append(_rim(white, g) + [HP(h) for h in holes])

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 14, 0.6)
