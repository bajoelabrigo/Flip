"""52923002 E07 (Titulo liquido: liquido azul que sube «FRESH», on black), drawing by drawing, read by eye off the grid
and written by hand. Sim px. --box 60,230,260,310. 30 fps; video 22.63-27.43 s (frames 679-824).
STATUS: done -- 23 entries: entrance 679-694 (every 1-2 frames), white wisps 698/703, empty 708 (hold: TITLES
only), exit 815-823 (every frame), empty 824. Read at 2.3-2.6x grid crops (scratch ti-52923002/e07); about +-5 px.
What happens: 679 a blue bar on the base under the F; 680-686 the F grows up out of it (a C/E shape first, then
the F), the R rises as a dome then a D, the E as a bar then a C; 688-694 the letters stand nearly full height (text,
growing), the S rises as a dome (688) and the H last (692); white drops and wisps fly round them; 696 full height.
Exit: 813-814 white wisps; 815-816 the letters drop and are cut off at a line (y ~302), 817 C/D/E/S/U stubs,
818 arches, 819 domes, 820 thin slabs, 821 cyan streaks on the line, 822-823 white specks; gone 824.
Lists: DRAWINGS (blue #18b4f0: the rising liquid letters, blobs), DRAWINGS_white (small white drops and wisps).
STYLE core.
Text (TITLES): «FRESH» one TITLE per letter per phase, Anton, final size 80 (cap height 57: cap top 242, baseline
299.5 off a 2.5x crop of frame 750; letter centres F 78, R 120, E 159.5, S 199.5, H 241), growing sizes while the
letters rise (bottom kept on 299.5), colour #1ac4ee (middle of the aqua #18f5e0 -> blue #1890f0 gradient).
Anton is not installed here: the width was checked only by the letter centres (Anton at 80 px is about 30-38 px
per letter, the reference 29-34).
Each letter has the vertical aqua-to-blue "gradient" (_GRAD).
Not captured: the rounded corners of the reference glyphs; the
letters cut off at the line 815-816 (TITLE squashed instead, glyphs about 5 px narrower); letter ripples in 813-816;
odd frames 683/685/687-697 held; white highlights inside the liquid (the engine adds its own); specks under 1 px.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («FRESH») is not copied: the titles say «FRESCO»
(Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line widths
(measured with PIL on the same font). Everything above about the text describes the reference. Anton 66.4 (was 80;
every growth and exit size x0.83, the base line 299.5 kept); each new letter grows with the phases of the nearest old
letter (S with E, C with S, O with H). The rising liquid was drawn as the old letters' shapes (F, R as a dome then a D, E as a
bar then a C, S, H) under the old centres 78-241: the new letters stand over the same stretch (centres 85.8-236.2)."""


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


