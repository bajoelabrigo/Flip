"""Side-by-side comparisons of a whole hand-drawn pack: for every ref_<video>_<key>.py that has a render, the
reference from its first drawing to its last (TIMES) next to ours, and all of them joined into one video.

    py tools/scene_templates/ref_compare_pack.py <video id> <prefix> [--only e01,e02] [--no-join]
"""

from __future__ import annotations

import argparse
import glob
import importlib
import os
import subprocess
import sys

V = "E:/FlipStudio/tienda/vfx-estudio/videos-base"
O = "E:/FlipStudio/tienda/vfx-estudio/liquido/propios"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("video")
    ap.add_argument("prefix")
    ap.add_argument("--only", default="")
    ap.add_argument("--no-join", action="store_true")
    a = ap.parse_args()
    only = {k for k in a.only.split(",") if k}
    est = f"{V}/estudio-{a.video}"
    os.makedirs(est, exist_ok=True)
    made = []
    for path in sorted(glob.glob(f"ref_{a.video}_*.py")):
        key = path[len(f"ref_{a.video}_"):-3]
        if "check" in key or "blank" in key or (only and key not in only):
            continue
        ours = f"{O}/{a.prefix}_{key}-1.mp4"
        if not os.path.exists(ours):
            continue
        mod = importlib.import_module(path[:-3])
        T = getattr(mod, "TIMES", None)
        if not T:
            continue
        out = f"{est}/comp-{key}.mp4"
        # a hair after the first drawing so the 30 fps sampling lands on it
        subprocess.run([sys.executable, "ref_compare.py", f"{V}/{a.video}.mp4", f"{T[0] + 0.006:.4f}",
                        f"{T[-1] + 0.05:.4f}", ours, out], check=True, stdout=subprocess.DEVNULL)
        made.append(out)
        print(out)
    if made and not a.no_join and not only:
        lst = f"{est}/lista.txt"
        with open(lst, "w", encoding="utf-8", newline="") as f:
            f.writelines(f"file '{os.path.basename(m)}'\n" for m in made)
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-f", "concat", "-safe", "0", "-i", lst, "-c", "copy",
                        f"{est}/comparacion-original-vs-flip.mp4"], check=True, cwd=est)
        print(f"{est}/comparacion-original-vs-flip.mp4")
    return 0


if __name__ == "__main__":
    sys.exit(main())
