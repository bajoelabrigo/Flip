"""52076951 E02 (Tercio inferior: barra roja, «HENRY REED», left pane of the three-pane split screen), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 30,20,170,110. 30 fps, video 7.97-11.07 s.
STATUS: done -- 28 entries: the streaks 239-257 on twos (a new drawing on the odd frames), 258-262 on ones, the small
bar 262-271 (one drawing; it barely moves under the spark glow), 272-277 the pop on ones, the hold 277-325 (one
drawing, read at 278/279/284/300/315/323), the exit 326-331 on ones, empty from 332. Read at 1.2-3x grid crops;
accepted at about +-4 px (the thin streaks +-3).
What happens: a small red-pink speck flutters down in the sky (239), turns into a thin pink streak that flips up and
thickens at its top into a small blob with a tail (241-249), breaks into thin streaks that scatter and loop round
near the top (251-258), gathers into a slanted red stroke (259), a small red blob (260-261) and a small rough red bar
x 91-113, y 49-58 inside a white electric spark glow (262-272); the bar pops out (273-276) to the coral-red rough
marker bar x 55-147, y 42-84 (277). Exit: it shrinks to a thin bar (326-329) and a speck (330-331).
The LIST is about right; it says the streaks start at 8.03 -- the first speck shows at 239 (7.97); the bar is x
55-147, y 42-84 (list: 53-148, 45-86); the pop is at 273-277 (9.10-9.23); the exit 326-331.
One list: DRAWINGS (#e5545f, the coral-red streaks, blob and bar).
Text (TITLES, front): «HENRY REED» white marker caps with a thick blue outline and a cream offset shadow, overflowing
the bar (x about 38-165), centre 100,62, cap height about 26 with the outline. It shows small inside the small bar from
about 264 and grows with the pop (a TITLE cannot scale: t_in set at 273); it shrinks out with the bar (t_out 10.97).
Not captured: the white electric spark glow / burst round the blob at 257-279 (light, not liquid: skipped); the white
gloss wipe across the bar at ~9.6 s; the faintest streak specks; the marker wobble of the bar's edge is only hinted;
the footage is never drawn."""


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


