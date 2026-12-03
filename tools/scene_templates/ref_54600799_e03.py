"""54600799 E03 (Redes: Telegram sky-blue lower third, right pane of the split screen -- the footage is not drawn),
drawing by drawing, read by eye off the grid and written by hand. Sim px. 30 fps, on ones.
--box 340,230,620,340. Video 12.90-18.97 s (frames 387-569, empty from 570).
STATUS: done -- see FRAMES: the strand entrance 387-420 on ones (414-417 empty), the white circle alone 421-425, the
cyan burst 426-428, ONE hold drawing 429-551 (read at 432, 440, 470, 500, 520, 545), the exit 552-569 (552-555,
556-559 and 560-562 held), empty from 570.
Read at 1.4-2.5x grid crops (its own frames, nothing taken from E02); accepted at about +-5 px (the strands, pale
cyan on the pale wall, at about +-6-8).
What happens: thin sky-blue strands (white-hot cores, mostly light) crackle in on the wall right of the dark table:
a squiggle at x ~480-492 (387), loops x ~460-505 (388-390), a wide loop up to y ~243 out to x ~534 (391-394), bits
(395-398), a loop again x ~441-532 (399-408) with an extra ring at 402, small crackles (409-413, 418-420). The white
Telegram circle shows from ~397 at 478,281 (r ~5) and grows to r ~12 (421-424); at 425 it slides left (443,283). At
426 the sky-blue capsule bursts out as a lumpy blob (x 368-588, y ~254-307) full of white streak lines, the circle at
430; it smooths (427-428) and is a capsule at 429. Hold: capsule x 370-587, y 264-302, the circle at its left end
(399,283). Exit: the pill swells (552: x 368-591; 556-562: x ~359-599, y ~262-306), then pulls in to its middle while
the circle follows it (563-569: x 364-595 -> 426-532, half-height 19 -> 9.5, circle r 15 -> 3); gone at 570.
The LIST is wrong on: the start (the strands start at 387, 12.90 s, fine) but the capsule's left end is at x 1110 in
1080p (sim 370), not 1077; the circle is at ~1197,849 (sim 399,283) in the hold and ~1434,843 during the entrance; the
caption starts at ~446-448 (14.9 s, about right) and is gone by 556 (18.5 s); the words erase 560-569 (18.67-18.97),
not 18.70-18.90.
Lists: DRAWINGS (#46c3e3 sky blue: strands and capsule). No solid white flash (the burst is cyan with white streak
lines: light), so no flash list.
Logo: the white Telegram circle (r ~13) is a round HOLE (LOGO) in the capsule, scaled with it in the exit.
Text (TITLES, front): «@MYACCOUNT» white bold rounded caps in the pill, x ~440-546, cap height ~11 sim px (1.9x crop),
centre 493,283; wipes in from the right end leftwards 14.25-14.7, erases left to right 18.67-18.95. «Follow Me»
white bold upper and lower case under the pill, x ~441-516, cap height ~12, centre 478,319; in ~14.9, gone ~18.5.
Not captured: the white-hot cores and cyan glow of the strands (drawn as thin blue body), the glow round the small
circle, the white streak lines in the burst (426-430), the light cyan streaks inside the pill early in the hold
(~448) and the lighter cyan blotches inside the pill during the exit (560-569: a lighter second tone, not drawn), and
the blue crackles at the exit.
TITLE AUDIT (2026-12-03): the source promo's own English sample text («Follow Me») is not copied: the titles say
«Sígueme» (Spanish sample text the user edits) at the same place; sizes and letter positions refitted to the old line
widths (measured with PIL on the same font). Everything above about the text describes the reference. The @handle is
kept. The line is aligned on the left under the name: its left edge is kept."""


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


def LOGO(cx, cy, r=13):
    """The white Telegram circle with its plane (read on the hold at 470): a round hole for the Flip logo."""
    return HD(cx, cy, r, r)


def PILL(x0, x1, cy, hw):
    """A capsule from x0 to x1 (its round ends included), half-height hw."""
    return S([(x0 + hw, cy), (x1 - hw, cy)], [hw, hw])


W = [0.5, 1, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2, 1.2]


