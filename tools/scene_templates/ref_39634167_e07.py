"""39634167 E07 (Título: chapoteo bajo que salpica, oficina), drawing by drawing, read by eye off the grid and
written by hand. Sim px. --box 120,100,540,240. 30 fps: 11 drawings (FRAMES 582-600 on twos, plus 587 which differs
from 586 and 588; gone at 601).
STATUS: done -- read at 1.3-2x grid crops, each drawing checked with the red outline on its frame (g.py OUT=1);
accepted at about +-6 px.
What happens: on the cut (582) a low sheet with two crests leaning right (x 322-442, y 188-234); 584 three horns over a
wide low sheet (x 164-443, top (220,137)); 586-587 tongues shoot up past the top of the box (a lump at the left, a
tall tongue at x ~290-312, a big mass at the right up to y ~104); 588 the sheet spreads end to end (x 139-535) with
small horns; 590 the middle sinks below «MUCH», a tall lump at the left and a big lump at the right; 592 it breaks in
two round the words (a wedge at the left, a mass rising at the right, drops); 594 the left wedge thins, a big drop on
the right mass; 596 a thin sheet at the right with a spire; 598-600 a low puddle at the right (x ~420-542, y ~202-229)
and falling drops; gone at 601.
Lists (back to front): DRAWINGS (#a6f0f0, the pale aqua body), DRAWINGS_dark (#8cb4dc, the blue bands: left empty,
see below). Footage gaps inside the sheet are holes (HP) in DRAWINGS.
Text (TITLES, behind the liquid): «MUCH» and «BETTER» on one line, blush #f8dcd2, Amatic SC 700 (size_px = cap height
x 1.46), cap ~47 sim px (top ~162, baseline ~210), «MUCH» x ~222-322, «BETTER» x ~335-445; each with a dark #2a1e1a
shadow 2.5 px down-right drawn first. t_in 19.6667 / 19.7333 (590/592; the letters of BETTER come in on ones over
592-597, one word in), held to the cut at 21.4667.
Not captured: the blue inner bands of the sheet (the engine shades the flat body; DRAWINGS_dark left empty), the light
rims of the drops, the finest specks, the stretched first frames of the letters; the text moves on ones while the
liquid is on twos (593, 595, 597 hold the liquid).
TITLE AUDIT (2026-12-03): the source promo's own English sample text («MUCH BETTER») is not copied: the titles say
«MUCHO MEJOR» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference. Each word
keeps its old centre."""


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


FRAMES = [582, 584, 586, 587, 588, 590, 592, 594, 596, 598, 600, 601]
TIMES = [round(f / 30.0, 4) for f in FRAMES]

