"""23555189 E20 (Titulo liquido: SOUND FX INCLUDED over the amplifier -- the footage is not drawn), drawing by drawing,
read by eye off the grid and written by hand. Sim px. --box 40,120,540,250. 30 fps; drawn on threes (the reference
is on ones), as E14.
STATUS: done -- 27 drawings, frames 1624-1729 (54.13-57.63 s): entrance 1624-1666 on threes, empty at 1669 for the
clean hold 1669-1698, exit 1699-1726 on threes, empty at 1729. Starts at 1624, when the bar block comes out from
under E19's white spiral (1620-1623 the bar is hidden under E19's arms; E19's arms are not drawn here).
What happens: 1624-1636 a white brush block (both lines, y 142-234, sky-blue streaks inside) slides right with a
bumpy rounded right end, the letters left behind its left end; 1639-1642 it splits into a top and a lower bar at
the right of FX; 1645-1651 the pieces gather at the right end into a fingered blob over strands; 1654-1660 it bursts
into a white and blue splash with spark lines and a thin ring round (470,180); 1663-1666 specks. Exit: hollow bubble
rings come in at the bottom left (1699-1705), roll right over the letters and eat them left to right (1708-1720),
the last ring breaks into flecks at (398,175) (1723-1726).
Lists: DRAWINGS (white #ffffff) and DRAWINGS_blue (sky blue #6fd0f6, the streaks in the bars, in front). Rings: R().
Text: TITLES, letter by letter, Luckiest Guy 46, white, front: SOUND FX cy 158.5, INCLUDED cy 201 (line ink widths
201 and 196 sim px against the reference's 199 and 196, read off frame 1680 at 2.4x; letter centres within ~1 px;
Lilita One would be 223 wide, Chewy 177-192, Alfa Slab One 256). Each letter comes in when the bar first covers it
(1624-1633) and goes when the rings eat it (1710-1722).
Read at 1.6-2.5x; red outline checked on every drawing at 0.8-1.8x (one pass).
Not captured: E19's spiral arms over the bar at 1624-1630 (E19's own drawings); the letters inside the bar are
revealed by its ragged left end with footage gaps between letter pieces (a TITLE is whole from its in frame); the
letters' crumbling into specks at the exit (they go whole at their out frame); the speckles inside the rings; the
frames between the drawn ones (on threes); specks under ~1 px.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («SOUND FX / INCLUDED») is not copied: the titles say
«TÍTULO DE / EJEMPLO» (neutral sample text the user edits) at the same place; sizes and letter positions refitted to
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


def R(cx, cy, r, hw=1.0, a0=0, a1=360):
    """A thin ring or arc of radius r (degrees a0-a1, read off the grid)."""
    n = max(4, int(abs(a1 - a0) / 22.5))
    pts = [(round(cx + r * math.cos(math.radians(a0 + (a1 - a0) * k / n)), 1),
            round(cy + r * math.sin(math.radians(a0 + (a1 - a0) * k / n)), 1)) for k in range(n + 1)]
    return S(pts, [hw] * (n + 1))


FRAMES = []
DRAWINGS = []
DRAWINGS_blue = []


def _add(f, d, b=()):
    FRAMES.append(f)
    DRAWINGS.append(d)
    DRAWINGS_blue.append(list(b))


# 1624 the bar block comes out from under E19's white at the left: x 60-222, y 142-234, its right end in three
# rounded bumps; a footage hole at (83,203); blue streaks at the top left
_add(1624, [P([(60, 143), (120, 140), (190, 141), (214, 143), (222, 152), (220, 166), (211, 172), (220, 180),
               (223, 193), (214, 203), (206, 207), (214, 213), (222, 222), (216, 232), (200, 236), (120, 234),
               (62, 232), (56, 190)]), HD(83, 203, 6, 11)],
     [S([(76, 156), (96, 156)], [4, 4]), S([(90, 171), (112, 173)], [3, 3]), D(145, 181, 4, 6), D(170, 188, 3, 5)])
# 1627 the block slides right: left end at 85 (top) / 118 (bottom), right end at 302 on top, the lower bar to 262
_add(1627, [P([(86, 147), (150, 143), (250, 142), (290, 146), (302, 160), (300, 185), (290, 200), (270, 205),
               (262, 212), (258, 222), (240, 228), (150, 228), (122, 222), (118, 205), (108, 190), (94, 185),
               (84, 175), (80, 160)]), HD(137, 205, 5, 10)],
     [S([(82, 174), (110, 176)], [4, 3]), D(175, 187, 4, 5), D(220, 195, 4, 5), S([(240, 197), (262, 200)], [3, 3])])
# 1630 the left end (with blue) at 125-140 on top, the letters S-O-U show from 160; solid bar 200-375,
# a knob at the top right (375,155), the lower right edge at 362, bottom at 225
_add(1630, [P([(128, 150), (170, 145), (260, 143), (340, 142), (368, 146), (376, 156), (372, 168), (362, 176),
               (362, 200), (355, 214), (340, 223), (300, 226), (230, 227), (205, 226), (205, 200), (200, 168),
               (180, 162), (140, 162)])],
     [S([(126, 155), (142, 155)], [4, 3]), D(200, 154, 4, 3), S([(244, 168), (246, 184)], [3, 3]),
      S([(272, 198), (282, 212)], [3, 3]), D(312, 170, 6, 3)])
# 1633 solid bar 252-432, rounded right end; blue streak at the top left of it
_add(1633, [P([(252, 145), (300, 141), (400, 141), (420, 146), (430, 165), (432, 190), (424, 205), (405, 215),
               (380, 222), (330, 225), (275, 226), (258, 222), (255, 190), (250, 165)])],
     [S([(306, 165), (340, 165)], [4, 4]), D(318, 198, 2, 4)])
# 1636 solid 292-440 (D and F under it), right end rounded; blue at the top right
_add(1636, [P([(292, 146), (330, 142), (420, 142), (434, 146), (441, 160), (441, 196), (434, 214), (420, 226),
               (380, 228), (320, 228), (308, 220), (310, 182), (298, 172)])],
     [S([(382, 154), (418, 154)], [4, 3]), D(240, 222, 3, 2), D(262, 224, 3, 2)])
# 1639 solid 355-465 with a dark notch at (365,178) and a hole at (430,177); a knob at the top right
_add(1639, [P([(352, 145), (400, 142), (455, 142), (466, 150), (465, 163), (458, 170), (458, 196), (452, 214),
               (440, 222), (400, 224), (365, 222), (360, 200), (358, 186)]),
            HP([(352, 172), (372, 170), (382, 178), (370, 186), (352, 186)]), HD(432, 177, 9, 6)],
     [S([(396, 168), (420, 170)], [3, 3]), S([(440, 174), (454, 176)], [3, 3])])
# 1642 two broken bars: the top one (345-470, 143-160) and the lower one (380-465, 180-215), the letters between
_add(1642, [P([(345, 146), (400, 142), (462, 142), (470, 150), (466, 160), (420, 162), (370, 162), (348, 158)]),
            P([(380, 182), (430, 178), (460, 180), (466, 195), (460, 212), (420, 216), (385, 214), (378, 198)])],
     [S([(396, 152), (420, 152)], [3, 3]), S([(398, 192), (440, 196)], [4, 4]), S([(430, 206), (455, 206)], [3, 3])])
# 1645 (read at 2.5x) the bar breaks at the right of the letters: a rounded top piece (440-478, 138-150), an oval
# (474,160), a blob (450-482, 170-200) with blue at its left, a wide bottom piece (415-484, 200-226), small ovals
_add(1645, [P([(441, 142), (450, 138), (474, 138), (479, 144), (474, 151), (450, 151), (442, 148)]), D(474, 160, 3.5, 7),
            P([(450, 172), (470, 169), (482, 176), (483, 192), (476, 201), (456, 201), (449, 190)]),
            P([(415, 202), (440, 199), (470, 202), (482, 206), (484, 216), (474, 224), (440, 226), (416, 224)]),
            D(420, 181, 4, 3.5), D(435, 183, 5, 3.5), D(410, 145, 7, 3), D(430, 145, 2, 2)],
     [S([(447, 180), (448, 198)], [3, 3]), S([(430, 214), (445, 214)], [2, 2])])
# 1648 the same pieces, shrinking: top piece (452-482, 140-156), blob (456-484, 176-204), bottom (416-476, 200-226)
_add(1648, [P([(452, 143), (470, 139), (482, 143), (482, 154), (470, 157), (454, 155)]),
            P([(457, 178), (474, 175), (484, 182), (484, 200), (472, 205), (458, 202), (455, 190)]),
            P([(416, 203), (440, 200), (468, 201), (476, 210), (470, 224), (440, 226), (417, 224)]),
            D(420, 182, 4, 3.5), D(437, 182, 5, 3.5)],
     [S([(445, 147), (450, 147)], [3, 3]), S([(452, 182), (452, 200)], [2.5, 2.5]), S([(428, 214), (444, 214)], [2, 2])])
# 1651 (2.5x) a fingered blob at the top (460-486, 140-156), a body (462-492, 176-200) running down into strands
# (470-480, to 226), a bottom streak (428-462, 212-224) with blue
_add(1651, [P([(460, 146), (466, 139), (472, 143), (478, 138), (486, 142), (484, 152), (474, 156), (462, 155)]),
            P([(463, 178), (478, 175), (491, 180), (492, 194), (484, 200), (480, 214), (478, 226), (472, 226), (470, 204),
               (463, 198)]),
            P([(428, 214), (445, 211), (462, 213), (460, 222), (440, 224), (429, 222)]), D(446, 183, 2.5, 2.5),
            D(453, 181, 2, 2)],
     [S([(465, 182), (468, 200), (472, 222)], [2, 2, 1.5]), S([(432, 218), (450, 218)], [2, 2])])
# 1654 (2.5x) the splash rises: upright fingers (464-490, 142-176), body (462-488, 176-196), strands down to 225,
# the bottom streak (425-470, 213-225)
_add(1654, [P([(466, 176), (464, 160), (468, 143), (472, 150), (474, 162), (478, 145), (482, 142), (484, 160),
               (490, 150), (490, 168), (488, 180), (488, 192), (480, 197), (480, 225), (472, 225), (470, 198),
               (462, 192)]),
            P([(425, 216), (445, 212), (470, 214), (468, 224), (440, 226), (426, 224)])],
     [S([(466, 168), (470, 190), (474, 222)], [2, 2, 1.5]), S([(484, 150), (485, 165)], [1.5, 1.5]),
      S([(430, 219), (452, 219)], [2, 2])])
# 1657 it bursts: spark lines from (470,170), a white drop at (495,165), blue blobs and a blue streak below
_add(1657, [S([(468, 168), (445, 140)], [1.5, 0.6]), S([(472, 166), (482, 135)], [2, 1]), S([(476, 172), (512, 160)], [1.5, 0.6]),
            S([(470, 176), (440, 196)], [1.5, 0.6]), D(495, 166, 7, 6), D(484, 142, 3, 7, 15), D(462, 204, 5, 3)],
     [D(466, 180, 7, 10), D(482, 186, 5, 7), S([(440, 210), (470, 212)], [3, 3])])
# 1660 a thin ring round (470,180) and longer spark strokes, a few blue drops
_add(1660, [R(470, 180, 35, 1.0, 200, 520), S([(500, 142), (520, 116)], [3, 1.5]), S([(450, 150), (425, 140)], [2, 0.8]),
            S([(485, 195), (500, 215)], [2.5, 1]), D(476, 160, 4, 3), D(448, 210, 4, 6)],
     [D(466, 172, 4, 5), D(478, 182, 3, 4), D(460, 218, 3, 3)])
# 1663 the ring thins and opens; specks
_add(1663, [R(472, 180, 40, 0.6, 220, 420), S([(505, 132), (515, 120)], [1.5, 0.8]), D(440, 140, 1.5, 1.5),
            D(496, 200, 2, 3), D(455, 220, 2, 2)])
# 1666 specks only; 1669 gone
_add(1666, [D(470, 138, 1.5, 1), D(500, 150, 1, 1), D(445, 214, 1.5, 1), D(512, 120, 1, 1)])
_add(1669, [])
# hold 1672-1698: clean letters, nothing drawn (the 1669 empty drawing holds)
# Exit (read at 1.6-2x): hollow bubble rings come in at the bottom left and roll right, eating the letters.
# 1699 a dot at (176,233)
_add(1699, [D(176, 232, 1.5, 1.5)])
# 1702 a thick ring (168,211) r 14 with specks inside, a small ring (195,210), a dot
_add(1702, [R(168, 211, 14, 1.6), D(162, 206, 1.5, 1), D(172, 216, 1.5, 1), R(195, 210, 6, 1.4), D(176, 233, 1.5, 1.5)])
# 1705 the rings open and thin: (160,215) r 13, (192,215) r 7, (200,229) r 4, an arc at the left of the I (222,190),
# a small ring below (284,231)
_add(1705, [R(160, 215, 13, 1.0, 0, 300), R(192, 215, 7, 1.5), R(200, 229, 4, 1.2), R(222, 190, 9, 1.4, 120, 260),
            R(284, 231, 6, 1.4), D(296, 228, 1, 1)])
# 1708 rings at (193,192) r 11 and (203,215) r 6 over the I, specks at the left
_add(1708, [R(193, 192, 11, 1.4), R(203, 215, 6, 1.4), D(166, 195, 1.5, 1), D(170, 185, 1, 1.5), D(178, 205, 1, 1),
            R(256, 227, 4, 1.0)])
# 1711 a big ring (190,178) r 18, a ring (205,207) r 11, an open C (240,201) r 15 where the I was
_add(1711, [R(190, 178, 18, 1.2), R(205, 207, 11, 1.4), R(240, 201, 15, 2.0, 100, 260), S([(256, 190), (258, 210)], [2, 1.5]),
            D(380, 236, 2.5, 2.5)])
# 1714 the S-O and I-N-C-L are gone: rings (180,167) r 18, (210,200) r 11, (300,182) r 9, (379,222) r 12, arcs
_add(1714, [R(180, 167, 18, 0.9, 0, 290), R(210, 200, 11, 1.2), R(300, 182, 9, 1.4), R(379, 222, 12, 1.5),
            R(232, 148, 10, 1.6, 180, 300), D(400, 228, 2, 2), D(262, 205, 1.5, 1)])
# 1717 SOUN and INCLU gone: rings (296,177) r 19, (308,201) r 12, a crescent (330,215), (373,212) r 14, (430,203) r 14
_add(1717, [R(296, 177, 19, 1.4), R(308, 201, 12, 1.4), S([(324, 208), (330, 218), (339, 221)], [1, 2.5, 1]),
            R(373, 212, 14, 1.6), R(430, 203, 14, 1.4), D(410, 233, 1.5, 1.5), D(190, 160, 1, 1), D(180, 175, 1, 1)])
# 1720 only F X left: rings (396,193) r 13, (436,180) r 18, (404,210) r 7, specks
_add(1720, [R(396, 193, 13, 1.4), R(436, 180, 18, 1.2), R(404, 210, 7, 1.4), D(310, 200, 1, 1.5), D(300, 210, 1, 1)])
# 1723 the letters gone: rings (395,183) r 22 (thin, broken), (405,206) r 12, a dot (380,158), an arc at the right
_add(1723, [R(395, 183, 22, 1.0, 0, 320), R(405, 206, 12, 1.3), D(380, 158, 3, 2.5), R(448, 168, 14, 1.0, 200, 340)])
# 1726 the last ring breaks into flecks round (398,175)
_add(1726, [R(398, 175, 22, 0.7, 0, 60), R(398, 175, 22, 0.7, 100, 150), R(398, 175, 22, 0.7, 200, 260),
            D(420, 196, 1, 1), D(388, 200, 1, 1)])
_add(1729, [])

TIMES = [round(f / 30.0, 4) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_blue"]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_blue": "#6fd0f6"}
STYLE = "flat"

# The title, letter by letter: Luckiest Guy 46 (chunky rounded caps; line widths 201 and 196 sim px against the
# reference's 199 and 196 read off frame 1680 at 2.4x, letter centres within 1 px). Each letter comes in when the
# bar first covers it and goes when the exit eats it.
_LETTERS = [  # text, cx, cy, in frame, out frame
    ("T", 233.8, 158.5, 1624, 1714), ("Í", 253.0, 158.5, 1624, 1714), ("T", 272.1, 158.5, 1624, 1714),
    ("U", 298.7, 158.5, 1627, 1715), ("L", 323.2, 158.5, 1630, 1716), ("O", 348.0, 158.5, 1630, 1718),
    ("D", 384.8, 158.5, 1633, 1722), ("E", 409.0, 158.5, 1633, 1722),
    ("E", 239.1, 201.0, 1624, 1710), ("J", 261.9, 201.0, 1627, 1711), ("E", 284.8, 201.0, 1627, 1712),
    ("M", 314.1, 201.0, 1630, 1714), ("P", 346.1, 201.0, 1633, 1717), ("L", 370.2, 201.0, 1633, 1718),
    ("O", 395.4, 201.0, 1633, 1720),
]
TITLES = []
for _t, _x, _y, _a, _b in _LETTERS:
    TITLES.append({"text": _t, "cx": _x, "cy": _y, "size_px": 46, "colour": "#ffffff", "t_in": round(_a / 30.0, 4),
                   "t_out": round(_b / 30.0, 4), "font": "Luckiest Guy", "weight": 400, "front": True})
