"""39634167 E01 (Título: disco cian que estalla en agujeros, bokeh), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 170,30,470,310. 30 fps; on ones 215-230, then 232 (held to 234), gone at 235.
STATUS: done -- 18 entries (FRAMES 215-230, 232, 235). Read at 1.0-1.7x grid crops, each drawing checked with the red
outline on its frame (cmp.py / g.py OUT=1); accepted at about +-6 px.
What happens: a cyan dot at (315,163) r 10 (215), only a speck at 216 (the dot really blinks out for one frame), then it
swells on ones: r 18 (217), 41 (218), 66 (219), ~100 at (317,165) (220-221). At 222 the disc goes lumpy (x 176-432,
y 49-286) with big darker teal blotches inside (223 the same, the title starts to show); 224-225 footage holes open
(left, upper left, under the title, right of it); 226-227 the middle is gone: a lace ring round the title open at the
upper left; 228-229 it breaks into thin teal strands (top piece, right arc, lower-left arc) with cyan in them; 230-231 a
cyan crescent at the right, a strand at the lower left and specks; 232-234 only scraps; gone at 235.
Against the LIST: the last specks are at 234 (7.80), gone at 235 (7.83), not 7.87; the title shows from 222 (7.40),
one frame earlier than listed; the dot is at sim (315,163) (1080p ~945,490), not ~(750,420).
Lists (back to front): DRAWINGS (#8cf8f2, the cyan body), DRAWINGS_dark (#3d7d9e, the darker teal blotches and the teal
lace; cyan patches inside them are holes in this list). Footage holes are cut from both lists.
Text (TITLES, behind the liquid): «LIQUID» / «TEXT» / «ELEMENT», pink #e570e8 condensed hand-drawn caps (Amatic SC 700,
size from the cap height ~36 sim px assuming caps ~0.7 em -- recheck in the window), centres (313.5,143), (314,184.5),
(314,226); each with a dark #2a2230 shadow 2.5 px down-right drawn first. t_in 7.40 / 7.4333 / 7.4667 (222/223/224),
held to the cut at 8.8333 (frame 265).
Not captured: the fine lace and the many specks under ~1.5 px at 224-231, the smaller cyan islands inside the teal at
222-225, the exact lumpiness of the teal blotches (simplified to 4-6 shapes), the thinning of the ring between 226 and
227 (one drawing), the soft blur of the title's shadow (flat), the hand-brush unevenness of the letters.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («LIQUID / TEXT / ELEMENT») is not copied: the titles
say «ESCRIBE / TU / TEXTO» (neutral sample text the user edits) at the same place; sizes and letter positions refitted
to the old line widths (measured with PIL on the same font). Everything above about the text describes the reference."""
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




FRAMES = list(range(215, 231)) + [232, 235]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (215) a small cyan dot
    [D(315, 163, 10, 10)],
    # 1  (216) only a speck left
    [D(315, 163, 1.2, 1.2)],
    # 2  (217) the dot again, bigger
    [D(316, 164, 18, 18)],
    # 3  (218)
    [D(316, 164, 41, 41)],
    # 4  (219)
    [D(317, 165, 66, 66)],
    # 5  (220)
    [D(317, 165, 101, 97)],
    # 6  (221)
    [D(314, 166, 105, 103)],
    # 7  (222) the disc goes lumpy, dark teal blotches inside
    [P([(176, 162), (182, 140), (188, 118), (196, 100), (210, 84), (229, 71), (258, 56), (288, 50), (323, 49),
        (358, 53), (388, 65), (405, 86), (420, 112), (429, 148), (432, 178), (432, 195), (429, 213), (417, 236),
        (411, 248), (405, 260), (382, 272), (352, 284), (332, 286), (311, 281), (282, 269), (252, 254), (229, 236),
        (211, 216), (196, 192), (184, 175)]),
     D(446, 186, 5, 5), D(434, 248, 7, 6)],
]
# 8  (223) barely moved from 222: the same disc, the title starts to show in the dark
DRAWINGS.append(list(DRAWINGS[7]))
# 9  (224) footage holes open in the disc, the title shows through
_H224 = [HP([(182, 125), (205, 115), (228, 118), (238, 135), (232, 160), (210, 170), (185, 165)]),
         HP([(236, 75), (255, 70), (265, 85), (262, 104), (245, 108), (234, 92)]),
         HP([(252, 195), (275, 185), (300, 190), (318, 200), (345, 205), (358, 225), (352, 250), (335, 268),
             (310, 274), (280, 270), (262, 255), (255, 225)]),
         HP([(340, 122), (362, 115), (385, 120), (395, 140), (390, 162), (375, 182), (355, 188), (343, 170),
             (338, 145)])]