def T(n):
    """Half-widths for a strand of n points: tapered at both ends."""
    return W[:n - 1] + [0.5] if n > 2 else [0.5, 0.5]


FRAMES = [387, 388, 389, 390, 391, 392, 393, 394, 395, 396, 397, 398, 399, 400, 401, 402, 403, 404, 405, 406, 407,
          408, 409, 410, 411, 412, 413, 414, 418, 419, 420, 421, 426, 427, 428, 429, 552, 556, 560, 563, 564, 565, 566,
          567, 568, 569, 570]
TIMES = [round(f / 30.0, 4) for f in FRAMES]


def _s(pts):
    return S(pts, T(len(pts)))


DRAWINGS = [
    # 0  (387) a short vertical squiggle on the wall, x 481-491
    [_s([(482, 276), (486, 288), (481, 298), (488, 310), (491, 326)])],
    # 1  (388) an S down from 466,272 to 486,322
    [_s([(466, 272), (470, 284), (480, 294), (474, 304), (476, 316), (486, 322), (494, 310), (498, 300)])],
    # 2  (389) a loop x 462-499, y 268-330
    [_s([(463, 330), (462, 300), (464, 272), (474, 268), (486, 280), (492, 290), (484, 306), (494, 318), (499, 330)])],
    # 3  (390) a rounder loop, top y ~263
    [_s([(468, 330), (461, 307), (464, 280), (472, 264), (486, 262), (496, 266), (505, 284), (502, 300), (500, 316)])],
    # 4  (391) a wide loop up to y ~244 and out to x ~534, a run across its middle
    [_s([(462, 332), (460, 300), (466, 270), (472, 255), (486, 244), (502, 250), (517, 256), (530, 246), (534, 262),
         (532, 290)]),
     _s([(480, 300), (491, 288), (510, 294), (520, 306)])],
    # 5  (392) the loop leans left, x 450-534
    [_s([(450, 328), (450, 300), (452, 270), (470, 255), (490, 249), (510, 252), (528, 256), (534, 280), (534, 300)]),
     _s([(470, 300), (490, 290), (505, 300)])],
    # 6  (393) a hump x 464-523, top 491,241
    [_s([(464, 320), (464, 290), (466, 265), (480, 248), (491, 241), (505, 248), (517, 254), (523, 268)]),
     _s([(480, 285), (504, 280), (518, 288)])],
    # 7  (394) the hump drifts left, x 446-520
    [_s([(446, 318), (448, 290), (455, 265), (470, 252), (495, 247), (512, 256), (520, 270)])],
    # 8  (395) a short bit at 460-488, y 276-312
    [_s([(460, 312), (466, 296), (472, 284), (480, 276), (488, 278)])],
    # 9  (396) a short bit at 450-466
    [_s([(450, 318), (454, 300), (458, 284), (466, 280)])],
    # 10  (397) a bit at the left of the small circle (476,282, r ~5: logo, not drawn)
    [_s([(452, 314), (460, 300), (468, 290), (476, 292)])],
    # 11  (398) the same bit, a touch lower
    [_s([(450, 282), (460, 292), (463, 302), (458, 320)])],
    # 12  (399) a loop again: x 459-532, top 485,247, a run under it
    [_s([(459, 314), (462, 290), (468, 268), (476, 252), (485, 247), (500, 252), (517, 260), (523, 273), (532, 290)]),
     _s([(485, 290), (504, 297), (520, 300)])],
    # 13  (400) it leans left: x 441-528, top 470,244
    [_s([(441, 306), (450, 274), (460, 252), (470, 244), (490, 250), (508, 261), (528, 280)]),
     _s([(470, 292), (490, 296), (505, 290)])],
    # 14  (401) a closed loop round the circle, x 455-530, y 246-312
    [_s([(465, 312), (455, 280), (462, 258), (478, 246), (500, 248), (517, 252), (530, 278), (517, 304), (491, 310),
         (470, 312)])],
    # 15  (402) a loop x 437-515 with a ring at its left (452,272)
    [_s([(444, 310), (437, 280), (440, 256), (452, 244), (470, 240), (490, 248), (502, 259), (515, 284)]),
     _s([(440, 258), (452, 254), (464, 262), (466, 278), (456, 290), (444, 286)])],
    # 16  (403) a loop x 443-529, top y ~244, a run under it
    [_s([(443, 290), (446, 262), (452, 248), (471, 244), (490, 246), (507, 251), (522, 262), (529, 273), (521, 294)]),
     _s([(470, 300), (486, 298), (500, 292)])],
    # 17  (404) a wavy top x 446-525
    [_s([(446, 280), (450, 262), (455, 248), (468, 246), (476, 258), (490, 262), (500, 256), (514, 270), (525, 287)])],
    # 18  (405) an arch x 450-518, top y ~242
    [_s([(457, 298), (450, 275), (452, 256), (457, 246), (475, 242), (493, 243), (507, 268), (518, 292)])],
    # 19  (406) a squarer arch x 450-504
    [_s([(450, 292), (452, 270), (454, 254), (465, 245), (475, 243), (490, 248), (500, 256), (504, 290)])],
    # 20  (407) the arch x 457-507, top y ~238
    [_s([(464, 300), (457, 270), (461, 242), (477, 238), (493, 241), (507, 270), (500, 299)])],
    # 21  (408) the arch x 454-504
    [_s([(457, 300), (454, 264), (464, 241), (482, 242), (500, 263), (504, 291)])],
    # 22  (409) the strands go: a crackle right of the circle
    [_s([(488, 292), (494, 290), (500, 296)])],
    # 23  (410) a crackle right of the circle
    [_s([(489, 292), (497, 290), (504, 298)])],
    # 24  (411) a crackle (the circle r ~9)
    [_s([(492, 298), (500, 296), (507, 303)])],
    # 25  (412) a crackle
    [_s([(498, 294), (504, 297), (508, 303)])],
    # 26  (413) a small loop right of the circle, x 490-520
    [_s([(490, 296), (498, 280), (510, 276), (520, 284), (516, 296), (504, 300)])],
    # 27  (414) only the circle (logo, not drawn) (415-417 the same)
    [],
    # 28  (418) a small loop right of the circle, x 493-529
    [_s([(493, 262), (503, 258), (511, 259), (518, 276), (529, 286), (521, 297), (504, 294), (496, 280)])],
    # 29  (419) a crackle x 498-522
    [_s([(498, 262), (506, 266), (504, 278), (512, 288), (522, 295)])],
    # 30  (420) a crackle x 496-507
    [_s([(496, 262), (500, 272), (507, 284), (504, 292)])],
    # 31  (421) only the circle (r ~12 at 478,282; 425 it slides left to 443) (422-425 the same)
    [],
    # 32  (426) the capsule bursts out as a lumpy blob, a bump up and a bulge down in its middle, the circle at 430
    [P([(372, 272), (380, 264), (400, 262), (420, 256), (440, 254), (460, 258), (470, 262), (490, 264), (520, 264),
        (560, 263), (580, 266), (588, 280), (580, 294), (560, 297), (520, 297), (480, 297), (460, 302), (440, 307),
        (420, 305), (400, 300), (380, 298), (370, 290), (368, 280)]), LOGO(430, 280)],
    # 33  (427) the same blob, the circle at 419
    [P([(372, 272), (382, 264), (405, 260), (420, 255), (440, 253), (460, 256), (475, 262), (500, 263), (540, 262),
        (570, 263), (585, 270), (588, 282), (580, 295), (560, 299), (520, 299), (480, 299), (462, 304), (440, 307),
        (420, 305), (400, 300), (378, 298), (369, 288), (368, 280)]), LOGO(419, 281)],
    # 34  (428) it smooths: the left part a touch taller, the circle at 411
    [P([(372, 268), (385, 260), (410, 258), (440, 258), (460, 260), (478, 266), (520, 265), (560, 265), (582, 270),
        (588, 282), (580, 295), (560, 298), (520, 298), (480, 298), (460, 302), (430, 304), (400, 303), (378, 300),
        (369, 290), (368, 278)]), LOGO(411, 283)],
    # 35  (429) THE HOLD 429-551 (read at 432, 440, 470, 500, 520, 545): capsule x 370-587, y 264-302, the circle
    # at its left end (it slides in from 407 to 399 over 429-432)
    [PILL(370, 587, 283, 19), LOGO(399, 283)],
    # 36  (552) exit: the pill starts to swell, x 368-591, y 263-303 (553-555 held)
    [PILL(368, 591, 283, 20), LOGO(396, 283, 14)],
    # 37  (556) swollen: x 360-599, y 262-307 (557-559 held)
    [PILL(360, 599, 284.5, 22.5), LOGO(388, 284, 15)],
    # 38  (560) the same, the words start to erase (561-562 held)
    [PILL(359, 599, 283.5, 22), LOGO(387, 283, 15)],
    # 39  (563) x 364-595, y 262-301
    [PILL(364, 595, 281.5, 19.5), LOGO(394, 281, 15)],
    # 40  (564) x 367-590, y 263-302
    [PILL(367, 590, 282.5, 19.5), LOGO(396, 281, 15)],
    # 41  (565) x 372-585, y 263-303
    [PILL(372, 585, 283, 19.5), LOGO(397, 281, 14)],
    # 42  (566) it pulls in: x 380-579, y 266-301
    [PILL(380, 579, 283.5, 17.5), LOGO(404, 283, 12)],
    # 43  (567) x 391-569, y 266-300
    [PILL(391, 569, 283, 17), LOGO(412, 282, 9)],
    # 44  (568) x 404-553, y 271-297
    [PILL(404, 553, 284, 13), LOGO(423, 283, 6)],
    # 45  (569) x 426-532, y 274-293
    [PILL(426, 532, 283.5, 9.5), LOGO(439, 283, 3)],
    # 46  (570) gone
    [],
] # end DRAWINGS

