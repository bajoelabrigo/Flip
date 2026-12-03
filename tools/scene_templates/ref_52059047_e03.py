"""52059047 E03 (Tercio inferior: barra fucsia, «NEVER / STOP», centre pane of the split screen, bottom), drawing by
drawing, read by eye off the grid and written by hand. Sim px. --box 213,200,427,360. 25 fps, video 10.20-14.56 s.
STATUS: done -- 40 entries: the entry 255-279 on ones, 280-287 held two frames each (the drops dying out), the hold
288-354 (one drawing), the exit 355-363 on ones, empty from 364. Read at 2.5-3x grid crops; every drawing checked
with the red outline on the reference (cl.sh); accepted at about +-4 px.
What happens: a small slanted fuchsia drop at the top left of the area (255) grows into a horn (256-257) whose foot
sweeps right into a slab with the horn standing at its left (258); the slab squares into a bar (259) that shoots right
(260-264, x 262-418) with a round bite out of its left end, drops flying in the bite and left of it, a purple rim round
the bite and along its bottom; the bar then slides back left, closes the bite and shrinks (265-269) to x 248-368; a white
splash streaks across it (266-274) and breaks into white drops over and round the bar (275-287) while the bar settles
at 266-373 x 270-305, radius 7. Exit: it swells to 256-379 x 269-310 (355-357), tilts clockwise and shrinks (358-362)
to a speck at 314,288 (363).
Lists, back to front: DRAWINGS_purple (#8f4ef0, the purple rim of the entry, 258-266), DRAWINGS_pink (#f05cf0, the
bar), DRAWINGS (#ffffff, the white splash and drops). RR() is a rounded bar from its corners and radius; RQ() a tilted
one from its four corners as read.
Text (TITLES, front): NEVER (white, x 299-342, caps y 273-283, cap height about 10 px) over STOP (white, x 295-346,
caps y 286-301, cap height about 15 px), read at 3x on 320. The letters write on one by one inside the liquid (NEVER
about 266-276, STOP about 269-280): t_in about halfway; they shrink and tilt out with the bar (361).
Not captured: the gloss sweeps across the bar during the hold (around 294 and 320) -- drawn flat; the bar's thin
purple drop shadow at the bottom during the hold and the exit (about 2 px); the white splash at 266-274 simplified to
a stroke and a few balls; drops under ~1.5 px; the letters tilting with the bar in the exit; footage never drawn.
Gloss (2026-12-01): DRAWINGS_gloss, a see-through pale list in front of the bar (OPACITY_gloss), bands of the bar
shape read off the grid frame by frame (hold frames put in by _gloss): three pale pink sweeps in the hold (290-296,
319-324, 339-347). Their soft edges are drawn hard.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («NEVER / STOP») is not copied: the titles say
«NUNCA / PARES» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


FRAMES = [255, 256, 257, 258, 259, 260, 261, 262, 263, 264, 265, 266, 267, 268, 269, 270, 271, 272, 273, 274, 275, 276, 277, 278, 279, 280, 282, 284, 286, 288, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364]
TIMES = [round(f / 25.0, 4) for f in FRAMES]

DRAWINGS_purple = [
    # 0  (255)
    [],
    # 1  (256)
    [],
    # 2  (257)
    [],
    # 3  (258) the purple fringe under the slab
    [P([(256, 243), (259, 254), (262, 266), (272, 270), (300, 276), (324, 278), (352, 282), (368, 288), (371, 291),
        (360, 298), (340, 302), (320, 304), (292, 306), (272, 306), (258, 300), (248, 290), (244, 274), (246, 258),
        (250, 248), (254, 243)])],
    # 4  (259)
    [P([(260, 273), (264, 270), (300, 270), (340, 271), (384, 268), (392, 273), (396, 287), (392, 297), (352, 303),
        (300, 306), (268, 305), (262, 299), (260, 295), (262, 287), (262, 281)])],
    # 5  (260) the bar with a bite at its left, purple rim round the bite
    [P([(268, 270), (300, 268), (340, 267), (380, 266), (406, 267), (410, 274), (411, 290), (406, 300), (360, 303),
        (320, 305), (288, 306), (274, 305), (272, 304), (280, 302), (286, 298), (289, 291), (289, 284), (285, 277),
        (277, 272)])],
    # 6  (261)
    [P([(266, 270), (300, 268), (360, 264), (408, 262), (416, 274), (418, 290), (412, 298), (360, 307), (320, 308),
        (288, 306), (280, 303), (284, 304), (296, 302), (306, 298), (310, 290), (308, 282), (296, 274), (276, 272)])],
    # 7  (262)
    [P([(266, 269), (300, 266), (360, 263), (408, 262), (416, 271), (419, 287), (416, 301), (360, 307), (320, 309),
        (288, 308), (276, 307), (296, 307), (310, 303), (316, 293), (312, 283), (300, 273), (280, 269)])],
    # 8  (263)
    [P([(266, 268), (300, 265), (360, 262), (408, 261), (416, 271), (418, 287), (414, 299), (360, 307), (320, 309),
        (292, 309), (278, 307), (300, 308), (312, 303), (318, 295), (316, 285), (304, 275), (284, 269)])],
    # 9  (264)
    [P([(262, 269), (300, 265), (360, 262), (408, 261), (416, 272), (418, 288), (414, 300), (360, 308), (320, 310),
        (292, 308), (280, 307), (304, 308), (316, 304), (320, 296), (318, 286), (308, 276), (288, 270)])],
    # 10  (265) the bar slides left, the bite rounds off; dented at its right end
    [P([(248, 267), (280, 266), (340, 264), (398, 262), (396, 270), (394, 280), (402, 292), (404, 302), (360, 308),
        (320, 309), (268, 308), (264, 306), (266, 302), (270, 294), (272, 286), (268, 278), (258, 273)])],
    # 11  (266) the bar slides on left and closes: a squarish slab, its right end dented
    [P([(236, 274), (244, 270), (260, 270), (300, 267), (340, 264), (372, 262), (374, 264), (371, 278), (374, 294),
        (372, 304), (340, 306), (300, 308), (260, 310), (242, 308), (236, 302), (233, 294), (233, 282)])],
    # 12  (267) a rounded bar (x 240-363); a white splash starts inside it
    [P([(242, 265), (260, 264), (300, 264), (340, 265), (360, 265), (362, 267), (363, 283), (362, 303), (358, 307),
        (320, 308), (260, 309), (244, 307), (240, 300), (240, 287), (240, 271)])],
    # 13  (268)
    [],
    # 14  (269)
    [],
    # 15  (270)
    [],
    # 16  (271)
    [],
    # 17  (272)
    [],
    # 18  (273)
    [],
    # 19  (274)
    [],
    # 20  (275)
    [],
    # 21  (276)
    [],
    # 22  (277)
    [],
    # 23  (278)
    [],
    # 24  (279)
    [],
    # 25  (280)
    [],
    # 26  (282)
    [],
    # 27  (284)
    [],
    # 28  (286)
    [],
    # 29  (288)
    [],
    # 30  (355)
    [],
    # 31  (356)
    [],
    # 32  (357)
    [],
    # 33  (358)
    [],
    # 34  (359)
    [],
    # 35  (360)
    [],
    # 36  (361)
    [],
    # 37  (362)
    [],
    # 38  (363)
    [],
    # 39  (364)
    [],
] # end DRAWINGS_purple

DRAWINGS_pink = [
    # 0  (255) a small slanted drop
    [P([(263, 244), (266, 240), (271, 237), (275, 237), (274, 240), (269, 243), (264, 246)])],
    # 1  (256) a horn: tip at the top right, curving down to the left
    [P([(273, 237), (265, 239), (257, 244), (253, 250), (250, 259), (251, 266), (255, 270), (260, 271), (262, 264),
        (262, 256), (265, 248), (270, 242)])],
    # 2  (257) the horn grows, its foot sweeping right
    [P([(262, 238), (264, 240), (263, 250), (265, 262), (270, 274), (276, 283), (280, 288), (290, 290), (294, 294),
        (280, 301), (260, 298), (250, 294), (245, 286), (244, 270), (246, 258), (252, 246)])],
    # 3  (258) a slab lying right with the horn standing up at its left
    [P([(256, 243), (259, 254), (262, 266), (272, 270), (300, 276), (324, 278), (352, 282), (368, 288), (371, 291),
        (360, 296), (340, 300), (320, 302), (292, 304), (272, 304), (260, 298), (250, 289), (247, 274), (248, 258),
        (251, 248), (254, 243)])],
    # 4  (259) the slab squares into a bar, a small notch at its left
    [P([(260, 273), (264, 270), (300, 270), (340, 271), (384, 268), (392, 273), (396, 287), (391, 295), (352, 301),
        (300, 304), (268, 303), (263, 298), (261, 295), (263, 287), (262, 281)])],
    # 5  (260) the bar stretches right, a round bite out of its left end; drops in and left of the bite
    [P([(268, 270), (300, 268), (340, 267), (380, 266), (406, 267), (410, 274), (411, 290), (406, 298), (360, 301),
        (320, 303), (292, 304), (282, 303), (288, 299), (292, 292), (292, 284), (288, 277), (279, 272)]),
     D(282, 284, 4, 3), D(255, 293, 7, 3)],
    # 6  (261)
    [P([(266, 270), (300, 268), (360, 264), (408, 262), (416, 274), (418, 290), (412, 296), (360, 305), (320, 306),
        (300, 305), (300, 304), (312, 298), (316, 290), (312, 280), (300, 272), (276, 271)]),
     D(280, 284, 6, 3), D(299, 289, 3, 3.5), D(292, 300, 5, 2.5), D(255, 294, 7, 3), D(263, 308, 1, 1)],
    # 7  (262)
    [P([(266, 269), (300, 266), (360, 263), (408, 262), (416, 271), (419, 287), (416, 299), (360, 305), (320, 307),
        (308, 306), (316, 301), (320, 291), (316, 279), (304, 271), (280, 269)]),
     D(279, 288, 5, 3), D(294, 289, 3.5, 3), D(284, 302, 6, 4), D(246, 293, 4, 3), D(252, 297, 3, 2)],
    # 8  (263)
    [P([(266, 268), (300, 265), (360, 262), (408, 261), (416, 271), (418, 287), (414, 297), (360, 305), (320, 307),
        (316, 307), (322, 301), (324, 291), (320, 280), (308, 271), (284, 268)]),
     D(272, 284, 2.5, 2.5), D(279, 281, 2, 2), D(292, 288, 4, 3), D(306, 293, 2, 2), D(280, 301, 6, 4), D(250, 297, 3, 3)],
    # 9  (264)
    [P([(262, 269), (300, 265), (360, 262), (408, 261), (416, 272), (418, 288), (414, 298), (360, 306), (320, 308),
        (318, 306), (324, 302), (326, 292), (324, 282), (312, 272), (288, 269)]),
     D(272, 284, 2, 2), D(279, 280, 2, 2), D(290, 290, 4, 2.5), D(294, 287, 2, 2), D(303, 295, 3, 3), D(278, 302, 6, 3.5),
     D(252, 296, 3, 3)],
    # 10  (265)
    [P([(248, 267), (280, 266), (340, 264), (396, 263), (394, 270), (392, 280), (399, 292), (400, 300), (360, 305),
        (320, 306), (276, 306), (270, 304), (274, 298), (278, 290), (276, 282), (264, 275)]),
     D(234, 295, 4, 3), D(242, 296, 2, 2), D(250, 297, 2.5, 2.5), D(270, 284, 2, 2), D(408, 290, 2, 2)],
    # 11  (266)
    [P([(236, 274), (244, 270), (260, 270), (300, 267), (340, 264), (372, 262), (374, 264), (369, 278), (372, 294),
        (369, 301), (340, 303), (300, 305), (260, 306), (243, 305), (237, 300), (234, 294), (234, 282)]),
     D(230, 294, 3, 2)],
    # 12  (267)
    [P([(242, 265), (260, 264), (300, 264), (340, 265), (360, 265), (362, 267), (362, 283), (360, 301), (355, 305),
        (320, 306), (260, 307), (245, 305), (241, 299), (241, 287), (241, 271)]),
     D(232, 293, 2.5, 2.5), D(235, 297, 2, 2), D(371, 302, 3, 3), D(375, 276, 1, 1)],
    # 13  (268) the bar (x 243-365); white balls and a streak splash inside it
    [P([(244, 267), (260, 266), (300, 266), (340, 266), (360, 267), (364, 275), (365, 295), (360, 303), (340, 307),
        (300, 308), (260, 308), (246, 305), (243, 291), (243, 275)]),
     D(232, 296, 2.5, 2.5), D(230, 290, 2, 2), D(379, 295, 3, 3), D(373, 302, 2, 2)],
    # 14  (269)
    [P([(250, 270), (260, 269), (300, 268.5), (340, 268.5), (364, 270), (368, 280), (368, 300), (364, 307), (340, 308),
        (300, 308.5), (260, 308.5), (250, 306), (248, 284), (248, 274)]),
     D(380, 296, 2.5, 2.5), D(374, 302, 2, 2), D(232, 290, 2, 2), D(234, 296, 2, 2)],
    # 15  (270) the bar draws in (x 256-370); the white splash runs across it to the upper right, a ball drips below
    [RR(256, 269, 370, 306, 7), D(376, 303, 2, 2)],
    # 16  (271)
    [RR(261, 270, 370, 306, 7), D(384, 295, 2, 2), D(388, 297, 1.5, 1.5)],
    # 17  (272)
    [RR(264, 271, 372, 306, 7)],
    # 18  (273)
    [RR(265, 272, 372, 304, 7)],
    # 19  (274)
    [RR(266, 272, 372, 305, 7)],
    # 20  (275) the bar settles (x 266-374); the splash breaks into white drops over and round it
    [RR(266, 270, 374, 304, 7)],
    # 21  (276)
    [RR(266, 270, 374, 305, 7)],
    # 22  (277)
    [RR(266, 270, 373, 305, 7)],
    # 23  (278)
    [RR(266, 270, 373, 305, 7)],
    # 24  (279)
    [RR(266, 270, 373, 305, 7)],
    # 25  (280-281) the drops shrink and fly off
    [RR(266, 270, 373, 305, 7)],
    # 26  (282-283)
    [RR(266, 270, 373, 305, 7)],
    # 27  (284-285)
    [RR(266, 270, 373, 305, 7)],
    # 28  (286-287)
    [RR(266, 270, 373, 305, 7)],
    # 29  (288-354) the hold: one drawing
    [RR(266, 270, 373, 305, 7)],
    # 30  (355) the exit: the bar swells
    [RR(261, 270, 377, 308, 8)],
    # 31  (356)
    [RR(256, 269, 379, 309, 9)],
    # 32  (357)
    [RR(256, 269, 379, 310, 9)],
    # 33  (358) it starts to tilt
    [RQ([(258, 270), (375, 271.5), (377, 305), (257, 307)], 9)],
    # 34  (359) shrinking and tilting clockwise
    [RQ([(261.5, 270), (371.5, 273.5), (370, 304), (262, 305)], 8)],
    # 35  (360)
    [RQ([(272.5, 274), (359.5, 279), (358.5, 304), (271.5, 297.5)], 7)],
    # 36  (361)
    [RQ([(296.5, 280), (332.5, 285.5), (331, 296), (295.5, 291)], 3)],
    # 37  (362)
    [RQ([(306, 284.5), (321.5, 286.5), (321, 290.5), (305.5, 289)], 1.2)],
    # 38  (363) a speck
    [D(314, 288, 3, 1.2)],
    # 39  (364) gone
    [],
] # end DRAWINGS_pink

DRAWINGS = [
    # 0  (255)
    [],
    # 1  (256)
    [],
    # 2  (257)
    [],
    # 3  (258)
    [],
    # 4  (259)
    [],
    # 5  (260)
    [],
    # 6  (261)
    [],
    # 7  (262)
    [],
    # 8  (263)
    [],
    # 9  (264)
    [],
    # 10  (265)
    [],
    # 11  (266)
    [S([(272, 284), (281, 284), (290, 284)], [1.5, 1.5, 0.5])],
    # 12  (267)
    [S([(276, 287), (286, 285), (296, 283)], [2, 3, 1])],
    # 13  (268)
    [D(302, 274, 6, 6), D(283, 291.5, 5, 5.5), D(272, 281, 4, 4), D(284, 279, 4, 3), D(270, 273, 2, 2),
     S([(280, 285), (295, 286), (312, 287), (328, 288)], [4, 3, 1.5, 0.5]),
     S([(262, 299), (271, 299), (280, 300)], [1, 2, 1])],
    # 14  (269)
    [D(304, 275, 5, 5), D(268, 280, 4, 4), D(276, 295, 5, 3),
     S([(292, 288), (302, 286), (312, 284), (326, 284), (340, 284), (352, 286)], [5, 4.5, 3.5, 2.5, 1.5, 0.5]),
     S([(260, 300), (268, 299), (276, 298)], [1, 2, 1.5])],
    # 15  (270)
    [S([(268, 300), (280, 295), (290, 290), (308, 287), (326, 284), (340, 282), (350, 280), (362, 276)],
       [2, 4, 5, 5, 4.5, 4, 3, 1]),
     D(286, 278, 5, 4), D(302, 288, 4, 4), D(323, 309, 5, 5),
     S([(350, 292), (356, 294), (362, 296)], [2, 2, 1])],
    # 16  (271)
    [S([(270, 298), (290, 296), (310, 294), (322, 291), (334, 288), (348, 286)], [3, 5, 5, 4, 3, 1]),
     D(286, 276, 4, 3), D(304, 284, 4, 4), D(320, 308, 5, 5), D(262, 285, 3, 3), D(354, 296, 3, 2)],
    # 17  (272)
    [S([(274, 296), (290, 287), (310, 289), (330, 291), (344, 289), (358, 287)], [2, 4, 4, 4, 3, 1]),
     D(284, 272, 4, 4), D(300, 282, 4, 4), D(320, 309, 4, 4), D(260, 287, 3, 3), D(258, 298, 2, 2)],
    # 18  (273)
    [D(284, 267, 4, 4), D(350, 273, 4, 4), D(274, 289, 5, 5), D(302, 305, 4, 6), D(316, 310, 4, 4), D(262, 288, 2, 2),
     S([(286, 292), (302, 291), (318, 291), (334, 291), (348, 287), (362, 282)], [3, 4, 4, 4, 3, 1])],
    # 19  (274)
    [D(284, 271, 5, 5), D(364, 274, 4, 4), D(274, 283, 5, 5), D(302, 307, 3, 5), D(314, 311, 2, 2), D(264, 288, 3, 3),
     D(362, 300, 4, 4), S([(284, 294), (300, 292), (316, 292), (332, 290), (346, 288)], [3, 4, 4, 3, 1])],
    # 20  (275)
    [D(284, 266, 4, 4), D(270, 282, 4, 4), D(342, 282, 3, 3), D(336, 302, 4, 3), D(302, 312, 4, 4), D(316, 313, 3.5, 3.5),
     D(280, 300, 3, 3), D(364, 278, 3, 3), D(256, 297, 1.5, 1.5)],
    # 21  (276)
    [D(284, 264, 4, 4), D(270, 274, 2, 2), D(280, 294, 4, 4), D(258, 296, 2, 2), D(294, 306, 4, 4), D(368, 274, 4, 5),
     D(364, 298, 3, 3), D(336, 304, 3, 3), D(298, 316, 3, 3), D(314, 310, 2, 2)],
    # 22  (277)
    [D(284, 263, 4.5, 4.5), D(276, 275, 3, 3), D(280, 299, 4, 4), D(324, 303, 4, 4), D(338, 293, 3, 3), D(362, 283, 3, 3),
     D(292, 315, 2, 2), D(316, 313, 2, 2)],
    # 23  (278)
    [D(270, 273, 5, 5), D(284, 263, 3, 3), D(276, 299, 4, 4), D(254, 295, 2, 2), D(294, 309, 4, 4), D(336, 305, 3, 3),
     D(372, 295, 3, 3), D(324, 279, 2.5, 2.5), D(314, 312, 2, 2)],
    # 24  (279)
    [D(268, 272, 5, 5), D(286, 262, 4, 4), D(348, 272, 3, 3), D(276, 304, 4, 4), D(294, 308, 3, 3), D(324, 306, 4, 4),
     D(336, 294, 3, 3), D(368, 300, 3, 3), D(258, 300, 2, 2), D(342, 280, 2, 2)],
    # 25  (280)
    [D(268, 268, 4, 4), D(302, 268, 3, 3), D(360, 278, 4, 5), D(274, 302, 4, 4), D(294, 310, 3, 3), D(368, 302, 3, 3),
     D(336, 308, 2, 2), D(256, 296, 1.5, 1.5), D(366, 268, 2, 2), D(290, 268, 1.5, 1.5)],
    # 26  (282)
    [D(266, 264, 3, 3), D(302, 265.5, 3, 3), D(346, 268, 3, 3), D(360, 274, 3, 3), D(270, 306, 3, 3), D(324, 310, 2.5, 2.5),
     D(338, 308, 2, 2), D(350, 296, 2.5, 2.5), D(288, 260, 1.5, 1.5)],
    # 27  (284)
    [D(284, 257, 2, 2), D(360, 271, 2.5, 2.5), D(322, 313, 2.5, 2.5), D(348, 303, 2, 2), D(336, 256, 1.5, 1.5),
     D(264, 289, 1.5, 1.5)],
    # 28  (286)
    [D(348, 267, 2, 2), D(356, 272, 2, 2), D(346, 299, 2, 2)],
    # 29  (288)
    [],
    # 30  (355)
    [],
    # 31  (356)
    [],
    # 32  (357)
    [],
    # 33  (358)
    [],
    # 34  (359)
    [],
    # 35  (360)
    [],
    # 36  (361)
    [],
    # 37  (362)
    [],
    # 38  (363)
    [],
    # 39  (364)
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS_purple", "DRAWINGS_pink", "DRAWINGS_gloss", "DRAWINGS"]   # back to front
COLOURS = {"DRAWINGS_purple": "#8f4ef0", "DRAWINGS_pink": "#f05cf0", "DRAWINGS": "#ffffff", "DRAWINGS_gloss": "#fcc8fc"}
OPACITY_gloss = 0.6   # the pale pink light is see-through
# soft edges: the light fades out at both sides of each band, as in the reference
GRADIENT_gloss = ([(0.0, "#fcc8fc", 0.0), (0.5, "#fcc8fc", 1.0), (1.0, "#fcc8fc", 0.0)], 0.0)
STYLE = "flat"
TITLES = [{"text": "NUNCA", "cx": 320.5, "cy": 278.5, "size_px": 13.1, "colour": "#ffffff", "t_in": 10.84,
           "t_out": 14.44, "front": True},
          {"text": "PARES", "cx": 320.5, "cy": 293.5, "size_px": 16.8, "colour": "#ffffff", "t_in": 10.96,
           "t_out": 14.44, "front": True}]


# ------------------------------------------------------------------------------------------------------- the gloss
# The light on the bar, read by eye off the grid: the soft pale sweeps that cross it and any shine that sits on it.
# DRAWINGS_gloss is written as {frame: [shapes]}; a frame that is not in FRAMES is put in (the hold: every other list
# repeats the drawing showing then, the bar does not change), so a sweep moves drawing by drawing.

def _dense(pts, step=3.0):
    """Points every `step` px along a closed outline, so the smoothing keeps straight edges straight."""
    import math
    out = []
    for i, (ax, ay) in enumerate(pts):
        bx, by = pts[(i + 1) % len(pts)]
        n = max(1, int(math.hypot(bx - ax, by - ay) / step))
        out += [(round(ax + (bx - ax) * j / n, 1), round(ay + (by - ay) * j / n, 1)) for j in range(n)]
    return out


def GB(body, xa, xb, ya=None, yb=None):
    """A band of light across the bar: the part of `body` (a rounded bar (x0, y0, x1, y1, r), or the shapes of a
    drawing) between x = xa and xb (each a number or None, or (x at y = -10, x at y = 370) for a slanted edge), and
    between y = ya and yb if given."""
    out = [RR(*body)] if isinstance(body, tuple) else list(body)
    t, b = -10, 370
    if xa is not None:
        at, ab = xa if isinstance(xa, tuple) else (xa, xa)
        out.append(HP(_dense([(-40, t), (at, t), (ab, b), (-40, b)], 6.0)))
    if xb is not None:
        bt, bb = xb if isinstance(xb, tuple) else (xb, xb)
        out.append(HP(_dense([(bt, t), (680, t), (680, b), (bb, b)], 6.0)))
    if ya is not None:
        out.append(HP(_dense([(-40, -40), (680, -40), (680, ya), (-40, ya)], 6.0)))
    if yb is not None:
        out.append(HP(_dense([(-40, yb), (680, yb), (680, 400), (-40, 400)], 6.0)))
    return out


def _at(lst, f):
    """The drawing of list `lst` showing at frame f (before any gloss frame is put in)."""
    return lst[max(k for k, v in enumerate(FRAMES) if v <= f)]


def _gloss(frames):
    g = globals()
    names = [n for n in g if n == "DRAWINGS" or (n.startswith("DRAWINGS_") and n != "DRAWINGS_gloss")]
    gl = [[] for _ in FRAMES]
    for f in sorted(frames):
        if f not in FRAMES:
            i = max(k for k, v in enumerate(FRAMES) if v < f)
            FRAMES.insert(i + 1, f)
            for n in names:
                g[n].insert(i + 1, g[n][i])
            gl.insert(i + 1, [])
        gl[FRAMES.index(f)] = frames[f]
    TIMES[:] = [round(f / 25.0, 4) for f in FRAMES]
    return gl

H = _at(DRAWINGS_pink, 288)   # the hold bar
DRAWINGS_gloss = _gloss({
    # three soft pale sweeps cross the bar in the hold, each from the left end to the right
    290: GB(H, None, 285), 291: GB(H, None, 300), 292: GB(H, None, 310), 293: GB(H, None, 345),
    294: GB(H, 295, None), 295: GB(H, 320, None), 296: GB(H, 340, None), 297: [],
    319: GB(H, None, 300), 320: GB(H, None, 330), 321: GB(H, 285, None), 322: GB(H, 300, None),
    323: GB(H, 330, None), 324: GB(H, 350, None), 325: [],
    339: GB(H, None, 278), 340: GB(H, None, 290), 341: GB(H, None, 305), 342: GB(H, None, 320),
    343: GB(H, None, 350), 344: GB(H, 290, None), 345: GB(H, 320, None), 346: GB(H, 340, None),
    347: GB(H, 350, None), 348: [],
})
