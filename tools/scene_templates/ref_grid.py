"""One frame of a reference video with a coordinate grid in SIM px (the 1920x1080 frame / 3), to read where each
shape of a hand-drawn effect goes — positions are read by eye and the shapes rebuilt by hand, nothing is copied.

    py tools/scene_templates/ref_grid.py <video> <t> <out.png> [--box x0,y0,x1,y1] [--step 20] [--scale 3]
"""

from __future__ import annotations

import argparse
import sys

import cv2


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("video")
    ap.add_argument("t", type=float)
    ap.add_argument("out")
    ap.add_argument("--box", default="0,0,640,360", help="sim px region to show")
    ap.add_argument("--step", type=int, default=20)
    ap.add_argument("--scale", type=float, default=3.0, help="output px per sim px")
    a = ap.parse_args()
    from ref_overlay import _frame_at
    cap = cv2.VideoCapture(a.video)
    fr = _frame_at(cap, a.t + 0.25 / (cap.get(cv2.CAP_PROP_FPS) or 30.0))   # a plain seek can land a frame early
    if fr is None:
        return 1
    x0, y0, x1, y1 = (int(v) for v in a.box.split(","))
    k = fr.shape[1] / 640.0   # video px per sim px (3 for 1080p, 1.5 for 540p)
    crop = fr[int(y0 * k):int(y1 * k), int(x0 * k):int(x1 * k)]
    s = a.scale / k
    img = cv2.resize(crop, None, fx=s, fy=s, interpolation=cv2.INTER_AREA)
    for x in range((x0 // a.step) * a.step, x1 + 1, a.step):
        px = int((x - x0) * a.scale)
        major = x % (a.step * 5) == 0
        cv2.line(img, (px, 0), (px, img.shape[0]), (0, 200, 255) if major else (0, 90, 120), 1)
        if major or a.step >= 20:
            cv2.putText(img, str(x), (px + 2, 12), cv2.FONT_HERSHEY_SIMPLEX, 0.35, (0, 255, 255), 1)
    for y in range((y0 // a.step) * a.step, y1 + 1, a.step):
        py = int((y - y0) * a.scale)
        major = y % (a.step * 5) == 0
        cv2.line(img, (0, py), (img.shape[1], py), (0, 200, 255) if major else (0, 90, 120), 1)
        cv2.putText(img, str(y), (2, py - 2), cv2.FONT_HERSHEY_SIMPLEX, 0.35, (0, 255, 255), 1)
    cv2.putText(img, f"{a.t:.3f}s", (img.shape[1] - 80, img.shape[0] - 8), cv2.FONT_HERSHEY_SIMPLEX, 0.5, (0, 255, 0), 1)
    cv2.imwrite(a.out, img)
    return 0


if __name__ == "__main__":
    sys.exit(main())
