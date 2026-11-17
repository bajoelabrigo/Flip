"""21114231 e12 (Humo: oleaje blanco — while the title IMPRESS YOUR CLIENTS slides across the blue room, a white band
runs along the floor either side of the disc and a lumpy surf of white puffs curls up from it at both ends, rolling
over and breaking into a «C» of bays before it thins out; the coloured rings that sweep over the floor are not smoke
and are not drawn), drawing by drawing at every sixth frame of 30 fps (15.800 s on; the real cadence is faster, the
curl is read at these twelve stages), read by eye off the grid and written by hand as outlines. Each side is one
hand-written lump; the right end is the left one turned over (x -> 640 - x), which is how it reads on the screen.
Sim px."""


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


def _flip(it):
    """The same hand-written piece seen from the other end of the floor."""
    k = it[0]
    if k in ("p", "hp"):
        return (k, [(640 - x, y) for x, y in it[1]])
    if k in ("s", "hs"):
        return (k, [(640 - x, y) for x, y in it[1]], it[2])
    return (k, 640 - it[1], it[2], it[3], it[4], -it[5])


def _both(items):
    return items + [_flip(i) for i in items]


FRAMES = [474, 480, 486, 492, 498, 504, 510, 516, 522, 528, 534, 540]
TIMES = [round(f / 30, 4) for f in FRAMES]

BAND = P([(-5, 261), (40, 259), (80, 261), (125, 266), (150, 271), (120, 277), (60, 277), (-5, 277)])

DRAWINGS = [
    # 0  15.800  a lump rises off the band, a drop beside it
    _both([BAND,
           P([(38, 262), (35, 245), (38, 232), (42, 220), (50, 208), (65, 205), (82, 208), (98, 208), (108, 222),
              (104, 230), (88, 234), (76, 238), (70, 248), (66, 262)]),
           D(30, 226, 8, 6)]),
    # 1  16.000  the top rolls over to the right, a leg is left on the band
    _both([BAND,
           P([(42, 232), (48, 215), (58, 208), (70, 207), (86, 213), (100, 219), (104, 229), (92, 235), (80, 238),
              (72, 246), (74, 256), (82, 264), (60, 264), (34, 264), (30, 252), (36, 242)]),
           D(46, 203, 4, 3), D(33, 207, 3, 3)]),
    # 2  16.200
    _both([BAND,
           P([(32, 235), (37, 222), (47, 216), (62, 212), (82, 217), (100, 221), (102, 230), (90, 234), (75, 235),
              (62, 240), (60, 255), (67, 262), (30, 265), (30, 255)]),
           D(22, 222, 4, 4), D(60, 200, 3, 3)]),
    # 3  16.400
    _both([BAND,
           P([(40, 225), (47, 217), (57, 221), (70, 227), (90, 226), (100, 232), (92, 240), (75, 242), (65, 250),
              (62, 262), (30, 265), (28, 250), (33, 236)]),
           D(26, 218, 3, 3)]),
    # 4  16.600  low and wide
    _both([BAND,
           P([(27, 260), (22, 247), (30, 240), (37, 232), (55, 235), (75, 240), (95, 242), (107, 247), (105, 255),
              (90, 260), (75, 262), (50, 262)]),
           D(38, 200, 12, 7)]),
    # 5  16.800  it climbs again
    _both([BAND,
           P([(40, 232), (45, 220), (55, 207), (75, 202), (92, 207), (102, 217), (100, 225), (85, 225), (80, 237),
              (75, 252), (67, 260), (40, 260), (45, 245)]),
           D(28, 245, 5, 4)]),
    # 6  17.000
    _both([BAND,
           P([(37, 227), (47, 217), (57, 207), (75, 207), (95, 215), (105, 222), (105, 232), (90, 232), (80, 240),
              (77, 250), (82, 260), (55, 260), (52, 247), (45, 235)]),
           D(20, 238, 6, 6), D(103, 211, 5, 3)]),
    # 7  17.200  a C: a column on the left with a bay that opens to the right
    _both([BAND,
           P([(30, 237), (32, 225), (45, 216), (65, 214), (85, 216), (100, 222), (102, 231), (92, 235), (80, 232),
              (67, 232), (60, 240), (60, 252), (67, 262), (40, 265), (32, 252)]),
           HD(80, 246, 16, 8)]),
    # 8  17.400  thinning, low
    _both([BAND,
           P([(35, 222), (47, 225), (62, 225), (80, 226), (95, 232), (100, 240), (85, 245), (70, 250), (65, 260),
              (45, 262), (40, 250), (37, 237)]),
           D(35, 195, 12, 7)]),
    # 9  17.600
    _both([BAND,
           P([(32, 237), (40, 230), (55, 227), (70, 235), (77, 242), (70, 255), (60, 262), (32, 262), (27, 250)])]),
    # 10  17.800  one last bigger curl
    _both([BAND,
           P([(42, 215), (55, 205), (75, 202), (95, 207), (107, 217), (102, 227), (85, 230), (75, 240), (67, 252),
              (70, 262), (40, 262), (35, 245), (40, 230)])]),
    # 11  18.000  shrinking, the band is gone
    _both([P([(42, 232), (45, 218), (55, 207), (70, 206), (87, 215), (100, 220), (97, 230), (85, 232), (72, 240),
              (67, 255), (62, 262), (45, 260), (40, 240)])]),
]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
