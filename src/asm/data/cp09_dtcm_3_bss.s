/* dtcm .bss: 0x027e0a8c–0x027e15e0 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gMoveSearchBuffer
.type gMoveSearchBuffer, %object
gMoveSearchBuffer:
.size gMoveSearchBuffer, 4
    .zero 4
.global gMoveSearchCurrent
.type gMoveSearchCurrent, %object
gMoveSearchCurrent:
.size gMoveSearchCurrent, 4
    .zero 4
.global gMoveSearchCount
.type gMoveSearchCount, %object
gMoveSearchCount:
.size gMoveSearchCount, 4
    .zero 4
.global gMoveSearchWrite
.type gMoveSearchWrite, %object
gMoveSearchWrite:
.size gMoveSearchWrite, 4
    .zero 4
.global data_027e0a9c
.type data_027e0a9c, %object
data_027e0a9c:
.size data_027e0a9c, 1330
    .zero 1330
.global data_027e0fce
.type data_027e0fce, %object
data_027e0fce:
.size data_027e0fce, 1510
    .zero 1510
.global gFramePending
.type gFramePending, %object
gFramePending:
.size gFramePending, 4
    .zero 4
.global gSpriteUpdateBusy
.type gSpriteUpdateBusy, %object
gSpriteUpdateBusy:
.size gSpriteUpdateBusy, 4
    .zero 4
.global gFrameCounter
.type gFrameCounter, %object
gFrameCounter:
.size gFrameCounter, 4
    .zero 4
.global gVBlankCount
.type gVBlankCount, %object
gVBlankCount:
.size gVBlankCount, 32
    .zero 32
