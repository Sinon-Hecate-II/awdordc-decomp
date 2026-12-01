/* main .bss: 0x02131180–0x021311a0 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gGroupChunkPendingMask
.type gGroupChunkPendingMask, %object
gGroupChunkPendingMask:
.size gGroupChunkPendingMask, 4
    .zero 4
.global data_02131184
.type data_02131184, %object
data_02131184:
.size data_02131184, 28
    .zero 28
