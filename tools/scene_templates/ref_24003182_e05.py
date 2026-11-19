"""24003182 E05 (Transición: lenguas blancas onduladas), drawing by drawing. STATUS: IN PROGRESS - first pass only for frames 440-442 (440, 441 roughly right; 442 must be redrawn: the reference has four stacked wavy tongues with city gaps between, my draft has one gap). Resume at frame 442. Not yet checked: that 439 is clean (contact sheet suggests the white starts at 440). Element seen on a 1x contact sheet to about 456 (457 clean); the white tongues rise from the BOTTOM LEFT and run up-right, cover by 449, then leave to the right showing the woman (SOCIAL MEDIA).
Read by eye off the image grids (ref_overlay frame reader) and written by hand; checked with the overlay. Sim px.
--box 0,0,640,360."""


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


FRAMES = list(range(440, 443))
TIMES = [round(f / 24.0, 4) for f in FRAMES]

WHITE = [
    # 0  (440) two white tongues rise from the bottom left corner
    [S([(-10, 365), (10, 345), (30, 318), (48, 290), (52, 284)], [14, 14, 13, 10, 6]),
     P([(-14, 374), (-14, 360), (30, 340), (71, 318), (141, 296), (200, 292), (214, 300), (205, 312), (150, 322), (100, 335),
        (50, 355), (30, 374)])],
    # 1  (441) they stretch up and right
    [S([(-14, 310), (30, 285), (80, 258), (120, 242), (132, 238)], [16, 15, 13, 10, 6]),
     P([(-14, 374), (-14, 365), (24, 352), (71, 315), (130, 295), (176, 286), (240, 280), (290, 279), (315, 284), (320, 292),
        (300, 300), (259, 305), (200, 315), (141, 327), (80, 345), (40, 374)])],
    # 2  (442) a white mass with wavy tongues; the city in one tapered gap
    [P([(-14, 374), (-14, 200), (24, 198), (55, 190), (66, 192), (62, 202), (40, 214), (71, 235), (141, 224), (212, 218),
        (250, 221), (260, 229), (250, 238), (224, 242), (176, 253), (118, 282), (60, 305), (29, 320), (71, 324), (176, 296),
        (271, 285), (330, 281), (388, 283), (396, 292), (388, 302), (353, 308), (259, 315), (176, 335), (118, 353), (100, 374)])],
]

DRAWINGS = WHITE
COLOURS = {"DRAWINGS": "#ffffff"}
