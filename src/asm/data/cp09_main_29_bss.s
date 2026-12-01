/* main .bss: 0x02144d60–0x02144d64 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gUnitMoveSlots
.type gUnitMoveSlots, %object
gUnitMoveSlots:
.size gUnitMoveSlots, 4
    .zero 4
