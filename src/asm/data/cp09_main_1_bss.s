/* main .bss: 0x0212dd74–0x0212e080 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global data_0212dd74
.type data_0212dd74, %object
data_0212dd74:
.size data_0212dd74, 392
    .zero 392
.global gArenaTableState
.type gArenaTableState, %object
gArenaTableState:
.size gArenaTableState, 8
    .zero 8
.global gExceptionHandlerState
.type gExceptionHandlerState, %object
gExceptionHandlerState:
.size gExceptionHandlerState, 4
    .zero 4
.global data_0212df08
.type data_0212df08, %object
data_0212df08:
.size data_0212df08, 4
    .zero 4
.global data_0212df0c
.type data_0212df0c, %object
data_0212df0c:
.size data_0212df0c, 36
    .zero 36
.global data_0212df30
.type data_0212df30, %object
data_0212df30:
.size data_0212df30, 128
    .zero 128
.global data_0212dfb0
.type data_0212dfb0, %object
data_0212dfb0:
.size data_0212dfb0, 4
    .zero 4
.global gSystemTickState
.type gSystemTickState, %object
gSystemTickState:
.size gSystemTickState, 8
    .zero 8
.global data_0212dfbc
.type data_0212dfbc, %object
data_0212dfbc:
.size data_0212dfbc, 8
    .zero 8
.global gTimerQueue
.type gTimerQueue, %object
gTimerQueue:
.size gTimerQueue, 12
    .zero 12
.global gVCountIrqState
.type gVCountIrqState, %object
gVCountIrqState:
.size gVCountIrqState, 20
    .zero 20
.global gArm7BootSync
.type gArm7BootSync, %object
gArm7BootSync:
.size gArm7BootSync, 4
    .zero 4
.global gVramBankOwnerMask
.type gVramBankOwnerMask, %object
gVramBankOwnerMask:
.size gVramBankOwnerMask, 4
    .zero 4
.global gVramBankOwners
.type gVramBankOwners, %object
gVramBankOwners:
.size gVramBankOwners, 20
    .zero 20
.global gSoundCommandSystemReady
.type gSoundCommandSystemReady, %object
gSoundCommandSystemReady:
.size gSoundCommandSystemReady, 4
    .zero 4
.global gSoundMutex
.type gSoundMutex, %object
gSoundMutex:
.size gSoundMutex, 28
    .zero 28
.global gSoundCommandQueueState
.type gSoundCommandQueueState, %object
gSoundCommandQueueState:
.size gSoundCommandQueueState, 36
    .zero 36
.global gSoundCommandSentBatches
.type gSoundCommandSentBatches, %object
gSoundCommandSentBatches:
.size gSoundCommandSentBatches, 60
    .zero 60