_B = {   # blue liquid (#18b4f0)
    # 679 a rounded bar on the base under the F
    679: [P([(66, 286.5), (94, 286.5), (96.5, 289), (96.5, 301), (94, 303.5), (66, 303.5), (64.5, 301), (64.5, 289)])],
    # 680 the F rises as a C: top bar and a foot
    680: [P([(66, 259), (93, 259), (96, 262), (96, 272), (93, 276), (78, 276.5), (76.5, 279), (76.5, 289), (79, 291.5),
             (88, 292), (90, 295), (89, 301), (86, 303.5), (66, 303.5), (64.5, 301), (64.5, 262)])],
    681: [P([(66, 253), (94, 253), (96.5, 256), (96.5, 264), (94, 266.5), (78, 267), (76.5, 270), (76.5, 286), (80, 290),
             (81, 297), (79, 302), (76, 304.5), (66, 304.5), (64.5, 302), (64.5, 256)])],
    # 682 the F with a short middle bar; the R starts as a dome on the base
    682: [P([(66, 250), (94, 250), (96, 253), (96, 259), (94, 261.5), (78, 262), (76.5, 265), (76.5, 281), (80, 283),
             (90, 283.5), (92, 285), (90, 287), (80, 288), (78, 290), (79, 298), (77, 303), (66, 303), (64.5, 300),
             (64.5, 253)]),
          P([(100, 302), (103, 296), (107, 289), (113, 286), (122, 285.5), (129, 288), (133, 293), (135.5, 303),
             (110, 303.5), (104, 304.5)])],
    # 684 F nearly full; the R a D with its counter
    684: [P([(66, 247.5), (94, 247.5), (96, 250), (96, 260), (94, 263), (78, 263.5), (76.5, 266), (76.5, 277),
             (80, 279), (88, 279.5), (90, 282), (88, 285), (80, 286), (78, 289), (78, 298), (76, 301), (66, 301),
             (64, 298), (64, 250)]),
          P([(106, 252.5), (122, 252.5), (130, 256), (135, 264), (136.5, 280), (134.5, 292), (133.5, 302), (106, 302),
             (104, 299), (104, 255)]),
          HP([(114.5, 271), (121, 271), (124.5, 275), (124.5, 285), (121, 289), (114.5, 289)])],
    # 686 F with its middle bar; R with a leg; E a C shape (no middle bar yet)
    686: [P([(66, 245), (94, 245), (96.5, 248), (96.5, 260), (94, 263), (78, 263.5), (76.5, 266), (76.5, 278),
             (80, 279), (88, 279.5), (90.5, 282), (90.5, 286), (88, 288), (80, 288), (78, 291), (78, 301), (76, 304),
             (66, 304), (64, 301), (64, 248)]),
          P([(106, 248.5), (122, 248.5), (130, 252), (135, 260), (136, 276), (135, 287), (139, 292), (142, 297),
             (139, 302), (134, 303), (106, 303), (104, 300), (104, 251)]),
          HP([(115.5, 261), (121.5, 261), (124.5, 265), (124.5, 284), (121.5, 288.5), (115.5, 288.5)]),
          P([(145, 257.5), (174, 257.5), (177, 260), (177, 268), (174, 270.5), (159, 271), (156, 274), (156, 289),
             (159, 292), (173, 292), (175.5, 294), (175.5, 300), (173, 302.5), (145, 302.5), (143, 300), (143, 260)])],
    # 688 the S rises as a dome on the base
    688: [P([(184, 302.5), (186, 295), (191, 289), (198, 286), (205, 286), (211, 290), (215, 296), (216.5, 302.5)])],
    692: [D(219.5, 305, 3, 2.5)],
    # 694 a bump of liquid still on top of the S
    694: [D(199, 246.5, 6, 4)],
    # exit: 815-816 the letters drop and are cut off at a line y ~302 (text, squashed); 817 on they are liquid stubs
    817: [P([(66, 272), (91, 272), (93, 274), (93, 283), (91, 285.5), (78, 286), (76.5, 288), (76.5, 294), (78, 296),
             (90, 296), (92.5, 298), (92.5, 303), (64, 303), (64, 274)]),
          P([(106, 272), (126, 272), (133, 275), (136, 281), (136, 303), (104, 303), (104, 274)]),
          HP([(116, 284), (122, 284), (124, 287), (124, 296), (116, 296)]),
          P([(145, 272), (174, 272), (176, 274), (176, 282), (174, 284.5), (158, 285), (156.5, 288), (158, 290),
             (172, 290.5), (174.5, 293), (174.5, 303), (143, 303), (143, 274)]),
          P([(186, 282), (190, 275), (198, 271.5), (207, 272), (214, 276), (216, 283), (214, 289), (210, 293),
             (214, 298), (213, 303), (186, 303), (186, 296)]), HD(200, 286, 4, 4),
          P([(226, 274), (235, 274), (237, 276), (237, 291), (240, 292), (244, 291), (245, 276), (247, 274), (256, 274),
             (258, 276), (258, 303), (224, 303), (224, 276)])],
    818: [P([(64, 302), (64, 285), (66, 282), (91, 282), (93, 284.5), (93, 291), (91, 292.5), (78, 293), (76.5, 295.5),
             (76.5, 302)]),
          P([(104, 302), (104, 286), (108, 282), (126, 282), (133, 285), (136, 290), (136, 302), (127, 302), (126, 294),
             (123, 292), (117, 292), (115, 294), (115, 302)]),
          P([(143, 302), (143, 285), (146, 282), (171, 282), (174, 285), (176, 287), (178, 290), (176, 292.5),
             (160, 292.5), (157, 295), (157, 302)]),
          P([(185, 302), (185, 292), (189, 285), (196, 281.5), (204, 282), (209, 286), (210, 292), (206, 296),
             (208, 302)]),
          P([(224, 302), (224, 289), (226, 287), (234, 287), (236, 289), (236, 302)]),
          P([(246, 302), (246, 289), (248, 287), (256, 287), (258, 289), (258, 302)])],
    819: [P([(64, 302), (64, 293), (67, 290), (90, 290), (93, 293), (93, 302)]),
          P([(104, 302), (105, 295), (110, 290.5), (124, 290), (131, 293), (135, 298), (136, 302)]),
          P([(143, 302), (143, 293), (146, 289.5), (170, 289.5), (174, 291), (178, 293), (175, 295), (174, 302)]),
          P([(186, 302), (188, 295), (194, 290), (202, 288.5), (209, 291), (214, 296), (216, 302), (198, 303),
             (192, 306)]),
          P([(224, 302), (224, 295), (226, 293), (234, 293), (236, 295), (236, 302)]),
          P([(246, 302), (246, 295), (248, 293), (256, 293), (258, 295), (258, 302)])],
    820: [P([(63, 302.5), (63, 300), (65, 298.5), (90, 298.5), (92, 300), (92, 302.5)]),
          P([(104, 302.5), (107, 300), (112, 299), (126, 299), (131, 300.5), (133, 302.5)]),
          P([(143, 302.5), (143, 300), (146, 298.5), (171, 298.5), (173, 300), (173, 302.5)]),
          P([(186, 303), (195, 298), (204, 296.5), (210, 299), (218, 303.5), (205, 303), (196, 305)]),
          P([(224, 302.5), (225, 299), (235, 299), (236, 302.5)]), P([(245, 302.5), (246, 299), (257, 299), (258, 302.5)])],
    # 821 only thin cyan streaks along the line
    821: [S([(70, 303), (94, 303)], [0.6, 0.6]), S([(108, 303), (122, 303)], [0.6, 0.6]),
          S([(134, 303), (142, 303)], [0.5, 0.5]), S([(151, 303), (162, 303)], [0.6, 0.6]),
          S([(167, 303), (180, 303)], [0.6, 0.6]), S([(200, 307), (212, 306)], [0.7, 0.5]),
          S([(224, 303), (236, 303)], [0.6, 0.6]), S([(242, 303), (256, 303)], [0.6, 0.6])],
}

