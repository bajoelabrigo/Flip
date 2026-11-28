"""24055788 E21 (Energia: remolino en ojo -- first effect of the GLOW / PIXILATE+GLOW / NO GLOW comparison: a white
speck swells into a half moon and a crescent open to the left, the crescent curls into a hook-shaped swirl with cyan
streaks inside, closes into an eye-shaped ring round the «GLOW» label, splits into a lid arc on top and a swoosh
underneath, thins to strokes and specks and fades), drawing by drawing: 21 drawings at 24 drawings/s inside 30 fps
(28.2 s on, the last one empty at 29.1), read by eye off the grid of the GLOW copy (the left one) and written by
hand. White core list in front of a cyan body list (the core widened; cyan streaks are holes cut in the core; the
dark inside of the eye cut in both); cyan halo = GLOW. --box 60,200,260,360.
The section 28.2-40.2 shows each effect three times side by side: «GLOW» (left, x 108-200 y 307-330, white bold,
under the effect), «PIXILATE+GLOW» (centre, a small pixelated copy inside a thin cyan rectangle x 245-382 y
207-290) and «NO GLOW» (right, the same drawings in plain white). They are labels, not a slow/fast pair: only the
GLOW copy is drawn. The «GLOW» label comes in at 28.5333 behind the energy. Sim px."""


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


TIMES = [28.2, 28.2667, 28.3, 28.3333, 28.3667, 28.4333, 28.4667, 28.5, 28.5333, 28.6, 28.6333, 28.6667, 28.7,
         28.7667, 28.8, 28.8333, 28.8667, 28.9333, 28.9667, 29.0, 29.1]

