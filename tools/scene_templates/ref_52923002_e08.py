"""52923002 E08 (Titulo liquido: manchas rojas «HIGH QUALITY», on black), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 400,240,560,300. 30 fps; video 22.73-27.90 s (frames 682-837).
STATUS: done -- 24 entries: entrance 683-702 (every 2-4 frames), drops 706-716, empty 720 (hold: TITLES only),
exit 798-834 (every 3-5 frames), empty 837. Read at 3x grid crops (scratch ti-52923002/e07); about +-5 px.
What happens: 683 a white slash (top of the L) and a pink speck; 685 white slashes and arcs (tops of G, Q, the L and
Y strokes) with a red shadow on their lower right; 687-693 white slashed letter pieces (H as a slanted M, I, G, the
Q as a slanted O, L, Y/K strokes) build the line left to right while round red blobs pop round them; 695 HIGH, Q
and L stand as text (HIGH and L white first), I T Y still a white X figure; 698-702 U A, then I T Y; 702-716 white
drops on top of T and Y fade. Exit: 798 an orange fill splash under the A, 802-806 it swallows the A and swirls
into a 2 shape, white streaks fly under HIGH and Y, 806-818 the letters shuffle and slant into other letter shapes
(H A A O U A L K Y), the fill blob rises above them, white splashes along the base, a red wedge under the G;
818-826 only H, H, A, L pieces stay with red hooks and white specks; 830-834 a red blob and specks; gone 837.
Lists: DRAWINGS (red blobs #d04848), DRAWINGS_shadow (the red extruded shadow #c04838 of the white pieces: the white
shapes moved 1.5 px right and down, our own numbers), DRAWINGS_white (white slashes), DRAWINGS_fill (the yellow-orange
fill pouring into the letters #f4b060). STYLE core.
Text (TITLES): «HIGH QUALITY» one TITLE per letter (League Gothic, size 42, cy 269 -- second pass 2026-12-02: the
reference line measured off a 3.3x crop of frame 750 is x 410-550 (140 sim), caps 250-285.5; Bebas 45 ran 184 sim
wide with every glyph ~40% too wide; League Gothic, the narrowest condensed caps in the packs, measured with PIL on
the ttf, at 42 matches each glyph's width at the letter centres (checked as outlines over the frame) with caps 31
sim), colours along the gradient pale yellow #fcd27a -> orange -> salmon #f08070 (each letter its own slice of it as a
"gradient"); a red shadow TITLE per
letter (#c04838) 2.7 px right and down, listed BEFORE its letter.
Not captured: the reference caps are ~4 px taller (League Gothic 42 is ~1 px short at the top, ~3 at the bottom);
the slanted, morphing letters of 806-826 (upright TITLES
moved to where each letter shape stands, keeping their own glyphs); the letters' white -> yellow fill (one step);
odd frames (held 2-5 frames); specks under ~1 px.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («HIGH QUALITY») is not copied: the titles say
«ALTA CALIDAD» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old
line widths (measured with PIL on the same font). Everything above about the text describes the reference. Same 4 + 7
letters, so every phase and exit position (by letter index) is kept; League Gothic 40.2 (was 42). The white slashes of
the entrance and the shuffling exit pieces were drawn after the old letters' shapes (H as a slanted M, the Q as an
O...): they still build and break the line at the same places, now under the new letters."""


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


def _ring(pts, hw):
    return S(pts, [hw] * len(pts))


