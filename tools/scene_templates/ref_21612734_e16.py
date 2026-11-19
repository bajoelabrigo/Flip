"""21612734 E16 (Transicion: franjas blancas y negras), drawing by drawing. STATUS: IN PROGRESS - 4 of about 33
drawings done (frames 1017-1020, 33.9 s on, on ones: every frame 1017-1050 is a new drawing). RESUME FROM FRAME 1021.
Read by eye off the grid and written by hand as outlines. Sim px. --box 0,0,640,360 (detail box 0,90,240,360 at
scale 2 for 1017-1020; 200,250,440,310 for the tip of the low tongue at 1020).
What happens (from the contact sheet): white horizontal tongues shoot in from the left over the light-blue page with
the text (1017-1032), joining into a white sheet with blue bays and blue drops along its rows; from ~1028 black
tongues shoot in from the left on top of the white in the same way (1028-1045) and leave a black page with white
drops in rows, on which the colour demo (E17 on) appears.
Lists: DRAWINGS = the white tongues; DRAWINGS_black = the black tongues (drawn on top), empty so far.
No text of its own (the TITLES of E15 are covered by the white from ~34.2 s).
Not captured yet: everything from 1021 on."""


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


W = {}
WB = {}
W[1017] = [P([(-5, 100), (10, 100), (25, 102), (33, 106), (25, 108), (10, 109), (-5, 109)]),
           P([(-5, 272), (20, 273), (45, 275), (62, 278), (45, 280), (20, 282), (-5, 283)])]
W[1018] = [P([(-5, 98), (23, 101), (58, 105), (75, 108), (58, 110), (28, 112), (8, 117), (-5, 121)]),
           P([(-5, 270), (23, 265), (43, 266), (68, 272), (98, 277), (125, 280), (98, 281), (68, 285), (38, 288),
              (8, 287), (-5, 286)])]
W[1019] = [P([(-5, 98), (30, 104), (60, 104), (85, 105), (102, 108), (85, 110), (55, 113), (30, 114), (10, 118),
              (-5, 122)]),
           D(2, 203, 8, 2.5),
           P([(-5, 263), (30, 260), (60, 264), (90, 270), (120, 275), (150, 276), (177, 278), (150, 281), (120, 285),
              (85, 289), (50, 292), (20, 292), (-5, 291)])]
W[1020] = [P([(-5, 98), (38, 100), (78, 100), (118, 103), (165, 108), (128, 113), (88, 117), (48, 118), (23, 120),
              (8, 125), (-5, 128)]),
           P([(-5, 197), (8, 197), (23, 196), (43, 200), (23, 201), (8, 205), (-5, 208)]),
           P([(-5, 260), (38, 257), (78, 258), (118, 263), (158, 270), (198, 278), (238, 282), (208, 285), (173, 290),
              (138, 293), (98, 297), (58, 299), (23, 297), (-5, 293)])]

FRAMES = sorted(W)
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [W[f] for f in FRAMES]
DRAWINGS_black = [WB.get(f, []) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff", "DRAWINGS_black": "#000000"}
