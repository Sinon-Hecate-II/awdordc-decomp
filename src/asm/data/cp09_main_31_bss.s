/* main .bss: 0x0214c0c0–0x0214c0e4 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gObjExtPlttWriteState
.type gObjExtPlttWriteState, %object
gObjExtPlttWriteState:
.size gObjExtPlttWriteState, 8
    .zero 8
.global gTerrainAnimOffsets
.type gTerrainAnimOffsets, %object
gTerrainAnimOffsets:
.size gTerrainAnimOffsets, 24
    .zero 24
.global gNarcFileData
.type gNarcFileData, %object
gNarcFileData:
.size gNarcFileData, 4
    .zero 4