_R = {   # red blobs (#d04848)
    683: [D(543.3, 249.3, 2, 1)],
    685: [D(513, 273, 4, 5)],
    687: [D(419, 250, 2.5, 1.2), D(491, 274.5, 9, 10), D(514.5, 260.5, 7, 7.5), D(505, 284, 5, 5.5)],
    689: [D(423, 284, 4, 4), D(431, 290, 2.5, 2.5), D(435, 279, 3.5, 3.5), D(488, 265, 5, 5), D(506, 275, 3, 3),
          D(514, 249, 3, 3), D(545, 276, 6, 6.5), D(555, 285, 3.5, 3.5), S([(555, 251), (555, 264)], [0.8, 1])],
    691: [D(420, 269, 5.5, 6.5), S([(430, 243), (430, 255)], [0.7, 1]), D(490, 256, 4, 4.5), D(514, 244, 2.5, 2.5),
          D(520, 252, 2, 2), D(545, 269.5, 4.5, 5), D(556.5, 279, 2.5, 2.5), S([(555, 248), (555, 258)], [0.8, 0.8])],
    693: [D(415, 265, 5, 6), D(545.5, 264.5, 2.5, 2.5), D(516.5, 243, 1.5, 1.5)],
    695: [D(544, 262, 2, 2), D(556, 275, 1.5, 1.5), D(518, 243, 1.5, 1.5)],
    # exit
    806: [S([(430, 292), (443, 291.5)], [0.8, 0.8])],
    811: [P([(432, 293), (437, 286), (442, 280), (445, 284), (443, 293)]), S([(530, 293), (540, 292.5)], [0.7, 0.5])],
    814: [P([(432, 294), (436, 286), (439, 280), (443, 277), (444, 286), (441, 294)]), D(536, 291.5, 2.5, 2)],
    818: [P([(432, 287), (435, 280), (440, 276), (446, 276), (447, 283), (443, 288)]),
          S([(537, 287), (546, 282)], [1.5, 1])],
    822: [D(436.5, 266.5, 5, 5), S([(541, 273), (545, 276), (543, 282), (537, 287), (531, 291)], [2, 2, 2.5, 2.5, 2]),
          D(533, 291, 3, 2.5)],
    826: [S([(431, 258), (434, 253), (440, 252.5), (442, 256)], [1.5, 1.5, 1.5, 1.2]), D(536, 276, 4, 6),
          D(550, 267.5, 1.5, 1.5), S([(532, 293), (537, 293)], [0.7, 0.7])],
    830: [D(535, 267, 5, 5.5), D(431.5, 249, 2, 1.5)],
    834: [D(533.5, 256.5, 1.5, 1.5)],
}

