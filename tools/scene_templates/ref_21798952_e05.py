"""21798952 E05 (huge flame blob that billows over the picture with a hole where the ball shows, 15.2-15.3 s), drawing
by drawing: 2 drawings (15.2 s on; on ones at 30 fps, here every 3rd frame), read by eye off the grid and written by
hand as one closed outline with a hole per tone. Sim px (640x360). Dark red rim (DRAWINGS), yellow body (DRAWINGS_yellow),
red glow. Not captured: the frames around it (the blob grows from 15.1 and leaves by 15.45 s), the sparkle footage."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


TIMES = [15.2, 15.3]

DRAWINGS = [
    # 0  15.200  the blob fills the right of the picture; the ball shows in a hole at the lower right
    [P([(210, 105), (260, 92), (330, 68), (380, 36), (430, 22), (482, 32), (505, 62), (545, 82), (600, 106), (645, 116),
        (645, 365), (95, 365), (118, 342), (178, 312), (238, 262), (296, 212), (336, 172), (332, 130), (285, 118)]),
     HP([(412, 250), (426, 198), (472, 168), (530, 166), (578, 196), (600, 240), (588, 288), (548, 326), (492, 338),
         (436, 316)])],
    # 1  15.300  the blob has moved on: the ball hole is at the left now
    [P([(122, 190), (195, 118), (285, 76), (355, 52), (410, 40), (445, 85), (474, 110), (508, 148), (488, 192),
        (460, 222), (428, 240), (392, 262), (390, 308), (415, 340), (455, 365), (122, 365), (118, 260)]),
     HP([(112, 248), (135, 190), (205, 158), (290, 152), (362, 176), (400, 224), (392, 290), (335, 335), (240, 345),
         (160, 322)])],
]

DRAWINGS_yellow = [
    [P([(225, 118), (270, 106), (338, 82), (384, 50), (430, 38), (470, 46), (492, 78), (540, 98), (600, 122), (645, 132),
        (645, 365), (115, 365), (140, 340), (198, 308), (255, 258), (310, 210), (346, 170), (344, 136), (292, 128)]),
     HP([(400, 250), (414, 192), (468, 156), (532, 154), (588, 188), (614, 240), (600, 296), (554, 338), (492, 350),
         (426, 324)])],
    [P([(135, 198), (205, 128), (290, 90), (358, 66), (408, 54), (434, 96), (464, 124), (494, 154), (476, 186),
        (450, 212), (418, 228), (380, 254), (376, 312), (404, 345), (440, 365), (135, 365), (128, 262)]),
     HP([(124, 250), (146, 196), (212, 170), (290, 166), (350, 188), (386, 228), (380, 286), (330, 324), (240, 332),
         (170, 312)])],
]

COLOURS = {"DRAWINGS": "#e8200f", "DRAWINGS_yellow": "#ffff10"}
STYLE = "flat"
GLOW = ("#ff2a10", 8, 0.5)
