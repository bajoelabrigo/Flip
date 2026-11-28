"""When does a hand-drawn reference change drawing? Prints the time of every new drawing between t0 and t1 (frames
where enough pixels change; over moving footage every frame changes, so read those by eye), so the hand-placed drawings line up one for one.

    py tools/scene_templates/ref_frames.py <video> <t0> <t1> [--thr 1.0]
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
    ap.add_argument("--thr", type=int, default=40, help="pixels (of 640x360) that change by more than 40 levels")
    a = ap.parse_args()
    cap = cv2.VideoCapture(a.video)
    fps = cap.get(cv2.CAP_PROP_FPS)
    cap.set(cv2.CAP_PROP_POS_MSEC, max(0.0, a.t0 - 1.0) * 1000)   # seeking lands near, not on: read on from before
    prev = None
    out = []
    while True:
        t = cap.get(cv2.CAP_PROP_POS_MSEC) / 1000.0
        ok, fr = cap.read()
        if not ok or t > a.t1:
            break
        g = cv2.resize(cv2.cvtColor(fr, cv2.COLOR_BGR2GRAY), (640, 360), interpolation=cv2.INTER_AREA).astype(np.float32)
        if t >= a.t0 - 1e-6 and (prev is None or int((np.abs(g - prev) > 40).sum()) > a.thr):
            out.append((int(round(t * fps)), t))
        prev = g
    print(f"fps {fps:.3f}; {len(out)} drawings")
    for k, (n, t) in enumerate(out):
        print(f"{k:3d}  frame {n}  t {t:.4f}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
