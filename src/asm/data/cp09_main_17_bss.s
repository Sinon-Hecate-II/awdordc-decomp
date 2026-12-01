/* main .bss: 0x0213c908–0x0213c92c (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSoundWorkerLock
.type gSoundWorkerLock, %object
gSoundWorkerLock:
.size gSoundWorkerLock, 24
    .zero 24
.global gSoundRequestQueue
.type gSoundRequestQueue, %object
gSoundRequestQueue:
.size gSoundRequestQueue, 12
    .zero 12
