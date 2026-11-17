"""21798952 E14 (a bonfire cone of flame, 37.0-38.0 s: it lights, the tips flicker, then it holds), drawing by drawing: 4
drawings (37.05 s on; on ones at 30 fps, here every 5th-9th frame), read by eye off the grid and written by hand as closed
outlines. Sim px (640x360). Red outer flame (DRAWINGS) and yellow body (DRAWINGS_yellow), red glow. The base is flat at
y 267 (a thin dark-red line on the ground). Not captured: the loose yellow/red sparks floating off the sides, the
in-between flicker frames, the white matte copy of the cone that follows at 38-38.9 s (a matte of this one)."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [37.05, 37.2, 37.5, 37.8]

DRAWINGS = [
    [P([(252, 267), (262, 250), (275, 235), (285, 220), (295, 190), (302, 160), (300, 143), (310, 148), (318, 160),
        (325, 150), (333, 150), (338, 165), (345, 185), (355, 215), (365, 235), (375, 250), (382, 262), (380, 267)])],
    [P([(252, 267), (265, 245), (278, 225), (288, 200), (298, 172), (308, 150), (315, 135), (320, 150), (325, 142),
        (332, 150), (340, 138), (345, 160), (355, 195), (365, 225), (378, 252), (388, 264), (385, 267)])],
    [P([(252, 267), (268, 250), (285, 225), (298, 195), (308, 170), (316, 150), (322, 162), (330, 158), (338, 175),
        (346, 200), (358, 228), (370, 248), (382, 262), (380, 267)])],
    [P([(257, 267), (268, 250), (278, 225), (290, 200), (300, 175), (308, 160), (312, 150), (318, 168), (324, 160),
        (328, 148), (334, 165), (340, 190), (350, 215), (362, 238), (372, 252), (380, 264), (376, 267)])],
]

DRAWINGS_yellow = [
    [P([(262, 265), (275, 245), (290, 225), (302, 205), (312, 188), (318, 178), (325, 190), (331, 181), (338, 200),
        (345, 225), (355, 245), (365, 262), (362, 265)])],
    [P([(262, 265), (285, 235), (300, 205), (310, 185), (316, 170), (322, 180), (328, 172), (334, 185), (342, 215),
        (355, 245), (368, 265)])],
    [P([(268, 265), (285, 240), (298, 215), (310, 195), (318, 180), (324, 195), (330, 185), (336, 205), (345, 228),
        (358, 250), (368, 265)])],
    [P([(270, 265), (285, 240), (298, 215), (308, 195), (313, 180), (320, 200), (327, 178), (335, 205), (342, 230),
        (355, 252), (365, 265)])],
]

COLOURS = {"DRAWINGS": "#f21a0a", "DRAWINGS_yellow": "#ffff10"}
STYLE = "flat"
GLOW = ("#ff2a10", 8, 0.5)
