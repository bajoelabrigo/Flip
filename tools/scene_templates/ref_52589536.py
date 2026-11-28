"""52589536 (social-media badges with flame entrances): each element rebuilt drawing by drawing from positions read
by eye off a grid (ref_52589536_eNN.py, DRAWING_BRIEF.md); icons are holes for the Flip logo."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Redes: escudo lavanda con barra (sofá)"),
    ("e02", "Redes: cinta morada envato (pantalla en tres, centro)"),
    ("e03", "Redes: triángulo naranja Instagram (izq., abajo)"),
    ("e04", "Redes: círculo violeta Threads (der., abajo)"),
    ("e05", "Redes: cuadrado magenta Telegram (arriba izq.)"),
    ("e06", "Redes: caja violeta Twitch (arriba der.)"),
    ("e07", "Redes: cuadrado azul Facebook (abajo izq.)"),
    ("e08", "Redes: círculo naranja TikTok con mecha (abajo der.)"),
)

register_pack("52589536", "l58", ELEMENTS, style="flat", seed0=3200)
