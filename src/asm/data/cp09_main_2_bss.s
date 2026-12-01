/* main .bss: 0x0212fae8–0x0212fb00 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSoundCommandQueueEnd
.type gSoundCommandQueueEnd, %object
gSoundCommandQueueEnd:
.size gSoundCommandQueueEnd, 24
    .zero 24
