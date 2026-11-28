"""1908013 E10 (Electricidad: flecha de chispas -- a flash on the left shoots a long spike to the right with
feather-like spikes fanned up and down behind it, like an arrow; the arrow breaks into thin streaks that fly on and
fade to specks), drawing by drawing: 8 drawings every 1/30 s (40.0667 s on), every drawing of the original, read
by eye off the grid and written by hand (P outlines for the arrow and feathers, thin ellipses and tapered strokes
for the streaks). White-hot core list in front of a cyan rim list (the core widened); cyan halo = GLOW.
--box 20,150,300,300. Sim px."""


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


def K(x, y, r=0.6):
    return D(x, y, r, r)


TIMES = [round(40.0667 + k / 30.0, 4) for k in range(8)]

DRAWINGS_core = [
    # 0 a flash with a short spike to the right
    [P([(57, 214), (60, 219), (70, 220), (88, 222), (70, 225), (67, 232), (69, 244), (60, 240), (52, 237), (55, 230),
        (51, 222)])],
    # 1 the arrow: two spikes forward, feathers up and down
    [P([(97, 187), (88, 200), (88, 209), (118, 214), (143, 215), (118, 220), (88, 225), (122, 226), (88, 232),
        (83, 240), (97, 256), (78, 250), (66, 242), (58, 232), (54, 218), (63, 203), (78, 197)])],
    # 2 a long spike, wings fanned out
    [P([(66, 207), (80, 186), (95, 171), (125, 165), (105, 186), (88, 203), (75, 210)]),
     P([(70, 213), (145, 211), (212, 212), (145, 217), (80, 219), (62, 222)]),
     D(122, 227, 12, 2),
     P([(65, 226), (90, 238), (118, 266), (95, 260), (90, 271), (78, 260), (68, 246), (60, 228)])],
    # 3 the arrow breaks into streaks
    [P([(81, 180), (84, 192), (72, 196)]),
     P([(108, 153), (111, 167), (101, 183), (104, 165)]),
     P([(145, 152), (130, 170), (118, 182), (94, 198), (115, 178), (130, 162)]),
     P([(78, 215), (88, 217), (80, 221)]), P([(72, 224), (78, 226), (73, 227)]),
     S([(98, 213), (120, 214), (143, 215)], [0.4, 1.6, 0.4]),
     S([(158, 214), (200, 212), (248, 210)], [0.4, 2.5, 0.3]),
     D(127, 226.5, 4, 1.2),
     P([(88, 233), (110, 246), (138, 273), (110, 262), (95, 250)]),
     P([(74, 245), (83, 253), (76, 251)]),
     S([(78, 259), (90, 267), (103, 276)], [0.4, 2.0, 0.4])],
    # 4 thin streaks fly on
    [S([(82, 177), (78, 186)], [2.0, 0.8]),
     S([(128, 177), (118, 183), (107, 189)], [0.5, 2.0, 0.5]),
     S([(145, 152), (134, 159)], [1.0, 2.0]),
     D(84, 215, 4, 2, -20), D(78, 227, 2.5, 1.5), D(117, 213, 6, 1.8), D(136, 226.5, 2.5, 1),
     D(194, 211.5, 8, 1.5), D(250, 210, 20, 2.2, -1),
     D(110, 241, 5, 1.5, 15), D(81, 251.5, 2, 1.5),
     S([(107, 252), (121, 258), (135, 264)], [0.4, 3.0, 0.4]),
     S([(102, 260), (117, 262), (132, 264)], [0.4, 1.5, 0.4]),
     S([(117, 269), (134, 274), (150, 279)], [0.5, 3.5, 0.4]),
     S([(99, 274), (106, 278)], [0.5, 1.5])],
    # 5 shorter
    [S([(82, 176), (83, 181)], [1.2, 0.6]),
     S([(129, 176), (123, 180)], [1.5, 0.6]),
     K(88, 215, 0.8), D(122, 213, 3, 1), K(82, 228, 0.5), K(139, 226, 0.5),
     D(200, 211.5, 3, 1), D(252, 210.5, 6, 1.2), D(272, 210, 4, 1),
     D(115, 242, 2, 1), K(83, 254, 0.6), D(111, 261, 3, 1.2),
     S([(123, 262), (130, 264), (138, 265)], [0.4, 1.8, 0.4]),
     D(105, 278, 3, 1.5, 30),
     S([(140, 275), (146, 276), (152, 278)], [0.4, 1.8, 0.4])],
    # 6 specks
    [K(82, 177.5, 0.5), K(131, 175, 0.5), K(89, 215.5, 0.4), K(126.5, 213.5, 0.5), K(81.5, 229, 0.4), K(204, 211, 0.6),
     D(255, 210.5, 4, 1), D(276.5, 209.5, 3, 0.8), K(117.5, 243, 0.5), K(84, 254.5, 0.4), K(115, 261.5, 0.5),
     D(137.5, 265.5, 4, 1), K(108.5, 279.5, 0.5), D(152.5, 279, 3, 1)],
    # 7 last specks
    [K(258, 210.5, 0.5), K(279, 209.5, 0.5), K(116.5, 262, 0.4), K(142, 266, 0.5), K(155.5, 279.5, 0.4)],
]


def _rim(items, by=1.6):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "d":
            k = 1.0 if it[3] > 2 else 0.5
            out.append(("d", it[1], it[2], it[3] + by * k, it[4] + by * k, it[5]))
        elif it[0] == "p":
            out.append(it)
            ring = list(it[1]) + [it[1][0]]
            out.append(("s", ring, [by] * len(ring)))
    return out


DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#22d6f2", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14c8ff", 12, 0.6)
