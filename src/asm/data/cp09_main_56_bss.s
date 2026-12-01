/* main .bss: 0x0212dbc0–0x0212dcb4 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gGxDisplayStatus
.type gGxDisplayStatus, %object
gGxDisplayStatus:
.size gGxDisplayStatus, 2
    .zero 2
.global data_0212dbc2
.type data_0212dbc2, %object
data_0212dbc2:
.size data_0212dbc2, 2
    .zero 2
.global gVramBankState
.type gVramBankState, %object
gVramBankState:
.size gVramBankState, 2
    .zero 2
.global gVramBankGrantBG
.type gVramBankGrantBG, %object
gVramBankGrantBG:
.size gVramBankGrantBG, 2
    .zero 2
.global gVramBankGrantOBJ
.type gVramBankGrantOBJ, %object
gVramBankGrantOBJ:
.size gVramBankGrantOBJ, 2
    .zero 2
.global gVramBankGrantObjCD
.type gVramBankGrantObjCD, %object
gVramBankGrantObjCD:
.size gVramBankGrantObjCD, 2
    .zero 2
.global gVramBankGrantTex
.type gVramBankGrantTex, %object
gVramBankGrantTex:
.size gVramBankGrantTex, 2
    .zero 2
.global gVramBankGrantOBJExtPltt
.type gVramBankGrantOBJExtPltt, %object
gVramBankGrantOBJExtPltt:
.size gVramBankGrantOBJExtPltt, 2
    .zero 2
.global gVramBankGrantTexExtPltt
.type gVramBankGrantTexExtPltt, %object
gVramBankGrantTexExtPltt:
.size gVramBankGrantTexExtPltt, 2
    .zero 2
.global gVramBankGrantBGExtPalette
.type gVramBankGrantBGExtPalette, %object
gVramBankGrantBGExtPalette:
.size gVramBankGrantBGExtPalette, 2
    .zero 2
.global gVramBankGrantObjExtPalette
.type gVramBankGrantObjExtPalette, %object
gVramBankGrantObjExtPalette:
.size gVramBankGrantObjExtPalette, 2
    .zero 2
.global gVramBankGrantSubBG
.type gVramBankGrantSubBG, %object
gVramBankGrantSubBG:
.size gVramBankGrantSubBG, 2
    .zero 2
.global gVramBankGrantSubOBJ
.type gVramBankGrantSubOBJ, %object
gVramBankGrantSubOBJ:
.size gVramBankGrantSubOBJ, 2
    .zero 2
.global gVramBankGrantBGExtPlttSub
.type gVramBankGrantBGExtPlttSub, %object
gVramBankGrantBGExtPlttSub:
.size gVramBankGrantBGExtPlttSub, 2
    .zero 2
.global gVramBankGrantOBJExtPlttSub
.type gVramBankGrantOBJExtPlttSub, %object
gVramBankGrantOBJExtPlttSub:
.size gVramBankGrantOBJExtPlttSub, 4
    .zero 4
.global gGxExtPlttLoad
.type gGxExtPlttLoad, %object
gGxExtPlttLoad:
.size gGxExtPlttLoad, 28
    .zero 28
.global gGxTexLoad
.type gGxTexLoad, %object
gGxTexLoad:
.size gGxTexLoad, 32
    .zero 32
.global gDmaTimerIrqHandlers
.type gDmaTimerIrqHandlers, %object
gDmaTimerIrqHandlers:
.size gDmaTimerIrqHandlers, 4
    .zero 4
.global data_0212dc20
.type data_0212dc20, %object
data_0212dc20:
.size data_0212dc20, 4
    .zero 4
.global data_0212dc24
.type data_0212dc24, %object
data_0212dc24:
.size data_0212dc24, 40
    .zero 40
.global gTimerIrqHandlers
.type gTimerIrqHandlers, %object
gTimerIrqHandlers:
.size gTimerIrqHandlers, 4
    .zero 4
.global gTimerIrqMasks
.type gTimerIrqMasks, %object
gTimerIrqMasks:
.size gTimerIrqMasks, 4
    .zero 4
.global gTimerIrqArgs
.type gTimerIrqArgs, %object
gTimerIrqArgs:
.size gTimerIrqArgs, 40
    .zero 40
.global data_0212dc7c
.type data_0212dc7c, %object
data_0212dc7c:
.size data_0212dc7c, 4
    .zero 4
.global gThreadManager
.type gThreadManager, %object
gThreadManager:
.size gThreadManager, 12
    .zero 12
.global gThreadSystemInitialized
.type gThreadSystemInitialized, %object
gThreadSystemInitialized:
.size gThreadSystemInitialized, 24
    .zero 24
.global gSocketManager
.type gSocketManager, %object
gSocketManager:
.size gSocketManager, 4
    .zero 4
.global data_0212dca8
.type data_0212dca8, %object
data_0212dca8:
.size data_0212dca8, 12
    .zero 12
