"""Where an effect is in a reference video, over time: per step, the bounding box, centroid and area of its coloured
(or white) pixels, in SIM px (the 1920x1080 frame / 3, or a catalog cell as it is).

    py tools/scene_templates/ref_measure.py <video> <t0> <t1> [--fps 12] [--cell x,y,w,h]
"""

from __future__ import annotations

import argparse
import sys

import cv2
import numpy as np


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("video")
    ap.add_argument("t0", type=float)
    ap.add_argument("t1", type=float)
    ap.add_argument("--fps", type=float, default=12)
    ap.add_argument("--cell", default="")
    a = ap.parse_args()
    cap = cv2.VideoCapture(a.video)
    t = a.t0
    while t <= a.t1 + 1e-6:
        cap.set(cv2.CAP_PROP_POS_MSEC, t * 1000)
        ok, fr = cap.read()
        if not ok:
            break
        scale = 3.0
        if a.cell:
            x, y, w, h = (int(v) for v in a.cell.split(","))
            fr = fr[y:y + h, x:x + w]
            scale = 1.0
        f_ = fr.astype(int)
        m = (((f_.max(2) - f_.min(2)) > 45) | (f_.min(2) > 200)).astype(np.uint8)
        m = cv2.morphologyEx(m, cv2.MORPH_OPEN, np.ones((3, 3), np.uint8))
        ys, xs = np.nonzero(m)
        if len(xs) > 30:
            print(f"{t:6.2f}  box {xs.min() / scale:5.0f},{ys.min() / scale:4.0f} - {xs.max() / scale:5.0f},"
                  f"{ys.max() / scale:4.0f}  centre {xs.mean() / scale:5.0f},{ys.mean() / scale:4.0f}  "
                  f"area {len(xs) / scale / scale:7.0f}")
        else:
            print(f"{t:6.2f}  -")
        t += 1.0 / a.fps
    return 0


if __name__ == "__main__":
    sys.exit(main())
