/* main .bss: 0x0213bb84–0x0213bb94 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gPlayingVoicesReady
.type gPlayingVoicesReady, %object
gPlayingVoicesReady:
.size gPlayingVoicesReady, 4
    .zero 4
.global gPlayingVoices
.type gPlayingVoices, %object
gPlayingVoices:
.size gPlayingVoices, 12
    .zero 12
