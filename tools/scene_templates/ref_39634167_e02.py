"""39634167 E02 (Título: ola que barre de izquierda a derecha, pasillo), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 120,90,520,280. 30 fps, on twos: 269, 271, ... 289 (each held two frames), gone 291.
STATUS: done -- 12 entries. Read at 2.2-3x grid crops (1.7-2x for the last small ones), each checked with the red
outline on its frame; accepted at about +-5 px.
What happens: a pale-aqua sliver at (128-165, 253-267) (269); it rears into a wave whose crest leans left over a curl
(271, x 180-306, crest tip (237,163)); the crest towers and leans right over a hollow with a thin tail at the left (273,
x 193-382, top 104); the wave sweeps right (275, x 252-405) and narrows to an upright column with drops flying off
(277, x 275-440); a thinner column leaning right (279, x 338-455), then a spike whose top flies off as a teardrop drop
(281, x 372-493), a narrower spike (283), a low splash (285), a flat puddle (287, x 443-502) and the last drop landing
at (460,250) (289); gone at 291.
Against the LIST: the first sliver is at sim (128-165, 253-267) (1080p ~385-495, 760-800), left of the listed spot; on
twos throughout (equal pairs 269/270 ... 289/290); last drop 289-290 (9.63-9.67), gone 9.70 as listed.
Lists (back to front): DRAWINGS (#a4e6e0, the pale aqua body), DRAWINGS_dark (#5aaedc, the mid-blue inner bands, only
the big ones).
Text (TITLES, behind the wave): «EVERY BODY» / «WANTS» / «YOU HAPPY», white condensed hand-drawn caps (Amatic SC 700,
size from the cap height 27-29 sim px assuming caps ~0.7 em -- recheck in the window), centres (317.5,155.5),
(319.5,187.5), (320,222); each with a dark brown #2a2018 shadow 2.5 px down-right drawn first. t_in 9.10 / 9.2333 /
9.3667 (273 / 277 / 281, when each first shows behind the wave), held to the cut at 10.9333 (frame 328).
Not captured: the thin lighter streaks inside the blue bands, the small spray specks under ~1.5 px, the stretched /
motion-blurred look of the letters as they arrive (plain text clip from t_in), the soft blur of the shadow.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («EVERY BODY / WANTS / YOU HAPPY») is not copied:
the titles say «TODOS / QUIEREN / VERTE FELIZ» (Spanish sample text the user edits) at the same place; sizes and
letter positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
describes the reference."""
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




FRAMES = [269, 271, 273, 275, 277, 279, 281, 283, 285, 287, 289, 291]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

DRAWINGS = [
    # 0  (269) a thin pale-aqua sliver at the bottom left
    [P([(128, 263), (140, 258), (154, 253), (157, 258), (165, 264), (150, 266), (130, 267)])],
    # 1  (271) it rears into a wave whose crest leans left over a curl
    [P([(180, 262), (204, 258), (224, 252), (232, 240), (236, 225), (240, 210), (241, 198), (240, 186), (238, 176),
        (237, 168), (238, 163), (242, 165), (248, 172), (258, 178), (266, 183), (276, 190), (280, 200), (288, 212),
        (296, 224), (298, 240), (301, 256), (306, 270), (260, 272), (220, 270)])],
    # 2  (273) the crest towers and leans right over a hollow; a thin tail trails at the left
    [P([(193, 266), (205, 262), (240, 262), (250, 260), (274, 256), (294, 236), (304, 222), (310, 212), (320, 216),
        (324, 204), (320, 188), (316, 172), (312, 156), (306, 144), (298, 132), (290, 124), (286, 112), (288, 104),
        (302, 108), (314, 116), (326, 128), (336, 132), (346, 140), (354, 148), (362, 160), (366, 172), (370, 188),
        (374, 212), (378, 232), (380, 252), (382, 270), (350, 270), (310, 268), (274, 267), (240, 268), (210, 268)])],
    # 3  (275) the whole wave sweeps right; «EVERY» shows behind it
    [P([(252, 267), (262, 262), (278, 256), (295, 244), (312, 229), (320, 217), (324, 204), (332, 208), (335, 200),
        (332, 183), (328, 162), (324, 146), (320, 131), (314, 119), (310, 108), (310, 99), (325, 99), (339, 104),
        (349, 117), (353, 129), (360, 142), (370, 154), (378, 171), (385, 192), (391, 212), (397, 233), (401, 254),
        (405, 267), (374, 271), (332, 270), (291, 268), (265, 269)])],
    # 4  (277) the crest narrows to an upright column, a drop flies off its top and one off its left
    [P([(275, 263), (290, 261), (315, 255), (344, 242), (359, 230), (369, 219), (373, 207), (375, 194), (373, 173),
        (369, 157), (359, 144), (352, 136), (348, 123), (348, 108), (352, 108), (365, 121), (373, 130), (386, 136),
        (398, 148), (405, 161), (407, 177), (409, 198), (413, 215), (419, 232), (427, 248), (440, 261), (440, 265),
        (394, 266), (332, 264), (290, 264)]),
     D(363, 105, 2, 2), D(358, 212, 4, 5)],
    # 5  (279) a thinner column leaning right, a strand and a drop at its top, a drop off its left
    [P([(338, 259), (355, 255), (376, 244), (388, 234), (395, 219), (397, 198), (395, 182), (392, 165), (388, 148),
        (380, 136), (372, 128), (370, 121), (376, 123), (384, 128), (392, 132), (403, 136), (411, 144), (420, 157),
        (426, 173), (428, 190), (430, 207), (434, 223), (440, 240), (449, 255), (455, 261), (426, 265), (384, 265),
        (355, 263)]),
     S([(366, 113), (371, 118), (375, 123)], [1, 2, 1.5]), D(368, 107, 2, 2), D(378, 219, 3, 4)],
    # 6  (281) the column thins to a spike at the right; its top flies off as a teardrop drop, drops round it
    [P([(372, 263), (393, 257), (406, 248), (418, 227), (420, 207), (422, 186), (422, 173), (422, 163), (427, 173),
        (433, 194), (439, 211), (447, 227), (456, 240), (466, 252), (481, 259), (493, 263), (464, 265), (422, 265),
        (385, 264)]),
     P([(383, 125), (392, 124), (398, 130), (400, 140), (396, 147), (390, 145), (385, 135)]),
     S([(418, 150), (421, 155), (425, 159)], [0.8, 1.5, 1]), D(404, 166, 2, 3), D(390, 241, 3, 3)],
    # 7  (283) a narrower spike further right, two drops falling at its left
    [P([(403, 262), (413, 255), (422, 240), (432, 232), (434, 219), (436, 202), (433, 186), (431, 173), (430, 165),
        (436, 173), (442, 186), (449, 202), (457, 219), (467, 236), (480, 248), (492, 261), (492, 264), (463, 265),
        (430, 265)]),
     P([(408, 145), (412, 147), (413, 155), (411, 161), (407, 158), (406, 150)]), D(390, 152, 2, 4)],
    # 8  (285) the spike sinks to a low splash, one drop still falling
    [P([(418, 262), (433, 256), (448, 248), (454, 233), (455, 221), (456, 215), (462, 227), (474, 245), (486, 256),
        (495, 262), (468, 264), (439, 264)]),
     P([(423, 172), (428, 175), (430, 182), (427, 186), (423, 183)])],
    # 9  (287) a flat puddle and the last drop
    [P([(443, 262), (450, 258), (470, 257), (482, 254), (490, 251), (496, 256), (502, 261), (480, 263), (460, 263)]),
     P([(437, 196), (442, 199), (445, 205), (443, 209), (438, 207), (436, 201)])],
    # 10 (289) only the drop, landing
    [D(460, 250, 4, 6)],
    # 11 (291) gone
    [],
]
_DK = {
    271: [P([(238, 238), (250, 222), (262, 212), (272, 200), (280, 206), (288, 218), (296, 236), (298, 256),
             (300, 266), (280, 268), (260, 266), (240, 262), (225, 262), (232, 252)])],
}
_DK[273] = [P([(330, 184), (345, 175), (355, 180), (365, 200), (372, 230), (375, 260), (340, 264), (300, 262),
               (285, 262), (300, 250), (318, 240), (326, 225), (330, 205)]),
            S([(316, 130), (330, 145), (345, 160), (352, 175)], [3, 4, 4, 2]),
            S([(293, 108), (303, 113), (312, 118)], [2, 3, 2]),
            S([(255, 260), (280, 261), (305, 262)], [1, 2, 1.5])]
