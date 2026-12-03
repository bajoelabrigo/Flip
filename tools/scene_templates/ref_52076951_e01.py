"""52076951 E01 (Tercio inferior: barra lavanda, «LOWER THIRDS», centre over the picnic footage), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 130,170,510,330. 30 fps, video 4.03-7.03 s.
STATUS: done -- 34 entries: the entry 121-156 on ones (127, 131, 133, 137, 142, 146, 147, 149, 151 held from the
drawing before), the hold 156-202 (one drawing, read at 156/170/190), the exit 203-210 (204-205 held), empty from 211.
Read at 1.2-3x grid crops; checked with the red outline on the reference; accepted at about +-5 px (the pale bar is
hard to tell from the white shirts behind it at 145-150, about +-8 px there).
What happens: a thin white stroke swings in left of centre (121-122), sweeps round into a long hook whose lower end
thickens into a band curling up at the right (123-124); the band swells into a flag-shaped blob while the arc behind
breaks into dashes (125), grows two long arms (126), closes into a mushroom cap on a stem (128-129), a rounded slab on
a thin stem (130-132) that lifts off it (134; the thread falls as splashes, 135); the slab bends into an arch (135),
flips into a crescent opening up (136), whips round inside the electric glow as an arch / ring (138-139), drops back to
a crescent under the letters (140), an arch again (141), a bowl (143-144) and squares off into a small rough pale bar
x 255-392, y 200-237 (145) that grows with the letters (148-155, a small overshoot down at 154-155) to the full rough
marker bar x 148-489, y 212-288 (156). Exit: the bar shrinks a little (203-206), then fast while tilting up to the
right (207-209) to a speck (210).
The LIST is about right; it says the bar shows at 4.80 and is full at 5.20 -- the stroke shows from 121 (4.03), the
first letter at 133 (4.43), the bar is full at 156 (5.20); the bar is x 148-489, y 212-288 (list: 143-497, 212-287);
the letters are much bigger than the list says (cap height about 60 sim px with outline, not 28).
One list: DRAWINGS (#eeeefc, the white stroke / blob and the pale lavender-white bar).
Text (TITLES, front): «LOWER THIRDS» aqua-turquoise marker caps (white core line, thick turquoise outline, blue offset
shadow) overflowing the bar, centre 320,244, cap height about 60. The letters come in one by one at the left from 133
and grow with the bar to full size at 156 (a TITLE cannot scale: t_in set at 145, when the whole word shows); on exit
they scatter apart and shrink (204-209): approximated by t_out.
Sparks (second pass): DRAWINGS_spark (#ffffff, glow #cfdcff) -- the white spark lines and dots of the electric burst
round the crescent, 137-142 drawing by drawing (137 and 142 get their own entries; the body is held there).
Re-read (third pass): the arch at 138 is bigger than first drawn (outer top y ~184, legs at x ~250 and ~389, inner
edge y ~217), and the ring at 139 rises to y ~185.
Not captured: the arc dashes after 125 and the finest splash streaks; the wobble of the marker
bar's edges is only hinted (a few px); the footage is never drawn.
TITLE AUDIT (2026-12-02): the source promo's own marketing text («LOWER THIRDS») is not copied: the titles say «TU
NOMBRE» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference."""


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


