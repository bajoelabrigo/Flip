"""1908013 E06 (Electricidad: chispazo al suelo -- a flat flash hits the ground: a long thin horizontal spike with
small spikes on top and a dark dome in its middle, grows into a fan of spikes, bursts, and its shards fly out
left, right and up as thin slivers that shrink and go out), drawing by drawing: 8 drawings every 1/30 s
(37.1333 s on), every drawing of the original, read by eye off the grid and written by hand (P outlines for the
flash, tapered strokes for the slivers). White-hot core list in front of a cyan rim list (the core widened); cyan
halo = GLOW. --box 0,160,330,265. Sim px."""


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


TIMES = [round(37.1333 + k / 30.0, 4) for k in range(8)]

DRAWINGS_core = [
    # 0 a long flat spike with little spikes on top and a dark dome
    [P([(113, 245), (137, 241), (135, 233), (147, 238), (154, 236), (157, 240), (176, 238), (188, 237), (177, 242),
        (212, 245), (177, 247), (147, 247)]),
     HD(161, 247, 7, 5)],
    # 1 nearly the same, the right spike lower
    [P([(113, 245), (137, 241), (135, 233), (147, 238), (155, 237), (158, 240), (185, 238), (178, 242), (212, 245),
        (177, 247), (147, 247)]),
     HD(162, 247, 7, 5)],
    # 2 a fan of spikes, wider
    [P([(93, 245), (130, 239), (115, 222), (137, 232), (151, 222), (153, 230), (180, 232), (192, 226), (186, 234),
        (213, 228), (195, 238), (229, 245), (180, 246), (130, 247)]),
     HD(160, 248, 12, 8)],
    # 3 it bursts: big spikes up-left, up and right, a long one to the left
    [P([(74, 246), (127, 240), (118, 249)]),
     P([(91, 205), (103, 206), (136, 223), (127, 235), (118, 228)]),
     P([(143, 200), (154, 218), (146, 220)]),
     P([(134, 242), (150, 232), (177, 229), (185, 237), (165, 236), (150, 238)]),
     P([(173, 221), (210, 214), (200, 221), (239, 216), (214, 233), (250, 246), (196, 244), (189, 233)])],
    # 4 the shards fly apart
    [S([(70, 193), (88, 204), (105, 215)], [0.4, 2.5, 2.8]),
     P([(52, 248), (98, 243), (95, 247), (93, 250)]),
     S([(116, 210), (122, 216), (128, 221)], [0.4, 1.8, 2.0]),
     S([(140, 191), (143, 200), (146, 208)], [0.3, 1.5, 2.5]),
     S([(108, 231), (119, 233)], [0.4, 1.5]),
     S([(130, 242), (136, 243)], [0.4, 1.5]),
     S([(141, 231), (144, 235)], [0.4, 1.2]),
     S([(150, 225), (151, 230)], [0.4, 1.8]),
     S([(174, 231), (180, 230)], [1.2, 0.4]),
     S([(181, 217), (186, 214)], [1.5, 0.4]),
     S([(182, 236), (187, 239)], [0.4, 1.2]), S([(184, 243), (189, 243)], [0.4, 1.2]),
     S([(196, 221), (208, 214), (220, 207)], [2.5, 1.5, 0.3]),
     S([(218, 225), (238, 216), (257, 206)], [3.0, 1.6, 0.3]),
     P([(220, 243), (226, 239), (268, 246), (222, 246)])],
    # 5 four slivers left, far apart
    [S([(61, 190), (69, 194), (77, 199)], [0.4, 1.8, 2.4]),
     S([(45, 248), (54, 248), (63, 248)], [0.4, 1.6, 2.2]),
     S([(210, 206), (217, 203), (224, 200)], [2.0, 1.2, 0.3]),
     S([(245, 206), (254, 202), (263, 197)], [2.0, 1.2, 0.3]),
     S([(249, 247), (264, 248), (278, 249)], [2.2, 1.2, 0.3])],
    # 6 the same slivers, a hair further out
    [S([(61, 191), (69, 195), (77, 199)], [0.4, 1.8, 2.4]),
     S([(45, 248), (54, 248), (63, 248)], [0.4, 1.6, 2.2]),
     S([(211, 208), (217, 204), (224, 201)], [2.0, 1.2, 0.3]),
     S([(246, 208), (254, 203), (263, 199)], [2.0, 1.2, 0.3]),
     S([(249, 246), (264, 247), (278, 249)], [2.2, 1.2, 0.3])],
    # 7 last small slivers
    [S([(59, 191), (65, 194)], [0.4, 1.4]),
     S([(41, 249), (49, 249)], [0.4, 1.4]),
     S([(260, 203), (266, 200)], [1.4, 0.3]),
     S([(273, 249), (283, 250)], [1.4, 0.3])],
]


def _rim(items, by=1.6):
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


# cyan rim = the core widened (back); the dome stays cyan
DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#22d6f2", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14c8ff", 12, 0.6)