_D = {
    # (582, held to 583) on the cut: a low splash sheet with two crests leaning right
    582: [P([(322, 231), (324, 222), (327, 204), (332, 193), (342, 188), (356, 191), (364, 196), (372, 202), (378, 203),
             (386, 195), (394, 193), (402, 197), (410, 206), (420, 218), (432, 225), (442, 230), (420, 233), (380, 234),
             (340, 234)])],
    # (584, held to 585) three horns leaning right over a wide low sheet
    584: [P([(164, 232), (172, 221), (176, 205), (180, 190), (189, 177), (200, 160), (212, 145), (220, 137), (230, 141),
             (236, 152), (242, 170), (247, 183), (256, 175), (266, 164), (280, 152), (296, 148), (308, 149), (314, 160),
             (316, 183), (324, 178), (334, 162), (343, 152), (351, 149), (362, 155), (374, 165), (386, 175), (397, 184),
             (410, 196), (420, 206), (430, 220), (443, 234), (400, 236), (300, 236), (220, 235)])],
    # (586) tongues shoot up: a lump at the left, a tall tongue in the middle, a big mass at the right
    586: [P([(150, 236), (148, 210), (151, 180), (156, 166), (168, 163), (182, 165), (194, 172), (200, 160), (198, 140),
             (204, 134), (210, 145), (213, 165), (225, 168), (245, 172), (262, 178), (276, 160), (280, 138), (288, 126),
             (300, 124), (308, 128), (306, 150), (308, 170), (316, 190), (330, 197), (350, 198), (374, 196), (390, 184),
             (404, 170), (418, 152), (428, 132), (443, 126), (462, 126), (476, 140), (484, 160), (494, 176), (501, 190),
             (503, 214), (497, 232), (440, 237), (360, 238), (260, 238)]),
          D(198, 127, 4, 4)],
    # (587) wider: a tall lump at the left, the tall middle tongue, the right mass towers past the top
    587: [P([(139, 230), (141, 200), (143, 175), (148, 162), (158, 158), (175, 157), (190, 160), (200, 164), (208, 160),
             (214, 150), (218, 162), (222, 168), (240, 163), (266, 162), (280, 150), (286, 130), (290, 112),
             (304, 110), (312, 125), (310, 160), (312, 189), (330, 197), (343, 198), (360, 190), (374, 180), (397, 155),
             (420, 132), (437, 115), (446, 104), (462, 104), (474, 128), (482, 151), (492, 170), (497, 182), (505, 205),
             (520, 220), (535, 229), (500, 232), (420, 233), (300, 234), (200, 233)]),
          S([(213, 152), (208, 132), (203, 114), (200, 100)], [3, 3, 2.5, 2])],
    # (588, held to 589) the sheet spreads end to end, small horns along its top, a hole at the left
    588: [P([(139, 231), (140, 200), (141, 170), (145, 148), (152, 142), (162, 141), (175, 142), (186, 143), (198, 145),
             (212, 152), (220, 165), (240, 160), (258, 155), (274, 151), (281, 146), (284, 160), (290, 168), (305, 179),
             (318, 189), (328, 195), (351, 198), (366, 182), (378, 165), (385, 154), (392, 158), (400, 164), (412, 162),
             (428, 150), (443, 140), (458, 123), (474, 112), (485, 119), (497, 146), (505, 172), (512, 164), (516, 158),
             (522, 166), (524, 181), (520, 204), (527, 218), (535, 229), (500, 233), (420, 234), (300, 234),
             (200, 234)]),
          HP([(186, 146), (200, 144), (214, 152), (220, 168), (216, 184), (204, 188), (190, 180), (186, 162)]),
          S([(166, 142), (165, 125), (166, 108)], [2.5, 2, 1])],
    # (590, held to 591) the middle sinks below «MUCH», a tall lump at the left, a big lump at the right
    590: [P([(139, 231), (140, 200), (140, 160), (142, 130), (148, 120), (160, 119), (172, 120), (178, 130), (178, 160),
             (186, 160), (197, 158), (206, 166), (212, 178), (225, 190), (250, 200), (274, 206), (316, 207), (343, 196),
             (374, 186), (389, 160), (397, 146), (402, 160), (410, 166), (428, 160), (443, 142), (462, 131), (474, 118),
             (482, 112), (497, 112), (501, 131), (497, 154), (508, 177), (514, 172), (520, 165), (524, 185), (520, 208),
             (527, 220), (535, 231), (500, 235), (420, 236), (300, 236), (200, 236)]),
          HP([(166, 142), (180, 141), (193, 146), (193, 160), (180, 162), (168, 158)])],
    # (592, held to 593) broken in two round «MUCH»: a wedge at the left, a mass rising at the right, drops
    592: [P([(118, 236), (120, 215), (128, 206), (142, 200), (156, 195), (166, 191), (178, 186), (189, 185), (204, 188),
             (220, 193), (245, 205), (270, 215), (293, 228), (260, 234), (200, 236), (150, 236)]),
          P([(326, 233), (350, 225), (374, 214), (392, 202), (405, 191), (420, 172), (428, 160), (436, 156), (443, 152),
             (455, 146), (466, 138), (476, 128), (482, 130), (489, 112), (500, 100), (512, 106), (512, 125), (508, 140),
             (505, 168), (514, 172), (520, 177), (526, 192), (530, 210), (537, 228), (500, 234), (420, 235),
             (360, 235)]),
          D(146, 134, 4, 6), D(175, 172, 3, 3), D(408, 146, 4, 6), D(520, 124, 2, 3), D(527, 172, 2, 3)],
    # (594, held to 595) the left wedge thins out, the right mass sinks round a gap, a big drop on its top
    594: [P([(118, 233), (125, 220), (140, 214), (151, 211), (170, 209), (189, 208), (205, 209), (220, 211),
             (245, 217), (266, 224), (240, 232), (180, 234), (130, 234)]),
          P([(364, 233), (380, 227), (392, 218), (405, 208), (420, 200), (432, 195), (443, 189), (458, 174), (474, 166),
             (489, 154), (505, 151), (514, 160), (520, 181), (531, 204), (537, 228), (500, 234), (420, 235)]),
          D(505, 120, 5, 9), D(412, 150, 4, 4), D(400, 157, 2, 2), D(247, 150, 2, 2)],
    # (596, held to 597) a thin sheet at the right with a spire, drops falling
    596: [P([(378, 230), (395, 225), (412, 220), (432, 215), (451, 211), (466, 207), (476, 202), (484, 190), (490, 172),
             (493, 165), (497, 175), (499, 190), (505, 203), (520, 210), (537, 214), (537, 230), (500, 231),
             (440, 231)]),
          D(512, 158, 4, 6), D(500, 120, 4, 5), D(412, 163, 3, 3), D(122, 230, 3, 2)],
    # (598, held to 599) a low puddle at the right with a small spike, drops falling
    598: [P([(420, 226), (430, 223), (440, 221), (455, 220), (470, 219), (480, 217), (486, 214), (492, 211), (496, 202),
             (499, 210), (502, 213), (512, 214), (520, 216), (530, 220), (542, 225), (520, 227), (480, 227),
             (440, 227)]),
          D(515, 137, 7, 9), D(517, 164, 6, 6), D(542, 169, 4, 5), D(544, 179, 3, 2), D(546, 202, 5, 7),
          D(421, 157, 4, 4), D(424, 184, 3, 4), D(498, 177, 2, 4), D(486, 164, 1.5, 1.5), D(502, 167, 1.5, 1.5),
          D(487, 107, 2, 2)],
    # (600) the puddle thins, the last drops
    600: [P([(454, 228), (468, 224), (480, 221), (490, 218), (497, 215), (504, 218), (510, 220), (525, 223), (540, 227),
             (500, 229.5), (470, 229.5)]),
          D(522, 155, 5, 8), D(524, 177, 4, 8), D(545, 176, 3, 3), D(551, 217, 6, 6), D(555, 160, 2, 2),
          D(501, 192, 2, 3), D(494, 176, 1.5, 1.5), D(425, 167, 3, 4)],
    # (601) gone
}
_K = {}
DRAWINGS = [_D.get(f, []) for f in FRAMES]
DRAWINGS_dark = [_K.get(f, []) for f in FRAMES]

ORDER = ["DRAWINGS", "DRAWINGS_dark"]   # back to front
COLOURS = {"DRAWINGS": "#a6f0f0", "DRAWINGS_dark": "#8cb4dc"}
STYLE = "flat"


# One line behind the liquid. Shadow first, then the letters. Amatic SC 700, size_px = cap height x 1.46.
_T = [("MUCHO", 272, 186, 55.8, 19.6667), ("MEJOR", 390, 186, 69, 19.7333)]
TITLES = []
for _txt, _cx, _cy, _sz, _tin in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#2a1e1a", "t_in": _tin,
                   "t_out": 21.4667, "font": "Amatic SC", "weight": 700})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": "#f8dcd2", "t_in": _tin,
                   "t_out": 21.4667, "font": "Amatic SC", "weight": 700})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