_W = {   # white slashes (#ffffff); the shadow list is these moved 1.5 px right and down
    683: [P([(505, 248.5), (513, 248), (517, 251), (514, 255.5), (509, 256.5), (507, 253)])],
    685: [P([(432, 248.5), (442, 248.5), (443.5, 251), (441, 256.5), (436, 255.5), (433, 252)]),
          P([(470, 249), (475, 248.5), (477.5, 252), (476, 256), (472, 254)]),
          S([(499, 249), (504, 262), (509, 276)], [2.2, 3, 3.5]),
          S([(537, 249.5), (541, 259), (544, 267)], [2, 2.5, 2])],
    687: [D(427, 251, 2.5, 3), S([(434, 251), (434.5, 276)], [2.3, 2.3]), S([(441, 251), (441.5, 276)], [2, 2]),
          S([(434, 276), (441, 276)], [2, 2]), S([(470, 250), (473, 265)], [2.5, 2.5]),
          S([(480, 250), (474, 262)], [2.2, 2]), S([(497, 253), (505, 268), (511, 281)], [2.5, 3, 3]),
          S([(503.5, 247), (503, 258)], [0.8, 1]), S([(523, 253), (535, 266)], [2.2, 2.5]),
          S([(532, 250), (538, 265), (545, 284)], [2, 2.5, 2.5])],
    689: [S([(413, 250), (411.5, 259)], [1.8, 1.5]), S([(418.5, 250), (416.5, 259)], [1.8, 1.5]),
          S([(425.5, 250), (422, 286)], [2.2, 2.2]),
          _ring([(442, 257), (440, 251), (434, 250), (430, 254), (429, 280), (432, 286), (438, 286), (442, 282),
                 (442, 270), (437, 270)], 2),
          _ring([(480, 252), (474, 251), (470, 256), (469, 280), (472, 287), (478, 287), (482, 282), (483, 258),
                 (480, 252)], 2),
          S([(500, 253), (501.5, 283)], [2.2, 2.2]), S([(501.5, 283), (512, 283)], [2, 2]),
          S([(520, 256), (533, 271)], [2.2, 2.2]), S([(531.5, 248), (536, 262), (540, 283)], [2, 2.2, 2.5])],
    691: [S([(414, 250), (410, 286)], [2.3, 2.3]), S([(415, 252), (421, 270)], [1.8, 1.8]),
          S([(424, 250), (423, 286)], [2.2, 2.2]),
          _ring([(442, 256), (440, 250.5), (434, 250), (430, 254), (429.5, 281), (432, 287), (438, 287), (442, 282),
                 (442, 270), (437, 270)], 2),
          _ring([(480, 252), (474, 250), (470, 256), (468, 282), (471, 289), (477, 289), (481, 283), (483, 258),
                 (480, 252)], 2.2),
          S([(506.5, 251), (506.5, 285)], [2.2, 2.2]), S([(506.5, 285), (516, 285)], [2, 2]),
          S([(520, 252), (531, 270)], [2.2, 2.2]), S([(533, 249), (527, 262)], [2, 2]),
          S([(531, 268), (543, 287)], [2.3, 2.3])],
    693: [P([(399, 274), (406, 270), (413, 270), (418, 273), (418.5, 280), (414, 285), (405, 285), (399, 281)]),
          D(402, 258, 1.5, 2.5), S([(414, 250), (412, 286)], [2.2, 2.2]), S([(415, 252), (421, 268)], [1.8, 1.8]),
          S([(424, 250), (423, 286)], [2.2, 2.2]),
          _ring([(442, 256), (440, 251), (434, 250.5), (430, 254), (429.5, 281), (432, 286.5), (438, 286.5),
                 (442, 282), (442, 270), (437, 270)], 2),
          S([(447.5, 250), (447, 258)], [1.5, 1.2]), S([(452, 250), (451.5, 258)], [1.5, 1.2]),
          _ring([(479, 251), (473, 250), (469, 256), (468, 282), (471, 288), (477, 288), (481, 282), (482, 257),
                 (479, 251)], 2.2),
          S([(469, 285), (485, 251)], [1.8, 1.8]), S([(492.5, 251), (492, 257)], [1.4, 1.2]),
          S([(507, 251), (508, 285)], [2.2, 2.2]), S([(508, 285), (517, 285)], [2, 2]),
          S([(525, 250), (525, 285)], [2.2, 2.2]), S([(529, 265), (536, 251)], [2, 2]),
          S([(530, 266), (543, 286)], [2.3, 2.3])],
    # 695 HIGH, Q, L stand as text; bits of U and A and an X-shaped white figure where I T Y will be
    695: [D(412, 267, 5, 6), S([(486, 252), (486, 259)], [1.5, 1.5]), S([(490, 252), (490, 259)], [1.5, 1.5]),
          S([(490, 266), (493.5, 257), (497, 266)], [1.5, 1.5, 1.5]), S([(522, 252), (522, 285)], [2.2, 2.2]),
          D(534, 255, 4, 5), S([(525, 284), (543, 260)], [2, 2]), S([(533, 270), (545, 286)], [2.2, 2.2])],
    698: [P([(523, 252), (530, 250), (535, 252), (536, 258), (533, 265), (526, 266), (523, 262)]),
          S([(520, 286), (532, 264)], [2, 2]), S([(539, 251), (539, 286)], [2.2, 2.2]),
          S([(543, 280), (543.5, 291)], [2, 2.5]), D(543.5, 291, 2.5, 2.5)],
    702: [D(527.5, 246.5, 4, 5), P([(540, 253), (546, 250), (550, 254), (550, 262), (546, 266.5), (541, 265)]),
          D(543, 279, 1.8, 2.5)],
    706: [D(526, 239.5, 3, 3), P([(540, 250), (544, 247), (549, 249), (550, 254), (546, 257), (541, 256)]),
          D(520, 260, 1.5, 2), D(543, 271.5, 2.5, 3), D(544, 263, 1, 1)],
    710: [D(524, 236, 1.2, 1.2), D(542, 243.5, 4, 3.5, -30), D(546, 240.5, 2, 2), D(543, 267.5, 2, 2)],
    716: [D(545.5, 234, 2, 2), D(539.5, 240, 1, 1)],
    # exit: white splashes and drops (no red shadow: the shadow list only follows the entrance pieces)
    802: [D(540, 284, 2, 1.5)],
    806: [S([(420, 277), (432, 282), (444, 286)], [1.5, 2.5, 3]), D(445, 285.5, 3, 2.5),
          S([(527, 289), (534, 286), (540, 282)], [2.5, 2, 1]), D(402, 262, 1.2, 1.2)],
    811: [P([(481, 292), (490, 290), (503, 289.5), (511, 290), (508, 293), (500, 294), (497, 298), (488, 298.5),
             (482, 296)]), D(404, 268, 1.2, 1.2), D(466.5, 290, 1.5, 1.5), D(531.5, 285, 1, 1), D(535, 282, 1, 1)],
    814: [S([(466, 287), (478, 289), (490, 290)], [1, 2, 2]), D(504, 293, 9, 4), D(431.5, 286, 1.2, 1.2),
          D(488, 294, 1.5, 1.5), D(491.7, 293, 1.3, 1.3)],
    818: [P([(447, 288), (450, 283), (455, 280), (458, 284), (457, 289)]),
          S([(534, 293), (545, 289), (557, 285)], [1.5, 2, 1.5]), D(553, 290, 3, 2), D(461, 293, 1, 1),
          D(475, 291, 1, 1), D(487, 292, 1, 1), D(497, 290, 1, 1), D(505, 291, 1, 1), D(523, 293, 1, 1)],
    822: [D(431, 281, 6, 3.5, 20), D(471.7, 288.3, 1, 1), D(475, 291.7, 1, 1), D(485, 295, 1.2, 1.2),
          D(491.7, 291.7, 1, 1), D(500, 289.3, 1.2, 1.2), D(513.3, 297.7, 1.2, 1.2), D(523.3, 283.3, 1, 1),
          D(558, 285, 1.2, 1.2), D(553, 295, 1, 1)],
    826: [D(405.5, 266.5, 3, 2.5), D(413, 266, 1, 1.5), D(465, 288, 1, 1), D(470, 294, 1, 1), D(487, 288, 1, 1),
          D(517, 292, 1.2, 1.2)],
    830: [D(404, 258.5, 2.5, 2.5), D(404, 266, 1, 1), D(447, 283, 1, 1), D(466, 286, 1, 1), D(519, 293, 1, 1)],
    834: [D(452, 286, 0.8, 0.8), D(509, 290, 0.8, 0.8)],
}