def RR(x0, y0, x1, y1, r, hole=False):
    """A rounded bar: the four corners (read off the grid) with arcs of radius r."""
    import math
    corners = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        corners.append([(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30)))
                        for k in range(4)])
    pts = []
    step = max(1.0, r * math.pi / 6)   # straight edges get points as close as the arc's, so the smoothing keeps corners
    for i, c in enumerate(corners):
        pts += c
        (ax, ay), (bx, by) = c[-1], corners[(i + 1) % 4][0]
        n = int(math.hypot(bx - ax, by - ay) / step)
        pts += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def RQ(c, r, hole=False):
    """A tilted rounded bar: its four corners as read (top-left, top-right, bottom-right, bottom-left), each rounded
    with radius r (three points per corner) and the straight edges filled with points r apart."""
    import math
    pts = []
    for i in range(4):
        (px, py), (cx, cy), (nx, ny) = c[i - 1], c[i], c[(i + 1) % 4]
        k1 = min(r, math.hypot(px - cx, py - cy) / 2.5) / math.hypot(px - cx, py - cy)
        k2 = min(r, math.hypot(nx - cx, ny - cy) / 2.5) / math.hypot(nx - cx, ny - cy)
        ax, ay = cx + (px - cx) * k1, cy + (py - cy) * k1
        bx, by = cx + (nx - cx) * k2, cy + (ny - cy) * k2
        mx, my = cx + (ax + bx - 2 * cx) * 0.293, cy + (ay + by - 2 * cy) * 0.293
        pts += [(ax, ay), (mx, my), (bx, by)]
        ex, ey = nx - (nx - cx) * k2, ny - (ny - cy) * k2
        n = int(math.hypot(ex - bx, ey - by) / max(1.0, r))
        pts += [(bx + (ex - bx) * j / (n + 1), by + (ey - by) * j / (n + 1)) for j in range(1, n + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


FRAMES = [239, 241, 243, 245, 247, 249, 251, 253, 255, 257, 258, 259, 260, 261, 262, 272, 273, 274, 275, 276, 277, 326, 327, 328, 329, 330, 331, 332]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (239) a small red-pink speck flutters down in the sky near the top (held at 240)
    [D(86, 95, 2.5, 1, 35)],
    # 1  (241) a thin pink streak (on twos to 257)
    [S([(80, 82), (83, 89), (88, 96)], [0.8, 1.5, 1])],
    # 2  (243) it flips up into a long thin streak
    [S([(84, 58), (81, 65), (80, 73), (81, 82), (84, 89)], [1.2, 1.5, 1.5, 1.2, 0.8])],
    # 3  (245) its top end thickens
    [S([(89, 55), (84, 58), (81, 65), (80, 73), (79, 82)], [2.5, 2.5, 1.5, 1, 0.6])],
    # 4  (247) a small blob with a fading tail
    [D(89, 55, 5, 3.5, -15), S([(83, 58), (80, 65), (79, 72), (79, 77)], [2, 1.2, 0.8, 0.5])],
    # 5  (249) it stretches into a slanted drop
    [D(87, 53, 7, 2.5, 40), D(83.5, 58, 1.5, 1), S([(80, 65), (80, 73)], [0.8, 0.5])],
    # 6  (251) it breaks into thin streaks
    [S([(84, 57), (92, 54), (100, 51), (108, 49), (113, 47), (110, 43)], [0.6, 1.2, 1.5, 1.5, 1.2, 0.6]), S([(94, 52), (93, 58)], [0.8, 0.5])],
    # 7  (253) streaks scatter
    [S([(106, 37), (110, 45), (110, 55), (108, 64)], [0.8, 1.5, 1.5, 0.6]), S([(97, 65), (103, 58)], [1, 0.8]), S([(99, 35), (105, 34), (111, 36)], [0.6, 1, 0.6]), S([(49, 68), (54, 63), (58, 59)], [0.6, 1.2, 0.6])],
    # 8  (255)
    [S([(56, 63), (62, 53), (69, 45), (76, 40)], [0.6, 1.2, 1.5, 0.8]), S([(87, 72), (94, 65)], [0.8, 0.8]), S([(112, 72), (110, 82)], [1, 0.6]), S([(85, 33), (97, 32)], [0.8, 0.8])],
    # 9  (257) a loop of streak along the top, bits below
    [S([(60, 54), (66, 46), (73, 40), (80, 37), (88, 36), (95, 38), (100, 42)], [0.6, 1, 1.3, 1.5, 1.3, 1, 0.6]), S([(81, 82), (89, 76)], [1, 0.6]), S([(101, 95), (104, 88)], [1.2, 0.6])],
    # 10  (258) on ones from here
    [S([(60, 50), (66, 42), (74, 37), (82, 35), (88, 37)], [0.6, 1, 1.2, 1, 0.6]), S([(78, 83), (84, 75)], [1, 0.6]), S([(101, 96), (104, 89)], [1, 0.6])],
    # 11  (259) the streaks gather into a slanted red stroke
    [S([(92, 41), (100, 48), (108, 54), (114, 58)], [0.6, 1.5, 2, 1]), S([(58, 56), (62, 52)], [0.6, 0.6]), S([(93, 104), (95, 99)], [0.6, 0.5])],
    # 12  (260) a small red blob
    [D(100, 51, 10, 3.5, 30), S([(59, 70), (62, 64)], [0.6, 0.6]), S([(62, 100), (65, 95)], [0.6, 0.5])],
    # 13  (261)
    [D(101, 49, 11, 4.5, 25), S([(55, 104), (58, 100)], [0.6, 0.5])],
    # 14  (262) a small rough red bar inside the white spark glow (held to 271)
    [P([(91, 52), (98, 50), (106, 49), (111, 51), (113, 55), (110, 58), (100, 58), (92, 57)])],
    # 15  (272)
    [P([(85, 47), (95, 46), (105, 46), (111, 48), (113, 53), (111, 57), (100, 58), (88, 57), (84, 52)])],
    # 16  (273) the bar pops out
    [P([(84, 53), (95, 52), (110, 52), (118, 53), (120, 58), (118, 64), (105, 65), (90, 65), (83, 63), (82, 58)])],
    # 17  (274)
    [P([(66, 48), (80, 47), (95, 47), (110, 47), (123, 48), (127, 53), (127, 62), (123, 67), (105, 67), (85, 67), (66, 67), (62, 62), (62, 52)])],
    # 18  (275)
    [P([(68, 41), (90, 41), (110, 40), (130, 41), (141, 42), (146, 48), (146, 70), (142, 76), (125, 77), (100, 77), (75, 77), (66, 76), (62, 70), (62, 48)])],
    # 19  (276)
    [P([(64, 44), (85, 44), (105, 43), (125, 44), (137, 45), (141, 51), (141, 75), (137, 81), (115, 81), (90, 82), (64, 81), (59, 76), (58, 60), (59, 49)])],
    # 20  (277) the coral-red rough marker bar at full size: held to 325 (gloss wipe at ~288 not drawn)
    [P([(62, 43), (80, 43), (100, 42), (120, 43), (140, 43), (145, 47), (147, 60), (146, 78), (141, 83), (120, 84), (100, 83), (80, 84), (60, 83), (56, 79), (55, 62), (56, 47)])],
    # 21  (326) it shrinks out
    [P([(66, 45), (100, 44), (135, 45), (140, 49), (141, 78), (136, 82), (100, 83), (65, 82), (60, 78), (60, 49)])],
    # 22  (327)
    [P([(69, 50), (100, 49), (136, 50), (140, 54), (140, 70), (136, 74), (100, 74), (68, 74), (65, 70), (65, 54)])],
    # 23  (328)
    [P([(81, 54), (105, 53), (128, 54), (131, 57), (131, 69), (128, 72), (105, 72), (80, 72), (77, 69), (77, 57)])],
    # 24  (329)
    [RQ([(87, 61), (122, 61), (122, 70), (87, 70)], 3)],
    # 25  (330) a speck
    [D(105, 67, 7, 2)],
    # 26  (331)
    [D(106, 67, 5, 1.5)],
    # 27  (332)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#e5545f"}
STYLE = "flat"
TITLES = [
    {"text": "HENRY REED", "cx": 100.5, "cy": 62, "size_px": 31.5, "colour": "#ffffff", "t_in": 9.1, "t_out": 10.97,
     "front": True, "stroke": (9.4, "#2f6fd1"), "shadow": ("#f3e6c4", 2.2, 2.8), "font": "Bangers", "weight": 400},
]
