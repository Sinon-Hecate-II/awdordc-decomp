/* main .bss: 0x0213c250–0x0213c2c0 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gCurrentArchive
.type gCurrentArchive, %object
gCurrentArchive:
.size gCurrentArchive, 4
    .zero 4
.global data_0213c254
.type data_0213c254, %object
data_0213c254:
.size data_0213c254, 60
    .zero 60
.global gSoundWorkerState
.type gSoundWorkerState, %object
gSoundWorkerState:
.size gSoundWorkerState, 12
    .zero 12
.global gSoundFreeRequests
.type gSoundFreeRequests, %object
gSoundFreeRequests:
.size gSoundFreeRequests, 12
    .zero 12
.global gSoundDecodeLock
.type gSoundDecodeLock, %object
gSoundDecodeLock:
.size gSoundDecodeLock, 24
    .zero 24
