/* main .bss: 0x02140f70–0x02140f88 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gMapHighlightState
.type gMapHighlightState, %object
gMapHighlightState:
.size gMapHighlightState, 24
    .zero 24
