"""24003182 E19 (Transición: ola aguamarina diagonal), drawing by drawing. STATUS: IN PROGRESS - 6 drawings done, #0-#5
(frames 1306-1311, on ones at 24 fps). RESUME AT FRAME 1312 (#6): append one drawing per frame to DRAWINGS and
DRAWINGS_teal (keep both lists the same length). #4-#5 need a second check pass (strokes read +-6-8 px; the aqua bands
are a little wider than drawn).
What happens (from the 2-8 fps sheets): over E18's white page aqua streaks (#7cdddd) shoot up-right from the bottom left
from 1306, thicken into long diagonal fingers and fill the frame by ~1317 with white gaps between them; dark teal streaks
(#4e8c88) follow from 1310 the same way and cover in teal by ~1325, the last aqua slivers and specks fading by ~1327
(E20's dark green enters from the right at 1328).
Lists back to front: DRAWINGS = the aqua; DRAWINGS_teal = the teal (from #4).
Structure so far: aqua = a P at the bottom-left corner + S strokes for the fingers (+ HP for white gaps); teal = S strokes.
Planned: from ~1313 the aqua as a full page with the white as HP/HS holes, from ~1318 the teal likewise with the aqua as holes.
Read by eye off image grids (ref_overlay frame reader) and written by hand. Sim px. --box 0,0,640,360."""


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


DRAWINGS = [
    # 0 (1306) the tip of an aqua streak shows at the bottom left
    [S([(58, 366), (66, 356), (72, 350)], [3, 3, 1])],
    # 1 (1307) two aqua streaks rise from the bottom left
    [S([(-4, 340), (6, 300), (16, 268), (27, 248)], [6, 5, 4, 1]),
     S([(16, 366), (40, 352), (62, 340), (82, 326)], [5, 5, 4, 1])],
    # 2 (1308) a long streak shoots up from the bottom left to (52, 210), another to (118, 305)
    [P([(-14, 374), (-14, 330), (0, 330), (15, 350), (25, 374)]),
     S([(-4, 345), (10, 315), (25, 280), (40, 245), (52, 210)], [8, 8, 7, 5, 1]),
     S([(50, 358), (85, 332), (118, 305)], [6, 5, 1])],
    # 3 (1309) the streaks lengthen and thicken; the left edge fills
    [P([(-14, 374), (-14, 215), (0, 212), (10, 230), (15, 260), (20, 300), (25, 340), (35, 374)]),
     S([(8, 188), (22, 176), (36, 166)], [5, 4, 1]),
     S([(14, 236), (20, 230), (50, 210), (85, 190), (120, 177)], [6, 6, 6, 4, 1]),
     S([(20, 292), (30, 284), (55, 264), (83, 238)], [6, 6, 5, 1]),
     S([(55, 320), (72, 293), (92, 262)], [5, 4, 1]),
     S([(25, 335), (70, 312), (110, 290), (160, 258)], [9, 8, 6, 1]),
     S([(140, 366), (160, 345)], [4, 1]),
     S([(55, 370), (90, 352), (130, 330)], [6, 5, 1])],
    # 4 (1310) the aqua fills the bottom left; long fingers reach up-right to x 94 / 161 / 142 / 197
    [P([(-14, 374), (-14, 170), (10, 180), (30, 200), (50, 230), (65, 270), (80, 310), (90, 350), (95, 374)]),
     S([(-4, 178), (37, 153), (69, 137), (94, 125)], [13, 12, 8, 1]),
     S([(10, 208), (62, 179), (112, 162), (161, 152)], [15, 15, 10, 1]),
     S([(30, 248), (81, 228), (142, 216)], [12, 11, 1]),
     S([(70, 310), (106, 279), (144, 254), (197, 225)], [15, 15, 11, 1]),
     S([(115, 366), (144, 337), (181, 322)], [8, 7, 1]),
     HP([(50, 328), (60, 312), (75, 302), (87, 300), (80, 315), (65, 325)])],
    # 5 (1311) the aqua fingers lengthen up-right (tips x 54 / 139 / 229 / 193 / 246 / 204)
    [P([(-14, 374), (-14, 150), (10, 160), (40, 200), (70, 250), (100, 290), (130, 330), (150, 360), (155, 374)]),
     S([(-4, 134), (25, 116), (54, 96)], [11, 10, 1]),
     S([(-4, 171), (40, 141), (90, 116), (139, 93)], [15, 14, 11, 1]),
     S([(20, 216), (86, 166), (157, 137), (229, 125)], [19, 19, 14, 1]),
     S([(60, 258), (129, 222), (193, 190)], [20, 18, 1]),
     S([(100, 286), (171, 236), (246, 202)], [20, 18, 1]),
     S([(138, 372), (171, 334), (204, 309)], [12, 11, 1]),
     HP([(64, 310), (75, 296), (93, 289), (85, 302), (70, 310)])],
]

DRAWINGS_teal = [
    # 0 (1306)
    [],
    # 1 (1307)
    [],
    # 2 (1308)
    [],
    # 3 (1309)
    [],
    # 4 (1310) dark teal streaks appear in the aqua at the bottom left
    [S([(-4, 310), (10, 280), (28, 246)], [10, 8, 1]),
     S([(45, 374), (65, 352), (81, 335)], [10, 8, 1])],
    # 5 (1311) the teal streaks grow from the bottom left
    [S([(-4, 330), (20, 280), (45, 240), (64, 210)], [12, 12, 8, 1]),
     S([(40, 374), (80, 340), (118, 303)], [12, 11, 1]),
     S([(32, 328), (42, 316), (50, 306)], [3, 3, 1])],
]

FRAMES = list(range(1306, 1306 + len(DRAWINGS)))
TIMES = [round(f / 24.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#7cdddd", "DRAWINGS_teal": "#4e8c88"}
ORDER = ["DRAWINGS", "DRAWINGS_teal"]
