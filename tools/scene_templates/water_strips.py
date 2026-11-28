"""Review sheet from the app's renders: one row of frames per piece, taken from <name>-1.mp4.

    py tools/scene_templates/water_strips.py gota_suelo,gotera [--cols 7] [--out hoja.png]
"""

from __future__ import annotations

import argparse
import sys

import cv2
import numpy as np

import vfx_liquid_gen as g


def strip(name: str, cols: int, height: int) -> np.ndarray:
    cap = cv2.VideoCapture(str(g.OUT / f"{name}-1.mp4"))
    n = int(cap.get(cv2.CAP_PROP_FRAME_COUNT))
    frames = []
    for i in range(cols):
        cap.set(cv2.CAP_PROP_POS_FRAMES, round(i * (n - 1) / (cols - 1)))
        ok, fr = cap.read()
        if not ok:
            continue
        w = int(fr.shape[1] * height / fr.shape[0])
        frames.append(cv2.resize(fr, (w, height), interpolation=cv2.INTER_AREA))
        frames.append(np.full((height, 3, 3), 60, np.uint8))
    r = np.concatenate(frames, axis=1)
    cv2.putText(r, name, (6, 18), cv2.FONT_HERSHEY_SIMPLEX, 0.55, (120, 255, 255), 1, cv2.LINE_AA)
    return r


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("names")
    ap.add_argument("--cols", type=int, default=7)
    ap.add_argument("--height", type=int, default=140)
    ap.add_argument("--out", default=str(g.OUT / "hoja-app.png"))
    a = ap.parse_args()
    rows = [strip(n, a.cols, a.height) for n in a.names.split(",")]
    W = max(r.shape[1] for r in rows)
    rows = [np.pad(r, ((0, 4), (0, W - r.shape[1]), (0, 0)), constant_values=40) for r in rows]
    cv2.imwrite(a.out, np.concatenate(rows, axis=0))
    print(a.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
