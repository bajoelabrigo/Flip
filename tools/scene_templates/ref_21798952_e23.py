"""21798952 E23 (a small spiky fireball that flies to the right over the footage with a thin glowing trail, 13.5-14.0 s,
after the big flame wipe), drawing by drawing: 3 drawings (13.5 s on; on ones at 30 fps, here every 8th frame), read by
eye off the grid and written by hand as closed outlines. Sim px (640x360). Dark red rim (DRAWINGS), yellow body
(DRAWINGS_yellow), red glow. Not captured: the long light trail and the ring it makes (footage), the red specks round
it, the frames in between, and the flame head that leaves the frame at the right edge at 14.85 s."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [13.5, 13.75, 14.0]

DRAWINGS = [
    [P([(243, 60), (250, 45), (262, 38), (275, 38), (285, 42), (300, 40), (306, 48), (302, 62), (300, 75), (305, 82),
        (290, 82), (280, 78), (268, 86), (256, 80), (250, 72)]),
     P([(298, 93), (290, 98), (284, 108), (282, 120), (288, 125), (298, 118), (292, 112), (294, 100)])],
    [P([(302, 56), (310, 45), (320, 42), (326, 48), (325, 62), (322, 72), (310, 72), (305, 64)]),
     P([(280, 60), (286, 50), (293, 48), (295, 58), (290, 70), (282, 68)])],
    [P([(372, 76), (378, 68), (388, 62), (398, 62), (403, 68), (402, 80), (396, 85), (384, 84), (376, 82)])],
]

DRAWINGS_yellow = [
    [P([(250, 58), (258, 48), (270, 48), (285, 52), (298, 50), (298, 60), (292, 68), (290, 75), (278, 70), (268, 78),
        (258, 72)])],
    [P([(310, 52), (318, 48), (320, 60), (318, 66), (310, 64)])],
    [P([(379, 74), (387, 68), (396, 68), (398, 76), (392, 80), (384, 78)])],
]

COLOURS = {"DRAWINGS": "#f21a0a", "DRAWINGS_yellow": "#ffff10"}
STYLE = "flat"
GLOW = ("#ff2a10", 4, 0.4)
