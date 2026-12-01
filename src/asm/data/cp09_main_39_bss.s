/* main .bss: 0x021581a8–0x021583e0 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global g3DSpriteOrderCursor
.type g3DSpriteOrderCursor, %object
g3DSpriteOrderCursor:
.size g3DSpriteOrderCursor, 4
    .zero 4
.global g3DSpriteLayerLists
.type g3DSpriteLayerLists, %object
g3DSpriteLayerLists:
.size g3DSpriteLayerLists, 48
    .zero 48
.global g3DSpriteSortOrder
.type g3DSpriteSortOrder, %object
g3DSpriteSortOrder:
.size g3DSpriteSortOrder, 516
    .zero 516