FRAMES = [121, 122, 123, 124, 125, 126, 128, 129, 130, 132, 134, 135, 136, 138, 139, 140, 141, 143, 144, 145, 148, 150, 152, 153, 154, 155, 156, 203, 206, 207, 208, 209, 210, 211]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (121) a thin white stroke swings in at the left of centre
    [S([(248, 204), (240, 210), (236, 220), (237, 232), (239, 242), (242, 252), (243, 261)], [0.8, 2.5, 3.5, 4, 4, 3.5, 2.5])],
    # 1  (122) it reaches up a little higher
    [S([(253, 197), (244, 204), (237, 214), (236, 226), (238, 240), (241, 252), (243, 262)], [0.8, 2, 3, 3.5, 3.5, 3, 2])],
    # 2  (123) it swings round into a long hook that thickens into a band at the bottom right
    [P([(249, 207), (242, 210), (237, 217), (235, 228), (236, 240), (239, 252), (245, 263), (254, 272), (266, 281), (280, 290), (295, 300), (310, 310), (322, 318), (335, 319), (344, 315), (349, 305), (350, 292), (348, 283), (344, 280), (340, 284), (337, 292), (330, 296), (318, 296), (302, 292), (285, 284), (270, 276), (258, 268), (249, 259), (244, 248), (241, 236), (241, 224), (244, 216), (250, 210)])],
    # 3  (124) the hook grows longer, its band end curls up at the right
    [P([(251, 185), (243, 201), (237, 222), (236, 242), (241, 261), (251, 274), (266, 284), (282, 292), (299, 301), (314, 307), (328, 310), (345, 306), (353, 297), (355, 286), (350, 279), (345, 280), (341, 289), (332, 295), (320, 295), (303, 289), (282, 281), (266, 274), (252, 263), (245, 249), (243, 230), (245, 209), (250, 190)])],
    # 4  (125) the band swells into a white flag-shaped blob; the arc behind breaks into dashes
    [P([(290, 233), (300, 236), (310, 240), (322, 243), (335, 241), (347, 237), (358, 233), (368, 230), (380, 228), (383, 233), (377, 246), (365, 256), (357, 266), (352, 278), (349, 290), (346, 300), (343, 308), (330, 307), (317, 303), (303, 299), (291, 296), (292, 293), (304, 291), (316, 286), (318, 277), (312, 262), (304, 250), (296, 241)]), S([(247, 188), (251, 186)], [1, 1]), S([(244, 200), (242, 212), (243, 225)], [1, 1.5, 1]), S([(247, 238), (250, 250), (256, 262)], [1, 1.5, 1]), S([(262, 269), (268, 275)], [1, 1])],
    # 5  (126) the flag blob grows: two long arms up left and right, a tail down to a foot
    [P([(264, 201), (277, 203), (293, 213), (306, 220), (318, 222), (335, 221), (356, 215), (377, 209), (397, 204), (407, 206), (404, 211), (389, 220), (375, 230), (366, 242), (360, 255), (354, 265), (347, 280), (345, 295), (343, 305), (339, 310), (327, 310), (306, 305), (293, 301), (302, 298), (318, 295), (322, 280), (318, 263), (306, 249), (289, 234), (277, 222), (268, 211)]), S([(266, 278), (275, 283)], [1, 1])],
    # 6  (128) the arms close into a wide cap: a mushroom of a slab on a stem
    [P([(267, 209), (265, 218), (273, 228), (292, 233), (308, 238), (323, 247), (329, 259), (331, 280), (329, 301), (321, 311), (337, 312), (350, 309), (344, 288), (346, 263), (352, 247), (367, 236), (383, 228), (392, 217), (390, 210), (375, 206), (354, 200), (333, 197), (312, 198), (292, 201), (275, 205)]), S([(262, 274), (266, 278)], [0.8, 0.8])],
    # 7  (129) the cap squares up, the stem thickens
    [P([(266, 205), (264, 215), (273, 225), (289, 231), (315, 235), (327, 244), (331, 260), (331, 286), (330, 309), (334, 313), (342, 312), (341, 300), (342, 278), (350, 263), (358, 248), (369, 238), (382, 231), (392, 222), (391, 205), (366, 199), (327, 197), (289, 199)])],
    # 8  (130) the cap grows into a rounded slab, the stem thins
    [P([(267, 209), (262, 222), (265, 234), (275, 238), (304, 236), (325, 240), (335, 249), (338, 263), (337, 284), (331, 301), (325, 311), (333, 312), (340, 305), (341, 288), (344, 267), (350, 247), (360, 240), (379, 238), (387, 234), (390, 226), (387, 211), (379, 203), (358, 197), (333, 195), (304, 195), (283, 199)])],
    # 9  (132) the slab rises and squares off over a thin stem (held at 133)
    [P([(263, 200), (261, 217), (263, 235), (273, 240), (313, 239), (330, 243), (333, 257), (332, 290), (333, 307), (338, 306), (343, 297), (340, 263), (345, 245), (360, 239), (383, 239), (390, 233), (392, 210), (383, 197), (353, 189), (313, 189), (280, 192)])],
    # 10  (134) the slab lifts off the stem, which thins to a thread
    [P([(267, 200), (265, 215), (267, 235), (280, 239), (305, 237), (325, 236), (345, 237), (360, 237), (380, 235), (387, 227), (389, 210), (385, 200), (365, 190), (340, 187), (310, 187), (285, 192)]), S([(337, 238), (338, 260), (339, 285), (340, 308)], [3, 2, 1.8, 1.2])],
    # 11  (135) the slab bends into an arch (a crescent opening down); the thread falls as splashes at the bottom
    [P([(262, 197), (257, 210), (257, 223), (262, 236), (270, 240), (278, 232), (290, 225), (300, 222), (325, 219), (350, 221), (370, 226), (382, 231), (390, 234), (395, 228), (397, 213), (390, 199), (365, 189), (330, 186), (300, 187), (275, 191)]), D(307, 296, 7, 5), D(330, 303, 9, 3), D(358, 287, 8, 4, -20)],
    # 12  (136) it flips into a crescent opening up (a smile), streaks of splash below
    [P([(261, 221), (280, 223), (299, 224), (322, 226), (346, 227), (365, 225), (381, 221), (393, 216), (402, 212), (400, 224), (396, 233), (381, 251), (358, 262), (328, 265), (299, 259), (275, 248), (261, 230)]), S([(296, 292), (306, 288), (316, 286)], [1.5, 2.5, 1.5]), S([(330, 300), (350, 297), (372, 300), (384, 304)], [1, 2, 2, 1]), S([(318, 305), (336, 306)], [1, 1.5])],
    # 13  (138) the crescent whips round into an arch inside the electric glow (glow not drawn; 137 held from 136)
    [P([(250, 250), (252, 238), (255, 225), (260, 212), (270, 201), (287, 192), (303, 187), (324, 184), (341, 185), (357, 190), (372, 198), (382, 208), (387, 221), (389, 233), (387, 246), (380, 249), (377, 236), (372, 226), (364, 220), (349, 217), (337, 216), (326, 217), (310, 219), (295, 224), (280, 231), (267, 241), (258, 250)])],
    # 14  (139) the arch rolls round as a ring in the glow
    [P([(258, 240), (262, 215), (275, 200), (295, 191), (320, 186), (345, 185), (370, 190), (390, 202), (394, 220), (390, 234), (378, 243), (368, 244), (368, 236), (372, 226), (368, 216), (350, 211), (325, 211), (305, 215), (290, 223), (282, 235), (275, 243), (265, 246)])],
    # 15  (140) and drops into a crescent opening up under the letters
    [P([(262, 219), (300, 221), (340, 223), (365, 218), (387, 211), (390, 223), (382, 241), (365, 256), (340, 261), (315, 259), (290, 253), (270, 241), (261, 228)])],
    # 16  (141) it whips back into an arch opening down behind the letters (held at 142)
    [P([(260, 223), (270, 208), (305, 196), (340, 193), (370, 197), (387, 208), (392, 228), (385, 236), (378, 231), (370, 223), (340, 217), (310, 220), (280, 231), (265, 238)])],
    # 17  (143) it settles as a bowl under the letters
    [P([(260, 222), (300, 222), (340, 221), (375, 219), (390, 217), (393, 226), (385, 235), (370, 242), (340, 255), (310, 255), (280, 245), (264, 236)])],
    # 18  (144) the bowl widens to the left
    [P([(250, 223), (290, 220), (340, 219), (375, 218), (390, 218), (389, 226), (385, 231), (365, 243), (340, 251), (305, 256), (280, 253), (260, 243), (251, 232)])],
    # 19  (145) the bowl squares off into a small rough pale bar behind the letters
    [P([(262, 201), (290, 199), (320, 200), (350, 201), (378, 203), (388, 207), (391, 218), (390, 230), (382, 236), (350, 238), (320, 238), (290, 237), (262, 234), (256, 226), (255, 212)])],
    # 20  (148) the bar stretches a little wider (held at 149)
    [P([(262, 199), (290, 197), (320, 197), (350, 197), (380, 196), (396, 199), (402, 210), (401, 228), (394, 237), (360, 239), (320, 239), (290, 239), (262, 238), (253, 230), (252, 210)])],
    # 21  (150) the bar starts to grow with the letters
    [P([(246, 208), (280, 207), (320, 206), (360, 206), (395, 206), (406, 210), (410, 224), (408, 240), (398, 246), (360, 247), (320, 247), (280, 246), (244, 245), (237, 236), (236, 218)])],
    # 22  (152) the bar pops out wide and tall with the letters
    [P([(234, 204), (280, 203), (330, 202), (380, 203), (430, 204), (438, 208), (441, 220), (440, 243), (434, 251), (400, 252), (350, 253), (300, 252), (250, 252), (229, 250), (224, 240), (224, 216)])],
    # 23  (153)
    [P([(204, 214), (250, 213), (300, 212), (350, 213), (400, 212), (442, 214), (451, 222), (453, 245), (451, 268), (443, 276), (400, 278), (350, 277), (300, 278), (250, 277), (203, 277), (195, 270), (192, 246), (194, 221)])],
    # 24  (154) it overshoots a little low
    [P([(182, 207), (230, 206), (280, 205), (330, 206), (380, 205), (430, 206), (458, 208), (466, 216), (468, 250), (466, 282), (457, 291), (420, 292), (370, 293), (320, 292), (270, 293), (220, 292), (180, 291), (170, 284), (168, 250), (170, 215)])],
    # 25  (155)
    [P([(167, 204), (220, 203), (270, 202), (320, 203), (370, 202), (420, 203), (468, 204), (478, 212), (480, 250), (478, 282), (469, 291), (420, 292), (370, 291), (320, 292), (270, 291), (220, 292), (165, 291), (155, 284), (153, 250), (155, 212)])],
    # 26  (156) the pale lavender-white rough marker bar at full size: held to 204
    [P([(160, 213), (200, 212), (250, 213), (300, 212), (350, 211), (400, 212), (450, 213), (474, 213), (484, 218), (488, 228), (489, 250), (488, 272), (484, 283), (474, 288), (440, 289), (400, 288), (350, 289), (300, 288), (250, 289), (200, 288), (162, 288), (152, 285), (148, 275), (148, 250), (148, 226), (151, 217)])],
    # 27  (203) the bar starts to shrink while the letters scatter (held at 204-205)
    [P([(170, 214), (220, 213), (270, 214), (320, 213), (370, 214), (420, 213), (456, 214), (465, 220), (468, 250), (466, 278), (457, 286), (420, 287), (370, 286), (320, 287), (270, 286), (220, 287), (168, 286), (159, 280), (157, 250), (159, 220)])],
    # 28  (206)
    [P([(198, 221), (240, 220), (290, 220), (340, 219), (390, 219), (438, 219), (446, 225), (447, 252), (445, 277), (436, 283), (390, 283), (340, 284), (290, 283), (240, 284), (197, 283), (189, 277), (187, 252), (189, 227)])],
    # 29  (207) it shrinks fast and tilts up to the right
    [RQ([(227, 238), (403, 231), (407, 266), (230, 273)], 7)],
    # 30  (208)
    [RQ([(277, 249), (360, 241), (360, 259), (275, 271)], 6)],
    # 31  (209)
    [RQ([(290, 255), (345, 247), (347, 259), (291, 267)], 4)],
    # 32  (210) a last speck
    [D(320, 258, 8, 2.5, -8)],
    # 33  (211)
    [],
] # end DRAWINGS

