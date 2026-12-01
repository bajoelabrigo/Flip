"""The 150 water effects (docs/estudio-agua/plan-150.md), built from the water study (docs/estudio-agua) on the liquid
generator (vfx_liquid_gen.py: drops, threads, drawn masks, our flat look).

    py tools/scene_templates/vfx_water.py --preview --only gota_agua_rapida
    py tools/scene_templates/vfx_water.py --exe <0.32 flipstudio.exe> --only gota_agua_rapida,gotera

Each section lives in its own module (water_a.py, …); they register their recipes here.
"""

from __future__ import annotations

import math

import cv2
import numpy as np

import vfx_liquid_gen as g
from vfx_liquid_gen import Sim, _disc_chain, _ease


# ------------------------------------------------------------------------------------------------ the pool
class Pool:
    """Still water seen from a little above (an ellipse with its side), and what drops do to it (study, part 1 § 4):
    each impact opens a crater, raises a crown with uneven fingers that throw droplets, sinks back tearing, shoots a
    thin jet up the middle that lets go of a drop, and leaves rings (ellipses) that run out and fade. ts stretches an
    impact's time (1 = our slow motion, 0.3 ≈ real speed); crown/jet can be left out for small drops (only rings)."""

    def __init__(self, s: Sim, cx: float, surf: float, rx: float, ry: float, th: float, rng: np.random.Generator,
                 ring_life: float = 46.0):
        self.s, self.cx, self.surf, self.rx, self.ry, self.th, self.rng = s, cx, surf, rx, ry, th, rng
        self.impacts = []
        self.geo = {}
        self.ring_life = ring_life
        self.extra_liquid = []        # (f) -> mask, added to the water (a stone, a bump)
        s.hooks.append(self.physics)
        s.raster = self.frame
        s.shade = self.shade

    def at(self, u: float, z: float = 0.0):
        """A point on the surface: u across (-1 … 1), z back to front (-1 … 1)."""
        return self.cx + u * self.rx * math.sqrt(max(0.0, 1 - z * z)) * 0.92, self.surf + z * self.ry * 0.85

    def impact(self, u: float, z: float, hit: int, R: float, ts: float = 1.0, crown: bool = True, jet: bool = True,
               fall: int = 16, v0: float = 6.0, drop: bool = True, rings: int = 3, height: float = 1.0,
               crater: bool = True):
        x, y = self.at(u, z)
        imp = dict(x=x, y=y, hit=hit, R=R, ts=ts, crown=crown, jet=jet, rings=rings, height=height, crater=crater,
                   fingers=sorted((self.rng.uniform(-1, 1), self.rng.uniform(0.55, 1.0), self.rng.uniform(0, 1))
                                  for _ in range(int(self.rng.integers(9, 12)))),
                   drop=None, jet_drop=None, back=None)
        if drop:
            g_ = self.s.gravity
            target = y - R
            y0 = target - fall * v0 - g_ * fall * (fall + 1) / 2
            imp["drop"] = self.s.add(x, y0, 0, v0, R, born=max(0, hit - fall), drag=0.0)
        self.impacts.append(imp)
        return imp

    # -- drawing
    def base(self):
        pool = np.zeros((self.s.h, self.s.w), np.uint8)
        cx, surf = int(self.cx), int(self.surf)
        cv2.ellipse(pool, (cx, surf), (int(self.rx), int(self.ry)), 0, 0, 360, 1, -1)
        if self.th > 0:
            cv2.ellipse(pool, (cx, int(self.surf + self.th)), (int(self.rx), int(self.ry)), 0, 0, 180, 1, -1)
            cv2.rectangle(pool, (int(self.cx - self.rx), surf), (int(self.cx + self.rx), int(self.surf + self.th)), 1,
                          -1)
        return pool

    def frame(self, f):
        H_, W_ = self.s.h, self.s.w
        pool = self.base()
        crown = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        geo = {"open": [], "crater": []}
        for imp in self.impacts:
            ts = imp["ts"]
            t = (f - imp["hit"]) / ts
            if t < 0:
                continue
            R, cx, surf = imp["R"], imp["x"], imp["y"]
            Rc = 2.6 * R
            if imp["crown"]:
                rise = _ease(t / 7.0)
                sink = _ease((t - 9) / 9.0)
                hgt = 4.2 * R * rise * (1 - sink) * imp["height"]
                if hgt > 1.5:
                    top_w = Rc * (1.0 + 0.55 * rise)
                    base_w = Rc * 0.95
                    ytop = surf - hgt
                    ry = 0.2 * top_w
                    poly = [(cx - base_w, surf + 0.06 * Rc), (cx - top_w, ytop)]
                    for a in np.linspace(math.pi, 0, 24):
                        poly.append((cx + top_w * math.cos(a), ytop - ry * math.sin(a)))
                    poly.append((cx + base_w, surf + 0.06 * Rc))
                    cv2.fillPoly(crown, [np.array(poly, np.int32)], 1)
                    geo["open"].append((cx, ytop, 0.86 * top_w, 0.8 * ry))
                    for (u, ln, ph) in imp["fingers"]:
                        a = math.acos(max(-1.0, min(1.0, u)))
                        fx, fy = cx + top_w * math.cos(a), ytop - ry * math.sin(a)
                        L = ln * 1.2 * R * _ease((t - 2) / 5.0) * (1 - sink) * imp["height"]
                        if L > 1.5:
                            out = math.cos(a)
                            w0 = 0.22 * R
                            _disc_chain(crown, [(fx + out * L * 0.45 * v, fy - L * v,
                                                 w0 * (1 - v) + 0.09 * R + 0.15 * R * math.exp(-((1 - v) / 0.15) ** 2))
                                                for v in np.linspace(0, 1, 7)])
                    if sink > 0.05:
                        for (u, ln, ph) in imp["fingers"][::2]:
                            hr = 0.55 * R * sink * (0.6 + 0.6 * ph)
                            if hr > 1:
                                cv2.ellipse(crown, (int(cx + 0.8 * top_w * u), int(surf - 0.55 * hgt)),
                                            (int(hr), int(hr * 1.4)), 0, 0, 360, 0, -1)
                    cv2.ellipse(foam, (int(cx), int(surf)), (int(base_w * 1.05), int(0.25 * base_w)), 0, 0, 180, 1,
                                max(1, int(0.27 * R * (1 - sink))))
            elif imp["crater"]:
                c = _ease(t / 4.0) * (1 - _ease((t - 5) / 6.0))
                if c > 0.08:
                    geo["crater"].append((cx, surf, 0.6 * Rc * c, 0.18 * Rc * c))
            if imp["jet"]:
                jh = 5.2 * R * _ease((t - 15) / 9.0) * (1 - _ease((t - 30) / 12.0)) * imp["height"]
                if jh > 2:
                    jd = _ease((t - 30) / 12.0)
                    _disc_chain(crown, [(cx, surf + 2 - jh * v, (0.62 * R) * (1 - 0.45 * v) * (0.6 + 0.4 * (1 - jd)))
                                        for v in np.linspace(0, 1, 12)])
            if imp["crown"]:
                c = _ease(t / 9.0) * (1 - _ease((t - 14) / 10.0))
                if c > 0.08 and not (hgt > 1.5):
                    geo["crater"].append((cx, surf, Rc * c, 0.3 * Rc * c))
            for k, (born, speed) in enumerate(((2, 3.6), (10, 3.0), (20, 2.5))[:imp["rings"]]):
                age = t - born
                if age < 0:
                    continue
                life = 1 - age / self.ring_life
                if life <= 0:
                    continue
                rr = Rc * 0.9 + speed * (R / 11.0) ** 0.5 * age * (1 - 0.006 * age)
                cv2.ellipse(foam, (int(cx), int(surf)), (int(rr), int(self.ry / self.rx * rr)), 0, 0, 360, 1,
                            max(1, int(round(1.4 * life))))
        for fn in self.extra_liquid:
            crown |= fn(f).astype(np.uint8)
        geo["crown"] = crown.astype(bool)
        self.geo[f] = geo
        inside = cv2.erode(pool, np.ones((5, 5), np.uint8))
        foam = foam & (inside | crown)
        liquid = cv2.GaussianBlur((pool | crown).astype(np.float32), (0, 0), 1.4) > 0.5
        return liquid, foam.astype(bool)

    def physics(self, sim, f):
        for imp in self.impacts:
            ts, R = imp["ts"], imp["R"]
            t = (f - imp["hit"]) / ts
            if imp["drop"] is not None and f == imp["hit"]:
                sim.drops[imp["drop"]].r = 0.0
                sim.ones_from, sim.ones_until = f, f + max(2, int(6 * ts))
            if imp["crown"] and imp["hit"] + int(7 * ts) == f:
                Rc = 2.6 * R
                for (u, ln, ph) in imp["fingers"]:
                    if ln < 0.7:
                        continue
                    a = math.acos(max(-1.0, min(1.0, u)))
                    sp = 1.0 / max(0.3, ts) ** 0.5
                    k = sim.add(imp["x"] + Rc * 1.3 * math.cos(a), imp["y"] - (3.2 + ln * 1.1) * R * imp["height"],
                                math.cos(a) * self.rng.uniform(2.0, 3.4) / ts, self.rng.uniform(-3.5, -2.0) / ts,
                                0.3 * R * self.rng.uniform(0.8, 1.3), born=f, hold=int(10 * ts) + 1, fade=0.88,
                                drag=0.01)
                    # At real speed what flies off falls as fast as the rest of the event happens.
                    sim.drops[k].weight = 1.0 / (ts * ts)
            if imp["jet"] and imp["jet_drop"] is None and f == imp["hit"] + int(27 * ts):
                imp["jet_drop"] = sim.add(imp["x"], imp["y"] + 4 - 5.2 * R * imp["height"], 0,
                                          -2.6 / ts, 0.55 * R, born=f, drag=0.0)
                sim.drops[imp["jet_drop"]].weight = 1.0 / (ts * ts)
            j = imp["jet_drop"]
            if j is not None and imp["back"] is None and sim.drops[j].vy > 0 and sim.drops[j].y >= imp["y"] - 4:
                imp["back"] = f
                sim.drops[j].r = 0.0
                for side in (-1, 1):
                    sim.add(imp["x"] + side * 4, imp["y"] - 3, side * 1.6, -2.4, 0.22 * R, born=f, hold=4, fade=0.85,
                            drag=0.02)
        falling = {imp["drop"] for imp in self.impacts if imp["drop"] is not None}
        for k, e in enumerate(sim.drops):
            if k in falling or not sim.live(e, f) or e.vy <= 0:
                continue
            if self.inside(e.x, e.y + 2):
                e.r *= 0.5

    def inside(self, x, y):
        dx, dy = (x - self.cx) / self.rx, (y - self.surf) / self.ry
        return dx * dx + dy * dy <= 1.0

    def shade(self, f, liquid, dark, shine):
        H_, W_ = self.s.h, self.s.w
        top = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(top, (int(self.cx), int(self.surf)), (int(self.rx) - 3, int(self.ry) - 3), 0, 0, 360, 1, -1)
        geo = self.geo.get(f, {})
        crown = geo.get("crown", np.zeros_like(liquid))
        pool_area = (top.astype(bool) | ((np.arange(H_)[:, None] > self.surf) & self.base().astype(bool))) & liquid \
            & ~crown
        dark = dark & ~pool_area
        shine = shine & ~pool_area & ~crown
        d = np.zeros((H_, W_), np.uint8)
        if self.th > 0:
            cv2.ellipse(d, (int(self.cx), int(self.surf + self.th)), (int(self.rx), int(self.ry)), 0, 0, 180, 1, -1)
            cv2.ellipse(d, (int(self.cx), int(self.surf + 2)), (int(self.rx), int(self.ry)), 0, 0, 180, 0, -1)
        for (ox, oy, orx, ory) in geo.get("open", []) + geo.get("crater", []):
            cv2.ellipse(d, (int(ox), int(oy)), (max(1, int(orx)), max(1, int(ory))), 0, 0, 360, 1, -1)
        sh = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(sh, (int(self.cx), int(self.surf)), (int(self.rx * 0.93), int(self.ry * 0.77)), 0, 200, 250, 1,
                    max(2, int(self.ry / 24)))
        return dark | (d.astype(bool) & liquid), shine | (sh.astype(bool) & liquid & ~d.astype(bool))


