"""Review mosaics for Jorge: the app's renders of a section side by side, each looping, with its name (water effects).

    py tools/scene_templates/water_mosaic.py <out name> name1,name2,...  [--cols 4] [--seconds 6]
"""

from __future__ import annotations

import argparse
import subprocess
import sys

import vfx_liquid_gen as g
import vfx_water

FONT = "C\\:/Windows/Fonts/arialbd.ttf"


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("names")
    ap.add_argument("--cols", type=int, default=4)
    ap.add_argument("--seconds", type=float, default=6.0)
    a = ap.parse_args()
    vfx_water.load_sections()
    names = a.names.split(",")
    cw, ch = 480, 300
    inputs, filters = [], []
    for i, n in enumerate(names):
        inputs += ["-stream_loop", "-1", "-i", str(g.OUT / f"{n}-1.mp4")]
        label = g.RECIPES[n][1].replace(":", "\\:").replace("'", "")
        filters.append(f"[{i}:v]fps=30,scale={cw}:{ch - 30}:force_original_aspect_ratio=decrease,"
                       f"pad={cw}:{ch}:(ow-iw)/2:30+(oh-30-ih)/2:color=0x101418,"
                       f"drawtext=fontfile='{FONT}':text='{label}':fontcolor=white:fontsize=18:x=10:y=7[v{i}]")
    rows = (len(names) + a.cols - 1) // a.cols
    for k in range(len(names), rows * a.cols):
        filters.append(f"color=c=0x101418:s={cw}x{ch}:r=30[v{k}]")
    layout = "|".join(f"{(k % a.cols) * cw}_{(k // a.cols) * ch}" for k in range(rows * a.cols))
    filters.append("".join(f"[v{k}]" for k in range(rows * a.cols)) +
                   f"xstack=inputs={rows * a.cols}:layout={layout}[out]")
    out = g.OUT / f"mosaico-{a.out}.mp4"
    subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", *inputs, "-filter_complex", ";".join(filters),
                    "-map", "[out]", "-t", str(a.seconds), "-c:v", "libx264", "-crf", "22", "-pix_fmt", "yuv420p",
                    str(out)], check=True)
    print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
