"""21114231 e12 (Humo: oleaje blanco — while the title IMPRESS YOUR CLIENTS slides across the blue room, a white band
runs along the floor either side of the disc and a lumpy surf of white puffs boils up from it at both ends, curling
over into a «C» with a bay that opens towards the disc, its top tearing off into a loose cloud and drops; the coloured
rings that sweep over the floor are not smoke and are not drawn), drawing by drawing: the reference draws it at 24
drawings/s inside 30 fps (every fifth frame held) as a loop of SIX drawings (A-F, 7.5 frames) that runs from frame
472 (15.733 s) to frame 545 and then is gone — 59 drawings, each the loop drawing it repeats (checked frame to frame:
the same shape comes back every 8/7 frames). The six were read by eye off the grid (frames 472, 473, 475, 476, 477,
478) and written by hand as outlines and drops. Each side is one hand-written lump; the right end is the left one
turned over (x -> 640 - x), which is how it reads on the screen. Sim px."""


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


def _flip(it):
    """The same hand-written piece seen from the other end of the floor."""
    k = it[0]
    if k in ("p", "hp"):
        return (k, [(640 - x, y) for x, y in it[1]])
    if k in ("s", "hs"):
        return (k, [(640 - x, y) for x, y in it[1]], it[2])
    return (k, 640 - it[1], it[2], it[3], it[4], -it[5])


def _both(items):
    return items + [_flip(i) for i in items]


# the floor band under the puffs (the disc covers it further in)
BAND = P([(-5, 264), (20, 264), (60, 265), (100, 265), (125, 266), (138, 268), (146, 271), (120, 271.5), (60, 271.5),
          (-5, 271.5)])

