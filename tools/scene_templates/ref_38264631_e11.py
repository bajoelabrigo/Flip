"""38264631 E11 (Acción: bocanadas de humo blanco -- beside the dancer's raised fist a flat white smoke puff bursts out
in one drawing, stretches up and to the right into a winged cloud, tears into three puffs that drift right and
shrink, and the last two specks go out by the chimney), drawing by drawing: 6 drawings every 1/30 s (17.1667 s on,
on ones), read by eye off a 1.6x grid of --box 340,20,540,140 and written by hand. One flat white list, no glow.
--box 340,20,540,140. Sim px.

Text: none.

Not captured: nothing of note (the cyan energy round the dancer that starts right after is another element)."""


def S(pts, hws):
    return ("s", pts, hws)


def D(cx, cy, rx, ry, ang=0.0):
    return ("d", cx, cy, rx, ry, ang)


def HS(pts, hws):
    return ("hs", pts, hws)


def HD(cx, cy, rx, ry, ang=0.0):
    return ("hd", cx, cy, rx, ry, ang)


def P(outline):
    return ("p", outline)


def HP(outline):
    return ("hp", outline)


TIMES = [17.1667, 17.2, 17.2333, 17.2667, 17.3, 17.3333]

DRAWINGS = [
    # 0 a white puff bursts out beside the fist (a grey bay at its left)
    [P([(358, 28), (372, 25), (385, 32), (390, 50), (395, 62), (410, 66), (430, 70), (445, 80), (448, 95), (440, 108),
        (425, 120), (418, 130), (420, 145), (410, 150), (390, 150), (375, 148), (362, 140), (358, 128), (375, 125),
        (378, 112), (372, 100), (358, 95), (352, 70), (355, 45)])],
    # 1 it stretches up and to the right into a winged cloud, with a grey bay under its neck
    [P([(362, 22), (395, 15), (415, 18), (425, 30), (425, 50), (440, 55), (470, 50), (495, 52), (503, 62), (500, 80),
        (490, 95), (470, 105), (450, 112), (425, 118), (410, 118), (405, 108), (415, 98), (408, 90), (395, 90),
        (388, 80), (385, 62), (370, 50), (360, 38)])],
    # 2 it tears into three puffs
    [P([(378, 20), (405, 20), (400, 26), (385, 26)]),
     P([(412, 46), (420, 42), (432, 43), (437, 48), (430, 53), (416, 54)]),
     P([(461, 52), (480, 48), (500, 45), (515, 48), (521, 58), (518, 72), (510, 82), (495, 88), (475, 89), (465, 82),
        (470, 72), (462, 62)]),
     P([(455, 94), (465, 92), (472, 100), (470, 110), (460, 115), (442, 117), (440, 112), (452, 106)])],
    # 3 they drift right and shrink
    [D(429, 45, 5, 3),
     P([(495, 52), (510, 47), (522, 50), (527, 62), (520, 75), (510, 82), (500, 78), (495, 68)]),
     P([(463, 108), (470, 100), (477, 102), (472, 112), (465, 114)])],
    # 4
    [D(433, 40, 3, 2.5),
     P([(510, 60), (520, 55), (530, 58), (531, 68), (522, 75), (512, 72)]),
     D(475, 108, 2.5, 1.5)],
    # 5 last specks
    [D(440, 39, 2, 1.5), D(527, 64, 6, 5)],
]

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