# ------------------------------------------------------------------------------------------------- registry
def register(name: str, make, es: str):
    g.RECIPES[name] = (make, es, None)


SECTIONS = ("water_a", "water_b", "water_c", "water_d", "water_e", "water_f", "water_g", "water_h",
            "ref_36189143", "ref_4498638", "ref_21114145", "ref_37498543", "ref_50287364", "ref_7808697", "ref_26206919", "ref_38665455", "ref_21241950", "ref_28430177", "ref_21798952", "ref_21114231", "ref_26467463", "ref_1908013", "ref_24055788", "ref_28720706", "ref_22815458", "ref_38264631", "ref_32067681", "ref_21612734", "ref_23506208", "ref_53434525", "ref_45359259", "ref_50502562", "ref_24233504", "ref_24003182", "ref_32173824", "ref_39880637", "ref_52059047", "ref_52076951", "ref_52589536", "ref_54600799", "ref_57009305", "ref_39634167", "ref_52923002", "ref_34240753", "ref_23555189", "ref_22809113", "ref_58324467")


def load_sections():
    import importlib
    for mod in SECTIONS:   # each section registers its recipes
        try:
            importlib.import_module(mod)
        except ModuleNotFoundError as e:
            if e.name != mod:
                raise


SAMPLES = "E:/FlipStudio/tienda/plantillas/muestras"


def _write_doc_with_samples(template, work, name):
    """Like vfx_demo.write_doc, but a photo slot (the logo) shows its sample picture in the render."""
    import json
    from pathlib import Path

    from PIL import Image

    def path_of(sample):
        for ext in (".png", ".jpg"):
            p = Path(SAMPLES) / f"{sample}{ext}"
            if p.exists():
                return p
        raise FileNotFoundError(sample)

    def size_of(sample):
        with Image.open(path_of(sample)) as im:
            return im.size
    doc = template.document(render=True, photo_size=size_of, sample_path=path_of, media_root=None)
    path = Path(work) / f"{name}.json"
    path.write_text(json.dumps(doc, ensure_ascii=False, indent=1), encoding="utf-8")
    return path


def main() -> int:
    import vfx_demo
    vfx_demo.write_doc = _write_doc_with_samples
    load_sections()
    return g.main()


if __name__ == "__main__":
    raise SystemExit(main())