# per drawing: (core items (holes in the core show cyan), dark holes cut in both)
_D = [
    # 0 a speck
    ([D(165, 317, 2, 3)], []),
    # 1
    ([D(165, 317, 3.5, 4.5)], []),
    # 2
    ([D(167, 317, 6, 8)], []),
    # 3 a half moon
    ([P([(165, 302), (172, 305), (177, 315), (177, 325), (172, 333), (163, 334), (160, 325), (163, 316),
         (161, 308)])], []),
    # 4 a crescent open to the left
    ([P([(143, 287), (152, 283), (164, 281), (178, 288), (187, 304), (191, 317), (188, 330), (177, 337), (160, 341),
         (144, 337), (150, 332), (157, 324), (161, 311), (154, 297)])], []),
    # 5 bigger, cyan streaks inside
    ([P([(135, 291), (148, 284), (161, 281), (180, 288), (195, 304), (198, 317), (193, 333), (181, 344), (155, 351),
         (138, 344), (148, 338), (155, 331), (151, 311), (145, 301)]),
      HS([(165, 288), (180, 297), (186, 308), (188, 325)], [1, 2.5, 2.5, 1]), HD(170, 315, 3, 6),
      D(111, 311, 1, 1)], []),
    # 6 the crescent curls into a hook-shaped swirl with a tail to the left
    ([P([(103, 310), (112, 302), (125, 295), (140, 285), (155, 279), (175, 280), (190, 285), (200, 295), (205, 310),
         (203, 325), (195, 337), (180, 345), (160, 348), (140, 345), (127, 337), (130, 330), (143, 330), (155, 325),
         (160, 315), (152, 312), (140, 313), (125, 318), (110, 320)]),
      HS([(158, 300), (170, 310), (175, 325), (168, 338)], [1, 4, 4, 1]),
      HS([(175, 290), (190, 300), (195, 318)], [1, 3, 1])], []),
    # 7
    ([P([(101, 310), (112, 301), (125, 293), (140, 282), (151, 277), (175, 280), (195, 285), (204, 293), (207, 308),
         (204, 323), (195, 340), (177, 350), (155, 350), (131, 343), (135, 335), (144, 330), (155, 325), (160, 315),
         (152, 311), (140, 312), (125, 317), (110, 320)]),
      HS([(158, 298), (172, 310), (177, 325), (170, 340)], [1, 4, 4, 1]),
      HS([(178, 288), (193, 300), (198, 318)], [1, 3, 1])], []),
    # 8 it closes into an eye-shaped ring round the label
    ([P([(97, 307), (110, 295), (127, 287), (145, 275), (160, 270), (180, 273), (193, 280), (205, 292), (210, 307),
         (207, 322), (203, 333), (190, 345), (173, 353), (150, 354), (133, 350), (115, 340), (103, 323)])],
     [HP([(123, 305), (140, 296), (165, 293), (185, 297), (195, 308), (193, 325), (183, 337), (160, 343), (138, 340),
          (125, 330), (120, 318)])]),
    # 9 a lid arc on top, the eye below
    ([S([(118, 283), (135, 268), (155, 262), (178, 268), (195, 282)], [1, 6, 8, 6, 1]),
      P([(90, 313), (110, 300), (135, 295), (170, 293), (200, 297), (212, 310), (205, 330), (185, 348), (155, 357),
         (125, 353), (100, 335)])],
     [HP([(120, 310), (150, 305), (185, 307), (198, 318), (185, 335), (155, 343), (127, 337), (115, 325)])]),
    # 10
    ([S([(122, 282), (135, 268), (150, 262), (170, 264), (180, 270)], [1, 5, 7, 5, 1]),
      S([(195, 288), (204, 294), (208, 305)], [0.6, 3, 0.6]),
      P([(91, 311), (110, 302), (135, 298), (170, 297), (200, 303), (206, 317), (198, 335), (175, 348), (144, 353),
         (115, 345), (98, 328)])],
     [HP([(115, 312), (150, 307), (185, 310), (196, 320), (185, 335), (155, 342), (125, 337), (112, 325)])]),
    # 11 the eye opens: lid, a tail on the left, a swoosh on the right and below
    ([P([(118, 283), (125, 272), (140, 264), (158, 261), (168, 266), (165, 276), (150, 280), (135, 284)]),
      S([(91, 312), (105, 308), (121, 305)], [0.6, 3, 1]),
      S([(195, 290), (203, 300), (205, 315), (200, 325)], [0.6, 3, 3, 0.6]),
      S([(100, 330), (120, 343), (150, 350), (180, 345), (200, 330)], [1, 5, 6, 5, 1])], []),
    # 12 the lid is a curved band; curls round the label
    ([S([(117, 285), (125, 272), (140, 265), (158, 263), (168, 268)], [1, 5, 6, 5, 1]),
      S([(200, 292), (208, 300), (212, 312), (210, 322)], [0.6, 2.5, 2.5, 0.6]),
      S([(100, 330), (115, 343), (140, 352), (170, 353), (192, 345)], [1, 5, 5, 3, 1]),
      S([(90, 315), (100, 310), (112, 307)], [0.6, 3, 0.6])], []),
    # 13
    ([S([(114, 290), (122, 276), (137, 268), (155, 265), (163, 265)], [0.6, 4, 5, 4, 0.6]),
      S([(205, 300), (210, 308), (208, 317)], [0.5, 2, 0.5]),
      S([(101, 315), (115, 333), (140, 348), (170, 352), (195, 345)], [1, 4, 4, 2.5, 0.6])], []),
    # 14 thinning
    ([S([(118, 287), (128, 273), (143, 266), (160, 265)], [0.6, 3.5, 3.5, 0.6]), D(211, 300, 1, 2),
      S([(98, 322), (115, 338), (140, 347), (165, 349)], [0.6, 3, 3, 0.6]), D(95, 307, 1, 1)], []),
    # 15
    ([S([(113, 287), (122, 275), (140, 267), (158, 265)], [0.6, 3, 3, 0.6]),
      S([(103, 325), (120, 335), (150, 342), (185, 345), (205, 340)], [0.6, 2, 2, 2, 0.6]),
      D(92, 307, 0.8, 0.8), D(212, 302, 1, 2)], []),
    # 16 strokes
    ([S([(114, 276), (130, 268), (145, 265), (157, 265)], [0.5, 2, 2, 0.5]),
      S([(101, 322), (118, 330), (137, 334)], [0.5, 1.5, 0.5]), D(214, 301, 0.8, 1.5)], []),
    # 17
    ([S([(145, 266), (150, 264), (155, 264)], [0.4, 1.5, 0.4]), S([(98, 326), (106, 327), (115, 328)], [0.4, 1, 0.4]),
      D(118, 277, 0.8, 0.8)], []),
    # 18 specks
    ([D(150, 263, 2, 1), D(117, 279, 1.5, 0.8, -40), S([(100, 320), (115, 325), (133, 330)], [0.4, 1, 0.4]),
      D(147, 343, 0.6, 0.6), D(92, 307, 0.6, 0.6)], []),
    # 19
    ([D(151, 263, 1.5, 1), D(114, 279, 1, 0.6), S([(101, 320), (114, 325), (127, 330)], [0.3, 0.8, 0.3]),
      D(147, 343, 0.5, 0.5)], []),
    # 20 gone
    ([], []),
]


def _shrink(outline, by):
    cx = sum(p[0] for p in outline) / len(outline)
    cy = sum(p[1] for p in outline) / len(outline)
    out = []
    for x, y in outline:
        dx, dy = x - cx, y - cy
        d = max(1.0, (dx * dx + dy * dy) ** 0.5)
        k = max(0.0, d - by) / d
        out.append((round(cx + dx * k, 1), round(cy + dy * k, 1)))
    return out


def _rim(items, by=2.5):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by * 0.6 for w in it[2]]))
        elif it[0] == "d":
            k = 0.6 if it[3] > 2 else 0.3
            out.append(("d", it[1], it[2], it[3] + by * k, it[4] + by * k, it[5]))
        elif it[0] == "p":
            out.append(it)
            ring = list(it[1]) + [it[1][0]]
            out.append(("s", ring, [by] * len(ring)))
    return out


DRAWINGS_core = [core + dark for core, dark in _D]
DRAWINGS = [_rim(core) + [("hp", _shrink(h[1], 2.5)) for h in dark] for core, dark in _D]

COLOURS = {"DRAWINGS": "#1fe3ef", "DRAWINGS_core": "#f4ffff"}
STYLE = "flat"
GLOW = ("#14d4ff", 12, 0.6)