LOOP = [
    # A  f472  a round head on a column, its right side rolling over a bay; drops thrown up and to the left
    _both([BAND,
           P([(57, 256), (58, 246), (57, 238), (52, 236), (48, 233), (47, 225), (47, 217), (50, 211), (55, 207),
              (61, 207), (66, 209), (72, 210), (78, 208), (85, 209), (89, 214), (93, 218), (99, 224), (105, 228),
              (108, 232), (104, 234), (97, 233), (90, 232), (86, 232), (81, 233), (77, 237), (76, 244), (78, 250), (84, 252), (95, 250), (106, 249), (103, 254),
              (90, 258), (75, 262), (62, 263)]),
           P([(37, 264), (40, 257), (45, 254), (46, 247), (49, 242), (54, 243), (56, 250), (57, 258), (55, 264)]),
           P([(-5, 249), (5, 248), (12, 252), (18, 258), (20, 265), (-5, 266)]),
           D(28, 184, 4.5, 9, -15), D(62, 182, 6.5, 4.5, 30), D(102, 206, 5, 3, 30), D(6, 235, 7, 5),
           D(34, 231, 5, 8, -30)]),
    # B  f473  the head swells up and right into a flat-topped lump, the column narrows
    _both([BAND,
           P([(38, 262), (37, 250), (37, 241), (38, 236), (42, 232), (44, 226), (42, 218), (44, 210), (49, 205),
              (56, 204), (63, 204), (70, 206), (76, 206), (81, 201), (88, 199), (96, 200), (102, 206), (104, 212),
              (108, 220), (106, 226), (100, 227), (94, 227), (87, 226), (81, 224), (75, 226), (70, 228), (69, 234),
              (69, 241), (72, 247), (80, 253), (94, 251), (106, 247), (114, 255), (125, 262), (137, 271), (110, 272),
              (70, 270)]),
           P([(-5, 241), (5, 240), (13, 243), (19, 249), (18, 256), (-5, 257)]),
           D(23, 179, 3.5, 5, 20), D(57, 177, 4.5, 3.5, -20), D(32, 227, 3.5, 8.5, 10), D(2, 232, 5, 4)]),
    # C  f475  the lump rises to a crest at the right, the bay under it deepens
    _both([BAND,
           P([(30, 268), (31, 255), (31, 243), (33, 236), (37, 231), (38, 222), (38, 212), (42, 203), (50, 200),
              (58, 199), (69, 199), (79, 198), (85, 193), (91, 191), (97, 192), (101, 199), (103, 206), (108, 211),
              (111, 216), (108, 220), (101, 219), (94, 216), (86, 216), (78, 217), (70, 221), (66, 228), (64, 236),
              (66, 244), (72, 251), (82, 255), (90, 248), (101, 248), (115, 255), (130, 263), (143, 270), (100, 271),
              (55, 271)]),
           P([(-5, 238), (5, 237), (12, 240), (18, 246), (17, 253), (-5, 254)]),
           D(23, 175, 2.5, 3), D(55, 174, 2.5, 3, 30), D(27, 218, 4, 4), D(23, 232, 2, 3), D(2, 226, 4, 3),
           D(92, 237, 1.5, 1.5), D(112, 244, 2, 2)]),
    # D  f476  the crest tears off as a loose cloud overhead; a new low lump with a closed bay is left on the band
    _both([BAND,
           P([(36, 185), (38, 182), (47, 179), (59, 176), (66, 172), (75, 172), (84, 175), (94, 179), (101, 185),
              (100, 189), (91, 191), (78, 192), (66, 193), (58, 196), (52, 202), (44, 207), (36, 209), (31, 205),
              (33, 198), (37, 191)]),
           D(101, 193, 2.5, 4),
           P([(32, 266), (34, 255), (33, 244), (33, 235), (38, 230), (44, 230), (50, 232), (56, 235), (62, 235),
              (67, 240), (75, 240), (90, 240), (100, 243), (108, 243), (111, 248), (120, 254), (137, 263),
              (141, 270), (100, 271), (50, 271)]),
           HP([(68, 252), (74, 247), (86, 246), (98, 249), (107, 252), (110, 258), (101, 264), (86, 265), (75, 263),
               (69, 258)]),
           D(82, 252, 2, 2),
           P([(-5, 236), (4, 236), (9, 239), (8, 243), (-5, 243)]),
           D(16, 244, 4, 3), D(24, 218, 4, 3.5), D(28, 213, 2, 2), D(21, 231, 2, 2), D(14, 225, 1.5, 1.5)]),
    # E  f477  the cloud drifts up and left; the lump grows a peak on the left and a long roof over an open bay
    _both([BAND,
           P([(27, 183), (26, 177), (31, 172), (44, 170), (55, 169), (66, 167), (77, 168), (86, 172), (94, 177),
              (99, 179), (95, 182), (84, 182), (75, 183), (63, 185), (55, 190), (50, 196), (47, 200), (39, 204),
              (33, 202), (31, 194), (30, 188)]),
           D(101, 186, 2.5, 3.5, 20),
           P([(31, 266), (31, 254), (30, 244), (31, 233), (34, 225), (37, 219), (45, 218), (48, 222), (47, 227),
              (50, 230), (59, 226), (70, 224), (84, 225), (94, 229), (100, 233), (106, 237), (108, 240), (104, 239),
              (94, 237), (81, 234), (71, 235), (66, 237), (64, 243), (66, 251), (72, 258), (81, 263), (94, 263),
              (105, 261), (111, 263), (125, 263), (140, 269), (100, 271), (50, 271)]),
           P([(-5, 230), (4, 230), (6, 236), (5, 241), (-5, 241)]),
           D(19, 244, 4, 4), D(79, 251, 1.5, 1.5), D(25, 209, 1.5, 1.5), D(20, 217, 4, 4), D(5, 224, 1.5, 1)]),
    # F  f478  the cloud breaks into pieces; the lump is a tall «C»: column on the left, roof over, bay open right
    _both([BAND,
           P([(25, 173), (31, 169), (38, 170), (41, 175), (39, 181), (42, 186), (45, 190), (43, 196), (37, 198),
              (32, 195), (30, 188), (27, 181)]),
           D(33, 201, 4, 3.5), D(53, 184, 7, 6, -30),
           P([(54, 176), (55, 171), (60, 168), (67, 166), (73, 166), (73, 170), (67, 172), (62, 175), (58, 178)]),
           D(93, 175, 6, 3.5, 20), D(102, 184, 2.5, 2.5), D(25, 208, 1.5, 1.5), D(18, 215, 3, 3),
           P([(31, 266), (34, 254), (36, 245), (34, 238), (31, 232), (33, 223), (40, 218), (51, 216), (61, 212),
              (69, 211), (81, 211), (92, 215), (100, 221), (102, 229), (98, 233), (94, 229), (81, 224), (69, 224),
              (63, 229), (61, 238), (62, 250), (69, 258), (81, 261), (94, 261), (106, 258), (113, 260), (125, 263),
              (141, 268), (100, 271), (50, 271)]),
           D(103, 239, 2, 2), D(76.5, 250, 1.5, 1.5),
           P([(-5, 229), (8, 229), (12, 233), (8, 237), (-5, 237)]),
           D(19, 243, 3.5, 3)]),
]

# every frame from 472 to 545 that starts a drawing (every fifth frame is a hold), and the loop drawing it shows
_held = set(range(474, 546, 5))
FRAMES = [f for f in range(472, 546) if f not in _held]
TIMES = [round(f / 30, 4) for f in FRAMES] + [round(546 / 30, 4)]

DRAWINGS = [LOOP[k % 6] for k in range(len(FRAMES))] + [[]]   # 59 loop drawings, then it is gone

COLOURS = {"DRAWINGS": "#ffffff"}
STYLE = "flat"
