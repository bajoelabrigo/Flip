"""57009305 (cartoon-water social-media lower thirds): each element rebuilt drawing by drawing from positions read by
eye off a grid (ref_57009305_eNN.py, DRAWING_BRIEF.md); icons are holes for the Flip logo."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Redes: Instagram con burbujas, píldora (tres, izq.)"),
    ("e02", "Redes: Spotify, bola azul y píldora (tres, centro)"),
    ("e03", "Redes: TikTok, ola y barra blanca (tres, der.)"),
    ("e04", "Redes: Threads, cometa blanca y barra (arriba izq.)"),
    ("e05", "Redes: Twitch, cúpula de limo violeta (arriba der.)"),
    ("e06", "Redes: web, corona de salpicadura (abajo izq.)"),
    ("e07", "Redes: Telegram, ola que rueda (abajo der.)"),
)

register_pack("57009305", "l57", ELEMENTS, style="flat", seed0=3400)
