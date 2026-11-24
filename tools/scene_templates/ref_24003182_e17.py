"""24003182 E17 (Transición: remolino negro y blanco), drawing by drawing. STATUS: IN PROGRESS - 2 drawings done, #0-#1
(frames 1227-1228), each read from its own 3x grid crop and checked twice with red overlays (#1:
the upper arms sit ~2-3 px high/wide; fix in the second pass). RESUME AT FRAME 1229 (#2):
append one drawing per frame to DRAWINGS (on ones at 24 fps). Seen on a 0.42x look for what is left: the black star of
six arms grows and its arms curl into a swirl (1229-1238) out to the edges; a white star lands in the centre at ~1240
and spins out in white swirl arms (its own list DRAWINGS_white, drawn over the black), white covers with black specks
that fade (E17 ends about 1270, 52.92 s; find the last frame frame by frame). Black specks fly off the arms from ~1234.
What happens: over E16's light violet page (#4a4299, its last drawing 1239 is all light violet) a black splat star
lands at the centre (325,183) at 1227 and spins out in swirl arms.
Lists back to front: DRAWINGS = the black swirl (#000000); DRAWINGS_white (to add from ~1240) = the white swirl.
Read by eye off 3x image grids (ref_overlay frame reader) and written by hand. Sim px. --box 0,0,640,360."""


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


DRAWINGS = [
    # 0 (1227) a black star of six short arms lands at the centre
    [D(324, 182, 12, 12),
     S([(325, 180), (325, 160), (326, 148)], [8.5, 6.5, 6]),
     S([(320, 178), (305, 172), (296, 168)], [9.5, 8.5, 7.5]),
     S([(330, 180), (345, 174), (355, 170)], [9.5, 8.5, 7.5]),
     S([(318, 188), (305, 196), (294, 202)], [8.5, 7.5, 6]),
     S([(323, 190), (322, 205), (320, 214)], [8.5, 7.5, 6.5]),
     S([(330, 188), (342, 197), (350, 205)], [8.5, 7.5, 6.5])],
    # 1 (1228) the arms grow longer with round ends
    [D(325, 183, 16, 15),
     S([(325, 175), (325, 152), (326, 138)], [10, 8.5, 7.5]),
     S([(318, 180), (295, 168), (275, 158), (270, 155)], [10, 9.5, 10.5, 10]),
     S([(333, 180), (355, 170), (375, 162), (385, 157)], [10, 9, 10, 11]),
     S([(315, 188), (298, 197), (282, 205), (274, 210)], [10, 9.5, 10.5, 10]),
     S([(325, 195), (322, 212), (317, 228), (315, 233)], [10, 9, 9.5, 8]),
     S([(332, 192), (345, 203), (355, 215)], [10, 10, 10])],
]

FRAMES = list(range(1227, 1227 + len(DRAWINGS)))
TIMES = [round(f / 24.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#000000"}
ORDER = ["DRAWINGS"]
