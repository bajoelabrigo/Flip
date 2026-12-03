"""22809113 E35 (Electricidad: impacto bajo el texto -- E34's ground impact shown again in cyan with white cores and a
cyan glow, 1.1 s later, with the title «UNIQUE SOUND FX / INCLUDED» coming up out of it: the flat lens (57.37),
the lid (57.40), the cap over the ground streak (57.43-57.47), the dome of curling bands (57.50-57.53), the arch
and wedge (57.57-57.60), the loose arcs and blob (57.63-57.67) while the letters sharpen behind it, the zigzag and the
chain of Z marks sliding right under «INCLUDED» (57.70-57.87), dashes and specks (57.90-58.13), gone at 58.17),
drawing by drawing: 24 drawings + 1 empty (57.3667 s on, every frame of the original). Not redrawn: every drawing is
one of E34's (ref_22809113_e34), taken by reference after an overlay of each E34 drawing on its E35 frame showed the
same bands, streaks and marks in the same places (behind the glow and the blurred letters); only the timing differs
(E35 skips E34's holds at 56.30, 56.47 and 56.63 and holds instead at 57.4667, 57.80, 57.8667, 57.9667 and
58.10-58.13; E34's last speck at 57.03 is not shown). White core list (E34's white) in
front of a cyan rim list (the core widened by 1.5 px; holes stay out of the rim); cyan halo = GLOW. --box
240,130,400,240 at 3.2 and 240,125,460,260 at 2.3. Sim px.
The text is not drawn: TITLES notes it (UNIQUE white and SOUND FX yellow on the first line, INCLUDED white and big on
the second; blurred blobs from 57.53, sharp from 57.67, still on at 60.57 when the closing wipe, another family,
covers it). The burst plays over the letters (the letters are behind it).

STATUS: reused from E34 by reference, overlay-checked (red outline) on every drawing against the E35 frames.
Frames: 57.3667 (E34 #0), 57.40 (#2), 57.4333 (#3, held 57.4667), 57.50 (#4), 57.5333 (#5), 57.5667 (#7), 57.60 (#8),
57.6333 (#9), 57.6667 (#10), 57.70 (#12), 57.7333 (#13), 57.7667 (#14, held 57.80), 57.8333 (#15, held 57.8667), 57.90 (#17),
57.9333 (#18, held 57.9667), 58.00 (#19), 58.0333 (#20), 58.0667 (#22, held 58.10, 58.1333), 58.1667 gone. The mapping was
chosen by overlaying the candidate E34 drawings on each E35 frame and keeping the one that follows it.
What is checked: each reused drawing's outline against its own E35 frame (ref_overlay).
Not captured: the cyan fill that blooms over the letters while they form (left to GLOW); everything E34 leaves out.

TITLE AUDIT (2026-12-02): the source promo's own marketing text («UNIQUE SOUND FX / INCLUDED») is not copied: the
titles say «UN TÍTULO / DE EJEMPLO» (neutral sample text the user edits) at the same place; sizes and letter positions
refitted to the old line widths (measured with PIL on the same font). Everything above about the text describes the
reference."""
import ref_22809113_e34 as _e34

# E35 drawing -> E34 drawing (None = gone)
_MAP = [0, 2, 3, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 14, 15, 15, 17, 18, 18, 19, 20, 22, 22, 22, None]

TIMES = [round(57.3667 + f / 30.0, 4) for f in range(len(_MAP))]


def _rim(items, by=1.5):
    out = []
    for it in items:
        if it[0] == "s":
            out.append(("s", it[1], [w + by for w in it[2]]))
        elif it[0] == "p":
            out.append(it)
        # holes stay out of the rim: the cyan shows through the white
    return out


DRAWINGS_core = [[] if k is None else list(_e34.DRAWINGS_core[k]) for k in _MAP]
DRAWINGS = [_rim(d) for d in DRAWINGS_core]

COLOURS = {"DRAWINGS": "#2ad8e8", "DRAWINGS_core": "#f6ffff"}
STYLE = "flat"
GLOW = ("#18c8e0", 10, 0.55)

TITLES = [
    {"text": "UN", "cx": 273.4, "cy": 162, "size_px": 18, "colour": "#ffffff", "t_in": 57.5333, "t_out": 60.6},
    {"text": "TÍTULO", "cx": 344.1, "cy": 162, "size_px": 18, "colour": "#f2e600", "t_in": 57.5333, "t_out": 60.6},
    {"text": "DE EJEMPLO", "cx": 320, "cy": 189, "size_px": 31, "colour": "#ffffff", "t_in": 57.5333, "t_out": 60.6},
]
