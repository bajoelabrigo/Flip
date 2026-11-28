"""Study sheet of one effect in a reference video: the frames of [t0, t1] at a given rate, cropped to where the
effect is (the union of what differs from the background), numbered by time.

    py tools/scene_templates/ref_study.py <video> <t0> <t1> <out.png> [--fps 20] [--cols 10] [--h 150]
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
    ap.add_argument("out")
    ap.add_argument("--fps", type=float, default=20)
    ap.add_argument("--cols", type=int, default=10)
    ap.add_argument("--h", type=int, default=150)
    ap.add_argument("--bg", type=int, default=29)
    ap.add_argument("--cell", default="", help="x,y,w,h: study only this part of the frame (a catalog cell)")
    a = ap.parse_args()
    cap = cv2.VideoCapture(a.video)
    frames, ts = [], []
    t = a.t0
    while t <= a.t1 + 1e-6:
        cap.set(cv2.CAP_PROP_POS_MSEC, t * 1000)
        ok, fr = cap.read()
        if ok:
            if a.cell:
                cx, cy, cw, ch = (int(v) for v in a.cell.split(","))
                fr = fr[cy:cy + ch, cx:cx + cw]
            frames.append(fr)
            ts.append(t)
        t += 1.0 / a.fps
    union = np.zeros(frames[0].shape[:2], bool)
    for fr in frames:
        f_ = fr.astype(int)
        # Coloured or white things only (grey watermarks and backgrounds do not count).
        union |= ((f_.max(2) - f_.min(2)) > 45) | (f_.min(2) > 200)
    ys, xs = np.nonzero(union)
    if len(xs):
        x0, x1, y0, y1 = max(0, xs.min() - 20), min(union.shape[1], xs.max() + 20), max(0, ys.min() - 20), \
            min(union.shape[0], ys.max() + 20)
    else:
        x0, x1, y0, y1 = 0, union.shape[1], 0, union.shape[0]
    tiles = []
    for fr, t in zip(frames, ts):
        c = fr[y0:y1, x0:x1]
        w = max(1, int(c.shape[1] * a.h / c.shape[0]))
        c = cv2.resize(c, (w, a.h), interpolation=cv2.INTER_AREA)
        cv2.putText(c, f"{t:.2f}", (3, 14), cv2.FONT_HERSHEY_SIMPLEX, 0.42, (0, 255, 255), 1)
        tiles.append(c)
    rows = []
    for i in range(0, len(tiles), a.cols):
        r = tiles[i:i + a.cols]
        r += [np.zeros_like(tiles[0])] * (a.cols - len(r))
        rows.append(np.concatenate([np.pad(x, ((0, 2), (0, 2), (0, 0))) for x in r], axis=1))
    cv2.imwrite(a.out, np.concatenate(rows, axis=0))
    print(a.out, f"crop {x0},{y0} {x1 - x0}x{y1 - y0}", len(frames), "frames")
    return 0


if __name__ == "__main__":
    sys.exit(main())
