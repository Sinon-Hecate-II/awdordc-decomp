/* main .bss: 0x02138cc0–0x02138cc8 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gTlsRandomState
.type gTlsRandomState, %object
gTlsRandomState:
.size gTlsRandomState, 8
    .zero 8