DRAWINGS.append([P([(246, 59), (270, 48), (305, 42), (341, 39), (376, 45), (405, 65), (420, 89), (429, 118),
                    (438, 148), (438, 184), (429, 207), (423, 225), (417, 248), (405, 266), (388, 278), (370, 286),
                    (341, 292), (305, 288), (288, 278), (258, 262), (229, 238), (205, 213), (188, 189), (180, 166),
                    (185, 140), (195, 110), (212, 85), (228, 68)]),
                 D(446, 186, 4, 4), D(444, 210, 3, 3), D(446, 251, 6, 4), D(194, 56, 4, 4)] + _H224)
# 10 (225) the holes widen, the lower right rim splits
_H225 = [HP([(183, 118), (205, 110), (230, 113), (240, 132), (236, 155), (255, 160), (275, 172), (270, 188),
             (250, 190), (225, 183), (205, 170), (185, 160)]),
         HP([(235, 70), (255, 66), (267, 82), (264, 104), (246, 110), (233, 92)]),
         HP([(252, 192), (275, 185), (300, 195), (320, 200), (345, 205), (362, 225), (358, 252), (340, 270),
             (310, 277), (280, 272), (262, 258), (252, 228)]),
         HP([(340, 125), (362, 116), (388, 120), (400, 140), (396, 165), (380, 188), (360, 195), (345, 180),
             (338, 150)]),
         HP([(372, 235), (395, 230), (417, 236), (410, 252), (385, 257), (370, 248)])]
DRAWINGS.append([P([(257, 50), (280, 43), (303, 40), (343, 38), (370, 42), (390, 50), (410, 62), (423, 77), (435, 100),
                    (443, 130), (442, 160), (440, 183), (433, 223), (423, 250), (410, 270), (390, 287), (363, 288),
                    (337, 284), (300, 278), (283, 273), (257, 257), (230, 230), (197, 197), (177, 170), (180, 140),
                    (192, 112), (210, 90), (237, 63)]),
                 D(447, 186, 4, 4), D(445, 210, 3, 3), D(448, 251, 6, 4), D(195, 57, 4, 4)] + _H225)
# 11 (226) the middle is gone: a lace ring round the title, open at the upper left
_H226 = [HP([(257, 90), (303, 83), (357, 87), (390, 97), (410, 117), (420, 163), (413, 203), (397, 230), (370, 243),
             (337, 250), (303, 243), (270, 230), (250, 210), (237, 190), (230, 163), (237, 130), (243, 103)]),
         HP([(160, 70), (238, 68), (246, 105), (238, 150), (215, 157), (190, 160), (165, 168), (158, 120)])]
DRAWINGS.append([P([(243, 57), (277, 40), (323, 37), (370, 40), (390, 53), (410, 70), (430, 103), (443, 137),
                    (450, 163), (447, 197), (433, 230), (417, 257), (390, 277), (370, 283), (337, 287), (303, 283),
                    (270, 280), (250, 273), (230, 257), (203, 230), (183, 203), (173, 177), (180, 140), (200, 100),
                    (220, 72)]),
                 D(448, 186, 4, 4), D(446, 212, 3, 3), D(449, 252, 5, 4), D(370, 247, 5, 5), D(277, 207, 3, 3)]
                + _H226)
# 12 (227) barely moved from 226 (the ring thins a touch): same drawing
DRAWINGS.append(list(DRAWINGS[11]))
# 13 (228) the ring breaks into thin teal lace with cyan strands
DRAWINGS.append([S([(190, 214), (205, 232), (222, 252), (240, 272), (252, 282)], [4, 6, 7, 5, 2]),
                 S([(440, 120), (450, 140), (448, 160), (442, 170)], [2, 5, 5, 2]),
                 D(463, 193, 3, 3), D(363, 207, 4, 4), D(223, 190, 4, 3), D(237, 230, 3, 3), D(310, 93, 4, 3),
                 D(197, 93, 3, 3), D(395, 58, 3, 2)])
# 14 (229) as 228, the top piece swells into a teal blob with cyan in it
DRAWINGS.append(DRAWINGS[13] + [D(323, 52, 14, 6)])
# 15 (230) the lace thins to a cyan crescent at the right, a strand at the lower left and specks
DRAWINGS.append([D(313, 53, 6, 3), D(270, 43, 2, 2),
                 S([(452, 128), (460, 145), (461, 160), (455, 175)], [1, 3, 3, 1]),
                 S([(210, 255), (218, 264), (224, 270)], [2, 2.5, 1]), D(220, 227, 2, 2), D(317, 93, 2, 2)])
