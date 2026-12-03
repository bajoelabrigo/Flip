"""57009305 E01 (Redes: Instagram con burbujas, píldora; three-pane split screen, LEFT pane), drawing by drawing, read
by eye off the grid and written by hand. Sim px. --box 20,200,200,340. 30 fps, a new drawing every frame; video
4.80-8.63 s (frames 144-258, empty from 259).
STATUS: done -- 44 entries: the entrance 144-156 on ones/twos, 158-169 every 2-3 frames (the slow swell held), the
burst 170-179 (176/178 held), the circle hold 181-203 (one drawing), the burst into the pill 204-212 (211 held), the
pill hold 214-239 (one drawing), the exit 240-256 every 2-3 frames, empty from 259.
Read at 2-3x grid crops; checked with the red outline on the reference (c1-c3); accepted at about +-5 px.
What happens: a small cornflower dome on the desk (144, ~(103,317)) swells into a wide mound (169: x 38-163,
top 256, base 330) whose inside turns pale periwinkle with a cornflower rim and base; at 170 it goes clear round the
hand, 171-173 it boils into a cornflower ball full of clear bubbles, 174-179 that ball shrinks into the cornflower
CIRCLE with the Instagram glyph (hold: centre (102.5,288) r 38; glyph square 83-122.5 x 266.5-305). 204 it squashes,
205-207 bursts sideways into a bubbly blob, 208-212 the pale periwinkle PILL comes out of it (overshoots to y 262-305,
x 38-178) with bubbles, hold x 40-166.5, y 270-298 (radius 8). Exit: 240-246 a pale see-through wave rises from below
over the pill (pill gone under it at 244), 248-250 it hangs as a wavy sheet y ~240-300, 253 strands, 256 the last
strand and specks; gone at 259.
Corrections to the LIST: the circle is bigger than listed (r ~38 sim = 114 px 1080p, centre (307,864)) and the pill
starts at x ~40 sim (120 px), not 147; the circle forms at 174 (5.80), not 5.87.
Lists (back to front): DRAWINGS (#b3c5fb, pale periwinkle: the mound's body and the pill), DRAWINGS_blue (#7e9ff7,
cornflower: the small dome, the mound's rim and base, the ball and the Instagram circle with the glyph as a HOLE for
the Flip logo), DRAWINGS_white (#ffffff, clear bubbles as white rings), DRAWINGS_pale (#c6d9fb, OPACITY 0.75, the
see-through exit wave).
Text (TITLES, front): «@account» white bold rounded sans, x 64-141, ascender top 275, baseline 290 (ascender ~12.7 at
3x), centre (102.5,283), from 208 (6.93 s, pops in with the pill inside the bubbles) to 243 (8.1 s, covered by the wave).
Inner streaks (second pass): DRAWINGS_vein (#7e9ff7, the cornflower bands along the mound's inside left and
bottom, its inner curve and the slit at 169, 148-169) and DRAWINGS_vlight (#c9d6fc, the pale streak, 154-158).
Not captured: the lighter blotches of the mound's top, the clear look of the mound round the
hand beyond one hole (170-171), the white glints and small blue drops of the bursts, bubbles under ~3 px, the drifting
bubbles of the holds (181-184, 214-220: skipped), the darker blue edges and white rims of the exit wave, its holes
where the footage shows through (246-250) and the faint left part of the sheet at 250.
"""
import math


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


