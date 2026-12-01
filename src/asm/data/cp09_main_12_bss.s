/* main .bss: 0x02138e38–0x0213b2c4 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gRandomEntropyPool
.type gRandomEntropyPool, %object
gRandomEntropyPool:
.size gRandomEntropyPool, 19
    .zero 19
.global gRandomEntropyPoolEnd
.type gRandomEntropyPoolEnd, %object
gRandomEntropyPoolEnd:
.size gRandomEntropyPoolEnd, 1
    .zero 1
.global gWfcSession
.type gWfcSession, %object
gWfcSession:
.size gWfcSession, 4
    .zero 4
.global gWfcSendState
.type gWfcSendState, %object
gWfcSendState:
.size gWfcSendState, 4
    .zero 4
.global gWfcSendThread
.type gWfcSendThread, %object
gWfcSendThread:
.size gWfcSendThread, 8
    .zero 8
.global gWfcSendLock
.type gWfcSendLock, %object
gWfcSendLock:
.size gWfcSendLock, 32
    .zero 32
.global gWfcSignalSampleCount
.type gWfcSignalSampleCount, %object
gWfcSignalSampleCount:
.size gWfcSignalSampleCount, 4
    .zero 4
.global gWfcSignalSamples
.type gWfcSignalSamples, %object
gWfcSignalSamples:
.size gWfcSignalSamples, 16
    .zero 16
.global gHeapListInitialized
.type gHeapListInitialized, %object
gHeapListInitialized:
.size gHeapListInitialized, 4
    .zero 4
.global gHeapList
.type gHeapList, %object
gHeapList:
.size gHeapList, 12
    .zero 12
.global gSoundInitState
.type gSoundInitState, %object
gSoundInitState:
.size gSoundInitState, 16
    .zero 16
.global data_02138eb0
.type data_02138eb0, %object
data_02138eb0:
.size data_02138eb0, 12
    .zero 12
.global data_02138ebc
.type data_02138ebc, %object
data_02138ebc:
.size data_02138ebc, 9188
    .zero 9188
.global gSoundChannelMasks
.type gSoundChannelMasks, %object
gSoundChannelMasks:
.size gSoundChannelMasks, 12
    .zero 12
.global gFreeVoices
.type gFreeVoices, %object
gFreeVoices:
.size gFreeVoices, 12
    .zero 12
.global gActiveVoices
.type gActiveVoices, %object
gActiveVoices:
.size gActiveVoices, 12
    .zero 12
