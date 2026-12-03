"""38264631 E07 (Energía: tajo grande con título «DYNAMIC» -- a huge white blade with cyan edges sweeps up from the
bottom left over the dancer with a burst star at its top, the shot cuts to dark, the blade curls into a sickle on
the right while a small cyan swirl hangs at the left and the title starts to show through, a long horizontal band
crosses the title with tongues flicking up at the top right and little stars, two blades cross in an X over the
title, the X becomes one long diagonal blade from the top left to the bottom right, which slides off down to the
right corner and goes out, leaving the title alone), drawing by drawing: 16 drawings every 1/30 s (12.9333 s on, on
ones), read by eye off a 0.8x grid of the whole frame and written by hand (bands as strokes with their widths,
the cyan edge as a wider stroke behind the white). Two lists: DRAWINGS = cyan body (back), DRAWINGS_core = white
core and stars (front). Soft cyan halo = GLOW. The dark navy background and the footage are not drawn.
--box 0,0,640,360. Sim px.

Text: «DYNAMIC» (TITLE dict) -- white, bold wide geometric sans caps, centred at (322, 181), cap height about 48 px,
partly hidden by the blades from 13.0 s, whole from 13.4 s, held until the fire wipe of E08 covers it at 14.0333 s
(red glow on it at 14.0 s from the fire). In 13.2-13.23 s the Y shows as a small «y» (a glitch letter swap).

Not captured: the hairline cyan streaks and sparks round the blades, the thin rays of the stars (drawn as 4- and
8-point stars), and the cyan glints inside the letters.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («DYNAMIC») is not copied: the titles say
«DINÁMICO» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference. The font_look
note describes the reference."""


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


def STAR(cx, cy, r, w=2.5):
    return P([(cx, cy - r), (cx + w, cy - w), (cx + r, cy), (cx + w, cy + w), (cx, cy + r), (cx - w, cy + w),
              (cx - r, cy), (cx - w, cy - w)])


def STAR8(cx, cy, r, w=2.5):
    """an eight-point burst: a long + star and a shorter x star"""
    d = r * 0.5
    return [STAR(cx, cy, r, w),
            P([(cx - d, cy - d), (cx + w, cy), (cx + d, cy - d), (cx, cy + w), (cx + d, cy + d), (cx - w, cy),
               (cx - d, cy + d), (cx, cy - w)])]


def BAND(pts, hws, edge=8):
    """a blade: the cyan edge (wider) for DRAWINGS"""
    return S(pts, [h + edge if h > 1.5 else h + 2 for h in hws])


TITLE = {"text": "DINÁMICO", "cx": 322, "cy": 181, "size_px": 60.3, "colour": "#ffffff",
         "font_look": "bold wide geometric sans, all caps (Montserrat ExtraBold)",
         "t_in": 13.0, "t_out": 14.0333}

TIMES = [round(12.9333 + k / 30.0, 4) for k in range(16)]

# white core and stars (front); the cyan list below is built from the same bands, wider
_A0 = [(-5, 350), (60, 300), (140, 245), (220, 195), (300, 150), (370, 115), (405, 100)]
_A1 = [(-5, 320), (80, 270), (170, 225), (250, 190), (330, 150), (400, 115), (445, 80)]
_SK2 = [(250, 262), (330, 245), (420, 215), (500, 175), (565, 115), (610, 50), (640, 0)]
_SK3 = [(250, 266), (335, 250), (425, 220), (505, 180), (570, 120), (615, 55), (645, 0)]
_H4 = [(-5, 215), (80, 222), (170, 228), (260, 232), (350, 232), (440, 222), (520, 205), (590, 186)]
_H5 = [(-5, 217), (80, 224), (170, 230), (260, 234), (350, 233), (440, 223), (520, 206), (595, 186)]
_XA = [(-5, 150), (60, 185), (130, 225), (200, 270), (260, 315), (300, 365)]
_XB = [(270, 365), (340, 310), (420, 250), (500, 180), (560, 120), (600, 70)]
_D8 = [(-5, 25), (100, 70), (200, 120), (280, 170), (340, 215)]
_E8 = [(90, 365), (170, 322), (260, 282), (340, 250), (410, 230)]
_L10 = [(55, 5), (187, 100), (312, 187), (425, 250), (544, 294)]
_L11 = [(68, 5), (200, 100), (325, 187), (437, 250), (556, 294)]
_L12 = [(320, 135), (380, 190), (450, 250), (520, 310), (585, 365)]
_L13 = [(335, 140), (395, 195), (465, 255), (535, 315), (600, 365)]
_L14 = [(468, 262), (510, 295), (560, 330), (610, 365)]
_L15 = [(470, 266), (515, 302), (565, 340), (605, 365)]

