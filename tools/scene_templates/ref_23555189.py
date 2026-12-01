"""23555189 (liquid titles pack): each element rebuilt drawing by drawing from positions read by eye off a grid
(ref_23555189_eNN.py, DRAWING_BRIEF.md); the letters stay real text. The transitions between the titles (swirls and
blobs) go to the transition category and Stock > VFX > Transiciones (build_vfx: «Transición» names in a y pack)."""

from __future__ import annotations

from ref_pack import register_pack

ELEMENTS = (
    ("e01", "Transición: remolino azul y blanco (apertura)"),
    ("e02", "Título líquido: LIQUID TITLES COLLECTIONS (playa)"),
    ("e03", "Transición: mancha blanca (playa a catálogo)"),
    ("e04", "Transición: mancha blanca desde la derecha"),
    ("e05", "Título líquido: barras blancas «HAND DRAWN TITLES»"),
    ("e06", "Transición: remolino blanco"),
    ("e07", "Título líquido: anillo rosa y blanco «IN AND OUT ANIMATION»"),
    ("e08", "Transición: remolino rosa y naranja"),
    ("e09", "Título líquido: arco blanco «TRANSITIONS INCLUDED»"),
    ("e10", "Transición: mancha blanca y violeta"),
    ("e11", "Título líquido: trazos y burbujas celestes «Easy to change»"),
    ("e12", "Transición: remolino blanco que cubre la pantalla"),
    ("e13", "Transición: mancha que destapa"),
    ("e14", "Título líquido: bloque goteante «USE ANY FONTS»"),
    ("e15", "Transición: mancha blanca (variante)"),
    ("e16", "Título líquido: escritura a mano «Enjoy»"),
    ("e17", "Transición: mancha blanca desde la derecha (variante)"),
    ("e18", "Título líquido: banda goteante «AWESOME»"),
    ("e19", "Transición: remolino blanco (variante)"),
    ("e20", "Título líquido: barras y salpicadura «SOUND FX INCLUDED»"),
    ("e21", "Transición: mancha blanca y celeste"),
    ("e22", "Transición: remolino blanco y gris oscuro"),
    ("e23", "Transición: remolino rosa, celeste y blanco (final)"),
)

register_pack("23555189", "y23", ELEMENTS, style="flat", seed0=3800)
