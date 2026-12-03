"""54600799 (electric social-media lower thirds): each element rebuilt drawing by drawing from positions read by eye
off a grid (ref_54600799_eNN.py, DRAWING_BRIEF.md); icons are holes for the Flip logo."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Redes: YouTube «NUEVO VIDEO» coral (centro, abajo)"),
    ("e02", "Redes: Instagram rosa (pantalla en dos, izq.)"),
    ("e03", "Redes: Telegram azul cielo (pantalla en dos, der.)"),
    ("e04", "Redes: Twitch «JUEGO EN VIVO» magenta (centro, abajo)"),
)

register_pack("54600799", "l54", ELEMENTS, style="flat", seed0=3300)
