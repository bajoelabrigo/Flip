"""21798952 E18 (a flying fireball that streaks across the title from left to right, 65.0-65.2 s), drawing by drawing: 3
drawings (65.0 s on; on ones at 30 fps, here every 3rd frame), read by eye off the grid and written by hand as closed
outlines. Sim px (640x360). Dark red rim (DRAWINGS), yellow body (DRAWINGS_yellow), red glow. Not captured: the frames
in between (it leaves in ~0.25 s), the tiny specks it sheds. The title text is a text clip: "UNIQUE" white + "SOUND FX"
yellow bold ~20 px at y 160, "INCLUDED" white bold ~34 px at y 195, centred at x 320, from 65.2 s to 68.5 s."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [65.0, 65.1, 65.2]

DRAWINGS = [
    [P([(100, 185), (140, 180), (180, 170), (230, 158), (270, 152), (295, 158), (302, 172), (298, 192), (280, 205),
        (240, 200), (200, 195), (150, 192)])],
    [P([(165, 190), (210, 180), (260, 170), (330, 150), (400, 138), (450, 132), (490, 140), (512, 165), (505, 195),
        (480, 212), (440, 215), (400, 208), (350, 205), (290, 205), (230, 198)])],
    [P([(420, 185), (460, 180), (500, 160), (520, 158), (535, 175), (530, 195), (510, 205), (480, 212), (450, 205),
        (430, 195)])],
]

DRAWINGS_yellow = [
    [P([(130, 185), (180, 178), (230, 168), (270, 165), (292, 172), (290, 190), (270, 198), (230, 192), (180, 190)])],
    [P([(330, 170), (380, 160), (430, 155), (470, 158), (498, 170), (492, 195), (460, 205), (420, 205), (370, 198)])],
    [P([(470, 185), (500, 170), (520, 172), (526, 185), (515, 198), (495, 200), (480, 198)])],
]

COLOURS = {"DRAWINGS": "#f21a0a", "DRAWINGS_yellow": "#ffff10"}
STYLE = "flat"
GLOW = ("#ff2a10", 6, 0.45)
