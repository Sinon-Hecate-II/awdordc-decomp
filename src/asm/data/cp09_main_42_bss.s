/* main .bss: 0x0215d848–0x0215d8a8 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gEffectSpritePoolOffset
.type gEffectSpritePoolOffset, %object
gEffectSpritePoolOffset:
.size gEffectSpritePoolOffset, 4
    .zero 4
.global gListRowDrawOffset
.type gListRowDrawOffset, %object
gListRowDrawOffset:
.size gListRowDrawOffset, 4
    .zero 4
.global gProductionMenuState
.type gProductionMenuState, %object
gProductionMenuState:
.size gProductionMenuState, 8
    .zero 8
.global gProductionChoices
.type gProductionChoices, %object
gProductionChoices:
.size gProductionChoices, 1
    .zero 1
.global gProductionChoicesUnaffordable
.type gProductionChoicesUnaffordable, %object
gProductionChoicesUnaffordable:
.size gProductionChoicesUnaffordable, 55
    .zero 55
.global gGameSettings
.type gGameSettings, %object
gGameSettings:
.size gGameSettings, 16
    .zero 16
.global gSaveSlotSummary
.type gSaveSlotSummary, %object
gSaveSlotSummary:
.size gSaveSlotSummary, 8
    .zero 8
