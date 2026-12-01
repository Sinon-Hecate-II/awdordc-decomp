/* main .bss: 0x02168fd0–0x02169020 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gNameGraphicFiles
.type gNameGraphicFiles, %object
gNameGraphicFiles:
.size gNameGraphicFiles, 20
    .zero 20
.global gGameHeap
.type gGameHeap, %object
gGameHeap:
.size gGameHeap, 4
    .zero 4
.global gFrameEndCallback
.type gFrameEndCallback, %object
gFrameEndCallback:
.size gFrameEndCallback, 4
    .zero 4
.global gUsernameFontCache
.type gUsernameFontCache, %object
gUsernameFontCache:
.size gUsernameFontCache, 8
    .zero 8
.global gMicTestIpc
.type gMicTestIpc, %object
gMicTestIpc:
.size gMicTestIpc, 4
    .zero 4
.global gMicTestTransferDesc
.type gMicTestTransferDesc, %object
gMicTestTransferDesc:
.size gMicTestTransferDesc, 40
    .zero 40
