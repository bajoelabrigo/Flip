"""39634167 E04 (Título: ola grande con picos sobre la moto, mar), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 80,100,440,264. 30 fps, on twos: 13 entries (FRAMES 396-418 every 2, gone at 420).
STATUS: done -- read at 1.55-3x grid crops, each drawing checked with the red outline on its frame (g.py OUT=1);
accepted at about +-6 px.
What happens: a small aqua sheet low at the left leaning up-right (396, x 82-248, y 203-261), it rears into a big sheet
whose crest reaches the boat (398, x 105-382, top (320,115)); 400 the crest towers by the boat (x 114-430, top ~123)
with a finger up at (238,172) and tongues to the right; 402-404 a column of water by the boat (x ~300-375, top ~108)
with tongues to the right and a lump left of the letters, «LIQUID» showing behind; 406-408 the wave has fallen into a
low sheet under «TITLES» (y ~200-260) with a trail of drops by the boat; 410-412 a flat strip right of «TITLES» and a
few drops; 414 a thin line of foam and drops; 416-418 the last drops at the right of «TITLES»; gone at 420.
Lists (back to front): DRAWINGS (#9ee6da, the pale aqua body and rims), DRAWINGS_dark (#2e9298, the teal inside and
the teal bands). A footage hole in the column at 404 is cut from both lists.
Text (TITLES, behind the liquid): «LIQUID» white, «TITLES» violet-pink #e878e8, Amatic SC 700 (size_px = cap height x
1.46, the rule checked on E01 in the window), centres (316,161) and (320.5,223.5), caps ~45 and ~47 sim px; each with
a dark #1e2a28 shadow 2.5 px down-right drawn first. t_in 13.40 / 13.5333 (402/406), held to the cut at 15.0333.
Not captured: the many small teal-and-aqua bands inside the wave (simplified to 3-4 strokes or one inner shape per
drawing), the light rims round each drop and the darker teal cores of the drops, small footage gaps between the
tongues at 400-404, the stretched/blurred first frames of the letters, the soft blur of the shadow.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («LIQUID / TITLES») is not copied: the titles say «TU /
TÍTULO» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference."""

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





FRAMES = [396, 398, 400, 402, 404, 406, 408, 410, 412, 414, 416, 418, 420]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

