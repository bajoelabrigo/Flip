"""Liquid VFX of our own (Jorge, 2026-11-16: the RTFX look, drawn from scratch so we can ship it).

The six liquid families studied from RTFX (vfx_liquid_rtfx2.py) taught the look: a flat turquoise body with a light
rim, dark pockets low and right and where drops meet, a white shine up and left, drawn on twos. Nothing here is traced:
each piece comes out of a small simulation of our own —

- drops (particles) with a radius, thrown by a recipe per family and pulled by gravity and drag;
- elastic threads between drops that stretch, thin out (they keep their volume) and snap past a length, so a column
  necks and breaks into drops by itself;
- the liquid is the metaball field of drops and threads (they melt into each other where they touch);
- the dark side, the pockets and the shine come from that field and the shape, not from any picture.

Every frame gives three masks (liquid, dark, shine) that vfx_liquid_rtfx2's drawing turns into our shapes (a clipping
group: body with its rim, pockets and shine inside it), one drawing every 2 frames. A seed gives another piece of the
same family.

    py tools/scene_templates/vfx_liquid_gen.py --preview            # quick masks-only sheets, no app
    py tools/scene_templates/vfx_liquid_gen.py --exe <0.32 flipstudio.exe> [--only chorro,goteo] [--seed 3]

Output in E:\\FlipStudio\\tienda\\vfx-estudio\\liquido\\propios.
"""

from __future__ import annotations

import argparse
import math
import os
import subprocess
import tempfile
from dataclasses import dataclass, field
from pathlib import Path

import cv2
import numpy as np

import vfx_demo
from scene import Box, Template
from vfx_liquid_rtfx2 import BODY, DARK, K, RIM, SHINE, crops, outlines, page_frames, part, svg_of

OUT = Path(r"E:\FlipStudio\tienda\vfx-estudio\liquido\propios")
FPS = 30
FOAM, FOAM_RIM = "#f4fbfc", "#bfe0e6"
EMPTY = "M 0 0 L 0.01 0 L 0.01 0.01 Z"
# Two specks too small to show, in opposite corners of the 0..100 box: a gradient fill is mapped on the path's bounding
# box, so with these it spans the whole frame (a gradient fixed to the screen, not to each drawing).
CORNERS = " M 0 0 L 0.01 0 L 0 0.01 Z M 100 100 L 99.99 100 L 100 99.99 Z"
ON = 2   # a new drawing every ON frames (animated on twos)


# --------------------------------------------------------------------------------------------- simulation
# What the study found (docs/plan-vfx.md, «Líquidos propios»): water never vanishes at once — every piece shrinks in
# proportion (8–10 % of the area a frame) while it splits into smaller drops; a thread that snaps leaves a satellite
# drop in its neck and the rest springs back; a falling drop stretches, and after it lets go it wobbles; on the
# ground it flattens into a puddle that spreads and draws back, throwing droplets in arcs that fade in turn.
@dataclass
class Drop:
    x: float
    y: float
    vx: float
    vy: float
    r: float
    born: int = 0          # frame it appears
    shrink: float = 0.0    # radius lost per frame once older than `hold`
    hold: int = 10**6
    pinned: bool = False   # a lip that stays put (goteo)
    drag: float = 0.02
    fade: float = 1.0      # radius kept per frame once older than `hold` (0.95 is about 10 % of the area a frame)
    grow: float = 0.0      # radius gained per frame until `grow_until` frames old (a hanging drop filling up)
    grow_until: int = 0
    sx: float = 1.0        # shape: >1 wider, set each frame from the motion, the wobble and the floor
    sy: float = 1.0
    wobble: float = 0.0    # amplitude of the oscillation after letting go (decays)
    wobble_t: int = 0
    on_floor: bool = False
    spread: float = 0.0    # puddle: how far it has flattened
    weight: float = 1.0    # gravity multiplier: a heavy tip stretches the thread it hangs from like elastic
    foam: bool = False     # white foam (its own layer, over the water, not clipped): cascade foam, ripples


@dataclass
class Thread:
    a: int
    b: int
    rest: float
    snap: float = 2.2      # breaks past rest * snap
    pull: float = 0.06     # how hard it pulls the drops back together
    alive: bool = True
    satellite: bool = True  # a small drop is left in the neck when it snaps
    recoil: float = 0.9     # how hard both ends spring back when it snaps (elastic: more)


@dataclass
class Sim:
    w: int
    h: int
    frames: int
    gravity: float = 0.35
    floor: float | None = None   # the ground (y), or none
    drops: list = field(default_factory=list)
    threads: list = field(default_factory=list)
    hooks: list = field(default_factory=list)   # f(sim, frame) run before each step
    ones_until: int = 0          # drawn on ones (every frame) from ones_from to before this frame, on twos else
    ones_from: int = 0
    palette: tuple | None = None  # (body, dark, shine, rim) for another water than the turquoise
    skip: int = 0                 # frames simulated before the recording starts (a loop that opens already full)
    raster: object = None         # f -> (liquid, foam) masks drawn directly (a shape that stays: cascade, wave)
    shade: object = None          # (f, liquid, dark, shine) -> (dark, shine): shading of its own (a flat surface)
    k: float = 0.0                # output pixels per sim pixel (0 = K); a finer sim canvas for thin things (rain)
    decorate: object = None       # (template, water track, W, H, dur) -> None: text, a logo, more tracks
    rim_w: float = 1.0            # the body's rim width (in sim px)
    glow: tuple | None = None     # (colour, radius in output px, opacity): a soft halo round the water
    body_paint: dict | None = None  # a fill layer (scene.gradient) for the body instead of the flat colour
    foam_palette: tuple | None = None  # (fill, rim) of the second layer instead of white foam
    ss: int = 0                   # trace outlines supersampled this many times (smooth, sub-pixel edges); 0 = off
    shine_polys: dict = field(default_factory=dict)
    # More flat colours (a hand-drawn piece in three colours): [{"name", "colour", "mask": f -> bool mask,
    # "front": drawn over the water or behind it, "glow": (colour, radius, opacity) | None, "paint": layer | None,
    # "opacity": 0..1}] — each its own part, so its colour stays editable.
    extra_layers: list = field(default_factory=list)  # frame -> [(points, holes)]: the shine drawn as vectors
    rng: np.random.Generator = field(default_factory=lambda: np.random.default_rng(0))

    def add(self, *a, **k) -> int:
        self.drops.append(Drop(*a, **k))
        return len(self.drops) - 1

    def link(self, a, b, **k):
        d = math.dist((self.drops[a].x, self.drops[a].y), (self.drops[b].x, self.drops[b].y))
        self.threads.append(Thread(a, b, max(d, 1.0), **k))

    def live(self, d: Drop, f: int) -> bool:
        return f >= d.born and d.r > 0.6

    def threads_of(self, i: int):
        return [t for t in self.threads if t.alive and (t.a == i or t.b == i)]

    def _snap(self, t: Thread, f: int):
        t.alive = False
        a, b = self.drops[t.a], self.drops[t.b]
        if t.satellite and min(a.r, b.r) > 3.0:
            # The neck breaks next to the big drop and, before it springs back, near the other end: a satellite.
            u = 0.45 + 0.1 * float(self.rng.random())
            self.drops.append(Drop(a.x + u * (b.x - a.x), a.y + u * (b.y - a.y), 0.5 * (a.vx + b.vx),
                                   0.5 * (a.vy + b.vy), 0.32 * min(a.r, b.r), born=f, hold=2, fade=0.9, drag=0.02))
        # Both ends spring back toward themselves, and whichever is now loose wobbles.
        dx, dy = b.x - a.x, b.y - a.y
        dist = math.hypot(dx, dy) or 1.0
        for i, d, s in ((t.a, a, -1.0), (t.b, b, 1.0)):
            if not d.pinned:
                d.vx += s * t.recoil * dx / dist
                d.vy += s * t.recoil * dy / dist
            if not self.threads_of(i):
                d.wobble, d.wobble_t = 0.28, f

    def _impact(self, d: Drop, f: int):
        """A drop reaching the ground: a puddle that spreads and draws back, droplets thrown out by the speed."""
        v = max(d.vy, 0.0)
        d.on_floor = True
        d.y = self.floor - 0.3 * d.r
        d.vx *= 0.25
        d.vy = 0.0
        d.spread = 0.0
        d.hold = min(d.hold, f - d.born + 3)
        d.fade = min(d.fade, 0.93)
        n = int(min(8, v / 2.2))
        for k in range(n):
            side = -1 if k % 2 == 0 else 1
            ang = math.radians(float(self.rng.uniform(35, 75)))
            sp = v * float(self.rng.uniform(0.35, 0.6))
            self.drops.append(Drop(d.x + side * 0.9 * d.r, self.floor - 0.6 * d.r, side * sp * math.cos(ang),
                                   -sp * math.sin(ang), d.r * float(self.rng.uniform(0.18, 0.32)), born=f, hold=3,
                                   fade=0.92, drag=0.02, foam=d.foam))

    def step(self, f: int):
        for hook in self.hooks:
            hook(self, f)
        for t in self.threads:
            if not t.alive:
                continue
            a, b = self.drops[t.a], self.drops[t.b]
            if not (self.live(a, f) and self.live(b, f)):
                continue
            dx, dy = b.x - a.x, b.y - a.y
            dist = math.hypot(dx, dy) or 1e-6
            if dist > t.rest * t.snap:
                self._snap(t, f)
                continue
            # Water that thin cannot hold: once either end has shrunk to a speck the thread lets go (otherwise a
            # fading neck lingers as a hairline).
            if min(a.r, b.r) < 2.6 and t.rest < 999:
                sat, t.satellite = t.satellite, False
                self._snap(t, f)
                t.satellite = sat
                continue
            # A thread pulls both ends back toward its rest length (surface tension), never pushes them apart.
            if dist > t.rest:
                k = t.pull * (dist - t.rest) / dist
                for d, s in ((a, 1.0), (b, -1.0)):
                    if not d.pinned:
                        d.vx += s * k * dx * 0.5
                        d.vy += s * k * dy * 0.5
        for d in list(self.drops):
            if not self.live(d, f) or d.pinned:
                continue
            if d.on_floor:
                # The puddle flattens out fast, then draws back as it shrinks.
                d.spread = min(1.0, d.spread + 0.35)
                d.x += d.vx
                d.vx *= 0.8
                continue
            d.vy += self.gravity * d.weight
            d.vx *= 1.0 - d.drag
            d.vy *= 1.0 - d.drag
            d.x += d.vx
            d.y += d.vy
            if self.floor is not None and d.vy > 0 and d.y + d.r * d.sy >= self.floor:
                self._impact(d, f)
        for d in self.drops:
            age = f - d.born
            if d.grow and 0 <= age < d.grow_until:
                d.r += d.grow
            if age > d.hold:
                d.r = max(0.0, d.r * d.fade - d.shrink)
                if d.r < 3.0:
                    d.r *= 0.82   # the last specks go quicker: they read as dust, not water
            # The shape: stretched along a fast fall, wobbling after letting go, flat on the ground.
            if d.on_floor:
                d.sx = 1.0 + 1.3 * d.spread * (0.6 + 0.4 * min(1.0, d.r / 8.0))
                d.sy = 0.5
            else:
                speed = math.hypot(d.vx, d.vy)
                st = 1.0 + min(0.35, 0.02 * speed) if not d.pinned else 1.0
                if d.wobble:
                    t = f - d.wobble_t
                    st *= 1.0 + d.wobble * math.exp(-t / 9.0) * math.cos(t * 0.7)
                d.sy, d.sx = st, 1.0 / math.sqrt(st)

    def field(self, f: int, scale: float = 1.0, foam: bool = False):
        """The metaball field on a w x h grid (1 = the liquid's edge), of the water or of the foam drops."""
        H, W = int(self.h * scale), int(self.w * scale)
        ys, xs = np.mgrid[0:H, 0:W].astype(np.float32) / scale
        fld = np.zeros((H, W), np.float32)
        for d in self.drops:
            if not self.live(d, f) or d.foam != foam:
                continue
            fld += d.r * d.r / (((xs - d.x) / d.sx) ** 2 + ((ys - d.y) / d.sy) ** 2 + 1e-3)
        for t in self.threads:
            if not t.alive:
                continue
            a, b = self.drops[t.a], self.drops[t.b]
            if not (self.live(a, f) and self.live(b, f)) or a.foam != foam or b.foam != foam:
                continue
            dx, dy = b.x - a.x, b.y - a.y
            dist2 = dx * dx + dy * dy
            if dist2 < 1e-6:
                continue
            # The thread keeps its volume: the longer, the thinner (the neck before a drop lets go).
            r = 0.62 * min(a.r, b.r) * min(1.0, math.sqrt(t.rest / math.sqrt(dist2)))
            u = np.clip(((xs - a.x) * dx + (ys - a.y) * dy) / dist2, 0.0, 1.0)
            px, py = a.x + u * dx, a.y + u * dy
            fld += r * r / ((xs - px) ** 2 + (ys - py) ** 2 + 1e-3)
        if self.floor is not None:
            fld[int(self.floor * scale) + 1:, :] = 0.0   # nothing below the ground
        return fld