# ---- the electric spark burst (light, second pass): the white spark lines and dots flashing round the crescent at
#      137-142, read drawing by drawing off 2x crops; the bluish-white glow is the list's GLOW ----
_SPARK = {
    137: [S([(385, 165), (395, 158), (405, 150)], [0.6, 1.4, 0.6]), D(265, 185, 1.8, 1.8), D(255, 205, 1.5, 1.5),
          S([(245, 265), (238, 278), (232, 295)], [0.6, 1.6, 0.6]), S([(295, 296), (305, 289), (312, 293), (320, 286)],
                                                                   [0.6, 1.2, 1.2, 0.6])],
    138: [S([(420, 150), (412, 168), (405, 185), (397, 205)], [0.6, 1.4, 1.4, 0.6]),
          S([(235, 260), (228, 275), (222, 290)], [0.6, 1.6, 0.6]),
          S([(260, 288), (268, 280), (276, 286), (284, 278), (290, 283)], [0.6, 1.2, 1.2, 1.2, 0.6]),
          S([(365, 290), (385, 282), (405, 278), (430, 268)], [0.6, 1.2, 1.2, 0.6])],
    139: [S([(370, 165), (385, 154), (400, 150), (410, 152)], [0.6, 1.3, 1.3, 0.6]),
          S([(422, 180), (412, 196), (406, 212), (400, 232)], [0.6, 1.5, 1.5, 0.6]),
          D(243, 153, 1.6, 1.6), D(248, 165, 1.4, 1.4),
          S([(252, 190), (240, 202), (234, 215), (232, 230)], [0.6, 1.5, 1.5, 0.6]),
          S([(238, 255), (230, 272), (224, 298)], [0.6, 1.6, 0.6])],
    141: [S([(430, 168), (433, 190), (428, 212), (432, 236), (426, 260), (424, 278)], [0.6, 1.3, 1.5, 1.5, 1.3, 0.6]),
          D(350, 155, 2, 2), D(395, 180, 2.2, 2.2),
          S([(245, 272), (250, 262), (258, 255), (265, 252)], [0.6, 1.4, 1.4, 0.6]),
          S([(290, 288), (300, 280), (308, 284), (315, 276)], [0.6, 1.2, 1.2, 0.6])],
    142: [S([(275, 155), (262, 162), (252, 175), (246, 192)], [0.6, 1.6, 1.6, 0.6]),
          S([(250, 196), (240, 208), (232, 224)], [0.6, 1.4, 0.6]),
          D(295, 167, 1.8, 1.8), D(355, 155, 1.6, 1.6), D(382, 155, 1.8, 1.8),
          S([(350, 280), (365, 270), (378, 264), (390, 256)], [0.6, 1.2, 1.2, 0.6])],
}
# 137 and 142 are held drawings of the body (136, 141): they get their own entries for the sparks
for _f in (137, 142):
    _i = next(k for k, f in enumerate(FRAMES) if f > _f)
    FRAMES.insert(_i, _f)
    DRAWINGS.insert(_i, DRAWINGS[_i - 1])
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS_spark = [_SPARK.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_spark"]
COLOURS = {"DRAWINGS": "#eeeefc", "DRAWINGS_spark": "#ffffff"}
GLOW_spark = ("#cfdcff", 16, 0.85)
STYLE = "flat"
TITLES = [
    {"text": "TU NOMBRE", "cx": 317.5, "cy": 244, "size_px": 57.6, "colour": "#3ef2cf", "t_in": 4.83, "t_out": 6.97,
     "front": True, "stroke": (17.3, "#ffffff"), "shadow": ("#2f5fd0", 4.0, 5.2), "font": "Bangers", "weight": 400},
]