_D = {
    # (396) a small aqua sheet low at the left, its point leaning up-right
    396: [P([(82, 257), (100, 250), (130, 233), (157, 220), (180, 211), (197, 206), (208, 203), (211, 210), (207, 223),
             (212, 233), (217, 243), (232, 248), (247, 252), (248, 256), (227, 258), (180, 261), (130, 261),
             (93, 261)])],
    # (398) it rears into a big sheet whose crest leans up-right toward the boat
    398: [P([(105, 257), (130, 247), (150, 240), (160, 232), (172, 210), (178, 225), (190, 222), (205, 212), (220, 200),
             (240, 185), (260, 170), (280, 155), (295, 140), (305, 128), (312, 120), (320, 115), (325, 135),
             (318, 160), (316, 185), (330, 200), (350, 200), (362, 196), (368, 210), (365, 225), (372, 245),
             (378, 255), (382, 263), (300, 263), (200, 263), (120, 262)])],
    # (400) the crest towers by the boat, a finger up at the left
    400: [P([(114, 255), (160, 243), (194, 234), (223, 220), (234, 174), (243, 171), (263, 186), (269, 200), (280, 194),
             (309, 163), (314, 134), (320, 126), (331, 123), (349, 123), (363, 134), (370, 160), (385, 165),
             (405, 158), (415, 160), (412, 180), (398, 195), (380, 205), (395, 215), (420, 235), (428, 255),
             (430, 263), (300, 264), (200, 264), (130, 262)])],
    # (402) a column of water by the boat, tongues to the right, «LI» shows behind
    402: [P([(132, 255), (177, 241), (216, 225), (245, 203), (255, 193), (271, 195), (294, 190), (300, 177),
             (306, 170), (319, 151), (329, 132), (345, 109), (361, 119), (365, 145), (371, 170), (384, 177),
             (403, 174), (394, 193), (377, 209), (390, 219), (403, 235), (423, 251), (426, 256), (380, 259),
             (300, 259), (200, 259), (140, 258)]), D(253, 163, 8, 12)],
    # (404) the column taller, a lump left of the letters
    404: [P([(165, 252), (229, 228), (248, 200), (250, 160), (261, 152), (268, 175), (280, 193), (294, 195),
             (319, 176), (326, 137), (345, 112), (358, 108), (371, 124), (374, 163), (403, 170), (397, 189),
             (377, 208), (403, 228), (423, 244), (426, 253), (380, 258), (300, 259), (200, 258)]),
          HD(333, 158, 9, 17)],
    # (406) the wave has fallen: a low sheet under «TITLES», a trail of drops up by the boat
    406: [P([(221, 256), (243, 239), (271, 233), (304, 225), (327, 219), (343, 206), (354, 197), (360, 211),
             (377, 222), (388, 231), (404, 242), (410, 253), (404, 258), (320, 259), (240, 259)]),
          D(366, 133, 8, 13), D(390, 144, 5, 7), D(372, 160, 6, 8), D(398, 160, 6, 7), D(349, 175, 3, 9),
          D(409, 179, 5, 6), D(392, 192, 6, 10), D(404, 214, 5, 10)],
    # (408) lower and narrower, the drops thinning out
    408: [P([(218, 260), (232, 246), (271, 240), (316, 236), (338, 230), (352, 213), (360, 227), (382, 235),
             (399, 243), (404, 254), (390, 261), (300, 262), (240, 262)]),
          D(372, 147, 7, 12), D(388, 163, 6, 8), D(404, 179, 5, 7), D(393, 196, 5, 8), D(382, 216, 4, 7)],
    # (410) a flat strip right of «TITLES», a few drops
    410: [P([(275, 255), (300, 251), (325, 247), (350, 240), (360, 232), (370, 237), (390, 241), (400, 247),
             (395, 254), (340, 256), (290, 257)]),
          D(386, 150, 8, 11), D(385, 182, 6, 7), D(415, 190, 6, 8), D(420, 225, 6, 9), D(275, 175, 2, 3)],
    # (412)
    412: [P([(310, 250), (340, 242), (360, 235), (370, 242), (395, 245), (405, 250), (380, 253), (330, 253)]),
          D(387, 142, 8, 10), D(395, 177, 5, 6), D(420, 195, 4, 6), D(422, 220, 4, 7), D(275, 177, 2, 3)],
    # (414) a thin line of foam and a few drops
    414: [S([(355, 247), (385, 245), (410, 244), (430, 246)], [1, 2.5, 2.5, 1]), D(397, 201, 6, 5), D(400, 233, 5, 7),
          D(421, 217, 2.5, 3), D(371, 231, 2, 3)],
    # (416)
    416: [D(403, 233, 5, 6), D(421, 219, 2, 3), D(374, 246, 3, 2), D(405, 248, 4, 3)],
    # (418) the last drops
    418: [D(403, 248, 4, 3), D(421, 248, 3, 2)],
    # (420) gone
}
_K = {
    396: [S([(150, 238), (175, 231), (203, 222)], [1.5, 3, 1.5]), S([(160, 245), (190, 242), (210, 240)], [1.5, 3, 1.5]),
          S([(130, 256), (180, 255), (235, 252)], [1.5, 2.5, 1.5])],
    398: [S([(195, 225), (250, 195), (310, 165)], [2, 4, 2]), S([(170, 240), (230, 220), (290, 200), (335, 180)],
                                                              [2, 4, 4, 2]),
          S([(130, 250), (190, 242), (255, 232), (330, 215)], [1.5, 3, 3, 1.5]),
          S([(210, 252), (265, 251), (320, 250)], [1.5, 3, 1.5])],
    400: [P([(275, 205), (300, 180), (320, 150), (340, 135), (360, 145), (365, 175), (350, 200), (330, 215), (300, 222),
             (280, 222)]),
          S([(137, 254), (240, 245), (354, 234)], [1.5, 4, 2]), S([(211, 240), (265, 232), (320, 223)], [2, 4, 2])],
    402: [P([(185, 248), (230, 228), (260, 208), (300, 198), (320, 178), (335, 142), (350, 124), (360, 136), (362, 170),
             (370, 190), (380, 215), (400, 240), (418, 252), (300, 254), (200, 253)])],
    404: [P([(190, 248), (235, 230), (255, 205), (258, 175), (265, 190), (285, 200), (300, 200), (322, 182),
             (333, 140), (350, 118), (362, 128), (365, 165), (372, 185), (385, 212), (405, 235), (418, 248),
             (300, 254), (210, 253)]), HD(333, 158, 9, 17)],
    406: [P([(245, 252), (275, 240), (310, 232), (335, 225), (350, 210), (365, 220), (385, 233), (400, 247),
             (330, 254), (260, 255)])],
    408: [P([(250, 255), (290, 246), (330, 240), (350, 225), (365, 235), (390, 244), (398, 252), (300, 256)])],
    410: [S([(300, 252), (345, 246), (395, 248)], [1, 2.5, 1])],
    412: [S([(330, 249), (365, 244), (398, 249)], [1, 2, 1])],
}
DRAWINGS = [_D.get(f, []) for f in FRAMES]
DRAWINGS_dark = [_K.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_dark"]   # back to front
COLOURS = {"DRAWINGS": "#9ee6da", "DRAWINGS_dark": "#2e9298"}
STYLE = "flat"


# The two lines sit behind the liquid. Each line: its soft dark shadow down-right first, then the letters. Amatic SC
# 700 (size_px = cap height x 1.46, checked in the window on E01: cap within ~6 %, letters ~8 % wider, thinner strokes).
_T = [("TU", 316, 161, 66, 13.4, "#ffffff"), ("TÍTULO", 320.5, 223.5, 62.4, 13.5333, "#e878e8")]
TITLES = []
for _txt, _cx, _cy, _sz, _tin, _col in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#1e2a28", "t_in": _tin,
                   "t_out": 15.0333, "font": "Amatic SC", "weight": 700})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": _col, "t_in": _tin,
                   "t_out": 15.0333, "font": "Amatic SC", "weight": 700})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