def DOME(x0, x1, yt, yb, xp, hole=False):
    """A mound sitting on a flat-ish base: left and right foot x0/x1, top yt at x xp, base yb (all read off the grid);
    the shoulders are a squarish ellipse, the base corners rounded."""
    pts = []
    h = yb - yt
    for k in range(13):                      # left foot up over the top to the right foot
        a = math.pi * (1 - k / 12)
        c, s = math.cos(a), math.sin(a)
        ex = abs(c) ** 0.8 * (1 if c >= 0 else -1)
        ey = abs(s) ** 0.8
        cx = xp + ex * ((x1 - xp) if c >= 0 else (xp - x0))
        pts.append((cx, yb - h * 0.12 - ey * h * 0.88))
    pts += [(x1 - h * 0.12, yb), ((x0 + x1) / 2, yb + 0.5), (x0 + h * 0.12, yb)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def RING(cx, cy, r, hw=0.7):
    """A clear bubble: its white rim."""
    n = max(8, int(r * 2))
    return S([(cx + r * math.cos(2 * math.pi * k / n), cy + r * math.sin(2 * math.pi * k / n)) for k in range(n + 1)],
             [hw] * (n + 1))


def RR(x0, y0, x1, y1, r):
    """A rounded bar: corners read off the grid, arcs of radius r."""
    pts = []
    for cx, cy, a0 in ((x1 - r, y0 + r, -90), (x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180)):
        pts += [(cx + r * math.cos(math.radians(a0 + k * 30)), cy + r * math.sin(math.radians(a0 + k * 30))) for k in range(4)]
    out = []
    for i in range(len(pts)):
        (ax, ay), (bx, by) = pts[i], pts[(i + 1) % len(pts)]
        n = int(math.hypot(bx - ax, by - ay) / max(1.0, r * 0.5))
        out += [(ax + (bx - ax) * j / (n + 1), ay + (by - ay) * j / (n + 1)) for j in range(n + 1)]
    return P([(round(x, 1), round(y, 1)) for x, y in out])


def GLYPH(cx, cy, s=1.0):
    """The Instagram glyph as holes (the Flip logo goes there): rounded-square rim, ring and dot, as read on the hold
    (square 83-122.5 x 266.5-305, rim 6 px; ring r 8 hw 2.7; dot r 2.5 at +10,-14), scaled by s about (cx, cy)."""
    h, r = 16.7 * s, 8 * s
    sq = []
    for qx, qy, a0 in ((cx + h - r, cy - h + r, -90), (cx + h - r, cy + h - r, 0), (cx - h + r, cy + h - r, 90),
                       (cx - h + r, cy - h + r, 180)):
        sq += [(qx + r * math.cos(math.radians(a0 + k * 30)), qy + r * math.sin(math.radians(a0 + k * 30))) for k in range(4)]
    sq.append(sq[0])
    rg = [(cx + 8 * s * math.cos(2 * math.pi * k / 16), cy - 1.5 * s + 8 * s * math.sin(2 * math.pi * k / 16)) for k in range(17)]
    return [HS(sq, [3 * s] * len(sq)), HS(rg, [2.7 * s] * len(rg)), HD(cx + 10 * s, cy - 14 * s, 2.5 * s, 2.5 * s)]


def CIRCLE(cx, cy, r, gx=None, gy=None, s=1.0):
    """The cornflower Instagram circle with the glyph as a hole."""
    return [D(cx, cy, r, r)] + GLYPH(gx if gx is not None else cx, gy if gy is not None else cy - 1, s)


def RINGS(*c):
    return [RING(x, y, r, 0.6 if r < 6 else 0.8) for x, y, r in c]


def WAVE(top):
    """The pale exit wave: its top edge read left to right, its bottom at y 316."""
    return P(top + [(top[-1][0], 316), (top[0][0], 316)])


def _dome2(x0, x1, yt, yb, xp, inset):
    """Body dome plus its dark rim: (body, dark) where dark = the whole dome minus an inner dome (inset l, r, t, b)."""
    l, r, t, b = inset
    return [DOME(x0, x1, yt, yb, xp)], [DOME(x0, x1, yt, yb, xp), DOME(x0 + l, x1 - r, yt + t, yb - b, xp, hole=True)]


# (frame, body, blue, white) -- body = pale periwinkle (dome, pill), blue = cornflower (dark rim of the dome, the
# Instagram circle with its glyph as a hole), white = bubble rims and foam.
_E = [
    # 144 a small cornflower dome on the desk
    (144, [], [DOME(97, 110, 314, 320, 103)], []),
    (145, [], [DOME(95, 115, 312, 320, 105)], []),
    (146, [], [DOME(92, 118, 310, 320, 105)], []),
    (147, [], [DOME(87, 120, 306, 322, 104)], []),
    (148, [], [DOME(85, 124, 304, 323, 105)], []),
    (149, [], [DOME(82, 130, 296, 325, 106)], []),
    # 150 it swells; the inside goes pale, the rim stays cornflower
    (150, *_dome2(77, 130, 287, 322, 104, (8, 7, 3, 7)), []),
    (151, *_dome2(68, 137, 282, 322, 103, (8, 7, 3, 7)), []),
    (152, *_dome2(70, 140, 275, 325, 104, (8, 7, 3, 7)), []),
    (153, *_dome2(65, 142, 270, 327, 103, (8, 7, 3, 7)), []),
    (154, *_dome2(62, 145, 266, 328, 104, (7, 6, 3, 7)), []),
    (156, *_dome2(60, 147, 261, 327, 104, (6, 5, 3, 7)), []),
    # 158 a wide pale mound; cornflower only along its base
    (158, *_dome2(60, 150, 262, 330, 100, (3, 3, 2, 7)), []),
    (160, *_dome2(53, 151, 265, 330, 100, (3, 3, 2, 7)), []),
    (163, *_dome2(50, 155, 262, 329, 102, (3, 3, 2, 7)), []),
    (166, *_dome2(45, 161, 260, 330, 103, (3, 3, 2, 7)), []),
    (169, *_dome2(38, 163, 256, 330, 100, (3, 3, 2, 7)), []),
    # 170 the mound goes clear round the hand, a cornflower pool at its bottom
    (170, [DOME(45, 166, 262, 330, 100), HD(114, 278, 12, 14)], [D(95, 308, 33, 10)], []),
    # 171 bubbles boil up inside it, a cornflower core
    (171, [DOME(55, 166, 258, 330, 110)], [P([(82, 268), (100, 261), (122, 262), (140, 270), (148, 290), (140, 312),
          (115, 318), (90, 316), (80, 300), (78, 282)])],
     RINGS((105, 282, 10), (85, 284, 6), (117, 270, 5), (76, 313, 3), (88, 315, 3))),
    # 172 a ball of cornflower full of clear bubbles
    (172, [], [D(108, 284, 52, 42)],
     RINGS((130, 263, 14), (82, 257, 12), (100, 255, 9), (106, 287, 12), (76, 291, 10), (136, 291, 9), (86, 313, 6),
           (124, 315, 6), (79, 314, 4))),
    (173, [], [D(108, 287, 50, 42)],
     RINGS((101, 255, 11), (137, 265, 10), (65, 259, 7), (103, 287, 12), (71, 287, 7), (137, 287, 7))),
    # 174 the circle with the glyph, still big, bubbles on it
    (174, [], CIRCLE(108, 284, 50, 103, 288, 1.25),
     RINGS((82, 254, 9), (110, 252, 7), (138, 256, 9), (66, 296, 7), (152, 290, 6), (120, 306, 4))),
    (175, [], CIRCLE(106, 284, 48, 103, 287, 1.2),
     RINGS((104, 256, 8), (141, 258, 9), (69, 282, 6), (153, 296, 6), (69, 300, 5))),
    (177, [], CIRCLE(103, 286, 42, 103, 287, 1.08),
     RINGS((80, 247, 7), (108, 245, 6), (150, 257, 8), (58, 287, 6), (164, 295, 6), (130, 303, 6), (86, 325, 5))),
    (179, [], CIRCLE(103, 287, 39, 102.5, 286, 1.0),
     RINGS((85, 245, 5), (117, 243, 5), (155, 259, 7), (56, 281, 5), (137, 301, 5), (79, 325, 5), (121, 323, 4))),
    # 181-203 hold: the circle (102.5, 288) r 38, glyph centre (102.7, 286)
    (181, [], CIRCLE(102.5, 288, 38, 102.7, 286, 1.0), []),
    # 204 the circle squashes and wobbles
    (204, [], [P([(102, 247), (127, 255), (140, 275), (142, 295), (132, 315), (115, 325), (90, 326), (70, 315),
                  (62, 295), (65, 270), (80, 252)])] + GLYPH(101, 286, 0.95), []),
    # 205 it bursts sideways into bubbles
    (205, [], [P([(60, 248), (85, 244), (110, 246), (130, 243), (146, 252), (148, 270), (142, 290), (147, 305),
                  (135, 318), (110, 320), (85, 322), (62, 316), (50, 300), (54, 280), (48, 262)])],
     RINGS((103, 285, 9), (88, 270, 6), (113, 267, 5), (96, 305, 5), (63, 280, 5))),
    (206, [], [P([(45, 242), (70, 240), (100, 245), (125, 240), (150, 245), (160, 258), (152, 275), (158, 292),
                  (148, 310), (125, 318), (100, 320), (75, 320), (52, 312), (42, 295), (46, 275), (40, 258)])],
     RINGS((75, 251, 9), (95, 281, 10), (115, 276, 8), (60, 298, 7), (87, 308, 7), (50, 268, 7), (142, 271, 5))),
    (207, [], [P([(45, 243), (75, 240), (105, 242), (130, 240), (155, 246), (165, 262), (158, 280), (165, 298),
                  (150, 312), (125, 315), (100, 318), (75, 316), (50, 310), (42, 292), (45, 270)])],
     RINGS((63, 251, 7), (88, 283, 9), (118, 278, 8), (53, 298, 7), (148, 293, 7), (123, 253, 6))),
    # 208 the pale pill comes out of the bubbles; «@account» pops in
    (208, [RR(38, 262, 172, 305, 9)], [],
     RINGS((140, 270, 10), (102, 277, 8), (67, 252, 6), (147, 304, 8), (95, 300, 7), (120, 252, 6), (50, 270, 6))),
    (209, [RR(39, 262, 178, 305, 9)], [],
     RINGS((138, 274, 10), (106, 262, 7), (53, 262, 5), (148, 304, 7), (81, 307, 6), (158, 250, 6))),
    (210, [RR(40, 261, 172, 302, 9)], [],
     RINGS((100, 262, 8), (137, 257, 7), (157, 277, 10), (147, 305, 8), (80, 315, 5), (52, 260, 5))),
    (212, [RR(40, 265, 168, 300, 8)], [],
     RINGS((81, 260, 5), (121, 297, 8), (138, 260, 5), (158, 290, 5), (48, 260, 4))),
    # 214-239 hold: the pill x 40-166.5, y 270-298
    (214, [RR(40, 270, 166.5, 298, 8)], [], []),
    # 240 a pale see-through wave rises over the pill's bottom edge (DRAWINGS_pale)
    (240, [RR(40, 270, 166.5, 298, 8)], [], []),
    (242, [RR(40, 270, 166.5, 298, 8)], [], []),
    (244, [], [], []),
    (246, [], [], []),
    (248, [], [], []),
    (250, [], [], []),
    (253, [], [], []),
    (256, [], [], []),
    (259, [], [], []),
]

FRAMES = [e[0] for e in _E]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [e[1] for e in _E]
DRAWINGS_blue = [e[2] for e in _E]
DRAWINGS_white = [e[3] for e in _E]
# the pale see-through exit wave, over the pill
_PALE = {
    240: [WAVE([(30, 300), (40, 292), (52, 288), (62, 293), (80, 294), (100, 295), (120, 293), (140, 291), (160, 287),
                (170, 285), (180, 290), (190, 296)])],
    242: [WAVE([(30, 287), (40, 280), (50, 275), (60, 279), (70, 280), (80, 277), (90, 275), (103, 278), (115, 277),
                (130, 273), (145, 270), (155, 272), (165, 275), (175, 282), (185, 288), (190, 292)])],
    244: [WAVE([(30, 256), (38, 250), (50, 243), (60, 241), (68, 245), (78, 249), (90, 253), (100, 250), (110, 248),
                (122, 246), (132, 247), (142, 250), (150, 253), (158, 260), (164, 268), (172, 274), (180, 278),
                (190, 284)])],
    246: [WAVE([(30, 265), (36, 262), (46, 253), (58, 248), (70, 244), (83, 243), (93, 250), (103, 258), (110, 252),
                (118, 248), (128, 250), (138, 253), (148, 255), (158, 258), (168, 262), (178, 268), (190, 276)])],
    248: [P([(30, 255), (50, 247), (70, 250), (85, 245), (105, 240), (120, 247), (135, 255), (150, 245), (165, 247),
             (180, 250), (189, 257), (190, 300), (150, 298), (110, 296), (70, 298), (30, 300)])],
    250: [P([(60, 262), (80, 256), (100, 255), (120, 250), (140, 246), (160, 243), (175, 240), (185, 245), (190, 252),
             (190, 300), (160, 302), (120, 300), (90, 298), (60, 300)])],
    253: [S([(45, 243), (49, 258), (46, 275), (50, 293)], [3, 6, 6, 3]),
          S([(115, 238), (119, 260), (120, 283), (117, 303)], [2, 4, 4, 2]),
          S([(170, 238), (174, 252), (177, 268)], [2, 4, 1.5]), S([(145, 268), (150, 283)], [3, 1.5])],
    256: [S([(173, 233), (178, 250), (181, 268)], [1, 2, 1]), D(118, 293, 2, 2), D(88, 303, 1.5, 1.5)],
}
DRAWINGS_pale = [_PALE.get(e[0], []) for e in _E]
# ---- the inner streaks (vetas) of the mound, drawing by drawing (148-169): the cornflower bands along its inside
#      left and bottom and the inner curve and slit, and the pale streak between them ----
_VEIN = {
    148: [S([(90, 318), (100, 316), (112, 316), (122, 318)], [1.5, 2.5, 2.5, 1.5])],
    149: [S([(88, 316), (100, 318), (115, 318), (126, 315)], [2, 3, 3, 2])],
    150: [S([(84, 310), (95, 312), (108, 313), (120, 311), (126, 307)], [2, 3.5, 4, 3.5, 2])],
    151: [S([(76, 300), (82, 310), (95, 316), (110, 317), (125, 315), (133, 310)], [2, 3, 3.5, 3.5, 3, 2])],
    152: [S([(72, 300), (78, 310), (90, 316), (105, 318), (120, 318)], [2, 3, 3.5, 3, 2])],
    153: [S([(70, 280), (68, 298), (72, 312), (82, 320)], [1.5, 3, 3, 2]),
          S([(85, 322), (100, 322), (120, 322), (135, 320)], [2, 3, 3, 2])],
    154: [S([(70, 285), (68, 300), (72, 315), (82, 322)], [1.5, 3, 3, 2]),
          S([(85, 320), (100, 318), (115, 318), (130, 320), (140, 318)], [2, 3, 3, 3, 2])],
    156: [S([(66, 282), (63, 298), (66, 312), (75, 322)], [1.5, 3, 3, 2]),
          S([(75, 322), (95, 321), (115, 322), (135, 321), (145, 318)], [2, 3, 3, 3, 2])],
    158: [S([(68, 318), (85, 323), (105, 324), (125, 324), (145, 320)], [2, 3, 3, 3, 2]),
          S([(64, 285), (62, 300), (66, 314)], [1, 2, 1.5])],
    160: [S([(58, 292), (56, 305), (60, 318)], [1.5, 2.5, 1.5]),
          S([(62, 318), (80, 322), (105, 323), (130, 322), (148, 318)], [1.5, 2.5, 2.5, 2.5, 1.5]),
          S([(62, 293), (80, 302), (100, 307), (125, 306), (145, 300)], [0.8, 1.5, 1.5, 1.5, 0.8])],
    163: [S([(52, 315), (75, 322), (105, 324), (130, 323), (150, 318)], [1, 2.5, 2.5, 2.5, 1]),
          S([(55, 282), (53, 298), (56, 312)], [1, 2, 1]), S([(55, 300), (70, 310), (85, 316), (100, 318)], [0.8, 1.5, 1.5, 0.8])],
    166: [S([(45, 315), (70, 320), (100, 322), (130, 321), (155, 316)], [1, 2, 2.5, 2, 1]),
          S([(50, 290), (48, 305), (50, 315)], [1, 1.5, 1])],
    169: [D(98, 297, 18, 3.5, -5), S([(72, 258), (85, 262), (100, 265), (115, 270)], [1, 3, 3, 1]),
          S([(45, 318), (70, 324), (100, 326), (130, 326), (160, 320)], [1, 2, 2.5, 2, 1])],
}
_VLIGHT = {
    154: [S([(92, 312), (110, 310), (130, 311)], [1, 2, 1])],
    156: [S([(90, 313), (110, 312), (130, 314)], [1, 2, 1])],
    158: [S([(80, 314), (100, 312), (120, 312), (140, 314)], [1, 2, 2, 1])],
}
DRAWINGS_vein = [_VEIN.get(e[0], []) for e in _E]
DRAWINGS_vlight = [_VLIGHT.get(e[0], []) for e in _E]
ORDER = ["DRAWINGS", "DRAWINGS_blue", "DRAWINGS_vein", "DRAWINGS_vlight", "DRAWINGS_white", "DRAWINGS_pale"]   # back to front
COLOURS = {"DRAWINGS": "#b3c5fb", "DRAWINGS_blue": "#7e9ff7", "DRAWINGS_white": "#ffffff",
           "DRAWINGS_vein": "#7e9ff7", "DRAWINGS_vlight": "#c9d6fc", "DRAWINGS_pale": "#c6d9fb"}
OPACITY_pale = 0.75
STYLE = "flat"
TITLES = [
    {"text": "@tucuenta", "cx": 102.5, "cy": 283, "size_px": 17.5, "colour": "#ffffff", "t_in": 6.933, "t_out": 8.1,
     "front": True},
]

# The «Tu logo» slot over the Instagram glyph hole in the circle phase (before it squashes into the pill) (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 102.5, "cy": 286, "size": 41, "t_in": 5.9667, "t_out": 6.8}]
