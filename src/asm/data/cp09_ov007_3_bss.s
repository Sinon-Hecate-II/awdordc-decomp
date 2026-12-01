/* ov007 .bss: 0x02221a00–0x02221a84 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gMapEditorState
.type gMapEditorState, %object
gMapEditorState:
.size gMapEditorState, 10
    .zero 10
.global gEditorUnitCounts
.type gEditorUnitCounts, %object
gEditorUnitCounts:
.size gEditorUnitCounts, 62
    .zero 62
.global gPlayerUnitCounts
.type gPlayerUnitCounts, %object
gPlayerUnitCounts:
.size gPlayerUnitCounts, 8
    .zero 8
.global gMapEditorButtonSprites
.type gMapEditorButtonSprites, %object
gMapEditorButtonSprites:
.size gMapEditorButtonSprites, 52
    .zero 52
