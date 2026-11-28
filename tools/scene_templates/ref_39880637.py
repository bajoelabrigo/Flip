"""39880637 (liquid lower thirds over footage): each element rebuilt drawing by drawing from positions read by eye
off a grid (ref_39880637_eNN.py, DRAWING_BRIEF.md)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Tercio inferior: salpicadura celeste y blanca"),
    ("e02", "Tercio inferior: trazo rosa (pantalla en tres, izq.)"),
    ("e03", "Tercio inferior: gota blanca y verde (centro, arriba)"),
    ("e04", "Tercio inferior: rizo amarillo y rojo (der.)"),
    ("e05", "Tercio inferior: línea azul con globo (Telegram)"),
    ("e06", "Tercio inferior: remolino morado (dos paneles, izq.)"),
    ("e07", "Tercio inferior: hebras cian y rosa (der.)"),
    ("e08", "Tercio inferior: gota morada con anillo"),
    ("e09", "Tercio inferior: mancha roja con anillos blancos"),
    ("e10", "Tercio inferior: olas naranja y azul («gracias»)"),
)

register_pack("39880637", "l39", ELEMENTS, style="flat", seed0=2900)
