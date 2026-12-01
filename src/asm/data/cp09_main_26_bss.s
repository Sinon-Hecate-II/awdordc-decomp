/* main .bss: 0x0213e6c4–0x0213ea18 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSocketCallbackLock
.type gSocketCallbackLock, %object
gSocketCallbackLock:
.size gSocketCallbackLock, 48
    .zero 48
.global data_0213e6f4
.type data_0213e6f4, %object
data_0213e6f4:
.size data_0213e6f4, 256
    .zero 256
.global data_0213e7f4
.type data_0213e7f4, %object
data_0213e7f4:
.size data_0213e7f4, 256
    .zero 256
.global data_0213e8f4
.type data_0213e8f4, %object
data_0213e8f4:
.size data_0213e8f4, 256
    .zero 256
.global gErrno
.type gErrno, %object
gErrno:
.size gErrno, 4
    .zero 4
.global gSocketCallbacks
.type gSocketCallbacks, %object
gSocketCallbacks:
.size gSocketCallbacks, 28
    .zero 28
.global gExitFunctionList
.type gExitFunctionList, %object
gExitFunctionList:
.size gExitFunctionList, 4
    .zero 4