_DK[275] = [P([(355, 200), (370, 195), (385, 205), (392, 225), (398, 250), (380, 258), (360, 250), (350, 230)]),
            S([(342, 140), (352, 160), (362, 180), (370, 196)], [3, 5, 5, 4]),
            S([(324, 110), (336, 116), (349, 124)], [2, 4, 2]),
            P([(315, 240), (330, 225), (350, 228), (360, 245), (340, 255), (318, 256)]),
            S([(282, 263), (320, 264), (353, 264)], [1, 2, 1])]
_DK[277] = [P([(375, 140), (390, 145), (400, 160), (405, 185), (405, 215), (395, 225), (385, 205), (378, 180),
               (372, 160)]),
            P([(352, 250), (370, 236), (390, 232), (410, 236), (425, 250), (430, 260), (400, 262), (370, 262),
               (345, 260)]),
            S([(298, 259), (325, 259), (348, 258)], [1, 2, 1])]
_DK[279] = [P([(400, 145), (412, 150), (420, 165), (425, 190), (428, 215), (420, 225), (410, 210), (404, 185),
               (398, 160)]),
            P([(385, 255), (405, 243), (425, 240), (440, 250), (450, 260), (420, 262), (395, 262)])]
_DK[281] = [P([(424, 180), (430, 200), (438, 225), (450, 245), (460, 258), (440, 260), (425, 255), (415, 250),
               (422, 230), (420, 205)]),
            D(390, 135, 3, 3)]
_DK[283] = [P([(436, 195), (445, 215), (455, 235), (470, 250), (478, 258), (455, 260), (440, 258), (420, 255),
               (432, 240), (436, 220)])]
_DK[285] = [P([(440, 255), (455, 248), (470, 248), (485, 256), (490, 262), (460, 263), (440, 262)])]
_DK[287] = [S([(456, 259), (470, 259), (486, 258)], [1, 1.5, 1])]
DRAWINGS_dark = [_DK.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_dark"]   # back to front
COLOURS = {"DRAWINGS": "#a4e6e0", "DRAWINGS_dark": "#5aaedc"}
STYLE = "flat"

# The three lines sit behind the wave (they show stretched behind it as it passes). Each line: its soft dark brown
# shadow down-right first, then the white letters. Condensed hand-drawn caps: Amatic SC 700 (as E01).
_T = [("TODOS", 317.5, 155.5, 41.5, 9.1), ("QUIEREN", 319.5, 187.5, 30.2, 9.2333),
      ("VERTE FELIZ", 320, 222, 37, 9.3667)]
TITLES = []
for _txt, _cx, _cy, _sz, _tin in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#2a2018", "t_in": _tin,
                   "t_out": 10.9333, "font": "Amatic SC", "weight": 700})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": "#ffffff", "t_in": _tin,
                   "t_out": 10.9333, "font": "Amatic SC", "weight": 700})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
