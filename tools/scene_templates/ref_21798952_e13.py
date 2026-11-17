"""21798952 E13 (a left-right symmetric flame that blooms in the middle of the screen, 31.35-32.3 s, and then changes
colour round the hue wheel until 35.9 s), drawing by drawing: 8 drawings (31.35 s on; on ones at 30 fps, here every
3rd-6th frame), read by eye off the grid and written by hand: half an outline typed per tone (left side, top to bottom,
centre line x = 320) and mirrored by MIR() (the reference is exactly symmetric). Sim px (640x360). Body (DRAWINGS) and
hot core (DRAWINGS_yellow). Colours: it starts red (#f01808) with a yellow core (#ffee00) and the whole thing turns
orange (32.3 s) -> green (33.0 s) -> cyan -> blue (34.2 s, magenta core) -> violet -> pink (35.2 s) -> red again by
35.7 s: the shapes of the first 8 drawings repeat, only the colours change (COLOURS holds the starting red/yellow; the
hue shift has to be animated). Not captured: the little hook flames either side at 31.65-33 s (only the 32.3 s ones are
drawn), the loose sparks, the soft red glow."""


def S(pts, hws): return ("s", pts, hws)
def D(cx, cy, rx, ry, ang=0.0): return ("d", cx, cy, rx, ry, ang)
def HS(pts, hws): return ("hs", pts, hws)
def HD(cx, cy, rx, ry, ang=0.0): return ("hd", cx, cy, rx, ry, ang)
def P(outline): return ("p", outline)
def HP(outline): return ("hp", outline)


def MIR(half):
    """a closed outline from its left half (top centre to bottom centre) and its mirror about x = 320"""
    return P(list(half) + [(640 - x, y) for x, y in reversed(half)])


TIMES = [31.35, 31.45, 31.55, 31.65, 31.8, 31.95, 32.1, 32.3]

DRAWINGS = [
    # 0  31.350  a small spiky spark
    [MIR([(320, 132), (310, 131), (303, 135), (299, 140), (298, 144), (305, 147), (312, 148), (320, 150)])],
    # 1  31.450  it widens, a drip under it
    [MIR([(320, 125), (308, 121), (298, 120), (290, 124), (287, 130), (292, 134), (300, 137), (305, 142), (310, 148),
          (316, 155), (320, 160)])],
    # 2  31.550  a heart with a V core
    [MIR([(320, 126), (312, 124), (303, 120), (298, 112), (292, 106), (284, 108), (278, 118), (280, 128), (285, 135),
          (295, 140), (305, 145), (314, 150), (320, 160)])],
    # 3  31.650  round blossom
    [MIR([(320, 123), (312, 124), (305, 128), (298, 135), (292, 142), (288, 150), (283, 155), (290, 160), (300, 162),
          (310, 160), (320, 163)])],
    # 4  31.800  a tall triangle of flame with curled feet
    [MIR([(320, 122), (310, 125), (300, 135), (292, 150), (285, 165), (278, 180), (273, 190), (280, 192), (290, 185),
          (298, 180), (308, 182), (314, 188), (320, 185)])],
    # 5  31.950  the triangle gets a spiky star outline
    [MIR([(320, 118), (312, 125), (303, 135), (296, 145), (288, 152), (282, 160), (276, 168), (283, 172), (290, 170),
          (300, 170), (310, 175), (320, 176)])],
    # 6  32.100  a wide bat shape
    [MIR([(320, 114), (312, 113), (305, 118), (295, 118), (285, 115), (275, 118), (268, 125), (270, 138), (280, 143),
          (290, 145), (300, 148), (312, 155), (320, 166)])],
    # 7  32.300  a goblet with wing tips and a hook flame either side
    [MIR([(320, 122), (310, 123), (300, 125), (290, 130), (280, 126), (270, 123), (272, 128), (280, 142), (290, 148),
          (300, 152), (312, 160), (320, 168)]),
     P([(240, 130), (250, 130), (260, 136), (262, 146), (255, 150), (248, 142), (240, 140)]),
     P([(400, 130), (390, 130), (380, 136), (378, 146), (385, 150), (392, 142), (400, 140)])],
]

DRAWINGS_yellow = [
    [MIR([(320, 138), (315, 140), (312, 142), (320, 144)])],
    [MIR([(320, 128), (308, 129), (303, 131), (312, 135), (320, 137)])],
    [MIR([(320, 138), (312, 133), (302, 124), (295, 120), (304, 121), (314, 128)])],
    [MIR([(320, 134), (314, 138), (311, 142), (320, 147)])],
    [MIR([(320, 132), (312, 135), (307, 145), (305, 158), (312, 152), (320, 148)])],
    [MIR([(320, 128), (312, 133), (307, 145), (304, 152), (312, 148), (320, 145)])],
    [MIR([(320, 127), (305, 127), (298, 129), (308, 138), (320, 140)])],
    [MIR([(320, 132), (312, 140), (320, 148)])],
]

COLOURS = {"DRAWINGS": "#f01808", "DRAWINGS_yellow": "#ffee00"}
STYLE = "flat"
GLOW = ("#ff2a10", 6, 0.5)
