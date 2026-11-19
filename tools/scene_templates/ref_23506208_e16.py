"""23506208 E16 (Transición: manchas grises), drawing by drawing (frames 1457 on, 48.567 s, on ones), read by eye off
the grid and written by hand. Sim px. --box 0,0,640,360.
STATUS: in progress -- drawings 0-5 (frames 1457-1462: the first grey speck growing in the middle) done and checked
on a zoomed grid and a full-frame side-by-side (1462's three small specks found that way); RESUME AT FRAME 1463
(48.767 s), reading each frame full frame from there on (the specks spread over the whole screen).
Plan from the contact sheet (1464-1511): over the light pink left by E15, grey spatter blobs and specks multiply round
the middle speck (1463-1479), spread into a grey sheet with round light-pink and white holes (1480-1487), white blobs
open inside the grey and grow (1484-1495) until the screen is white with grey edges and grey round-holed bays at the
right (1495-1503); the last grey leaves at the right edge about 1504-1506. From ~1505 the small blue and red drop at
the bottom (x ~300) is E17, not this element. Every frame is its own drawing (ref_frames lists no holds 1457-1515).
Lists (back to front): DRAWINGS (the grey), DRAWINGS_white (the white blobs over it). The light pink #f5c5fc is the
screen left by E15, not drawn. Grey read off the frame: #b5b5b5.
Text: none."""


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


FRAMES = list(range(1457, 1463))
TIMES = [round(f / 30.0, 4) for f in FRAMES]

GREY = [
    # 0  (1457) a grey speck in the middle
    [D(322, 187, 5, 6.5, 0.5)],
    # 1  (1458)
    [D(320, 190, 6, 7.5, 0.4)],
    # 2  (1459)
    [D(318, 191, 8, 6, -0.5)],
    # 3  (1460)
    [D(317, 191, 10, 6.5, -0.3)],
    # 4  (1461)
    [D(317, 191, 11.5, 8, -0.2)],
    # 5  (1462)
    [D(317, 192, 12.5, 9, -0.3), D(405, 203, 2, 1.5), D(275, 237, 4, 2.5, -0.2), D(317, 235, 1.5, 1)],
]

WHITE = [
    # 0
    [],
    # 1
    [],
    # 2
    [],
    # 3
    [],
    # 4
    [],
    # 5  a white dot below left of the speck
    [D(303, 203, 1.2, 1.2)],
]

DRAWINGS = GREY
DRAWINGS_white = WHITE
ORDER = ["DRAWINGS", "DRAWINGS_white"]   # back to front
COLOURS = {"DRAWINGS": "#b5b5b5", "DRAWINGS_white": "#ffffff"}
STYLE = "flat"
