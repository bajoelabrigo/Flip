"""Side by side: the reference video's stretch [t0, t1] on the left, our render on the right, each 960x540, looping
three times, labelled — the comparison Jorge reviews.

    py tools/scene_templates/ref_compare.py <video> <t0> <t1> <ours.mp4> <out.mp4>
"""

from __future__ import annotations

import subprocess
import sys

FONT = "C\\:/Windows/Fonts/arialbd.ttf"


def main() -> int:
    video, t0, t1, ours, out = sys.argv[1], float(sys.argv[2]), float(sys.argv[3]), sys.argv[4], sys.argv[5]
    crop = ""
    if len(sys.argv) > 6:                      # x,y,w,h: compare against one cell of a catalog grid
        x, y, w, h = sys.argv[6].split(",")
        crop = f"crop={w}:{h}:{x}:{y},"
    dur = t1 - t0
    lab = lambda s: (f"drawtext=fontfile='{FONT}':text='{s}':fontcolor=white:fontsize=24:x=(w-text_w)/2:y=10:"
                     "box=1:boxcolor=black@0.6:boxborderw=6")
    flt = (f"[0:v]trim={t0}:{t1},setpts=PTS-STARTPTS,fps=30,{crop}scale=960:540,setsar=1,loop=2:{int(dur * 30) + 1}:0,"
           f"{lab('Original')}[l];"
           f"[1:v]fps=30,scale=960:540,setsar=1,loop=2:{int(dur * 30) + 1}:0,{lab('Flip')}[r];"
           f"[l][r]hstack=inputs=2[v]")
    subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", "-i", video, "-i", ours, "-filter_complex", flt,
                    "-map", "[v]", "-an", "-c:v", "libx264", "-crf", "20", "-pix_fmt", "yuv420p", out], check=True)
    print(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
