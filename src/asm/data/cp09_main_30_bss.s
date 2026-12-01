/* main .bss: 0x0214bfa4–0x0214bfac (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSpriteBatch
.type gSpriteBatch, %object
gSpriteBatch:
.size gSpriteBatch, 4
    .zero 4
.global gRandomSeed
.type gRandomSeed, %object
gRandomSeed:
.size gRandomSeed, 4
    .zero 4