_W = {   # white drops and wisps (#ffffff)
    679: [D(128, 288.5, 1.2, 0.7)],
    680: [D(124, 257.5, 1.5, 0.8, -40), D(127, 274.5, 1.5, 0.8, -40), D(131, 285.5, 1, 0.7), D(105, 306, 1.5, 0.8, -30)],
    681: [D(122.7, 251, 1.5, 0.8, -40), D(124, 274, 1.3, 0.8, -30), D(133, 282, 1.2, 0.7), D(104, 301, 1.5, 0.8, -30)],
    682: [D(123.5, 245, 1.5, 0.8, -40), D(124, 270, 1.2, 0.7), D(133.8, 278.8, 1, 0.7)],
    684: [D(124.8, 237.8, 1.5, 0.8, -40), D(142, 301, 1.3, 0.7, -30)],
    686: [D(125, 234.8, 1.5, 0.8, -40), D(171, 265, 1.2, 0.7), D(145, 279, 1.2, 0.7)],
    688: [D(147, 270, 1.3, 0.8), D(178, 281, 1.2, 0.7), D(154, 298.8, 1.2, 0.7)],
    690: [D(146, 272, 1.2, 0.8), D(175, 262, 1, 0.7)],
    694: [D(232, 262, 1.5, 1)],
    698: [S([(103, 268), (104, 282)], [0.8, 0.5]), D(88.5, 283, 1, 0.7), D(91, 288, 1, 0.7)],
    703: [S([(90, 265), (87, 278)], [0.9, 0.5]), S([(98, 263.5), (100, 279.5)], [0.9, 0.5]),
          S([(132, 247.5), (134, 267.5)], [0.9, 0.5]), S([(136, 269.5), (134, 281.5)], [0.8, 0.5]),
          S([(146, 283.5), (148, 295.5)], [0.8, 0.5])],
    815: [S([(128, 301), (140, 298), (155, 300), (170, 304), (182, 302)], [0.5, 0.7, 0.7, 0.6, 0.4])],
    816: [S([(130, 299), (145, 296), (160, 300), (175, 304), (190, 300)], [0.5, 0.7, 0.7, 0.6, 0.4]),
          D(168, 247, 1, 1.5)],
    817: [D(168, 263, 1, 1.5), S([(160, 305), (172, 303), (182, 299)], [0.5, 0.6, 0.4])],
    818: [S([(96, 287), (102, 283)], [0.6, 0.4]), D(167, 270, 0.8, 1.2)],
    819: [S([(96, 295), (102, 292)], [0.6, 0.4]), D(184, 299, 1, 0.7)],
    820: [S([(80, 297), (92, 289)], [0.7, 0.4]), D(178, 300, 1, 0.7)],
    821: [S([(84, 302), (88, 296)], [0.6, 0.4]), D(182, 300, 1, 0.8), D(197, 302, 0.8, 0.8)],
    822: [D(172, 300, 0.8, 0.8), D(180, 301, 0.8, 0.8), D(190, 302, 0.8, 0.8), D(200, 301, 0.8, 0.8)],
    823: [D(176, 300, 0.8, 0.8), D(190, 302, 0.8, 0.8), D(204, 301, 0.8, 0.8)],
}