_F = {   # the yellow-orange fill pouring into the letters (#f4b060)
    693: [D(476, 282, 5, 7)],
    798: [P([(481, 291), (488, 288), (494, 285), (497, 279), (499, 283), (502, 290), (495, 292.5), (485, 293)])],
    802: [P([(482, 296), (486, 291), (489, 286), (490, 278), (494, 272), (500, 268), (502, 262), (506, 259), (510, 261),
             (510, 266), (506, 270), (507, 278), (505, 285), (500, 290), (502, 296)])],
    806: [P([(492, 258), (498, 252), (506, 251), (511, 256), (510, 263), (504, 268), (498, 272), (500, 276), (507, 280),
             (508, 287), (500, 291), (492, 292), (488, 289), (492, 284), (495, 279), (492, 274), (497, 268), (503, 263),
             (502, 258), (496, 260)])],
    811: [P([(486, 262), (486, 254), (490, 249), (496, 248.5), (500, 252), (500, 259), (497, 264), (492, 267)]),
          D(520, 245, 2.5, 2), D(513, 246, 1, 1.5)],
    814: [P([(483, 250), (483, 242), (488, 237), (495, 236.5), (500, 240), (500, 247), (496, 252), (493, 258),
             (488, 256)]), D(516.5, 244, 1.5, 1.5), D(507, 244, 1.3, 1.3), D(488, 264, 1.2, 2)],
    818: [D(490, 231.5, 1.5, 1.5), D(497, 240, 1.3, 1.3), D(505, 243, 1, 1)],
}

_EMPTY = [720, 837]


def _moved(shapes, dx=1.5, dy=1.5):
    """the shadow of our own white shapes: the same numbers moved right and down"""
    out = []
    for sh in shapes:
        if sh[0] == "s":
            out.append(("s", [(x + dx, y + dy) for x, y in sh[1]], sh[2]))
        elif sh[0] == "p":
            out.append(("p", [(x + dx, y + dy) for x, y in sh[1]]))
        elif sh[0] == "d":
            out.append(("d", sh[1] + dx, sh[2] + dy) + tuple(sh[3:]))
    return out


