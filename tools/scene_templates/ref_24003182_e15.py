"""24003182 E15 (Transición: rayas blancas en abanico), drawing by drawing. STATUS: IN PROGRESS - 3 drawings read
(1168-1170, #0-#2), each from its own 2.5x grid crop; no overlay check yet. NOT DONE: drawings 1171 to the last black
speck (~1203; check 1204 at grid scale) - RESUME AT 1171; then the overlay passes.
What happens (from a 0.4x look at 1166-1201): on the black SOUND FX page (footage = a hole), white curved stripes
with round tips fan in from the left edge (1168 first, three tongues), grow longer and more of them until the white
covers the left (1176), then most of the frame; the black left between the stripes thins into curved bands and
drops that drift right and shrink to specks (still some at 1201). E16's violet splat starts over the white at 1191
(not part of this element).
On ones at 24 fps (one drawing per frame). 1167 is the clean black page; 1168 is the first drawing.
Lists: DRAWINGS = the white (#ffffff, flat); the black page and its text are footage (from ~1176 on: P(FULL) with the
black bands and drops as holes).
Text: the SOUND / FX / INCLUDED title of E14 (TITLES in ref_24003182_e14.py) stays on the black page and is covered
by the white stripes (under the white); not repeated here.
Read by eye off 2.5-4x image grids (ref_overlay frame reader) and written by hand. Sim px. --box 0,0,640,360."""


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


FULL = [(-14, -14), (654, -14), (654, 374), (-14, 374)]

DRAWINGS = [
    # 0  (1168) three round white tips come in at the left edge (y 135, 255, 352)
    [P([(-14, 122), (0, 126), (5, 132), (6, 140), (3, 148), (0, 152), (-14, 156)]),
     P([(-14, 240), (0, 243), (8, 242), (15, 245), (19, 252), (18, 262), (12, 270), (5, 278), (0, 282), (-14, 286)]),
     P([(-14, 345), (0, 348), (7, 347), (12, 352), (10, 360), (8, 374), (-14, 374)])],
    # 1  (1169) the three tips grow into curved stripes leaning up-right (tips 26,115; 38,227; 26,327)
    [P([(-14, 122), (0, 120), (4, 119), (12, 116), (20, 114), (26, 115), (27, 120), (22, 128), (14, 136), (6, 146),
        (0, 156), (-14, 165)]),
     P([(-14, 246), (0, 242), (4, 240), (12, 236), (22, 230), (30, 226), (38, 227), (42, 234), (40, 242), (32, 250),
        (22, 260), (12, 272), (4, 280), (0, 284), (-14, 292)]),
     P([(-14, 346), (2, 338), (8, 332), (16, 326), (26, 327), (27, 334), (22, 344), (16, 354), (12, 362), (8, 374),
        (-14, 374)])],
    # 2  (1170) the stripes run further up-right (tips 46,94; 72,196; 42,300)
    [P([(-14, 118), (0, 114), (12, 106), (24, 100), (36, 95), (46, 94), (56, 97), (60, 104), (58, 112), (50, 118),
        (40, 126), (28, 136), (16, 146), (4, 156), (0, 160), (-14, 170)]),
     P([(-14, 244), (0, 238), (16, 222), (32, 210), (48, 201), (62, 196), (72, 196), (78, 204), (76, 214), (68, 221),
        (56, 230), (44, 240), (32, 252), (20, 264), (8, 276), (0, 282), (-14, 290)]),
     P([(-14, 342), (0, 336), (12, 320), (24, 308), (34, 301), (42, 300), (48, 304), (47, 312), (40, 322), (32, 334),
        (24, 348), (18, 360), (14, 374), (-14, 374)])],
]

FRAMES = list(range(1168, 1168 + len(DRAWINGS)))
TIMES = [round(f / 24.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
ORDER = ["DRAWINGS"]
