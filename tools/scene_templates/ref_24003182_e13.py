"""24003182 E13 (Transición: barras blancas diagonales), drawing by drawing. STATUS: IN PROGRESS - 4 drawings (1027-1030), each
checked once with cm2 side by side. RESUME AT 1031 (42.9583 s).
How to resume: from 1031 the white is a set of wide bars along the diagonal with footage tongues (round lower-left
ends) between them and the night street still above/right; read off 2-2.5x tiles of ~200x200. 1031 first readings
(2.0x tiles): bar A at the left edge with a round tip at (38,98), its right edge reaching x=0 at y 140; bar B tip
(45,175); a footage tongue with its round end at (10,250) whose lower edge runs (20,252),(75,235),(125,205),
(165,175),(220,140); the main bar C reaches a round tip at about (480,62) (right edge (490,75),(480,100),(460,120),
(420,145)); dark footage ellipses inside the white at (120,265) r 12x6 and (180,321) r 12x8. From the contact sheet:
the white covers nearly everything by 1036-1037 (stripes of footage left at the right), the drawing-hand shot comes
in from the bottom left at 1038-1039 (dark sleeve), the white leaves as diagonal bars towards the top right
(1042-1046) and as drops; small white drops are still at the right edge at 1053 (find the last one).
1026 is the clean night-street shot; 1027 is the first drawing (a round white bar tip at the bottom left); on ones at
24 fps (one drawing per frame).
What happens: white bars with round ends shoot in from the bottom left along a diagonal (rising to the right), widen
and merge until the white covers the frame (~1037-1038) with footage tongues between them; the drawing-hand shot
comes in from the bottom left (~1038) and the white leaves as bars and drops towards the top right.
Lists: DRAWINGS = the white (#ffffff, flat); the footage between the bars (night street, later the hand) is a hole.
Read by eye off 2.2x image grids (ref_overlay frame reader) and written by hand; checked with cm2 side by side.
Sim px. --box 0,0,640,360."""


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
    # 0  (1027) a round white bar tip comes in at the bottom left
    [P([(10, 374), (20, 360), (45, 345), (70, 332), (85, 326), (98, 325), (108, 331), (113, 342), (110, 355),
        (102, 365), (98, 374)])],
    # 1  (1028) the bar grows up and to the right (tip 145,283); a white drop at the left edge
    [P([(-5, 374), (5, 356), (14, 350), (45, 338), (80, 316), (109, 296), (130, 286), (145, 283), (155, 287),
        (160, 296), (161, 311), (155, 322), (145, 328), (130, 340), (118, 352), (114, 374)]),
     D(2, 325, 5, 9)],
    # 2  (1029) three bar tips: one at the left edge (29,313), the main one (tip 191,239), a short one (196,352)
    [P([(-14, 374), (-14, 298), (0, 298), (15, 302), (25, 306), (29, 313), (24, 320), (12, 330), (6, 337), (8, 344),
        (15, 346), (40, 332), (70, 312), (100, 290), (130, 272), (160, 254), (180, 243), (191, 239), (200, 238),
        (210, 244), (214, 252), (210, 265), (195, 280), (165, 300), (140, 318), (125, 332), (118, 346), (120, 354),
        (128, 357), (150, 346), (175, 340), (190, 343), (196, 352), (190, 362), (180, 374)])],
    # 3  (1030) four bars (tips at 19,212 / 128,222 / 332,159 / 280,300) with footage tongues between them
    [P([(-14, 196), (0, 196), (11, 201), (19, 210), (16, 222), (5, 232), (-14, 236)]),
     P([(-14, 374), (-14, 277), (0, 277), (45, 247), (91, 222), (114, 215), (128, 216), (139, 224), (139, 234),
        (123, 252), (109, 265), (114, 274), (160, 248), (200, 218), (221, 202), (260, 185), (300, 166), (320, 158),
        (332, 157), (343, 165), (345, 179), (336, 197), (314, 211), (255, 256), (214, 293), (182, 314), (168, 324),
        (166, 332), (173, 338), (200, 330), (245, 306), (270, 298), (280, 300), (284, 308), (282, 314), (268, 334),
        (232, 361), (215, 374)]),
     HD(23, 330, 9, 7, -30), HD(129, 356, 9, 5, -20)],
]

FRAMES = list(range(1027, 1027 + len(DRAWINGS)))
TIMES = [round(f / 24.0, 4) for f in FRAMES]
COLOURS = {"DRAWINGS": "#ffffff"}
ORDER = ["DRAWINGS"]
