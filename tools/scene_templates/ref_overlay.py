"""Check hand-placed drawings against the reference: for each drawing, the reference frame (grid in sim px) with the
outline of OUR drawing over it in red, so what is off can be moved by eye. Only our own outline is drawn — nothing is
taken from the video.

    py tools/scene_templates/ref_overlay.py <module> <video> <times> <out_dir> [--box x0,y0,x1,y1] [--only 3,4]
       [--scale 2] [--step 20] [--fat 1.0]

<times>: a file with one time per drawing (the `t` column of ref_frames.py), or "t0+n" for n drawings every 1/30 s.
"""

from __future__ import annotations

import argparse
import importlib
import os
import sys

import cv2
import numpy as np

from ref_draw import render


def _frame_at(cap, t):
    """The frame showing at time t, read on from a second before (a seek lands near, not on, the frame)."""
    cap.set(cv2.CAP_PROP_POS_MSEC, max(0.0, t - 1.0) * 1000)
    fr = None
    while True:
        tt = cap.get(cv2.CAP_PROP_POS_MSEC) / 1000.0
        if tt > t:
            return fr
        ok, f2 = cap.read()
        if not ok:
            return fr
        fr = f2


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("module")
    ap.add_argument("video")
    ap.add_argument("times")
    ap.add_argument("out")
    ap.add_argument("--box", default="0,0,640,360")
    ap.add_argument("--only", default="")
    ap.add_argument("--scale", type=float, default=2.0)
    ap.add_argument("--step", type=int, default=20)
    ap.add_argument("--fat", type=float, default=1.0)
    a = ap.parse_args()
    mod = importlib.import_module(a.module)
    importlib.reload(mod)
    D = mod.DRAWINGS
    if "+" in a.times and not os.path.exists(a.times):
        t0, n = a.times.split("+")
        times = [float(t0) + k / 30.0 for k in range(int(n))]
    else:
        times = [float(l.split()[-1]) for l in open(a.times) if l.strip() and not l.startswith("fps")]
    os.makedirs(a.out, exist_ok=True)
    only = {int(v) for v in a.only.split(",") if v}
    x0, y0, x1, y1 = (int(v) for v in a.box.split(","))
    cap = cv2.VideoCapture(a.video)
    fps = cap.get(cv2.CAP_PROP_FPS)
    for i, items in enumerate(D):
        if only and i not in only or i >= len(times):
            continue
        fr = _frame_at(cap, times[i] + 0.25 / fps)
        if fr is None:
            break
        k = fr.shape[1] / 640.0   # video px per sim px (3 for 1080p, 1.5 for 540p)
        crop = fr[int(y0 * k):int(y1 * k), int(x0 * k):int(x1 * k)]
        s = a.scale / k
        img = cv2.resize(crop, None, fx=s, fy=s, interpolation=cv2.INTER_AREA)
        m = render(items, fat=a.fat).astype(np.uint8)[y0:y1, x0:x1]
        big = cv2.resize(m * 255, (img.shape[1], img.shape[0]), interpolation=cv2.INTER_LINEAR)
        cs, _ = cv2.findContours((big > 127).astype(np.uint8), cv2.RETR_LIST, cv2.CHAIN_APPROX_NONE)
        cv2.drawContours(img, cs, -1, (0, 0, 255), 1)
        for x in range((x0 // a.step) * a.step, x1 + 1, a.step):
            px = int((x - x0) * a.scale)
            cv2.line(img, (px, 0), (px, img.shape[0]), (0, 90, 120), 1)
            if x % (a.step * 2) == 0:
                cv2.putText(img, str(x), (px + 2, 12), cv2.FONT_HERSHEY_SIMPLEX, 0.35, (0, 255, 255), 1)
        for y in range((y0 // a.step) * a.step, y1 + 1, a.step):
            py = int((y - y0) * a.scale)
            cv2.line(img, (0, py), (img.shape[1], py), (0, 90, 120), 1)
            cv2.putText(img, str(y), (2, py - 2), cv2.FONT_HERSHEY_SIMPLEX, 0.35, (0, 255, 255), 1)
        cv2.putText(img, f"#{i}  {times[i]:.4f}s", (img.shape[1] - 150, img.shape[0] - 8), cv2.FONT_HERSHEY_SIMPLEX,
                    0.5, (0, 255, 0), 1)
        cv2.imwrite(os.path.join(a.out, f"ov{i:02d}.png"), img)
    print(a.out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