ORDER = ["DRAWINGS"]
COLOURS = {"DRAWINGS": "#46c3e3"}
STYLE = "flat"
TITLES = [
    {"text": "@MYACCOUNT", "cx": 493, "cy": 283, "size_px": 13, "colour": "#ffffff", "t_in": 14.25, "t_out": 18.67,
     "front": True},
    {"text": "Sígueme", "cx": 472.0, "cy": 319, "size_px": 15, "colour": "#ffffff", "t_in": 14.9, "t_out": 18.5,
     "front": True},
]

# The «Tu logo» slot over the Telegram hole in the capsule during the hold (ref_pack.logo): centre and side in sim px, times in s.
LOGOS = [{"cx": 399.5, "cy": 283.5, "size": 22, "t_in": 14.3, "t_out": 18.4}]


# --- Second pass: the white-hot cores of the strands (DRAWINGS_core, white, in front of the coloured body) ---------
# Each strand is a white-hot line with a coloured glow round it; the coloured body is the inner glow. The core runs
# along the strand's own centre-line (the same points read for the body) at a fraction k of its half-width, tapered
# to 0.4 at both ends; k (and where the white stops) read by eye on each drawing at 2-4x grid crops.


def _core(st, k, a=0, b=None, cap=1.6):
    pts, hws = st[1][a:b], st[2][a:b]
    h = [round(min(cap, max(0.4, w * k)), 2) for w in hws]
    h[0] = h[-1] = 0.4
    return S(pts, h)


def _cores(items, spec, cap=1.6):
    """spec: one k for every strand of the drawing, or a list per strand (0 = no core, (k, a, b) = points a..b)."""
    strands = [it for it in items if it[0] == "s" and max(it[2]) <= 4]
    if not isinstance(spec, list):
        spec = [spec] * len(strands)
    out = []
    for st, sp in zip(strands, spec):
        k, a, b = sp if isinstance(sp, tuple) else (sp, 0, None)
        if k and len(st[1][a:b]) >= 2:
            out.append(_core(st, k, a, b, cap))
    return out

# k per drawing: 0.55 throughout (pale white lines with a cyan glow on the pale wall).
DRAWINGS_core = [_cores(d, 0.55) for d in DRAWINGS]
ORDER = ["DRAWINGS", "DRAWINGS_core"]
COLOURS["DRAWINGS_core"] = "#f4fdff"
GLOW_core = ("#4fd4ff", 18, 0.8)     # the cyan glow round the strands (only the strands: the pill has none)