FRAMES = sorted(set(_R) | set(_W) | set(_F) | set(_EMPTY))
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [_R.get(f, []) for f in FRAMES]
DRAWINGS_shadow = [_moved(_W.get(f, [])) if f < 796 else [] for f in FRAMES]
DRAWINGS_fill = [_F.get(f, []) for f in FRAMES]
DRAWINGS_white = [_W.get(f, []) for f in FRAMES]
ORDER = ["DRAWINGS_shadow", "DRAWINGS", "DRAWINGS_fill", "DRAWINGS_white"]
COLOURS = {"DRAWINGS": "#d04848", "DRAWINGS_shadow": "#c04838", "DRAWINGS_fill": "#f4b060",
           "DRAWINGS_white": "#ffffff"}
STYLE = "core"

# One TITLE per letter: (letter, cx). League Gothic 42, cy 269 (frame 750).
_LET = [
    ("A", 408.6), ("L", 422.5), ("T", 435.1), ("A", 449.6), ("C", 470.5), ("A", 485.4), ("L", 499.2), ("I", 509.1),
    ("D", 520.3), ("A", 535.6), ("D", 550.9),
]
_C0, _C1, _C2 = (0xfc, 0xd2, 0x7a), (0xf4, 0xa0, 0x60), (0xf0, 0x80, 0x70)   # yellow, orange, salmon


def _grad(x):
    u = min(1.0, max(0.0, (x - 416) / (541 - 416)))
    a, b, v = (_C0, _C1, u * 2) if u < 0.5 else (_C1, _C2, u * 2 - 1)
    return "#%02x%02x%02x" % tuple(int(round(a[k] + (b[k] - a[k]) * v)) for k in range(3))


_CY, _SIZE, _SH = 269, 40.2, 2.7
# letter phases: (letter index, frame in, frame out, colour; None = its place on the gradient). Each letter also gets
# its red shadow TITLE (listed before it) for the same frames.
_PH = [
    (0, 695, 699, "#ffffff"), (1, 695, 699, "#ffffff"), (2, 695, 699, "#ffffff"), (3, 695, 699, "#ffffff"),
    (4, 695, 804, None),
    (5, 698, 804, None), (6, 698, 800, None),
    (7, 695, 704, "#ffffff"), (7, 704, 804, None),
    (8, 702, 706, "#ffffff"), (8, 706, 804, None),
    (9, 702, 706, "#ffffff"), (9, 706, 804, None),
    (10, 702, 804, None),
] + [(k, 699, 804, None) for k in range(4)]
# exit: the letters shuffle and slant into other letter shapes (806-818) and break up; each TITLE keeps its glyph and
# its colour, moved to where a letter shape stands in that drawing: (frame in, frame out, dy, [(index, cx)])
_EX = [
    (804, 808, 0, [(0, 410), (1, 422), (2, 437), (3, 452), (4, 466), (5, 479), (8, 515), (9, 529), (10, 543)]),
    (808, 812, 0, [(0, 413), (1, 427), (2, 443), (4, 457), (5, 471), (6, 487), (7, 505), (8, 517), (10, 535)]),
    (812, 816, 3, [(0, 415.5), (1, 430), (2, 442.5), (4, 456.5), (5, 470), (6, 482.5), (7, 494), (8, 509.5),
                   (10, 528.5)]),
    (816, 820, 5, [(0, 420), (3, 444), (5, 472), (6, 501), (7, 511), (10, 535)]),
    (820, 824, 3, [(0, 422), (3, 454), (6, 495), (7, 508)]),
    (824, 828, 6, [(3, 453), (6, 496)]),
]
_PH = [(i, f0, f1, col, None, 0) for i, f0, f1, col in _PH]
for _f0, _f1, _dy, _ls in _EX:
    _PH += [(i, _f0, _f1, None, x, _dy) for i, x in _ls]
TITLES = []
for _i, _f0, _f1, _col, _mx, _dy in _PH:
    _c, _x = _LET[_i]
    _cx = _x if _mx is None else _mx
    for _cc, _dx in (("#c04838", _SH), (_col or _grad(_x), 0.0)):
        TITLES.append({"text": _c, "cx": _cx + _dx, "cy": _CY + _dy + _dx, "size_px": _SIZE, "colour": _cc,
                       "t_in": round(_f0 / 30.0, 3), "t_out": round(_f1 / 30.0, 3), "font": "League Gothic",
                       "weight": 400})
        if _cc != "#c04838" and _col is None:   # each letter its own slice of the word's gradient
            TITLES[-1]["gradient"] = ([(0.0, _grad(_x - 6)), (1.0, _grad(_x + 6))], 0.0)
