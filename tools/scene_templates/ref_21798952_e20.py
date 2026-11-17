"""21798952 E20 (full-screen fire wipe: two flaming diagonal streaks sweep over the title, grow to a ring/vortex, then a
star burst and a screen full of yellow flame, 72.1-72.65 s; it then dissolves into red sparks and slivers with a white
lightning doodle), drawing by drawing: 5 drawings (72.1 s on; on ones at 30 fps, here every 3rd-5th frame), read by eye
off the grid and written by hand as closed outlines and holes. Sim px (640x360). Dark red body (DRAWINGS) behind, yellow
(DRAWINGS_yellow) on top, red glow. Rough: the vortex (72.3 s) is two ellipses, the star burst (72.45 s) a lobed blob;
not captured: its tentacles and crescent, the dissolve (72.8-73.3 s: ~60 red slivers and a grey smoke cloud), the white
lightning (footage-like line art, not fire)."""
import math


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


def ELL(cx, cy, rx, ry, n=20):
    return [(round(cx + rx * math.cos(2 * math.pi * i / n)), round(cy + ry * math.sin(2 * math.pi * i / n)))
            for i in range(n)]


TIMES = [72.1, 72.2, 72.3, 72.45, 72.6]

DRAWINGS = [
    # 0  72.100  two flaming streaks from the lower left / lower middle to the upper right
    [P([(8, 300), (60, 240), (120, 170), (180, 110), (225, 72), (245, 68), (250, 85), (235, 110), (190, 160), (130, 225),
        (70, 290), (20, 315)]),
     P([(350, 265), (400, 215), (470, 150), (540, 85), (600, 20), (630, -5), (645, -5), (645, 30), (600, 90), (540, 150),
        (470, 215), (410, 265), (370, 290), (352, 280)])],
    # 1  72.200  the streaks widen into bands
    [P([(-5, 330), (100, 250), (200, 150), (300, 60), (380, -5), (440, -5), (380, 60), (290, 160), (180, 260), (80, 345),
        (20, 365)]),
     P([(200, 365), (300, 310), (400, 250), (500, 170), (570, 90), (620, 20), (645, -5), (645, 60), (600, 130),
        (540, 210), (450, 290), (360, 350), (330, 365)])],
    # 2  72.300  a vortex: a red mass round a ring
    [P(ELL(320, 175, 270, 190))],
    # 3  72.450  the star burst
    [P([(-5, -5), (645, -5), (645, 365), (-5, 365)])],
    # 4  72.600  nearly full screen
    [P([(-5, -5), (645, -5), (645, 365), (-5, 365)])],
]

DRAWINGS_yellow = [
    [P([(30, 295), (90, 230), (150, 170), (205, 100), (235, 82), (215, 120), (160, 185), (100, 255), (45, 300)]),
     P([(370, 262), (430, 205), (500, 140), (570, 70), (625, 5), (630, 25), (580, 95), (510, 165), (440, 225),
        (390, 268)])],
    [P([(20, 325), (110, 245), (215, 145), (320, 48), (370, 10), (310, 95), (205, 195), (100, 285), (40, 335)]),
     P([(230, 355), (320, 305), (415, 250), (510, 170), (580, 85), (630, 20), (645, 10), (640, 70), (580, 145),
        (500, 225), (420, 290), (350, 345)])],
    [P(ELL(310, 170, 200, 135)), HP(ELL(310, 160, 85, 78))],
    [P([(20, 90), (120, 60), (200, 100), (300, 70), (400, 60), (500, 90), (580, 120), (645, 100), (645, 330), (560, 310),
        (460, 340), (340, 330), (240, 355), (120, 330), (60, 300), (10, 250)])],
    [P([(-5, 5), (645, 5), (645, 180), (560, 200), (540, 260), (520, 320), (440, 365), (200, 365), (120, 330),
        (-5, 300)])],
]

COLOURS = {"DRAWINGS": "#ee1a0a", "DRAWINGS_yellow": "#ffff10"}
STYLE = "flat"
GLOW = ("#ff2a10", 8, 0.5)