DRAWINGS_core = [
    # 0 a huge blade sweeps up from the bottom left, a burst star at its top
    [S(_A0, [55, 50, 45, 38, 30, 18, 2]),
     S([(190, 365), (230, 325), (280, 280), (330, 240), (390, 205), (430, 190)], [1.5, 2.5, 2.5, 2, 1.5, 0.5]),
     *STAR8(387, 106, 30, 4)],
    # 1 dark background; the blade edges up and right
    [S(_A1, [55, 55, 50, 45, 35, 20, 2]),
     S([(237, 365), (300, 300), (375, 250), (437, 219)], [1.5, 2.5, 2, 0.5]),
     *STAR8(387, 106, 28, 4)],
    # 2 a sickle on the right, a swirl at the left, the star at the top
    [S(_SK2, [1.5, 18, 30, 38, 40, 36, 30]),
     S([(287, 225), (360, 180), (440, 120), (500, 60), (525, 45)], [0.5, 2, 2.5, 2, 0.5]),
     S([(95, 213), (130, 215), (170, 222), (200, 245), (207, 275)], [0.5, 2.5, 3, 2.5, 0.5]),
     S([(120, 240), (140, 255), (155, 275)], [0.5, 1.5, 0.5]),
     *STAR8(394, 106, 22, 3)],
    # 3 the swirl thins to lines, the star to rays
    [S(_SK3, [1.5, 16, 28, 36, 38, 34, 28]),
     S([(292, 228), (365, 182), (445, 122), (505, 62), (530, 46)], [0.5, 1.5, 2, 1.5, 0.5]),
     S([(95, 220), (130, 218), (170, 226), (200, 250), (205, 280)], [0.3, 1, 1.2, 1, 0.3]),
     STAR(390, 112, 16, 1.2)],
    # 4 a long horizontal band crosses the title, tongues at the top right
    [S(_H4, [65, 60, 52, 42, 30, 18, 8, 1]),
     S([(500, 125), (560, 60), (620, 5)], [0.8, 3, 1]),
     S([(290, 190), (300, 150), (310, 120), (300, 90)], [0.8, 3, 2, 0.5]),
     STAR(362, 287, 7, 1.5)],
    # 5 stars at the left and below
    [S(_H5, [65, 60, 52, 42, 30, 18, 8, 1]),
     S([(505, 125), (565, 60), (625, 5)], [0.8, 3, 1]),
     S([(292, 190), (302, 150), (312, 120), (302, 90)], [0.8, 3, 2, 0.5]),
     *STAR8(355, 287, 20, 3), STAR(130, 150, 14, 2)],
    # 6 two blades cross in an X over the title
    [S(_XA, [16, 22, 24, 22, 18, 12]), S(_XB, [14, 20, 18, 14, 8, 1.5]),
     S([(290, 190), (305, 150), (318, 115), (310, 75)], [0.8, 4, 3, 0.5]),
     *STAR8(362, 281, 18, 3), STAR(137, 150, 16, 2)],
    # 7
    [S([(x + 5, y) for x, y in _XA], [16, 22, 24, 22, 18, 12]), S([(x + 5, y) for x, y in _XB], [14, 20, 18, 14, 8, 1.5]),
     S([(292, 190), (307, 150), (320, 115), (312, 75)], [0.8, 4, 3, 0.5]),
     *STAR8(365, 281, 16, 3), STAR(142, 150, 15, 2)],
    # 8 the X opens: a band from the top left, one from the bottom left
    [S(_D8, [35, 32, 26, 16, 2]), S(_E8, [18, 18, 14, 8, 1.5]),
     S([(250, 30), (290, 70), (330, 110)], [1, 5, 1]),
     STAR(140, 175, 12, 1.5)],
    # 9
    [S([(x + 5, y + 3) for x, y in _D8], [35, 32, 26, 16, 2]), S([(x + 5, y) for x, y in _E8], [18, 18, 14, 8, 1.5]),
     S([(255, 30), (295, 70), (335, 110)], [1, 5, 1])],
    # 10 one long diagonal blade from the top left to the bottom right
    [S(_L10, [18, 36, 36, 20, 1]), S([(95, 365), (120, 340), (150, 322)], [2, 3, 0.5])],
    # 11
    [S(_L11, [16, 34, 34, 18, 1]), S([(105, 365), (130, 340), (160, 322)], [2, 3, 0.5])],
    # 12 it slides off to the bottom right
    [S(_L12, [1.5, 18, 25, 25, 25]), S([(319, 70), (322, 80), (320, 92)], [0.5, 1.5, 0.5])],
    # 13
    [S(_L13, [1.5, 17, 24, 24, 24]), S([(330, 72), (333, 82), (331, 94)], [0.5, 1.5, 0.5])],
    # 14 only a short blade in the corner
    [S(_L14, [1, 8, 13, 15])],
    # 15 last
    [S(_L15, [1, 6, 10, 10])],
]

