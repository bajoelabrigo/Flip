"""39634167 E03 (Título: mancha que corre y se deshace en puntos, bañera), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 40,100,500,260. 30 fps: on twos at first (342, 344, 346 each held two frames), then
on ones (348, 349, 350 held to 351, 352 held to 353, 354-364), gone at 365.
STATUS: done -- 19 entries. Read at 1.6-2.4x grid crops (1.2-1.7x for the specks), each checked with the red outline
on its frame; accepted at about +-5 px.
What happens: a fat cyan streak appears whole from the left edge to a round head (342, x 46-294, y 140-219); the head
swells and the tail shortens, a lobe hangs under the head (344, x 139-411, y 128-243); one big lumpy blob with a tongue
left over «VANISH» and a hole (346, x 236-450); it opens round the letters of «INTO» (348-349); breaks into round lumps
(350) and dots (352) that shrink and drift right (354-357); a spray of small drops and specks (358-364) round x 390-495;
gone at 365.
Against the LIST: the streak starts at the left edge (x ~46, 1080p ~140), not at 200; on twos only to 347, then on ones;
the specks last to 364 (12.13), gone at 365 (12.17), not 11.97/12.00; no darker patch is a big clear shape here
(DRAWINGS_dark kept empty).
Lists (back to front): DRAWINGS (#86e4fa, the flat cyan), DRAWINGS_dark (#3c8cb0, empty).
Text (TITLES, behind the blob): «VANISH INTO» / «THIN AIR», pale yellow #fdf596 condensed hand-drawn caps (Amatic SC
700, size from the cap height 34 / 32 sim px assuming caps ~0.7 em -- recheck in the window), centres (311,165),
(314.5,217); each with a dark #2a2418 shadow 2.5 px down-right drawn first. t_in 11.4667 / 11.5333 (344 / 346), held to
the cut at 13.0 (frame 390).
Not captured: the faint lighter rim inside the blob, the letter-shaped openings as the blob parts round «INTO» at 348-349
(one hole round the letters), the small specks under ~1 px, the slight differences between 352 and 353 (one drawing),
the soft blur of the shadow.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («VANISH INTO / THIN AIR») is not copied: the
titles say «DESAPARECE / EN EL AIRE» (Spanish sample text the user edits) at the same place; sizes and letter
positions refitted to the old line widths (measured with PIL on the same font). Everything above about the text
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




FRAMES = [342, 344, 346, 348, 349, 350, 352, 354, 355, 356, 357, 358, 359, 360, 361, 362, 363, 364, 365]
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [
    # 0  (342) a fat cyan streak whole from the left edge to a round head
    [P([(46, 175), (50, 161), (67, 159), (83, 157), (106, 155), (122, 158), (133, 163), (150, 162), (161, 158),
        (169, 149), (183, 144), (217, 141), (250, 140), (272, 142), (283, 149), (292, 163), (294, 180), (292, 197),
        (283, 208), (267, 213), (250, 216), (233, 219), (217, 216), (208, 208), (189, 199), (161, 192), (133, 191),
        (106, 190), (83, 192), (67, 194), (50, 188)])],
    # 1  (344) the head swells, the tail shortens; a lobe hangs under the head
    [P([(139, 169), (155, 160), (180, 157), (205, 160), (224, 165), (255, 163), (264, 148), (274, 135), (292, 129),
        (330, 128), (361, 129), (386, 138), (405, 157), (411, 175), (410, 190), (406, 210), (391, 229), (368, 241),
        (337, 243), (306, 241), (283, 233), (279, 222), (283, 210), (300, 200), (308, 194), (286, 191), (255, 194),
        (230, 198), (211, 191), (192, 188), (167, 188), (149, 185), (139, 179)])],
    # 2  (346) one big blob with a lumpy front over the words, a tongue left over «VANISH», a footage hole in it
    [P([(236, 174), (250, 163), (270, 160), (294, 161), (312, 157), (318, 146), (312, 136), (325, 125), (344, 120),
        (360, 116), (371, 114), (394, 116), (412, 125), (430, 136), (444, 150), (450, 168), (448, 191), (439, 209),
        (430, 227), (416, 241), (398, 248), (371, 251), (344, 250), (332, 241), (330, 227), (339, 216), (355, 214),
        (371, 210), (371, 200), (353, 193), (350, 182), (335, 177), (323, 182), (312, 191), (303, 193), (289, 187),
        (270, 188), (250, 189)]),
     HP([(341, 139), (353, 136), (371, 139), (378, 148), (373, 159), (357, 161), (344, 157)]), D(175, 176, 4, 3)],
    # 3  (348) the blob goes lumpy and opens round the letters of «INTO»
    [P([(298, 173), (307, 164), (321, 159), (325, 150), (321, 139), (325, 130), (337, 123), (348, 125), (357, 123),
        (371, 118), (380, 115), (398, 114), (416, 118), (430, 125), (444, 134), (457, 145), (464, 159), (462, 173),
        (455, 180), (464, 184), (471, 195), (466, 214), (453, 225), (439, 230), (430, 236), (416, 243), (398, 250),
        (380, 250), (366, 245), (360, 236), (364, 223), (375, 214), (389, 209), (378, 202), (371, 195), (350, 196),
        (335, 195), (318, 193), (300, 186)]),
     HP([(341, 141), (362, 143), (385, 139), (396, 145), (398, 164), (394, 180), (387, 189), (371, 191), (360, 184),
         (348, 177), (341, 164)]),
     HP([(421, 178), (432, 174), (440, 182), (437, 195), (425, 198), (420, 188)]), HD(391, 130, 6, 3),
     D(364, 198, 2, 2)],
]
# 4  (349) as 348 (the outline barely moved), a second hole opens under the letters
DRAWINGS.append(DRAWINGS[3] + [HP([(355, 208), (375, 203), (395, 210), (392, 225), (372, 230), (357, 222)])])
# 5  (350) the blob breaks into round lumps and dots round the letters
DRAWINGS.append([
    D(345, 137, 9, 8), D(331, 129, 3, 4), D(396, 120, 14, 10),
    P([(410, 125), (420, 119), (432, 121), (441, 135), (453, 140), (464, 146), (468, 162), (462, 173), (445, 171),
       (437, 177), (424, 175), (420, 167), (414, 156), (410, 146)]),
    P([(368, 162), (378, 150), (393, 148), (403, 154), (416, 162), (424, 171), (422, 183), (410, 185), (395, 181),
       (382, 183), (370, 179)]),
    D(461, 190, 16, 13),
    P([(399, 204), (412, 198), (428, 202), (445, 198), (462, 200), (480, 206), (482, 221), (472, 233), (457, 237),
       (441, 240), (432, 246), (420, 248), (403, 248), (389, 244), (380, 237), (387, 225), (401, 221), (403, 212)]),
    HD(420, 233, 4, 7), HD(437, 222, 6, 3),
    D(383, 193, 4, 5), D(374, 119, 2, 2), D(403, 142, 3, 3)])
# 6  (352) (350 held through 351) the lumps split into round dots
DRAWINGS.append([
    D(402, 118, 7, 8), D(391, 115, 3, 3), D(345, 131, 3, 4), D(410, 140, 3, 3), D(424, 131, 11, 11),
    D(458, 155, 11, 15), D(447, 152, 8, 7), D(428, 170, 13, 10), D(410, 165, 4, 4),
    P([(455, 185), (470, 180), (480, 190), (482, 210), (483, 230), (475, 242), (460, 244), (452, 232), (455, 215),
       (452, 200)]),
    D(422, 210, 8, 14), D(442, 238, 11, 11), D(370, 228, 8, 9), D(368, 245, 6, 5), D(401, 236, 8, 8),
    D(415, 245, 5, 4), D(368, 200, 2, 2)])
# 7  (354) (352 held through 353) the dots shrink and drift right
DRAWINGS.append([
    D(400, 114, 6, 6), D(427, 131, 8, 10), D(455, 152, 11, 14), D(432, 168, 9, 6), D(423, 210, 7, 13),
    P([(460, 186), (475, 183), (488, 192), (490, 215), (487, 235), (475, 242), (462, 238), (457, 220), (460, 200)]),
    D(402, 227, 6, 9), D(372, 229, 7, 7), D(369, 245, 6, 5), D(442, 226, 6, 8), D(409, 245, 6, 5)])
# 8  (355) smaller
DRAWINGS.append([D(402, 117, 3, 4), D(429, 123, 4, 5), D(450, 152, 4, 12), D(463, 175, 3, 3), D(475, 212, 8, 20),
                 D(430, 216, 6, 14), D(394, 236, 6, 5), D(415, 240, 6, 5)])
# 9  (356) the dots again a touch bigger (the pack alternates two drawings here)
DRAWINGS.append([D(399, 116, 4, 6), D(425, 134, 6, 8), D(467, 159, 6, 12), D(423, 211, 8, 14), D(479, 213, 10, 25),
                 D(456, 224, 8, 6), D(400, 232, 6, 6), D(421, 246, 6, 5), D(371, 240, 6, 6)])
# 10 (357) a few thin dots left at the right
DRAWINGS.append([D(475, 159, 4, 8), D(479, 213, 7, 22), D(429, 209, 4, 8), D(408, 240, 4, 6), D(432, 170, 3, 3)])
# 11 (358) a spray of small drops and specks drifting right
DRAWINGS.append([D(441, 127, 3, 5), D(472, 160, 4, 6), D(406, 165, 3, 5), D(447, 154, 2, 3), D(428, 177, 2, 2),
                 D(441, 177, 2, 2), D(483, 188, 2, 3), D(485, 208, 5, 9), D(431, 208, 3, 5), D(477, 231, 4, 4),
                 D(446, 237, 4, 5), D(387, 231, 3, 2), D(418, 242, 2, 2)])
# 12 (359) the drops thin to specks
DRAWINGS.append([D(447, 131, 2, 4), D(408, 158, 2, 3), D(489, 208, 3, 6), D(432, 204, 2, 4), D(451, 238, 2, 4),
                 D(482, 235, 2, 3), D(443, 177, 2, 2)])
# 13 (360)
DRAWINGS.append([D(446, 129, 2, 4), D(476, 162, 2.5, 5), D(444, 178, 2.5, 2), D(409, 170, 1.5, 3),
                 D(491, 211, 3, 6), D(491, 202, 1.5, 3), D(482, 232, 2, 3), D(450, 241, 2, 4), D(432, 205, 2, 4)])
# 14 (361)
DRAWINGS.append([D(479, 169, 1.5, 3), D(447, 135, 1.5, 3), D(433, 208, 1.5, 3), D(491, 212, 2, 4), D(483, 235, 2, 3),
                 D(451, 242, 1.5, 3), D(387, 235, 1.5, 1.5)])
# 15 (362)
DRAWINGS.append([D(447, 131, 1, 3), D(477, 166, 1.5, 3), D(445, 179, 1.5, 1.5), D(433, 207, 1.5, 3),
                 D(493, 217, 2, 4), D(483, 234, 2, 2), D(451, 241, 1, 3)])
# 16 (363)
DRAWINGS.append([D(432, 208, 1.5, 2.5), D(493, 219, 1.5, 3), D(451, 242, 1, 2), D(462, 169, 1, 1)])
# 17 (364) the last specks
DRAWINGS.append([D(478, 167, 1, 2), D(494, 219, 1, 3), D(452, 241, 1, 2), D(434, 207, 1, 1)])
# 18 (365) gone
DRAWINGS.append([])
DRAWINGS_dark = [[] for _ in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_dark"]   # back to front
COLOURS = {"DRAWINGS": "#86e4fa", "DRAWINGS_dark": "#3c8cb0"}
STYLE = "flat"

# The two lines sit behind the blob (seen where it opens). Each line: its soft dark shadow down-right first, then the
# pale yellow letters. Condensed hand-drawn caps: Amatic SC 700 (as E01).
_T = [("DESAPARECE", 311, 165, 48.5, 11.4667), ("EN EL AIRE", 314.5, 217, 39, 11.5333)]
TITLES = []
for _txt, _cx, _cy, _sz, _tin in _T:
    TITLES.append({"text": _txt, "cx": _cx + 2.5, "cy": _cy + 2.5, "size_px": _sz, "colour": "#2a2418", "t_in": _tin,
                   "t_out": 13.0, "font": "Amatic SC", "weight": 700})
    TITLES.append({"text": _txt, "cx": _cx, "cy": _cy, "size_px": _sz, "colour": "#fdf596", "t_in": _tin,
                   "t_out": 13.0, "font": "Amatic SC", "weight": 700})

# Weight (second pass 2026-12-02): the reference letters' strokes are ~0.10 em thick (stems measured on 3.5-4x crops of
# E01 and E04), Amatic SC 700's are 0.052 em, so it read too thin: every TITLE (letters and shadow) gets an outside
# stroke in its own colour of 0.026 x the old size (sim px) and the size drops to 0.93x, which keeps the cap height.
for _t in TITLES:
    _s0 = _t["size_px"]
    _t["size_px"] = round(_s0 * 0.93, 2)
    _t["stroke"] = (round(_s0 * 0.0773, 2), _t["colour"])
