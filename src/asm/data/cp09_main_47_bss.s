/* main .bss: 0x0216408c–0x02164d64 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gPlayerColorIndex
.type gPlayerColorIndex, %object
gPlayerColorIndex:
.size gPlayerColorIndex, 8
    .zero 8
.global gBreakCutIn
.type gBreakCutIn, %object
gBreakCutIn:
.size gBreakCutIn, 4
    .zero 4
.global gProfileSaveBlock
.type gProfileSaveBlock, %object
gProfileSaveBlock:
.size gProfileSaveBlock, 4
    .zero 4
.global data_0216409c
.type data_0216409c, %object
data_0216409c:
.size data_0216409c, 140
    .zero 140
.global gBattleSaveBlock
.type gBattleSaveBlock, %object
gBattleSaveBlock:
.size gBattleSaveBlock, 4
    .zero 4
.global data_0216412c
.type data_0216412c, %object
data_0216412c:
.size data_0216412c, 720
    .zero 720
.global data_021643fc
.type data_021643fc, %object
data_021643fc:
.size data_021643fc, 2400
    .zero 2400
.global gBattleHelpPanel
.type gBattleHelpPanel, %object
gBattleHelpPanel:
.size gBattleHelpPanel, 1
    .zero 1
.global gTouchConfirmFlag
.type gTouchConfirmFlag, %object
gTouchConfirmFlag:
.size gTouchConfirmFlag, 7
    .zero 7