# 16 (232) (230 held through 231) only the thin crescent at the right, a scrap at the lower left and specks
DRAWINGS.append([D(313, 53, 3, 2), S([(452, 135), (458, 150), (458, 165)], [0.8, 1.5, 0.8]), D(200, 243, 2, 2)])
# 17 (235) (232 held through 234) gone
DRAWINGS.append([])
_DK = {
    222: [P([(185, 135), (198, 120), (212, 92), (232, 78), (258, 80), (272, 95), (270, 122), (300, 128), (330, 128),
             (345, 140), (342, 165), (320, 185), (290, 192), (265, 185), (245, 172), (225, 170), (200, 170),
             (186, 155)]),
          P([(365, 92), (385, 95), (400, 115), (405, 140), (395, 165), (372, 172), (352, 160), (348, 130),
             (355, 105)]),
          P([(380, 178), (405, 170), (428, 180), (432, 205), (420, 232), (395, 242), (372, 230), (366, 200)]),
          P([(268, 205), (290, 195), (320, 200), (345, 190), (368, 205), (378, 232), (360, 255), (330, 270),
             (300, 268), (275, 255), (262, 230)])],
}
_DK[223] = _DK[222]
_DK[224] = [P([(215, 120), (240, 65), (280, 55), (330, 50), (370, 55), (398, 75), (408, 100), (412, 130), (425, 160),
                 (428, 195), (420, 225), (408, 245), (390, 265), (360, 280), (330, 284), (300, 276), (280, 262),
                 (265, 248), (250, 225), (240, 200), (228, 180), (215, 160)]),
            HD(382, 201, 8, 5), HD(426, 231, 5, 10), HD(364, 236, 8, 6), HD(326, 234, 5, 5), HD(276, 95, 6, 4),
            HD(361, 89, 4, 4)] + _H224
_DK[225] = [P([(215, 118), (240, 72), (280, 66), (330, 64), (370, 66), (398, 82), (410, 105), (415, 135), (425, 165),
                 (428, 195), (420, 225), (408, 248), (390, 268), (360, 280), (330, 282), (300, 274), (280, 262),
                 (265, 248), (250, 225), (240, 205), (225, 188), (210, 165)]),
            HD(382, 203, 8, 5), HD(364, 238, 8, 6), HD(276, 97, 6, 4), HD(361, 90, 4, 4)] + _H225
_DK[226] = [P([(255, 60), (300, 55), (350, 58), (385, 70), (405, 90), (412, 115), (400, 110), (370, 98), (330, 92),
               (290, 90), (255, 95), (245, 80)]),
            P([(405, 115), (420, 130), (430, 170), (425, 210), (410, 235), (400, 230), (412, 200), (418, 165),
               (410, 130)]),
            P([(300, 250), (340, 252), (375, 245), (400, 235), (415, 250), (400, 268), (370, 278), (335, 280),
               (300, 275), (290, 262)])] + _H226
_DK[227] = _DK[226]
_DK[228] = [P([(270, 52), (300, 43), (343, 38), (377, 42), (392, 52), (372, 63), (337, 60), (303, 67), (277, 64)]),
            D(380, 76, 8, 5),
            S([(413, 70), (427, 103), (437, 130), (443, 150), (440, 183), (437, 210), (427, 237), (410, 263),
               (390, 283)], [1.5, 2.5, 3, 3, 3, 3, 3, 3, 2]),
            S([(183, 197), (203, 223), (223, 250), (243, 270), (263, 283)], [2, 3, 3, 3, 2]),
            D(243, 127, 10, 6), D(360, 163, 6, 4), D(400, 197, 10, 6), D(377, 180, 3, 3), D(237, 160, 4, 4)]
_DK[229] = [P([(270, 50), (303, 40), (350, 40), (390, 47), (383, 63), (350, 70), (323, 80), (297, 77), (277, 67)]),
            HD(323, 52, 13, 5)] + _DK[228][1:]
_DK[230] = [D(323, 60, 3, 2), D(387, 53, 5, 3),
            S([(433, 90), (438, 100), (443, 110)], [1, 2, 1]),
            S([(430, 237), (427, 247), (423, 257)], [1, 2, 1]), D(403, 277, 4, 3),
            S([(183, 222), (195, 235), (205, 245)], [2, 3, 2]),
            D(397, 190, 6, 4), D(363, 163, 3, 3), D(237, 130, 3, 2), D(230, 210, 3, 3)]
_DK[232] = [S([(450, 128), (457, 145), (459, 160), (456, 175)], [1, 1.5, 1.5, 1]),
            S([(185, 232), (195, 240), (205, 248)], [1.5, 2, 1]), D(390, 53, 2, 2)]
DRAWINGS_dark = [_DK.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_dark"]   # back to front
COLOURS = {"DRAWINGS": "#8cf8f2", "DRAWINGS_dark": "#3d7d9e"}
STYLE = "flat"

# The three lines sit behind the liquid (seen through its holes). Each line: its soft dark shadow down-right first,
# then the pink letters. Condensed hand-drawn caps: Amatic SC bold, the closest app face (Bebas Neue is ~40% wider).
_T = [("ESCRIBE", 313.5, 143, 48, 7.4), ("TU", 314, 184.5, 50, 7.4333), ("TEXTO", 314, 226, 52, 7.4667)]
TITLES = []
for _txt, _cx, _cy, _sz, _tin in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#2a2230", "t_in": _tin,
                   "t_out": 8.8333, "font": "Amatic SC", "weight": 700})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": "#e570e8", "t_in": _tin,
                   "t_out": 8.8333, "font": "Amatic SC", "weight": 700})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