_EMPTY = [708, 824]

FRAMES = sorted(set(_B) | set(_W) | set(_EMPTY))
TIMES = [round(f / 30.0, 4) for f in FRAMES]
DRAWINGS = [_B.get(f, []) for f in FRAMES]
DRAWINGS_white = [_W.get(f, []) for f in FRAMES]
ORDER = ["DRAWINGS", "DRAWINGS_white"]
COLOURS = {"DRAWINGS": "#18b4f0", "DRAWINGS_white": "#ffffff"}
STYLE = "core"

# One TITLE per letter per phase: (letter, frame in, frame out, size). Bottom stays on the baseline 299.5; the cap
# height is 57/80 of the size (frame 750: size 80, cap top 242).
_CX = {"F": 85.8, "R": 115.0, "E": 144.6, "S": 173.4, "C": 204.3, "O": 236.2}
_COL = "#1ac4ee"
_GRAD = ([(0.0, "#15ffea"), (0.5, "#12c8ef"), (1.0, "#0c94f6")], 90.0)   # aqua at the top of each letter to blue at the bottom
_BASE = 299.5
_PH = [
    ("F", 688, 696, 63.1), ("R", 688, 696, 63.1), ("E", 688, 690, 59.8), ("E", 690, 696, 62.2), ("S", 688, 690, 59.8),
    ("S", 690, 696, 62.2), ("C", 690, 692, 57.3), ("C", 692, 696, 62.2), ("O", 692, 694, 49.8), ("O", 694, 696, 60.6),
]
_HOLD = [(c, 696, 815) for c in "FRESCO"]
# exit: 815 dropped and cut at y 303 (cap top 252), 816 cap top 262 cut at 301 (text squashed: the glyphs cannot be clipped)
_EXIT = ([(c, 815, 816, 59.8, 303) for c in "FRESCO"] + [(c, 816, 817, 44.8, 301) for c in "FRESCO"])
TITLES = []


def _title(c, f0, f1, size, cy=None, col=_COL):
    if cy is None:
        cy = _BASE - size * 57.0 / 80.0 / 2.0
    TITLES.append({"text": c, "cx": _CX[c], "cy": round(cy, 1), "size_px": size, "colour": col,
                   "t_in": round(f0 / 30.0, 3), "t_out": round(f1 / 30.0, 3), "font": "Anton",
                   "gradient": _GRAD})


for _c, _f0, _f1, _sz in _PH:
    _title(_c, _f0, _f1, _sz)
for _c, _f0, _f1 in _HOLD:
    _title(_c, _f0, _f1, 66.4)
for _c, _f0, _f1, _sz, _b in _EXIT:
    _title(_c, _f0, _f1, _sz, _b - _sz * 57.0 / 80.0 / 2.0)
