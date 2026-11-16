"""One review sheet for several water pieces: each a row of 8 frames spread over its length (masks only, no app).

    py tools/scene_templates/water_sheet.py gota_suelo,gota_rebota  [--cols 8] [--out hoja.png]
"""

from __future__ import annotations

import argparse
import sys
from pathlib import Path

import cv2
import numpy as np

import vfx_liquid_gen as g
import vfx_water

vfx_water.load_sections()


def row(name: str, cols: int, height: int) -> np.ndarray:
    sim, frames = g.simulate(name, 1)
    idx = g.drawn_frames(sim, len(frames))
    pick = [idx[round(i * (len(idx) - 1) / (cols - 1))] for i in range(cols)]
    tiles = g.preview_image([frames[i] for i in pick], sim.w, sim.h, scale=1)
    out = []
    for t in tiles:
        w = int(t.shape[1] * height / t.shape[0])
        out.append(cv2.resize(t, (w, height), interpolation=cv2.INTER_AREA))
        out.append(np.full((height, 3, 3), 60, np.uint8))
    r = np.concatenate(out, axis=1)
    cv2.putText(r, name, (6, 18), cv2.FONT_HERSHEY_SIMPLEX, 0.55, (255, 255, 120), 1, cv2.LINE_AA)
    return r


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("names")
    ap.add_argument("--cols", type=int, default=8)
    ap.add_argument("--height", type=int, default=150)
    ap.add_argument("--out", default=str(g.OUT / "hoja-revision.png"))
    a = ap.parse_args()
    rows = [row(n, a.cols, a.height) for n in a.names.split(",")]
    W = max(r.shape[1] for r in rows)
    rows = [np.pad(r, ((0, 4), (0, W - r.shape[1]), (0, 0)), constant_values=40) for r in rows]
    cv2.imwrite(a.out, cv2.cvtColor(np.concatenate(rows, axis=0), cv2.COLOR_RGB2BGR))
    print(a.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
