"""38264631 E19 (Fuego: chispazo pequeño, catálogo arriba a la izquierda -- a small cartoon flame at about (48-127,
135-180) standing on an invisible floor at y=180: a pale-yellow body with an orange rim on top and red edges on the
right, first a "duck" shape (a hooked top at the left and a small lobe at the right), then it opens into two lobes
(an orange crescent at the left, a pointed tongue at the right) round a dark-red centre and last breaks into a
floating crescent, a "<" crescent and a tall tongue), drawing by drawing:
6 drawings (24.5 s on, frames 735/736/738/740/741/743; 737/739/742 are holds), read by eye off 3x-5x grids and written
by hand. At frame 744 the pink smoke of E21 rises from it: from there on it is E21 (the explosion). The catalog
loops it every 61 frames: shown a second time at 796-804 (same drawings), then the tile is empty.
Four lists, back to front: DRAWINGS = red (whole silhouette), DRAWINGS_orange = the top rim, DRAWINGS_yellow = the
pale body, DRAWINGS_dark = the dark-red centre. Red-orange halo = GLOW. --box 42,130,138,182. Sim px.

The soft dark-red shading inside the centre is GRADIENT_dark (radial).
Not captured: the thin red line between the yellow and the dark centre."""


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


# the five drawings: (red, orange, yellow, dark)
_LOOP = [
    # 0  735  a low flame on the floor: red rim, pale body, a bump in the middle
    ([P([(44, 168), (45, 161), (55, 160), (62, 162), (66, 167), (70, 166), (80, 166), (89, 171), (86, 175), (84, 180),
         (58, 180), (56, 175), (50, 172)])],
     [],
     [P([(46, 166), (55, 164), (62, 166), (66, 170), (72, 168), (80, 169), (86, 172), (83, 175), (82, 180), (59, 180),
         (58, 174), (52, 170)])],
     []),
    # 1  736  duck shape: hooked top at the left, small lobe at the right
    ([P([(48, 158), (52, 153.5), (58, 150.5), (65, 151.5), (69.5, 156), (71, 162), (75, 163), (82, 163), (86, 164),
         (88, 167), (86, 169.5), (82, 171.5), (83, 176), (85, 180), (60, 180), (61, 170), (60, 163), (55, 159.5)])],
     [P([(48, 158), (52, 153.5), (58, 150.5), (65, 151.5), (69.5, 156), (71, 162), (68, 163), (66, 158), (62, 155),
         (57, 155), (53, 157)])],
     [P([(58, 157), (62, 155.5), (66, 158), (68, 163), (72, 164), (80, 163), (84, 164), (86, 166), (83, 169), (79, 171),
         (80, 176), (81, 180), (61.5, 180), (61.5, 170), (60, 163)])],
     []),
    # 2  738  taller: the hook rises to y 143, the right lobe reaches x 90
    ([P([(52, 155), (55, 148), (61.5, 143), (68, 144), (73, 147.5), (74, 154.5), (80, 155.5), (88, 157.5), (92, 161),
         (86, 165), (80, 168.5), (81.5, 174), (83.5, 180), (56.5, 180), (58, 171), (55, 164), (56, 158)])],
     [P([(52, 155), (55, 148), (61.5, 143), (68, 144), (73, 147.5), (74, 154.5), (71, 155), (69, 150), (64, 147),
         (59, 149), (56, 154)])],
     [P([(56, 155), (60, 150), (64, 148), (69, 150.5), (71, 156), (78, 157), (85, 159), (86.5, 162.5), (81, 164),
         (78, 168), (79.5, 174), (81, 180), (58.5, 180), (60, 171), (57, 164)])],
     []),
    # 3  740  the hook rises to y 139 (orange top), a small red tongue is born at the right
    ([P([(54, 148), (58, 142), (64, 139), (70, 140), (74, 145), (74, 150), (77, 152), (84, 154), (88, 158), (84, 161),
         (78, 162), (72, 164), (70, 168), (71, 174), (74, 180), (56, 180), (51, 175), (52, 168), (57, 163), (60, 157),
         (56, 152)]),
      P([(95, 180), (97, 174), (101, 170), (104, 167), (103, 172), (108, 176), (109, 180)])],
     [P([(54, 148), (58, 142), (64, 139), (70, 140), (74, 145), (74, 150), (71, 150), (69, 146), (65, 144), (60, 146),
         (57, 150)])],
     [P([(58, 150), (63, 146), (68, 147), (71, 152), (76, 155), (83, 156), (85, 158), (80, 159), (74, 160), (68, 163),
         (66, 168), (68, 174), (72, 180), (58, 180), (54, 175), (55, 169), (60, 163), (62, 156)]),
      P([(99, 180), (100, 176), (103, 173), (106, 177), (106, 180)])],
     [D(84, 172, 12, 8)]),
    # 4  741  wider: tongue tip at (121,149) with a tail at the right
    ([P([(56, 155.4), (58, 146), (58, 139.4), (64, 135.4), (72, 135), (76, 139.4), (79, 145.4), (84, 150.4), (89, 152.4),
         (92, 154.4), (98, 156), (104, 156), (110, 152.4), (121, 149.4), (115, 151.4), (113, 157.4), (114, 165.4),
         (119, 169.4), (127, 171.4), (123, 176.4), (122, 180), (55, 180), (52, 170), (51, 161.4)])],
     [P([(58, 146), (58, 139.4), (64, 135.4), (72, 135), (76, 139.4), (79, 145.4), (84, 150.4), (89, 152.4), (92, 154.4),
         (87, 154.6), (78, 150.4), (72, 146.4), (66, 145.4), (62, 147.4), (59, 152)])],
     [P([(53, 166), (56, 159), (59, 154.4), (62, 148.5), (66, 146.5), (72, 148), (78, 152), (88, 156), (100, 158),
         (110, 154), (117, 151), (112, 157), (112, 165), (117, 170), (122, 173), (120, 180), (56, 180), (53, 173)])],
     [D(84.5, 167.5, 25.5, 12)]),
    # 5  743  breaks in three: a floating orange crescent at the top, a "<" crescent at the left and a big tongue
    #         at the right, just before the smoke (E21) rises
    ([P([(59, 138.75), (66.5, 133.75), (74, 133.75), (77.75, 138.75), (79, 145), (87.75, 151.25), (81.5, 152.5), (75, 152.5),
         (73, 146), (70, 141.5), (66, 140.5), (61.5, 140)]),
      P([(69, 155), (62, 158), (54, 160), (48, 165), (47.75, 167), (54, 173.75), (62, 176), (69, 177.5), (63, 174), (59, 170),
         (58, 166), (61, 161)]),
      P([(82.75, 179.5), (95, 175), (104, 172.5), (114, 168.75), (111.5, 162.5), (107.75, 155), (111.5, 148.75), (119, 142.5),
         (126.5, 141.25), (121.5, 147), (124, 157.5), (129, 162.5), (134, 167.5), (130.25, 170), (126.5, 175), (124, 179.5)])],
     [P([(59, 138.75), (66.5, 133.75), (74, 133.75), (77.75, 138.75), (79, 145), (84, 149), (81.5, 150.5), (76, 149), (74, 144),
         (71, 140), (66, 139), (61.5, 139.5)]),
      P([(107.75, 155), (111.5, 148.75), (119, 142.5), (126.5, 141.25), (121.5, 147), (117, 148), (113, 151), (110, 156)])],
     [S([(66, 138), (71, 139), (74, 143), (76, 148), (80, 150.5)], [0.4, 1, 1.2, 1, 0.4]),
      P([(64, 159), (58, 162), (52, 166), (57, 171), (65, 175), (60, 170), (59, 166)]),
      P([(88, 179), (100, 176), (110, 173), (116, 170), (114, 163), (111, 156), (116, 150), (120, 149), (121, 157), (126, 164),
         (131, 168), (127, 171), (123, 176), (121, 179)])],
     []),
]

_FR = [735, 736, 738, 740, 741, 743]
_SEQ = [(f, i) for i, f in enumerate(_FR)] + [(744, None)] + [(f + 61, i) for i, f in enumerate(_FR)] + [(805, None)]
FRAMES = [f for f, _ in _SEQ]
TIMES = [round(f / 30.0, 4) for f in FRAMES]


def _pick(j):
    return [([] if i is None else _LOOP[i][j]) for _, i in _SEQ]


DRAWINGS = _pick(0)
DRAWINGS_orange = _pick(1)
DRAWINGS_yellow = _pick(2)
DRAWINGS_dark = _pick(3)

COLOURS = {"DRAWINGS": "#e8241a", "DRAWINGS_orange": "#f7931e", "DRAWINGS_yellow": "#fff4a8",
           "DRAWINGS_dark": "#5a0d0d"}
STYLE = "flat"
GLOW = ("#ff2a10", 24, 0.75)
# the dark centre: darkest a little left of and below its middle, redder towards its rim (read off 740/741)
GRADIENT_dark = ([(0.0, "#4a1409"), (0.5, "#56170a"), (1.0, "#6e1a0b")], 0.0,
                 {"kind": "radial", "center": (0.42, 0.6), "scale": 0.7})
