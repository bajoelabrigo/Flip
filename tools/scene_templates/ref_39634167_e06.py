"""39634167 E06 (Título: copa que crece y se hunde en charco, calle), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 90,80,560,270. 30 fps: 11 entries (FRAMES 513 held to 515, then 516-524 on twos, 526,
527, 528 held to 529, 530 held to 531, gone at 532).
STATUS: done -- read at 1.5-3x grid crops, each drawing checked with the red outline on its frame (g.py OUT=1);
accepted at about +-6 px.
Against the LIST: the cut to the street is at frame 513 (17.10), not 514, and the cup is already there on 513; 526 and
527 are separate drawings (the white ripple first shows at 527).
What happens: a cup with two horns and a wavy open top on the cut (513, x 258-367, y 168-236), it grows up and out into a
bowl (516 x 234-387, 518 x ~213-411), the biggest at 520 (x 203-413, walls up to y ~83, base ~248); 522 it slumps and
the middle opens round «BUBBLE» (a U with the two arms up, x 200-427); 524 a wide low ring round the base of the words
(x 190-427, y 137-254); 526 a long low puddle strand along the floor line (x 178-460, y ~205-258) with drops; 527 the
puddle thins and a thin WHITE ripple ellipse shows at both ends (x ~104-205 and ~420-543, y 245-265; hidden behind the
woman in the middle); 528-529 thin cyan streaks and the ripple; 530-531 dashes and the last of the ripple; gone at 532.
Lists (back to front): DRAWINGS (#80e4e6, the light cyan body; its white highlight streaks count as body),
DRAWINGS_white (#ffffff, the ripple ellipse on the floor).
Text (TITLES, behind the liquid): «BUBBLE» / «BURST», pale yellow #fbe79a, Amatic SC 700 (size_px = cap height x 1.46,
the rule checked on E01 in the window), centres (325,156) and (325,208), caps ~48 and ~44 sim px; each with a dark
#201c14 shadow 2.5 px down-right drawn first. t_in 17.40 / 17.4667 (522/524), held to the cut at 19.40.
Not captured: the white highlight streaks inside the bowl (the engine shades the flat body), the small footage gaps
in the left arm at 522-524, the finer drops and specks at 526-531, the ripple's exact thickness.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («BUBBLE / BURST») is not copied: the titles say
«ESTALLA / LA BURBUJA» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to
the old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""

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


def RPOLY(c, r, hole=False):
    """A rounded polygon: its corners as read (in order round the edge), each rounded with radius r (three points per
    corner) and the straight edges filled with points r apart."""
    pts = []
    n = len(c)
    for i in range(n):
        (px, py), (cx, cy), (nx, ny) = c[i - 1], c[i], c[(i + 1) % n]
        k1 = min(r, math.hypot(px - cx, py - cy) / 2.5) / math.hypot(px - cx, py - cy)
        k2 = min(r, math.hypot(nx - cx, ny - cy) / 2.5) / math.hypot(nx - cx, ny - cy)
        ax, ay = cx + (px - cx) * k1, cy + (py - cy) * k1
        bx, by = cx + (nx - cx) * k2, cy + (ny - cy) * k2
        mx, my = cx + (ax + bx - 2 * cx) * 0.293, cy + (ay + by - 2 * cy) * 0.293
        pts += [(ax, ay), (mx, my), (bx, by)]
        ex, ey = nx - (nx - cx) * k2, ny - (ny - cy) * k2
        k = int(math.hypot(ex - bx, ey - by) / max(1.0, r))
        pts += [(bx + (ex - bx) * j / (k + 1), by + (ey - by) * j / (k + 1)) for j in range(1, k + 1)]
    return ("hp" if hole else "p", [(round(x, 1), round(y, 1)) for x, y in pts])


def RR(x0, y0, x1, y1, r):
    return RPOLY([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], r)


def RQ(c, r):
    return RPOLY(c, r)





FRAMES = [513, 516, 518, 520, 522, 524, 526, 527, 528, 530, 532]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

_D = {
    # (513, held to 515) right on the cut: a cup with two horns and a wavy open top
    513: [P([(258, 172), (262, 190), (270, 204), (280, 216), (286, 234), (310, 236), (338, 232), (346, 216), (356, 198),
             (364, 180), (367, 168), (358, 180), (342, 186), (322, 180), (310, 184), (298, 184), (282, 180),
             (268, 178), (264, 174)])],
    # (516) it grows up and out into a bowl, its rim dipping between the horns
    516: [P([(237, 112), (234, 140), (244, 171), (262, 199), (275, 224), (287, 237), (325, 239), (350, 234), (366, 212),
             (381, 177), (387, 152), (384, 121), (378, 114), (369, 124), (356, 137), (350, 149), (334, 146),
             (328, 143), (319, 146), (309, 140), (300, 149), (284, 146), (269, 134), (256, 124), (247, 115)])],
    # (518) a big bowl, small spikes on the inner rim
    518: [P([(223, 104), (213, 144), (220, 181), (240, 206), (266, 232), (293, 243), (346, 243), (379, 226), (402, 194),
             (412, 157), (412, 123), (405, 101), (396, 116), (385, 123), (372, 138), (349, 157), (332, 157),
             (318, 145), (316, 135), (312, 146), (299, 147), (279, 135), (276, 116), (273, 132), (259, 135),
             (240, 123), (229, 111)])],
    # (520) the biggest: the walls reach y ~83
    520: [P([(217, 83), (203, 120), (207, 160), (223, 193), (250, 220), (270, 240), (310, 248), (357, 243), (383, 223),
             (403, 187), (413, 147), (410, 107), (407, 83), (390, 107), (370, 120), (350, 127), (330, 123),
             (320, 110), (313, 120), (297, 127), (277, 120), (263, 107), (243, 100), (230, 90)])],
    # (522) it slumps: the middle opens round «BUBBLE», a U with the two arms up
    522: [P([(215, 98), (205, 110), (200, 132), (200, 165), (217, 199), (243, 225), (277, 242), (323, 245), (363, 232),
             (390, 212), (417, 179), (427, 145), (423, 112), (413, 95), (405, 100), (400, 118), (403, 145),
             (390, 165), (370, 172), (350, 192), (323, 199), (290, 192), (263, 185), (243, 172), (237, 145),
             (240, 125), (232, 110)]),
          D(213, 92, 4, 4), D(277, 105, 3, 5)],
    # (524) lower: a wide ring round the base of the words, a hole in its middle
    524: [P([(193, 150), (190, 184), (203, 210), (230, 234), (270, 250), (323, 254), (370, 244), (403, 224),
             (423, 197), (427, 171), (420, 151), (417, 137), (407, 157), (393, 177), (370, 188), (357, 198),
             (337, 203), (323, 200), (297, 205), (277, 198), (250, 201), (220, 191), (210, 177), (217, 161),
             (237, 154), (257, 151), (263, 144), (230, 137), (205, 140)]),
          D(203, 120, 3, 3), D(223, 133, 3, 3), D(417, 120, 3, 4)],
    # (526) a long low puddle strand along the floor line
    526: [S([(190, 205), (180, 215), (186, 230), (205, 237), (240, 245), (270, 249), (300, 255), (333, 255), (367, 253),
             (400, 249), (427, 244), (445, 236), (458, 232)], [1.5, 2.5, 3, 3.5, 4, 4, 3.5, 3, 3, 3, 2.5, 2, 1.2]),
          D(452, 225, 3, 5), D(378, 235, 3, 5), S([(388, 240), (388, 233)], [2, 1]), D(335, 233, 2, 2),
          D(323, 248, 3, 4), D(288, 243, 2, 4)],
    # (527) the puddle thins; the white ripple ellipse shows at both ends
    527: [P([(177, 220), (191, 229), (236, 238), (282, 245), (327, 250), (380, 250), (420, 247), (445, 242), (452, 236),
             (456, 226), (460, 236), (462, 248), (440, 255), (400, 259), (360, 261), (327, 260), (282, 257),
             (236, 248), (205, 240), (185, 232), (175, 225)]),
          D(379, 234, 3, 5), D(334, 236, 2, 3)],
    # (528, held to 529) only thin cyan streaks on the floor line
    528: [S([(160, 222), (168, 232), (175, 240)], [1, 2, 1]), S([(182, 252), (215, 254), (245, 256)], [1, 2, 1]),
          S([(255, 256), (270, 254), (282, 256)], [1, 2, 1]), S([(305, 262), (327, 262)], [1, 1]),
          S([(343, 261), (384, 260), (430, 256), (465, 250)], [1, 2, 2.5, 1]), S([(465, 250), (465, 243)], [1.5, 1])],
    # (530, held to 531) dashes
    530: [D(145, 250, 3, 1.5), D(175, 250, 3, 2), S([(195, 252), (218, 252)], [1, 1.5]), D(216, 247, 2, 3),
          D(257, 245, 2, 3), S([(255, 257), (268, 257)], [1, 1.5]), S([(347, 260), (361, 260)], [1, 1]),
          S([(379, 260), (411, 260)], [1, 1.5]), S([(443, 256), (465, 256)], [1, 1.5]), D(463, 253, 1.5, 2)],
    # (532) gone
}
_W = {
    527: [S([(205, 252), (170, 251), (127, 251), (108, 254), (104, 258), (115, 261), (150, 263), (200, 264)],
            [1, 1.5, 2, 2.5, 2.5, 2.5, 2, 1]),
          S([(461, 245), (495, 246), (525, 249), (543, 254), (535, 261), (500, 264), (460, 264), (420, 263)],
            [1, 1.5, 2.5, 2.5, 2.5, 2, 1.5, 1])],
    528: [S([(182, 253), (140, 252), (110, 254), (100, 258), (115, 262), (150, 263), (177, 262)],
            [1, 1.5, 2, 2, 2, 1.5, 1]),
          S([(438, 243), (470, 245), (515, 248), (538, 255), (525, 262), (490, 264), (443, 262)],
            [1, 1.5, 2, 2.5, 2, 1.5, 1])],
    530: [S([(100, 255), (110, 257)], [1, 0.8]), S([(497, 263), (525, 263), (550, 262)], [0.8, 1.5, 1])],
}
DRAWINGS = [_D.get(f, []) for f in FRAMES]
DRAWINGS_white = [_W.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_white"]   # back to front
COLOURS = {"DRAWINGS": "#80e4e6", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"


# The two lines sit behind the liquid. Shadow first, then the letters. Amatic SC 700, size_px = cap height x 1.46
# (checked in the window on E01).
_T = [("ESTALLA", 325, 156, 63.5, 17.40), ("LA BURBUJA", 325, 208, 32.3, 17.4667)]
TITLES = []
for _txt, _cx, _cy, _sz, _tin in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#201c14", "t_in": _tin,
                   "t_out": 19.40, "font": "Amatic SC", "weight": 700, "front": True})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": "#fbe79a", "t_in": _tin,
                   "t_out": 19.40, "font": "Amatic SC", "weight": 700, "front": True})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