# cyan edges (back): the same bands, wider
DRAWINGS = [
    # 0
    [BAND(_A0, [55, 50, 45, 38, 30, 18, 2]),
     S([(190, 365), (230, 325), (280, 280), (330, 240), (390, 205), (430, 190)], [5, 7, 7, 6, 4, 1]),
     P([(95, 232), (110, 225), (125, 232), (115, 245), (100, 245)])],
    # 1
    [BAND(_A1, [55, 55, 50, 45, 35, 20, 2]),
     S([(237, 365), (300, 300), (375, 250), (437, 219)], [5, 7, 5, 1]),
     P([(90, 225), (106, 218), (122, 225), (112, 238), (96, 237)])],
    # 2
    [BAND(_SK2, [1.5, 18, 30, 38, 40, 36, 30]),
     S([(287, 225), (360, 180), (440, 120), (500, 60), (525, 45)], [1, 6, 7, 6, 1]),
     S([(95, 213), (130, 215), (170, 222), (200, 245), (207, 275)], [1, 7, 8, 7, 1]),
     S([(120, 240), (140, 255), (155, 275)], [1, 4, 1])],
    # 3
    [BAND(_SK3, [1.5, 16, 28, 36, 38, 34, 28]),
     S([(292, 228), (365, 182), (445, 122), (505, 62), (530, 46)], [1, 5, 6, 5, 1]),
     S([(95, 220), (130, 218), (170, 226), (200, 250), (205, 280)], [1, 3, 3.5, 3, 1])],
    # 4
    [BAND(_H4, [65, 60, 52, 42, 30, 18, 8, 1], 10),
     S([(500, 125), (560, 60), (620, 5)], [2, 7, 3]), S([(560, 100), (600, 60), (630, 30)], [1, 4, 1]),
     S([(290, 190), (300, 150), (310, 120), (300, 90)], [2, 7, 5, 1]),
     S([(130, 230), (150, 262), (145, 290)], [1, 4, 1]), S([(190, 240), (205, 270), (200, 295)], [1, 4, 1])],
    # 5
    [BAND(_H5, [65, 60, 52, 42, 30, 18, 8, 1], 10),
     S([(505, 125), (565, 60), (625, 5)], [2, 7, 3]), S([(565, 100), (605, 60), (635, 30)], [1, 4, 1]),
     S([(292, 190), (302, 150), (312, 120), (302, 90)], [2, 7, 5, 1]),
     S([(130, 232), (150, 264), (145, 292)], [1, 4, 1]), S([(190, 242), (205, 272), (200, 297)], [1, 4, 1])],
    # 6
    [BAND(_XA, [16, 22, 24, 22, 18, 12]), BAND(_XB, [14, 20, 18, 14, 8, 1.5]),
     S([(290, 190), (305, 150), (318, 115), (310, 75)], [2, 9, 7, 1])],
    # 7
    [BAND([(x + 5, y) for x, y in _XA], [16, 22, 24, 22, 18, 12]),
     BAND([(x + 5, y) for x, y in _XB], [14, 20, 18, 14, 8, 1.5]),
     S([(292, 190), (307, 150), (320, 115), (312, 75)], [2, 9, 7, 1])],
    # 8
    [BAND(_D8, [35, 32, 26, 16, 2]), BAND(_E8, [18, 18, 14, 8, 1.5]),
     S([(250, 30), (290, 70), (330, 110)], [2, 9, 2])],
    # 9
    [BAND([(x + 5, y + 3) for x, y in _D8], [35, 32, 26, 16, 2]),
     BAND([(x + 5, y) for x, y in _E8], [18, 18, 14, 8, 1.5]),
     S([(255, 30), (295, 70), (335, 110)], [2, 9, 2])],
    # 10
    [BAND(_L10, [18, 36, 36, 20, 1]), S([(95, 365), (120, 340), (150, 322)], [4, 5, 2])],
    # 11
    [BAND(_L11, [16, 34, 34, 18, 1]), S([(105, 365), (130, 340), (160, 322)], [4, 5, 2])],
    # 12
    [BAND(_L12, [1.5, 18, 25, 25, 25]), S([(319, 70), (322, 80), (320, 92)], [1, 3, 1])],
    # 13
    [BAND(_L13, [1.5, 17, 24, 24, 24]), S([(330, 72), (333, 82), (331, 94)], [1, 3, 1])],
    # 14
    [BAND(_L14, [1, 8, 13, 15])],
    # 15
    [BAND(_L15, [1, 6, 10, 10])],
]

COLOURS = {"DRAWINGS": "#3fe0f2", "DRAWINGS_core": "#ffffff"}
STYLE = "flat"
GLOW = ("#28c8f0", 18, 0.8)