# ------------------------------------------------------------------------------------------------ recipes
def chorro(rng: np.random.Generator):
    """A column shot up from the ground: up in three frames (drawn on ones), it slows and hangs, its necks thin and
    snap (satellites between the bulges), and the pieces fall back, splash on the ground and fade away."""
    s = Sim(170, 340, 46, gravity=1.0, floor=332.0, ones_until=5, rng=rng)
    sway, phase = rng.uniform(0.6, 1.2), rng.uniform(0, 2 * math.pi)
    sizes = [rng.uniform(15, 19) if i in (1, 5, 9) else rng.uniform(5.5, 7.5) for i in range(12)]
    prev = None
    for i in range(12):
        # The first out is the fastest: the head flies on, the tail falls back, the middle stretches.
        speed = 17.5 - 1.1 * (11 - i) + rng.uniform(-0.3, 0.3)
        # Stacked from the ground up and shown a third at a time: the column shoots up in three frames.
        idx = s.add(85 + 6 * math.sin(phase + i * 0.7), 322 - 14 * i, sway * math.sin(phase + i * 0.9), -speed,
                    sizes[i], born=i // 4,
                    hold=11 + i // 3, fade=0.945, drag=0.012)
        if prev is not None:
            s.link(prev, idx, snap=rng.uniform(1.45, 1.8), pull=0.008)
        prev = idx
    return s


def goteo(rng: np.random.Generator):
    """Liquid that drips like elastic (Jorge, 2026-11-16: «que caiga como elástico y se rompa»): a thin tongue with a
    heavy bulb at its tip stretches far down from the body before the bulb lets go and the rest springs back up; then
    the body itself lets go and falls, stretching into a string of bulbs with thin necks that part into drops, while
    the two ends left on top stretch into arms that snap and draw back to their sides. Drops splash on the ground;
    everything shrinks away little by little."""
    s = Sim(240, 520, 94, gravity=0.62, floor=505.0, rng=rng)
    cx = 120 + rng.uniform(-12, 12)
    # The body: a fat lump of liquid on top, its middle over the drip.
    body = []
    for i in range(9):
        x = cx - 64 + i * 16 + rng.uniform(-1.5, 1.5)
        centre = abs(i - 4) <= 1
        # A rounded lump: fuller in the middle but no lower, so it does not start as a downward point.
        body.append(s.add(x, 70 + rng.uniform(-1.5, 1.5), 0, 0,
                          (15.0 if centre else 12.5 + 1.2 * (abs(i - 4) <= 2)) + rng.uniform(-1, 1), pinned=True,
                          hold=66, fade=0.93,
                          drag=0.06))
    for a, b in zip(body, body[1:]):
        s.link(a, b, snap=3.2, pull=0.05, recoil=2.2)
    # Hidden in the middle of the body: drops stacked under one another, heavier toward the bottom. When the body
    # lets go they pull apart like elastic into a string of bulbs and necks that part one by one.
    column, prev_c, sizes_full = [], body[4], []
    for i, (r, w) in enumerate(((14.5, 1.0), (13.0, 1.12), (12.0, 1.25), (11.0, 1.4), (10.0, 1.6))):
        # Small and inside the body until it lets go (full size, it pushed the body into a downward point).
        full = r + rng.uniform(-0.8, 0.8)
        idx = s.add(s.drops[body[4]].x + rng.uniform(-1, 1), 70 + 2 * i, 0, 0, 0.45 * full,
                    pinned=True, drag=0.03, hold=10**6, fade=0.95)
        s.drops[idx].weight = w
        sizes_full.append(full)
        s.link(prev_c, idx, snap=3.4 + 0.3 * rng.random(), pull=0.05, recoil=2.0)
        column.append(idx)
        prev_c = idx
    # The tongue: a string of thin drops hanging from the middle, a bulb at its tip that fills up and pulls.
    prev = body[4]
    tongue = []
    for i in range(7):
        r = 7.5 - 0.35 * i
        # Gathered inside the body at first (their rest length set apart): the bulb pulls them out one by one, so
        # the tongue grows out of the lump instead of starting as a point under it.
        idx = s.add(s.drops[body[4]].x + rng.uniform(-0.8, 0.8), 74 + 1.5 * i, 0, 0, r, drag=0.08, hold=60, fade=0.93)
        s.link(prev, idx, snap=4.2, pull=0.32 - 0.03 * i, recoil=2.0, satellite=i > 3)
        s.threads[-1].rest = 7.0
        tongue.append(idx)
        prev = idx
    tip = s.add(s.drops[body[4]].x, 86, 0, 0, 8.0, grow=0.36, grow_until=18, weight=1.6, drag=0.02, hold=10**6,
                fade=0.95)
    s.link(prev, tip, snap=3.0, pull=0.12, recoil=2.4)
    s.threads[-1].rest = 9.0

    def let_go(sim, f):
        # A beat after the bulb has gone, the middle of the body lets go too and falls stretching; its ends stay.
        if f == 30:
            sim.drops[body[4]].pinned = False
            for i, full in zip(column, sizes_full):
                d = sim.drops[i]
                d.pinned = False
                # It fills out to its size over a few frames as it pulls away.
                # (grow runs while age < grow_until, age counted from its birth: six more frames from now)
                d.grow, d.grow_until = (full - d.r) / 6.0, (f - d.born) + 6
            # The falling middle thins into bulbs and necks: its threads to the ends become long elastic arms.
            for t in sim.threads:
                if t.a in body and t.b in body:
                    t.snap, t.pull = 3.6, 0.03
            for i in tongue:
                sim.drops[i].weight = 1.15
        if f == 54:
            for i in (2, 3, 5, 6):
                sim.drops[body[i]].pinned = False
    s.hooks.append(let_go)
    return s


def _splash_sheets(s: Sim, cx: float, floor: float, f: int, rng: np.random.Generator, power: float = 1.0):
    """The splash itself: two sheets thrown out sideways from where the drop hit, their thick rim tearing into
    droplets, a few droplets flung off at once (prompt splash), a short bump in the middle."""
    for side in (-1, 1):
        prev = None
        n = 9
        for i in range(n):
            u = i / (n - 1)
            ang = math.radians(90 - side * (8 + 32 * u) + rng.uniform(-3, 3))
            sp = (9.0 + 8.0 * u) * rng.uniform(0.92, 1.08) * power
            r = ((9.5 + 6.0 * u * u) * rng.uniform(0.85, 1.1) if i < n - 1 else rng.uniform(13, 16)) * power
            idx = s.add(cx + side * 6 * u, floor - 5 - 4 * u, sp * math.cos(ang), -sp * math.sin(ang), r,
                        born=f + i // 4, hold=7 + i // 3, fade=0.93, drag=0.035)
            if prev is not None:
                s.link(prev, idx, snap=rng.uniform(1.5, 2.1), pull=0.02, recoil=1.2)
            prev = idx
        for k in range(3):
            ang = math.radians(90 - side * rng.uniform(40, 60))
            sp = rng.uniform(13, 17) * power
            s.add(cx + side * 8, floor - 9, sp * math.cos(ang), -sp * math.sin(ang), rng.uniform(4, 6.5) * power,
                  born=f + 1, hold=6, fade=0.92, drag=0.02)
    s.add(cx, floor - 5, 0, -3.0, 16 * power, born=f, hold=3, fade=0.88, drag=0.2)


def salpicadura(rng: np.random.Generator):
    """A drop falls from above, hits the ground, and the splash opens there: two sheets thrown out sideways, their
    rims tearing into droplets that fall back, splash in turn and fade away (a story: cause, splash, the end)."""
    floor = 305.0
    s = Sim(440, 360, 42, gravity=0.7, floor=floor, rng=rng)
    cx = 220 + rng.uniform(-10, 10)
    # The cause: a drop falling into the frame, stretched by its speed.
    drop = s.add(cx, 20, 0, 9.0, 13.0, drag=0.0)
    s.drops[drop].weight = 1.4
    state = {"done": False}

    def hit(sim, f):
        d = sim.drops[drop]
        if not state["done"] and d.y + d.r * d.sy >= floor - 4:
            state["done"] = True
            d.r = 0.0                                   # it becomes the splash
            sim.ones_from, sim.ones_until = f, f + 4    # the burst drawn on ones
            _splash_sheets(sim, d.x, floor, f, rng)
    s.hooks.append(hit)
    return s


def racimo(rng: np.random.Generator):
    """A lump of liquid thrown in from one side: as it flies its lobes pull apart (a Y), the necks stretch thin and
    snap, and the drops fly on in an arc, round up and shrink away."""
    s = Sim(320, 240, 30, gravity=0.18, rng=rng)
    cx, cy = 40.0, 150 + rng.uniform(-6, 6)
    throw_x, throw_y = rng.uniform(7.0, 8.0), rng.uniform(-4.2, -3.6)
    core = s.add(cx, cy, throw_x, throw_y, rng.uniform(24, 27), hold=12, fade=0.92, drag=0.025)
    base = rng.uniform(0, 2 * math.pi)
    for i in range(3):
        a = base + i * 2 * math.pi / 3 + rng.uniform(-0.25, 0.25)
        dist, sp = rng.uniform(26, 32), rng.uniform(1.9, 2.6)
        lobe = s.add(cx + dist * math.cos(a), cy + dist * math.sin(a), throw_x + sp * math.cos(a),
                     throw_y + sp * math.sin(a), rng.uniform(15, 20), hold=12, fade=0.92, drag=0.025)
        prev = core
        for j, u in enumerate((0.38, 0.68)):
            nk = s.add(cx + u * dist * math.cos(a), cy + u * dist * math.sin(a), throw_x + u * sp * math.cos(a),
                       throw_y + u * sp * math.sin(a), rng.uniform(9, 11) * (1 - 0.2 * j), hold=10, fade=0.9,
                       drag=0.025)
            s.link(prev, nk, snap=rng.uniform(1.5, 1.8), pull=0.03, recoil=1.4)
            prev = nk
        s.link(prev, lobe, snap=rng.uniform(1.5, 1.8), pull=0.03, recoil=1.4)
    return s


def anillo(rng: np.random.Generator):
    """Seen from above: a drop falls toward the ground (it grows as it comes closer), hits a thin film of water and
    the impact throws out a ring, thicker in places, that tears into arcs, dashes and specks; a little of the drop
    stays in the middle and fades."""
    s = Sim(280, 280, 30, gravity=0.0, rng=rng)
    cx, cy = 140.0, 140.0
    drop = s.add(cx, cy, 0, 0, 5.0, grow=1.6, grow_until=7, drag=0.0)
    state = {"done": False}

    def hit(sim, f):
        if state["done"] or f < 7:
            return
        state["done"] = True
        d = sim.drops[drop]
        r_hit = d.r
        d.r, d.grow = 0.62 * r_hit, 0.0
        d.hold, d.fade = 0, 0.9                       # what is left in the middle shrinks away
        sim.ones_from, sim.ones_until = f, f + 4
        n = 40
        ids = []
        spin = rng.uniform(0.01, 0.03) * (1 if rng.random() < 0.5 else -1)
        p1, p2 = rng.uniform(0, 2 * math.pi), rng.uniform(0, 2 * math.pi)
        for i in range(n):
            a = 2 * math.pi * i / n
            thick = 4.2 + 2.0 * math.sin(3 * a + p1) + 1.2 * math.sin(5 * a + p2)
            r0, out = r_hit * 0.9, rng.uniform(8.0, 9.5)
            ids.append(sim.add(cx + r0 * math.cos(a), cy + r0 * math.sin(a),
                               out * math.cos(a) - spin * r0 * math.sin(a), out * math.sin(a) + spin * r0 * math.cos(a),
                               max(2.2, thick), born=f, hold=4, fade=0.88, drag=0.16))
        for i in range(n):
            sim.link(ids[i], ids[(i + 1) % n], snap=rng.uniform(1.25, 1.7), pull=0.01, recoil=0.6, satellite=False)
    s.hooks.append(hit)
    return s


def gota(rng: np.random.Generator):
    """A drop thrown up out of a little puddle (Jorge, 2026-11-16: «no entiendo si el agua cae o si la tiran de
    abajo a arriba», and at the top it looked like it hit something): the puddle is there from the start, a jet rises
    out of it still joined to it (a Worthington jet), lets go of the puddle, its round head slows to a stop at the top
    — no flattening, nothing up there — and falls back speeding up, the tail breaking into droplets on the way, all of
    it landing in the puddle with a small splash and fading away."""
    floor = 268.0
    s = Sim(150, 290, 50, gravity=1.15, floor=floor, ones_until=4, rng=rng)
    # The puddle: flat drops on the ground from the first frame.
    puddle = []
    for dx, r in ((-22, 9.0), (0, 12.0), (22, 9.0)):
        d = s.add(75 + dx + rng.uniform(-2, 2), floor - 0.3 * r, 0, 0, r, hold=36, fade=0.93)
        s.drops[d].on_floor, s.drops[d].spread = True, 1.0
        puddle.append(d)
    # The jet: stacked on the puddle, the top one fastest; its foot stays in the puddle for a few frames.
    v = rng.uniform(18.5, 19.5)
    ids = []
    for i in range(6):
        r = 9.5 if i == 0 else 7.2 - 0.6 * i
        d = s.add(75 + rng.uniform(-0.5, 0.5), floor - 14 - 7 * (5 - i), rng.uniform(-0.15, 0.15),
                  -(v - 2.3 * i), r, hold=20 if i else 10**6, fade=0.92, drag=0.008)
        ids.append(d)
        if i:
            s.link(ids[i - 1], d, snap=rng.uniform(2.4, 2.9), pull=0.025, recoil=1.0)
    foot = ids[-1]
    s.drops[foot].pinned = True
    s.link(puddle[1], foot, snap=9.0, pull=0.05, satellite=False)
    head = s.drops[ids[0]]
    head.grow, head.grow_until = 0.55, 8

    def lift(sim, f):
        # The foot lets go of the puddle once the jet has stretched out of it.
        if f == 5:
            sim.drops[foot].pinned = False
            sim.drops[foot].vy = -4.0
        # The head fades only after it has fallen back into the puddle (on_floor turns its fade on).
    s.hooks.append(lift)
    return s


BLUE = ("#3c9ed0", "#1f6a98", "#e8f6ff", "#8fcbe8")   # the cascade's water: deeper blue


def _bez(p0, p1, p2, s):
    a = (1 - s) * (1 - s)
    b = 2 * (1 - s) * s
    c = s * s
    return (a * p0[0] + b * p1[0] + c * p2[0], a * p0[1] + b * p1[1] + c * p2[1])


def _bez_d(p0, p1, p2, s):
    return (2 * (1 - s) * (p1[0] - p0[0]) + 2 * s * (p2[0] - p1[0]),
            2 * (1 - s) * (p1[1] - p0[1]) + 2 * s * (p2[1] - p1[1]))


def cascada(rng: np.random.Generator):
    """A spout pouring without end (a loop): thin at the spout at the top right, the water curves down and spreads
    into a horn-shaped curtain; bands of white foam with a scalloped lower edge run down across it; at the foot it
    boils into white foam; little splashes at the spout. Drawn from its centre line (not drops): the shape stays,
    the foam runs — as a pour does."""
    W_, H_ = 270, 430
    period = 36                                          # frames for the foam to move one band down: the loop
    s = Sim(W_, H_, 2 * period + 14, gravity=0.5, floor=420.0, rng=rng)   # + the warm-up: a whole loop recorded
    s.palette = BLUE
    s.skip = 14                                          # the spray and the falling drops already going
    p0, p1, p2 = (236.0, 42.0), (92.0, 52.0), (98.0, 372.0)
    blobs = [(rng.uniform(-0.45, 0.45), rng.uniform(0, 1), rng.uniform(7, 15)) for _ in range(12)]
    specks = [(rng.uniform(0, 1), rng.uniform(-1, 1)) for _ in range(4)]

    def frame(f):
        liquid = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        t = (f % period) / period
        N = 70

        def edge_pt(si, w, wob=0.0):
            x, y = _bez(p0, p1, p2, si)
            dx, dy = _bez_d(p0, p1, p2, si)
            n = math.hypot(dx, dy) or 1.0
            nx, ny = -dy / n, dx / n
            width = 7 + 112 * si ** 1.2
            k = (w - 0.5) * width + wob
            return x + nx * k, y + ny * k

        wob = lambda si, side: 2.2 * math.sin(11 * si - 2 * math.pi * f / period + side) * si
        left = [edge_pt(i / N, 0.0, wob(i / N, 0.0)) for i in range(N + 1)]
        right = [edge_pt(i / N, 1.0, wob(i / N, 1.7)) for i in range(N + 1)]
        poly = np.array(left + right[::-1], np.int32)
        cv2.fillPoly(liquid, [poly], 1)
        # The bands of foam running down: one every 0.2 of the length, a band a frame-exact loop.
        for kb in range(-1, 7):
            st = 0.12 + 0.2 * (kb + t)
            if st < 0.1 or st > 0.9:
                continue
            h = 0.03 + 0.025 * st
            # Both edges wavy; the lower one hangs in tongues (longer lower down).
            top = [edge_pt(st - 0.012 * math.sin(2.6 * math.pi * (w / 16) + kb * 1.3), w / 16) for w in range(17)]
            bottom = []
            for w in range(16, -1, -1):
                ww = w / 16
                drip = 0.045 * max(0.0, math.sin(3.6 * math.pi * ww + kb * 0.9)) ** 1.6 * (0.5 + 1.0 * st)
                bottom.append(edge_pt(min(1.0, st + h + drip), ww))
            cv2.fillPoly(foam, [np.array(top + bottom, np.int32)], 1)
        # The foot: the last of the curtain is foam, and it boils into blobs that pulse with the loop.
        foot_top = [edge_pt(0.9 - 0.015 * math.sin(3 * math.pi * w / 16 + 2 * math.pi * t), w / 16) for w in range(17)]
        foot_bot = []
        for w in range(16, -1, -1):
            ww = w / 16
            tongue = 0.045 * max(0.0, math.sin(4.2 * math.pi * ww + 2 * math.pi * t)) ** 1.5
            foot_bot.append(edge_pt(1.0, ww)[0:1] + (edge_pt(1.0, ww)[1] + 260 * tongue,))
        cv2.fillPoly(foam, [np.array(foot_top + foot_bot, np.int32)], 1)
        bx, by = _bez(p0, p1, p2, 1.0)
        foam &= cv2.dilate(liquid, np.ones((3, 3), np.uint8)) | (np.arange(H_)[:, None] > by - 26)
        return liquid.astype(bool), foam.astype(bool)
    def physics(sim, f):
        # Where the water is born: a fan of droplets and spikes flung out of the spout every frame.
        dx, dy = _bez_d(p0, p1, p2, 0.0)
        base = math.atan2(dy, dx)
        for _ in range(3):
            # Born already apart from the stream (or they melt into it and the spout looks like a trumpet).
            a = base + math.pi + rng.uniform(-1.5, 1.5) if rng.random() < 0.6 else base + rng.uniform(-1.4, 1.4)
            sp = rng.uniform(2.5, 5.0)
            off = rng.uniform(9, 14)
            sim.add(p0[0] + off * math.cos(a), p0[1] + off * math.sin(a), sp * math.cos(a), sp * math.sin(a) - 1.0,
                    rng.uniform(2.0, 3.4), born=f, hold=3, fade=0.83, drag=0.02)
        # Where it lands: the foot keeps pouring drops down; they hit the ground (Sim.floor: puddle + bounce).
        bx, by = _bez(p0, p1, p2, 1.0)
        for _ in range(2):
            u = rng.uniform(-0.5, 0.5)
            e = sim.add(bx + u * 110, by + rng.uniform(12, 24), rng.uniform(-0.6, 0.6) + u * 1.5, rng.uniform(4.0, 6.5),
                        rng.uniform(3.0, 5.0), born=f, hold=6, fade=0.9, drag=0.01)
            sim.drops[e].foam = True
        # What has landed splashes and is gone at once: it must not pile up into a mound.
        for d in sim.drops:
            if d.on_floor:
                d.fade = min(d.fade, 0.6)
    s.hooks.append(physics)
    s.raster = frame
    return s


def ondas(rng: np.random.Generator):
    """A drop falls into still water: a small jet jumps back up and drops again, and thin white rings open on the
    water one after another, growing and fading."""
    s = Sim(420, 260, 64, gravity=0.8, rng=rng)
    cx, surface = 210.0, 196.0
    drop = s.add(cx, 10, 0, 6.0, 9.0, drag=0.0)
    state = {"hit": None}

    def ring(sim, f, speed, thick):
        # Starts wide enough not to fill in, and its drops are held by threads that never break, so it stays a
        # line as it grows (thinner and thinner) instead of turning into dots.
        n = 48
        ids = []
        for i in range(n):
            a = 2 * math.pi * i / n
            d = sim.add(cx + 34 * math.cos(a), surface + 0.3 * 34 * math.sin(a), speed * math.cos(a),
                        0.3 * speed * math.sin(a), thick, born=f, hold=10, fade=0.93, drag=0.035)
            sim.drops[d].foam = True
            sim.drops[d].weight = 0.0
            ids.append(d)
        for i in range(n):
            sim.link(ids[i], ids[(i + 1) % n], snap=60.0, pull=0.0, satellite=False)
            # A long rest length: the line keeps its thickness (a thread thins as it stretches past its rest).
            sim.threads[-1].rest, sim.threads[-1].snap = 1000.0, 1.0

    def hit(sim, f):
        d = sim.drops[drop]
        if state["hit"] is None and d.y >= surface:
            state["hit"] = f
            d.r = 0.0
            sim.ones_from, sim.ones_until = f, f + 4
            j = sim.add(cx, surface, 0, -10.0, 6.5, born=f + 2, hold=8, fade=0.9, drag=0.01)
            t = sim.add(cx, surface + 6, 0, -6.5, 4.8, born=f + 2, hold=6, fade=0.88, drag=0.01)
            sim.link(j, t, snap=2.0, pull=0.03)
            for side in (-1, 1):
                sim.add(cx + side * 6, surface - 2, side * 3.4, -5.8, 3.4, born=f + 1, hold=5, fade=0.88, drag=0.02)
        h = state["hit"]
        if h is not None and f in (h, h + 8, h + 17):
            k = (f - h) // 8
            ring(sim, f, 7.5 - 1.6 * k, 2.4 - 0.3 * k)
        # What falls back sinks into the water.
        if h is not None:
            for e in sim.drops:
                if sim.live(e, f) and not e.foam and e.vy > 0 and e.y > surface:
                    e.r *= 0.45
    s.hooks.append(hit)
    return s


def corona(rng: np.random.Generator):
    """A drop falls into a shallow pool: a hollow crown rises out of it — two walls leaning out — and a droplet forms
    at the tip of each of its points and flies off; the crown sinks back into the pool, which settles and fades."""
    floor = 270.0
    s = Sim(420, 300, 58, gravity=0.62, floor=floor, rng=rng)
    cx = 210.0
    for dx, r in ((-75, 9), (-45, 11), (-15, 12), (15, 12), (45, 11), (75, 9)):
        p = s.add(cx + dx, floor - 0.3 * r, 0, 0, r, hold=46, fade=0.92)
        s.drops[p].on_floor, s.drops[p].spread = True, 1.0
    drop = s.add(cx, 14, 0, 7.0, 11.0, drag=0.0)
    state = {"done": False}

    def hit(sim, f):
        d = sim.drops[drop]
        if state["done"] or d.y + d.r < floor - 8:
            return
        state["done"] = True
        d.r = 0.0
        sim.ones_from, sim.ones_until = f, f + 4
        for side in (-1, 1):
            # The wall: a thin sheet leaning out, thicker at its rim.
            prev = None
            for i in range(5):
                u = i / 4
                ang = math.radians(90 - side * (10 + 14 * u))
                sp = 6.0 + 6.0 * u
                w = sim.add(cx + side * (18 + 5 * u), floor - 4 - 3 * u, sp * math.cos(ang), -sp * math.sin(ang),
                            7.5 + 2.0 * u, born=f, hold=10, fade=0.9, drag=0.05)
                if prev is not None:
                    sim.link(prev, w, snap=2.6, pull=0.02, satellite=False)
                prev = w
            # The points on the rim, each throwing its droplet.
            for j in range(3):
                a = math.radians(90 - side * (12 + 12 * j) + rng.uniform(-3, 3))
                sp = rng.uniform(12.0, 14.0)
                tip = sim.add(cx + side * (20 + 6 * j), floor - 8, sp * math.cos(a), -sp * math.sin(a),
                              rng.uniform(6.0, 7.5), born=f, hold=12, fade=0.93, drag=0.02)
                sim.link(prev, tip, snap=rng.uniform(2.6, 3.4), pull=0.015, recoil=1.0)
    s.hooks.append(hit)
    return s


def _ease(x: float) -> float:
    x = min(1.0, max(0.0, x))
    return x * x * (3 - 2 * x)


def ola(rng: np.random.Generator):
    """A low wave breaking again and again (a loop), drawn by the rules of docs/plan-vfx.md (study of waves, sea and
    rivers). Each crest is one wave of a set: it builds out of the sheet (steep front, long back) and runs a little
    ahead; its top becomes a lip that curls over and falls forward into the trough in front of it, never back. Where
    it lands: a splash up and forward, and a patch of white foam that lies on the surface, drifts on, stretches into
    streaks and melts away, while the crest behind flattens. A small crest beside the big one, out of step."""
    W_, H_ = 460, 230
    floor = 205
    cycle = 48                                          # one wave per crest per loop
    HIT = 0.6                                           # when in its life the lip lands
    s = Sim(W_, H_, cycle + 24, gravity=0.55, rng=rng)   # + the warm-up: a whole loop recorded
    s.skip = 24                                         # splashes of the last wave already in the air
    xs = np.arange(W_, dtype=np.float32)
    crests = ((165.0, 1.0, 0.0), (305.0, 0.62, 0.5))   # x, size, phase (part of the loop)
    ker = np.exp(-0.5 * (np.arange(-18, 19) / 6.0) ** 2)
    ker /= ker.sum()

    def life(k, f):
        return ((f / cycle) + crests[k][2]) % 1.0

    def crest_at(k, u):
        cx, size, _ = crests[k]
        build = _ease(u / 0.45)
        after = min(1.0, max(0.0, (u - HIT) / (1 - HIT)))
        h = size * (14 + 54 * build) * (1 - 0.85 * after ** 0.7)       # grows, then flattens once broken
        pk = cx + size * (-10 + 24 * build + 16 * after)                # its top runs ahead
        front = size * (44 - 18 * build + 26 * after)                   # the front steepens, then lies down
        return h, pk, front, build, after

    def sheet(f):
        u0 = np.clip((xs - 20) / 420.0, 0, 1)
        prof = 15.0 * np.maximum(0.0, np.sin(np.pi * u0)) ** 0.9
        for k, (cx, size, _) in enumerate(crests):
            h, pk, front, _, _ = crest_at(k, life(k, f))
            back = np.clip(1 - np.maximum(0, pk - xs) / (110 * size), 0, 1) ** 1.3
            fr = np.clip(1 - np.maximum(0, xs - pk) / max(6.0, front), 0, 1) ** 0.8
            mound = 0.3 * np.exp(-((xs - cx) / (75 * size)) ** 2)
            prof = np.maximum(prof, h * np.maximum(np.minimum(back, fr), mound))
        prof = np.convolve(prof, ker, mode="same")                      # no corners: water has none
        tw = 2 * math.pi * f / cycle
        wav = 2.2 * np.sin(xs * 0.09 + 3 * tw) + 1.3 * np.sin(xs * 0.23 - 5 * tw)
        return np.where(prof > 3, np.maximum(1.0, prof + wav * np.clip(prof / 20, 0, 1)), prof)

    def lip(k, u, prof):
        """The lip as [x, y, width] discs from its root at the top of the crest to its tip, or [] before it forms."""
        cx, size, _ = crests[k]
        h, pk, _, _, _ = crest_at(k, min(u, HIT))
        fall = _ease((u - 0.28) / (HIT - 0.28))
        if fall <= 0:
            return []
        n = 30
        L = 62 * size * (0.35 + 0.65 * fall)
        pts = []
        x, y = pk - 8 * size, floor - h + 13 * size
        for i in range(n + 1):
            v = i / n
            wdt = (14 * size) * (1 - v) ** 0.6 + 2.0 * (1 - v) + 1.8 + 2.6 * size * math.exp(-((1 - v) / 0.09) ** 2)
            pts.append([x, y, wdt])
            ang = math.radians(72 - 175 * fall * v ** 1.3)              # curls over more as it falls
            x += math.cos(ang) * L / n
            y -= math.sin(ang) * L / n
        # It falls: the far end drops to the trough in front, reaching it just as the lip lands.
        tx = int(min(W_ - 1, max(0, pts[-1][0])))
        drop = max(0.0, (floor - prof[tx] - 1.5) - pts[-1][1]) * fall ** 1.6
        for i, pt in enumerate(pts):
            pt[1] += drop * (i / n) ** 1.5
        return pts

    hits = {}
    for k in range(len(crests)):
        # Where each lip lands (the same every loop): measured on the drawing at the moment it lands.
        f_hit = ((HIT - crests[k][2]) % 1.0) * cycle
        hits[k] = lip(k, HIT, sheet(f_hit))[-1][:2]

    def frame(f):
        liquid = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        prof = sheet(f)
        top = floor - prof
        for x in range(W_):
            if prof[x] > 0.6:
                liquid[int(top[x]):floor, x] = 1
        for k, (cx, size, _) in enumerate(crests):
            u = life(k, f)
            after = crest_at(k, u)[4]
            pts = lip(k, u, prof)
            if pts:
                # After landing the lip thins and lets go of the crest from the root on, sinking into the water.
                cut = int(len(pts) * min(1.0, after * 3.0))
                for i, (x, y, wdt) in enumerate(pts):
                    if i < cut:
                        continue
                    w2 = wdt * max(0.0, 1 - 2.2 * after) ** 1.2
                    if w2 > 0.8:
                        sink = 40 * after * size * (i / len(pts)) ** 0.5
                        cv2.circle(liquid, (int(round(x)), int(round(y + sink))), int(round(w2)), 1, -1)
                # White water at the curl while it pours over.
                cap = _ease((u - 0.42) / 0.2) * (1 - after) ** 1.5
                if cap > 0.05:
                    x, y, _ = pts[len(pts) // 3]
                    cv2.circle(foam, (int(x), int(y + 3 * size)), max(1, int(6 * size * cap)), 1, -1)
            if after > 0:
                # The foam where it landed: lies on the surface, drifts on, stretches into streaks and melts.
                ix, _ = hits[k]
                for j in range(4):
                    fx = ix + (j - 1.2) * size * (6 + 22 * after ** 0.7) + 26 * size * after
                    fx_i = int(min(W_ - 1, max(0, fx)))
                    rad = size * (9 - 1.6 * j) * (1 - after) ** 0.9 + 0.5
                    if rad < 1.0:
                        continue
                    cv2.ellipse(foam, (fx_i, int(top[fx_i] + 1)),
                                (int(rad * (1.4 + 1.6 * after)), max(1, int(rad * 0.75))), 0, 0, 360, 1, -1)
        liquid = cv2.GaussianBlur(liquid.astype(np.float32), (0, 0), 3.0) > 0.5
        foam = cv2.GaussianBlur(foam.astype(np.float32), (0, 0), 1.5) > 0.5
        return liquid, foam & cv2.dilate(liquid.astype(np.uint8), np.ones((9, 9), np.uint8)).astype(bool)

    def splash(sim, f):
        for k, (cx, size, _) in enumerate(crests):
            u, u_prev = life(k, f), life(k, f - 1)
            if u_prev < HIT <= u:
                # The lip lands: a splash thrown up and forward (and a little back), some of it white.
                ix, iy = hits[k]
                for _ in range(int(7 * size) + 2):
                    a = math.radians(rng.uniform(55, 115))
                    sp = rng.uniform(4.5, 8.0) * size + 1.5
                    e = sim.add(ix + rng.uniform(-4, 4), iy - 3, sp * math.cos(a) + 1.8, -sp * math.sin(a),
                                rng.uniform(2.2, 5.0) * size + 0.8, born=f, hold=4, fade=0.88, drag=0.02)
                    sim.drops[e].foam = rng.random() < 0.45
            elif 0.4 < u < HIT and f % 4 == k:
                # Droplets torn off the lip as it curls.
                pts = lip(k, u, sheet(f))
                if pts:
                    x, y, _ = pts[-1]
                    sim.add(x, y, rng.uniform(1.5, 3.0), rng.uniform(-2.5, -0.5), rng.uniform(1.6, 2.6) * size + 0.6,
                            born=f, hold=3, fade=0.86, drag=0.02)
        # What falls back melts into the sheet.
        for d in sim.drops:
            if sim.live(d, f) and d.vy > 0 and d.y > floor - 14:
                d.r *= 0.55
    s.hooks.append(splash)
    s.raster = frame
    return s


# ------------------------------------------------------------------- water batch 1 (docs/estudio-agua/README.md)
def _disc_chain(mask, pts, value=1):
    """Discs along [(x, y, r), ...], joined: a round-ended tapering stroke."""
    for (x, y, r) in pts:
        if r >= 0.8:
            cv2.circle(mask, (int(round(x)), int(round(y))), int(round(r)), value, -1)
    for (x0, y0, r0), (x1, y1, r1) in zip(pts, pts[1:]):
        n = int(max(1, math.hypot(x1 - x0, y1 - y0) / 1.5))
        for k in range(1, n):
            u = k / n
            r = r0 + (r1 - r0) * u
            if r >= 0.8:
                cv2.circle(mask, (int(round(x0 + (x1 - x0) * u)), int(round(y0 + (y1 - y0) * u))), int(round(r)),
                           value, -1)


def gota_agua(rng: np.random.Generator):
    """A drop falls into still water, in stylized slow motion with the real order and proportions (study, part 1 § 4):
    it falls → the surface opens a crater → a crown rises around it, its rim pulled into fingers of uneven length →
    droplets let go of the finger tips and fly out in arcs → the crown sinks back, tearing → the crater closes from
    below and shoots a thin jet up the middle → the jet's top pinches off a drop → the jet sinks → the drop falls back
    with a small splash → rings run out as ellipses (the fine ones ahead) and fade. Seen from a little above the
    surface: a slab of water tapering at both ends."""
    W_, H_ = 420, 330
    surf = 220.0                                        # the water's surface
    s = Sim(W_, H_, 84, gravity=0.42, rng=rng)
    xs = np.arange(W_, dtype=np.float32)
    cx = 210.0
    R0 = 11.0                                           # the drop's radius
    HIT = 16                                            # frame it touches the surface
    drop = s.add(cx, surf - 16 - 8.4 * HIT - 0.21 * HIT * HIT, 0, 8.4, R0, drag=0.0)
    nf = int(rng.integers(9, 12))
    fingers = sorted(((rng.uniform(-1, 1), rng.uniform(0.55, 1.0), rng.uniform(0, 1)) for _ in range(nf)))
    state = {"jet_drop": None, "back": None}

    PRX, PRY, PTH = 196, 30, 12                         # the pool: an ellipse seen from a little above, and its side
    geo = {}                                            # per frame: the crown's opening and the crater, for shading

    def frame(f):
        t = f - HIT
        pool = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(pool, (int(cx), int(surf)), (PRX, PRY), 0, 0, 360, 1, -1)
        cv2.ellipse(pool, (int(cx), int(surf + PTH)), (PRX, PRY), 0, 0, 180, 1, -1)
        cv2.rectangle(pool, (int(cx - PRX), int(surf)), (int(cx + PRX), int(surf + PTH)), 1, -1)
        crown = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        Rc = 2.6 * R0                                   # the crater: 2–3 drop diameters wide
        if t >= 0:
            # The crown: a sheet rising out of the crater's rim and leaning out, seen across (a cup), its rim pulled
            # into fingers of uneven length; up fast, a short hang, then it sinks back, tearing.
            rise = _ease(t / 7.0)
            sink = _ease((t - 9) / 9.0)
            hgt = 4.2 * R0 * rise * (1 - sink)
            if hgt > 1.5:
                top_w = Rc * (1.0 + 0.55 * rise)
                base_w = Rc * 0.95
                ytop = surf - hgt
                ry = 0.2 * top_w
                poly = [(cx - base_w, surf + 0.2 * Rc * 0.3), (cx - top_w, ytop)]
                # The rim's front edge, then back along its far edge (higher): a cup seen from above.
                for a in np.linspace(math.pi, 0, 24):
                    poly.append((cx + top_w * math.cos(a), ytop - ry * math.sin(a)))
                poly.append((cx + base_w, surf + 0.2 * Rc * 0.3))
                cv2.fillPoly(crown, [np.array(poly, np.int32)], 1)
                geo[f] = {"open": (cx, ytop, 0.86 * top_w, 0.8 * ry)}
                for (u, ln, ph) in fingers:
                    a = math.acos(max(-1.0, min(1.0, u)))
                    fx = cx + top_w * math.cos(a)
                    fy = ytop - ry * math.sin(a)
                    L = ln * 1.2 * R0 * _ease((t - 2) / 5.0) * (1 - sink)
                    if L > 1.5:
                        out = math.cos(a)
                        tip = [(fx + out * L * 0.45 * v, fy - L * v,
                                2.4 * (1 - v) + 1.0 + 1.7 * math.exp(-((1 - v) / 0.15) ** 2))
                               for v in np.linspace(0, 1, 7)]
                        _disc_chain(crown, tip)
                # Sinking, the thin sheet tears: holes open under the rim and widen.
                if sink > 0.05:
                    for k, (u, ln, ph) in enumerate(fingers[::2]):
                        hx = cx + 0.8 * top_w * u
                        hy = surf - 0.55 * hgt
                        hr = 6.0 * sink * (0.6 + 0.6 * ph)
                        if hr > 1:
                            cv2.ellipse(crown, (int(hx), int(hy)), (int(hr), int(hr * 1.4)), 0, 0, 360, 0, -1)
                # Foam where the crown leaves the water.
                cv2.ellipse(foam, (int(cx), int(surf)), (int(base_w * 1.05), int(0.25 * base_w)), 0, 0, 180, 1,
                            max(1, int(3 * (1 - sink))))
            # The jet: thinner than the drop, up from the middle once the crater closes, round top, then down.
            jet_up = _ease((t - 15) / 9.0)
            jet_down = _ease((t - 30) / 12.0)
            jh = 5.2 * R0 * jet_up * (1 - jet_down)
            if jh > 2:
                pts = [(cx, surf + 2 - jh * v, (0.62 * R0) * (1 - 0.45 * v) * (0.6 + 0.4 * (1 - jet_down)))
                       for v in np.linspace(0, 1, 12)]
                _disc_chain(crown, pts)
            # Rings on the surface (ellipses), born one after another from the hit: each a main ring with a fine one
            # running just ahead of it; the fine ones fade first.
            for k, (born, speed) in enumerate(((2, 3.6), (10, 3.0), (20, 2.5))):
                age = t - born
                if age < 0:
                    continue
                rr = Rc * 0.9 + speed * age * (1 - 0.006 * age)
                life = 1 - age / 46.0
                if life <= 0:
                    continue
                cv2.ellipse(foam, (int(cx), int(surf)), (int(rr), int(0.153 * rr)), 0, 0, 360, 1,
                            max(1, int(round(1.4 * life))))
        if t >= 0 and f not in geo:
            # No crown up: the crater shows as a hollow while it is open.
            c = _ease(t / 9.0) * (1 - _ease((t - 14) / 10.0))
            if c > 0.08:
                geo[f] = {"crater": (cx, surf, Rc * c, 0.3 * Rc * c)}
        geo.setdefault(f, {})["crown"] = crown.astype(bool)
        inside = cv2.erode(pool, np.ones((5, 5), np.uint8))
        foam = foam & (inside | crown)
        liquid = cv2.GaussianBlur((pool | crown).astype(np.float32), (0, 0), 1.4) > 0.5
        return liquid, foam.astype(bool)

    def physics(sim, f):
        t = f - HIT
        d = sim.drops[drop]
        if t == 0:
            d.r = 0.0                                   # it becomes the crater and the crown
            sim.ones_from, sim.ones_until = f, f + 6    # the burst drawn on ones
        if t == 7:
            # Droplets let go of the finger tips and fly out in arcs.
            Rc = 2.6 * R0
            for (u, ln, ph) in fingers:
                if ln < 0.7:
                    continue
                a = math.acos(max(-1.0, min(1.0, u)))
                fx = cx + Rc * 1.3 * math.cos(a)
                out = math.cos(a)
                sim.add(fx, surf - 3.2 * R0 - ln * 1.1 * R0, out * rng.uniform(2.0, 3.4), rng.uniform(-3.5, -2.0),
                        rng.uniform(2.6, 4.2), born=f, hold=10, fade=0.88, drag=0.01)
        if t == 27 and state["jet_drop"] is None:
            # The jet's top pinches off a drop; it goes on up a little, hangs, and falls back.
            state["jet_drop"] = sim.add(cx, surf + 4 - 5.2 * R0 * _ease(12 / 9.0), 0, -2.6, 0.55 * R0, born=f,
                                        drag=0.0)
        j = state["jet_drop"]
        if j is not None and state["back"] is None and sim.drops[j].vy > 0 and sim.drops[j].y >= surf - 4:
            state["back"] = f
            sim.drops[j].r = 0.0
            for side in (-1, 1):
                sim.add(cx + side * 4, surf - 3, side * 1.6, -2.4, 2.4, born=f, hold=4, fade=0.85, drag=0.02)
        # Droplets that fall back sink into the water.
        for e in sim.drops:
            if sim.live(e, f) and e is not d and e.vy > 0 and e.y > surf - 2:
                e.r *= 0.5
    def shade(f, liquid, dark, shine):
        # A flat pool is not a drop: its side is dark, its top plain with a long shine along the far rim; the crown's
        # opening (we look into the cup) and the crater are dark. Drops and the jet keep the usual shading.
        top = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(top, (int(cx), int(surf)), (PRX - 3, PRY - 3), 0, 0, 360, 1, -1)
        g = geo.get(f, {})
        crown = g.get("crown", np.zeros_like(liquid))
        pool_area = (top.astype(bool) | (np.arange(H_)[:, None] > surf)) & liquid & ~crown
        dark = dark & ~pool_area
        shine = shine & ~pool_area & ~crown
        d = np.zeros((H_, W_), np.uint8)
        side = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(side, (int(cx), int(surf + PTH)), (PRX, PRY), 0, 0, 180, 1, -1)
        cv2.ellipse(side, (int(cx), int(surf + 2)), (PRX, PRY), 0, 0, 180, 0, -1)
        d |= side
        if "open" in g:
            ox, oy, orx, ory = g["open"]
            cv2.ellipse(d, (int(ox), int(oy)), (max(1, int(orx)), max(1, int(ory))), 0, 0, 360, 1, -1)
        if "crater" in g:
            ox, oy, orx, ory = g["crater"]
            cv2.ellipse(d, (int(ox), int(oy)), (max(1, int(orx)), max(1, int(ory))), 0, 0, 360, 1, -1)
        sh = np.zeros((H_, W_), np.uint8)
        cv2.ellipse(sh, (int(cx), int(surf)), (PRX - 14, PRY - 7), 0, 200, 250, 1, 3)
        return dark | (d.astype(bool) & liquid), shine | (sh.astype(bool) & liquid & ~d.astype(bool))
    s.hooks.append(physics)
    s.raster = frame
    s.shade = shade
    return s


def lanzada(rng: np.random.Generator):
    """Water thrown from a glass (study, part 1 § 5), side view: the water leaves the glass (off the left edge) over a
    few frames, the first of it fastest, so it stretches into a tongue that fans out as a sheet; the sheet tears
    between its strands (holes), the strands neck into beads like a necklace, the beads let go as drops of many sizes
    that fly on in arcs, fall and fade. Every drop comes from a strand: nothing appears from nowhere."""
    W_, H_ = 640, 400
    s = Sim(W_, H_, 66, gravity=0.55, rng=rng)
    strands = 7
    angles = np.linspace(math.radians(52), math.radians(14), strands) + rng.uniform(-0.05, 0.05, strands)
    prev = [None] * strands
    state = {"row": None}

    def throw(sim, f):
        if f > 9:
            return
        row = []
        u = f / 9.0                                     # 0: the first water out (the head), 1: the tail
        for j in range(strands):
            a = angles[j] + rng.uniform(-0.03, 0.03)
            sp = (22.0 - 9.0 * u) * rng.uniform(0.95, 1.05)
            edge = j in (0, strands - 1)
            r = (7.5 - 3.2 * u) * (1.15 if (edge or f == 0) else 1.0) + rng.uniform(-0.4, 0.4)
            k = sim.add(-6 + rng.uniform(-2, 2), 330 + 5 * (j - strands / 2) + rng.uniform(-2, 2), sp * math.cos(a),
                        -sp * math.sin(a), r, born=f, hold=30 + int(rng.integers(0, 12)), fade=0.9, drag=0.012)
            if prev[j] is not None:
                # Along a strand: holds longest (the beads on a thread).
                sim.link(prev[j], k, snap=rng.uniform(1.7, 2.6), pull=0.03, recoil=0.9)
            if row:
                # Across, between strands: the thin sheet, it tears first (the holes).
                sim.link(row[-1], k, snap=rng.uniform(1.25, 1.6), pull=0.02, recoil=0.5, satellite=False)
            prev[j] = k
            row.append(k)
    s.hooks.append(throw)
    return s


RAIN = ("#cfe9f1", "#8fc0cf", "#ffffff", "#eef8fb")   # rain: pale, nearly white streaks


def lluvia(rng: np.random.Generator):
    """Rain over the picture, a 1 s loop (study, part 1 § 1–2). Streaks, not tear drops (that is what the eye sees of
    a falling drop). Three depths: far = many short thin slow streaks, near = few long thick fast ones; small drops
    lean more in the wind. Each streak lands on the ground (lower on the screen the nearer it is) and splashes for 2–3
    drawings: a flat spot with droplets thrown low, then a ring. Drawn on ones (rain on twos stutters); every streak's
    cycle divides the loop, so it closes without a jump."""
    S = 2                                               # drawn at twice the resolution: thin streaks stay clean
    W_, H_ = 640 * S, 360 * S
    N = 30
    s = Sim(W_, H_, N, gravity=0.0, rng=rng)
    s.k = K / S
    s.palette = RAIN
    s.ones_from, s.ones_until = 0, N
    layers = (  # count, cycle frames, streak length, width, lean (deg), ground band (fraction of height)
        (64, 30, 9.0, 0.9, 17, (0.70, 0.80)),
        (34, 15, 17.0, 1.3, 13, (0.80, 0.90)),
        (14, 10, 32.0, 2.2, 9, (0.90, 0.99)))
    streaks = []
    for (n, T, L, wdt, lean, band) in layers:
        for _ in range(n):
            gy = rng.uniform(*band) * H_
            streaks.append(dict(x0=rng.uniform(-40, W_ + 40), gy=gy, T=T, ph=rng.uniform(0, 1),
                                L=2.2 * S * L * rng.uniform(0.75, 1.3), w=S * 0.75 * max(1.1, wdt), tan=math.tan(math.radians(lean)),
                                splash=S * (0.6 + 0.4 * wdt / 2.2)))

    def frame(f):
        liquid = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        for st in streaks:
            T = st["T"]
            span = st["gy"] + 20 + st["L"]
            # Position in its cycle: the last 3 frames are the splash on the ground, the rest the fall.
            k = (f + st["ph"] * T) % T
            fall = T - 3
            if k < fall:
                y = -st["L"] - 10 + span * (k / fall)
                if y > st["gy"]:
                    continue
                x = st["x0"] + (y - st["gy"]) * st["tan"]
                x1, y1 = x - st["L"] * st["tan"], y - st["L"]
                # A clean tapered streak: a point at the tail, round at the head (discs in a row went wobbly).
                dx, dy = x - x1, y - y1
                n = math.hypot(dx, dy) or 1.0
                nx, ny = -dy / n * st["w"], dx / n * st["w"]
                poly = np.array([(x1, y1), (x + nx, y + ny), (x - nx, y - ny)], np.float32)
                cv2.fillConvexPoly(liquid, np.round(poly * 4).astype(np.int32), 1, shift=2)
                cv2.circle(liquid, (int(round(x * 4)), int(round(y * 4))), int(round(st["w"] * 4)), 1, -1, shift=2)
            else:
                j = int(k - fall)                       # 0, 1, 2
                x, y = st["x0"], st["gy"]
                sc = st["splash"]
                if j == 0:
                    cv2.ellipse(liquid, (int(x), int(y)), (int(4 * sc), max(1, int(1.3 * sc))), 0, 0, 360, 1, -1)
                    for side in (-1, 1):
                        cv2.circle(liquid, (int(x + side * 5 * sc), int(y - 3 * sc)), max(1, int(1.2 * sc)), 1, -1)
                elif j == 1:
                    cv2.ellipse(foam, (int(x), int(y)), (int(6 * sc), max(1, int(1.8 * sc))), 0, 0, 360, 1, 1)
                    for side in (-1, 1):
                        cv2.circle(liquid, (int(x + side * 8 * sc), int(y - 2 * sc)), max(1, int(0.9 * sc)), 1, -1)
                elif sc > 0.8:
                    cv2.ellipse(foam, (int(x), int(y)), (int(8.5 * sc), max(1, int(2.4 * sc))), 0, 0, 360, 1, 1)
        return liquid.astype(bool), foam.astype(bool)

    def shade(f, liquid, dark, shine):
        # Thin streaks: no pockets, no shine; the pale body and its rim are the rain.
        return np.zeros_like(liquid), np.zeros_like(liquid)
    s.raster = frame
    s.shade = shade
    return s


def trans_salpicon(rng: np.random.Generator):
    """Transition (study, part 3 § 5c): a blob of water flies in from below and bursts in the middle; the splash
    spreads out as a sheet with a lobed rim, droplets running ahead of it, until it covers the whole picture — the
    cut goes there, with the screen fully covered for a few frames; then the sheet opens from the middle, its edge
    breaking into drops that fly out and fade, and the next picture shows through. 16:9, 1.3 s."""
    W_, H_ = 640, 360
    N = 40
    s = Sim(W_, H_, N, gravity=0.18, rng=rng)
    cx, cy = W_ / 2, H_ / 2
    HIT, FULL0, FULL1, END = 6, 17, 21, 37
    diag = math.hypot(W_ / 2, H_ / 2) + 30
    lobes = [(rng.uniform(0, 2 * math.pi), rng.integers(5, 9), rng.uniform(0.04, 0.09)) for _ in range(3)]
    blob = s.add(cx + 20, H_ + 40, -3.0, -26.0, 30.0, drag=0.0)
    s.drops[blob].weight = 0.0

    def wobble(a, f, amp=1.0):
        return 1 + amp * sum(m * math.sin(k * a + ph + 0.15 * f) for ph, k, m in lobes)

    def ring_poly(r, f, amp=1.0, n=96):
        return np.array([(cx + r * wobble(a, f, amp) * math.cos(a), cy + r * 0.92 * wobble(a, f, amp) * math.sin(a))
                         for a in np.linspace(0, 2 * math.pi, n, endpoint=False)], np.int32)

    def radii(f):
        t = f - HIT
        outer = diag * 1.25 * _ease(t / (FULL0 - HIT)) ** 0.8 if t >= 0 else 0.0
        hole = diag * 1.3 * ((f - FULL1) / (END - FULL1)) ** 1.6 if f > FULL1 else 0.0
        return outer, hole

    def frame(f):
        liquid = np.zeros((H_, W_), np.uint8)
        foam = np.zeros((H_, W_), np.uint8)
        outer, hole = radii(f)
        if outer > 2:
            cv2.fillPoly(liquid, [ring_poly(outer, f, 1.4)], 1)
            if f >= FULL0 and f <= FULL1:
                liquid[:] = 1                           # the cut: nothing of the picture shows
            if hole > 2:
                cv2.fillPoly(liquid, [ring_poly(hole, f, 1.8)], 0)
                # White water along the opening edge (the sheet tearing).
                cv2.polylines(foam, [ring_poly(hole + 4, f, 1.8)], True, 1, 3)
            elif f < FULL0:
                # Where it hit: a cluster of white water that spreads a little and melts as the sheet runs on.
                left = 1 - _ease((f - HIT - 3) / 7.0)
                for k in range(7):
                    a = 2 * math.pi * k / 7 + 0.3 * k
                    rr = (6 + 0.05 * outer) * (0.4 + 0.6 * ((k * 37) % 10) / 10)
                    px, py = cx + 0.6 * rr * math.cos(a), cy + 0.6 * rr * math.sin(a)
                    if rr * left > 1:
                        cv2.circle(foam, (int(px), int(py)), int(rr * left), 1, -1)
        return liquid.astype(bool), foam.astype(bool) & liquid.astype(bool)

    def shade(f, liquid, dark, shine):
        # The rim of a sheet is thick (dark), its middle thin (plain body); a few long shines run out radially.
        outer, hole = radii(f)
        d = np.zeros((H_, W_), np.uint8)
        sh = np.zeros((H_, W_), np.uint8)
        if hole > 2:
            cv2.polylines(d, [ring_poly(hole + 12, f, 1.8)], True, 1, 16)
        elif outer > 2 and f < FULL0:
            cv2.polylines(d, [ring_poly(outer - 10, f, 1.4)], True, 1, 14)
        # One long shine following the curve of the rim, up and left (the light's side).
        if hole > 2:
            arc = ring_poly(hole + 32, f, 1.8)[52:70]
        elif outer > 2 and f < FULL0:
            arc = ring_poly(max(4.0, outer - 30), f, 1.4)[52:70]
        else:
            arc = None
        if arc is not None:
            cv2.polylines(sh, [arc], False, 1, 4)
        dark_drops = dark & ~liquid_fill(f)
        shine_drops = shine & ~liquid_fill(f)
        return dark_drops | (d.astype(bool) & liquid), shine_drops | (sh.astype(bool) & liquid & ~d.astype(bool))

    def liquid_fill(f):
        m = np.zeros((H_, W_), np.uint8)
        outer, hole = radii(f)
        if outer > 2:
            cv2.fillPoly(m, [ring_poly(outer + 10, f, 1.4)], 1)
            if hole > 2:
                cv2.fillPoly(m, [ring_poly(max(1.0, hole - 10), f, 1.8)], 0)
        return m.astype(bool)

    def physics(sim, f):
        b = sim.drops[blob]
        if f == HIT:
            b.r = 0.0                                   # it becomes the burst
            sim.ones_from, sim.ones_until = HIT, HIT + 6
        outer, hole = radii(f)
        if HIT <= f < FULL0 and f % 2 == 0:
            # Droplets running ahead of the spreading rim.
            for _ in range(10):
                a = rng.uniform(0, 2 * math.pi)
                r = outer * wobble(a, f, 1.4) + 6
                sp = rng.uniform(8, 14)
                sim.add(cx + r * math.cos(a), cy + 0.92 * r * math.sin(a), sp * math.cos(a), 0.92 * sp * math.sin(a),
                        rng.uniform(3, 7), born=f, hold=4, fade=0.85, drag=0.03)
        if f > FULL1 and f % 2 == 0 and hole < diag:
            # The opening edge breaks into drops that fly out and fade.
            for _ in range(7):
                a = rng.uniform(0, 2 * math.pi)
                r = hole * wobble(a, f, 1.8) + rng.uniform(4, 14)
                sp = rng.uniform(5, 9)
                sim.add(cx + r * math.cos(a), cy + 0.92 * r * math.sin(a), sp * math.cos(a), 0.92 * sp * math.sin(a),
                        rng.uniform(4, 8), born=f, hold=2, fade=0.82, drag=0.02)
    s.hooks.append(physics)
    s.raster = frame
    s.shade = shade
    return s


RECIPES = {"chorro": (chorro, "Chorro que se parte en gotas", "columna"),
           "goteo": (goteo, "Goteo", "goteo"),
           "salpicadura": (salpicadura, "Gota que cae y salpica", "salpicadura"),
           "racimo": (racimo, "Racimo lanzado que se separa", "racimo"),
           "anillo": (anillo, "Gota que cae y abre un anillo", "anillo"),
           "gota": (gota, "Gota que salta del charco", "gota"),
           # Reference cells of the study page as (w, h, x, y, first frame, last frame), for the comparison only.
           "cascada": (cascada, "Cascada", (267, 402, 378, 158, 140, 240)),
           "ondas": (ondas, "Gota que cae y abre ondas", None),
           "corona": (corona, "Corona", (386, 207, 1452, 618, 145, 240)),
           "ola": (ola, "Ola baja", (317, 185, 378, 785, 145, 240)),
           # Water batch 1, from the study (docs/estudio-agua): no reference, our own.
           "gota_agua": (gota_agua, "Gota que cae al agua", None),
           "lanzada": (lanzada, "Agua lanzada", None),
           "lluvia": (lluvia, "Lluvia", None),
           "trans_salpicon": (trans_salpicon, "Transición: salpicón que cubre", None)}


# ----------------------------------------------------------------------------------------- masks per frame
def shift(m, dx, dy):
    """The mask moved by (dx, dy). What comes in from beyond the frame repeats the edge: a body cut by the frame goes
    on past it, so `liquid & ~shift(liquid, ...)` (the dark side, a shine) stays on the body's own outline and does not
    draw a band along the frame's edge (it did, along the right and bottom, on everything that reached them)."""
    M = np.float32([[1, 0, dx], [0, 1, dy]])
    return cv2.warpAffine(m.astype(np.uint8), M, (m.shape[1], m.shape[0]), flags=cv2.INTER_NEAREST,
                          borderMode=cv2.BORDER_REPLICATE).astype(bool)


def masks_at(sim: Sim, f: int):
    """liquid, dark (low-right side and the pockets where drops meet), shine (up-left crescents) and foam (white,
    its own layer) of frame f."""
    fld = sim.field(f)
    liquid = fld > 1.0
    foam = (sim.field(f, foam=True) > 1.0) if any(d.foam for d in sim.drops) else np.zeros_like(liquid)
    if sim.raster is not None:
        # A drawn shape (and whatever drops fly off it): the field is then the distance into the shape.
        r_liq, r_foam = sim.raster(f)
        liquid = liquid | r_liq
        foam = foam | r_foam
        fld = np.maximum(fld, 1.0 + cv2.distanceTransform(liquid.astype(np.uint8), cv2.DIST_L2, 3) / 8.0)
    if not liquid.any():
        return liquid, liquid, liquid, foam
    if liquid.all():
        # A full screen of water (a transition at its cut): measure from a border outside the picture.
        dist = cv2.distanceTransform(cv2.copyMakeBorder(liquid.astype(np.uint8), 1, 1, 1, 1, cv2.BORDER_CONSTANT, 0),
                                     cv2.DIST_L2, 3)[1:-1, 1:-1]
    else:
        dist = cv2.distanceTransform(liquid.astype(np.uint8), cv2.DIST_L2, 3)
    thick = float(np.percentile(dist[liquid], 90)) if liquid.sum() > 20 else 1.0
    # Each bulge (a local thickest point of the body) gets one big dark pocket low and right and one wide shine up
    # and left, both as big as the bulge; pockets of bulges next to each other run together. Inside only, with a
    # rim of light left around them.
    o = max(1.5, 0.55 * thick)
    k = max(3, int(1.6 * thick) | 1)
    peaks = (dist >= cv2.dilate(dist, np.ones((k, k), np.float32)) - 1e-3) & (dist > max(2.5, 0.5 * thick))
    n, lab, stats, cents = cv2.connectedComponentsWithStats(peaks.astype(np.uint8), 8)
    pockets = np.zeros(liquid.shape, np.uint8)
    shines = np.zeros(liquid.shape, np.uint8)
    for j in range(1, n):
        cx, cy = cents[j]
        R = float(dist[int(round(cy)), int(round(cx))])
        cv2.ellipse(pockets, (int(cx + 0.22 * R), int(cy + 0.38 * R)), (int(0.95 * R), int(0.68 * R)), -15, 0, 360, 1, -1)
        cv2.ellipse(shines, (int(cx - 0.38 * R), int(cy - 0.42 * R)), (int(0.5 * R), max(1, int(0.2 * R))), -55, 0, 360,
                    1, -1)
    inner = dist > max(1.6, 0.16 * thick)
    dark = inner & (pockets.astype(bool) | ~shift(liquid, -0.35 * o, -o))
    dark = cv2.morphologyEx(dark.astype(np.uint8), cv2.MORPH_OPEN, np.ones((3, 3), np.uint8)).astype(bool)
    shine = shines.astype(bool) & (dist > max(1.8, 0.2 * thick)) & ~dark
    # Specks too small to draw cleanly go: a shine is at least a few pixels.
    n, lab, stats, _ = cv2.connectedComponentsWithStats(shine.astype(np.uint8), 8)
    for k in range(1, n):
        if stats[k, cv2.CC_STAT_AREA] < 6:
            shine[lab == k] = False
    if sim.shade is not None:
        dark, shine = sim.shade(f, liquid, dark, shine)
    return liquid, dark, shine, foam


def drawn_frames(sim: Sim, n: int) -> list[int]:
    """The frames that get a drawing: every one while it is fast (sim.ones_until), every ON after (on twos)."""
    return [i for i in range(sim.skip, n) if sim.ones_from <= i < sim.ones_until or (i - sim.skip) % ON == 0]


def simulate(name: str, seed: int):
    make = RECIPES[name][0]
    sim = make(np.random.default_rng(seed))
    frames = []
    for f in range(sim.frames):
        frames.append(masks_at(sim, f))
        sim.step(f)
    return sim, frames


def preview_image(frames, w, h, scale=2):
    """The masks drawn flat (body, dark, shine, rim), for a quick look without the app."""
    tiles = []
    for liquid, dark, shine, foam in frames:
        img = np.zeros((h, w, 3), np.uint8)
        img[liquid] = (0x5e, 0xba, 0xb1)
        img[dark] = (0x21, 0x6b, 0x66)
        img[shine] = (0xec, 0xfb, 0xfb)
        img[foam] = (0xf2, 0xfb, 0xfb)
        tiles.append(cv2.resize(img, (w * scale, h * scale), interpolation=cv2.INTER_NEAREST))
    return tiles


def outlines_ss(mask, ss, min_area, eps_px=0.7, sigma=1.2):
    """Outlines of a mask traced on a canvas ss times finer: the mask is softened a little and cut at half, so the
    edge runs between the pixels (no stair steps, no crumbs), then mapped back to mask pixels."""
    if not mask.any():
        return []
    h, w = mask.shape
    soft = cv2.GaussianBlur(mask.astype(np.float32), (0, 0), sigma)
    big = cv2.resize(soft, (w * ss, h * ss), interpolation=cv2.INTER_CUBIC) > 0.5
    m = big.astype(np.uint8)
    cs, hier = cv2.findContours(m, cv2.RETR_CCOMP, cv2.CHAIN_APPROX_NONE)
    if hier is None:
        return []
    out = []
    for j, c in enumerate(cs):
        if hier[0][j][3] >= 0 or cv2.contourArea(c) < min_area * ss * ss:
            continue
        pts = [(float(x) / ss, float(y) / ss) for x, y in cv2.approxPolyDP(c, eps_px, True).reshape(-1, 2)]
        if len(pts) < 3:
            continue
        holes = []
        k = hier[0][j][2]
        while k >= 0:
            if cv2.contourArea(cs[k]) > 2 * ss * ss:
                hp = [(float(x) / ss, float(y) / ss) for x, y in cv2.approxPolyDP(cs[k], eps_px, True).reshape(-1, 2)]
                if len(hp) >= 3:
                    holes.append(hp)
            k = hier[0][k][0]
        out.append((pts, holes))
    return out


# ----------------------------------------------------------------------------------------------- template
def build(name: str, seed: int):
    sim, frames = simulate(name, seed)
    w, h = sim.w, sim.h
    kk = sim.k or K
    W, H = int(w * kk) // 2 * 2, int(h * kk) // 2 * 2
    box = (0.0, 0.0, float(w), float(h))
    bodies, darks, shines, foams, times = [], [], [], [], []
    extras = [[] for _ in sim.extra_layers]
    last = None
    for i in drawn_frames(sim, len(frames)):
        liquid, dark, shine, foam = frames[i]
        # Our own pieces may run off the frame (a pour, a wave): keep them, cut by the edge.
        # A drawn (raster) piece has long outlines: the usual step would cut its round tips into points.
        if sim.ss:
            b = svg_of(outlines_ss(liquid, sim.ss, 1.5), box)
            d = svg_of(outlines_ss(dark, sim.ss, 3.0), box)
            if i in sim.shine_polys:
                s = svg_of(sim.shine_polys[i], box)
            else:
                s = svg_of(outlines_ss(shine, sim.ss, 0.8, sigma=0.9), box)
            fo = svg_of(outlines_ss(foam, sim.ss, 1.5), box)
        else:
            body = outlines(liquid, 3, 0.0015 if sim.raster else 0.005, keep_edges=True)
            b = svg_of(body, box)
            d = svg_of(outlines(dark, 6, 0.02, False, keep_edges=True), box)
            s = svg_of(outlines(shine, 3, 0.03, keep_edges=True), box)
            fo = svg_of(outlines(foam, 3, 0.002 if sim.raster else 0.006, keep_edges=True), box)
        ex = tuple(svg_of(outlines_ss(L["mask"](i), sim.ss or 4, 1.5), box) for L in sim.extra_layers)
        if (b, d, s, fo, ex) == last:
            continue
        last = (b, d, s, fo, ex)
        for k, e in enumerate(ex):
            extras[k].append(e)
        bodies.append(b)
        darks.append(d)
        shines.append(s)
        foams.append(fo)
        times.append((i - sim.skip) / FPS)
    dur = (len(frames) - sim.skip) / FPS
    es = RECIPES[name][1]
    t = Template(f"vfx-liquido-propio-{name}-{seed}", es, name, "vfx", dur, size=(W, H), background="#000000")
    tr = t.track("video")
    clip = t.solid(tr, "#ffffff", 0.0, dur, box=Box(0, 0, W, H), kind="rectangle")
    st = clip["shapeStyle"]
    st["layers"] = []
    st["partsRef"] = [W, H]
    body_c, dark_c, shine_c, rim_c = sim.palette or (BODY, DARK, SHINE, RIM)
    st["parts"] = [{"id": "g1", "name": "Gota", "group": True, "clip": True, "children": [
        part("p1", "Brillo", W, H, shine_c, shines, times),
        part("p2", "Lado oscuro", W, H, dark_c, darks, times),
        part("p3", "Cuerpo", W, H, body_c, bodies, times, rim=(sim.rim_w * kk, rim_c)),
    ]}]
    if sim.glow is not None:
        from scene import glow as glow_layer
        gc, gr, go = sim.glow
        st["parts"][0]["children"][2]["shape"]["layers"].insert(0, glow_layer(gc, gr, go))
    if sim.body_paint is not None:
        paint = dict(sim.body_paint)
        if paint.pop("screen", False):
            body = st["parts"][0]["children"][2]["shape"]
            body["pathShapes"] = [p + CORNERS for p in body["pathShapes"]]
            body["customPath"] = body["pathShapes"][0]
        st["parts"][0]["children"][2]["shape"]["layers"][-2] = paint  # [.., fill, rim]
    if any(fo != EMPTY for fo in foams):
        # Foam over the water (the first part is drawn on top): white with a pale rim.
        fc, frc = sim.foam_palette or (FOAM, FOAM_RIM)
        st["parts"].insert(0, part("p0", "Espuma", W, H, fc, foams, times, rim=(1.0 * kk, frc)))
    for k, L in enumerate(sim.extra_layers):
        pt = part(f"x{k}", L["name"], W, H, L["colour"], extras[k], times)
        lay = pt["shape"]["layers"]
        if L.get("paint") is not None:
            paint = dict(L["paint"])
            if paint.pop("screen", False):
                pt["shape"]["pathShapes"] = [p + CORNERS for p in pt["shape"]["pathShapes"]]
                pt["shape"]["customPath"] = pt["shape"]["pathShapes"][0]
            lay[-1] = paint
        if L.get("glow") is not None:
            from scene import glow as glow_layer
            lay.insert(0, glow_layer(*L["glow"]))
        if L.get("opacity") is not None:
            lay[-1]["opacity"] = L["opacity"]
        if L.get("front"):
            st["parts"].insert(0, pt)
        else:
            st["parts"].append(pt)
    if sim.decorate is not None:
        sim.decorate(t, tr, W, H, dur)
    return t, dur, len(times)


FONT = "C\\:/Windows/Fonts/arialbd.ttf"


def side_by_side(name: str, ours: Path, out: Path, seconds: float = 4.0) -> Path:
    """RTFX's element (quality reference only) beside ours, each looping, same height."""
    ref_name = RECIPES[name][2]
    if ref_name is None:
        return ours
    if isinstance(ref_name, tuple):
        w, h, x, y, f0, f1 = ref_name
        refs = [fr[y:y + h, x:x + w].copy() for fr in page_frames(f0, f1)]
    else:
        refs = crops(ref_name)
    tmp = tempfile.mkdtemp(prefix="vfxgen_")
    for i, f in enumerate(refs):
        cv2.imwrite(os.path.join(tmp, f"r{i:04d}.png"), cv2.cvtColor(f, cv2.COLOR_RGB2BGR))
    HH = 760
    lab = lambda s: (f"drawtext=fontfile='{FONT}':text='{s}':fontcolor=white:fontsize=28:x=(w-text_w)/2:y=12:"
                     "box=1:boxcolor=black@0.7:boxborderw=8")
    flt = (f"[0:v]scale=-2:{HH}:flags=lanczos,setsar=1,pad=iw+40:ih+60:20:60:black,{lab('RTFX (calidad)')}[l];"
           f"[1:v]scale=-2:{HH},setsar=1,fps=30,pad=iw+40:ih+60:20:60:black,{lab('Nuestro (original)')}[r];"
           f"[l][r]hstack=inputs=2,trim=duration={seconds}[v]")
    target = out / f"lado-a-lado-{name}.mp4"
    subprocess.run(["ffmpeg", "-nostdin", "-v", "error", "-y", "-stream_loop", "-1", "-framerate", "30",
                    "-i", os.path.join(tmp, "r%04d.png"), "-stream_loop", "-1", "-i", str(ours),
                    "-filter_complex", flt, "-map", "[v]", "-an", "-c:v", "libx264", "-crf", "18", "-pix_fmt",
                    "yuv420p", "-t", str(seconds), str(target)], check=True)
    return target


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", default="")
    ap.add_argument("--out", default=str(OUT))
    ap.add_argument("--only", default="")
    ap.add_argument("--seed", type=int, default=1)
    ap.add_argument("--preview", action="store_true", help="masks only, as sheets: no app")
    args = ap.parse_args()
    out = Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    names = [n for n in RECIPES if not args.only or n in args.only.split(",")]
    if args.preview:
        for name in names:
            sim, frames = simulate(name, args.seed)
            tiles = preview_image([frames[i] for i in drawn_frames(sim, len(frames))], sim.w, sim.h, scale=1)
            cols = min(8, len(tiles))
            rows = (len(tiles) + cols - 1) // cols
            sheet = np.full((rows * (sim.h + 4), cols * (sim.w + 4), 3), 40, np.uint8)
            for k, tile in enumerate(tiles):
                y, x = (k // cols) * (sim.h + 4), (k % cols) * (sim.w + 4)
                sheet[y:y + sim.h, x:x + sim.w] = tile
            cv2.imwrite(str(out / f"vista-{name}-{args.seed}.png"), cv2.cvtColor(sheet, cv2.COLOR_RGB2BGR))
            print(name, len(tiles), "drawings", flush=True)
        return 0
    if not args.exe:
        raise SystemExit("--exe is needed to render (or --preview)")
    work = out / "_proyectos"
    work.mkdir(parents=True, exist_ok=True)
    jobs = []
    for name in names:
        t, dur, nkeys = build(name, args.seed)
        tag = f"{name}-{args.seed}"
        print(f"{tag}: {dur:.2f} s, {nkeys} drawings", flush=True)
        jobs.append((tag, vfx_demo.write_doc(t, work, tag), dur))
    vfx_demo.render(jobs, args.exe, out, capture_at=0.3)
    for name in names:
        ours = out / f"{name}-{args.seed}.mp4"
        if ours.exists():
            print("side by side", side_by_side(name, ours, out), flush=True)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
