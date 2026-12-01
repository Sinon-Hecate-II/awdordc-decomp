/* main .bss: 0x0213d100–0x0213d200 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gWfcManager
.type gWfcManager, %object
gWfcManager:
.size gWfcManager, 20
    .zero 20
.global gNasConnection
.type gNasConnection, %object
gNasConnection:
.size gNasConnection, 8
    .zero 8
.global gNasTaskOwner
.type gNasTaskOwner, %object
gNasTaskOwner:
.size gNasTaskOwner, 4
    .zero 4
.global data_0213d120
.type data_0213d120, %object
data_0213d120:
.size data_0213d120, 20
    .zero 20
.global data_0213d134
.type data_0213d134, %object
data_0213d134:
.size data_0213d134, 4
    .zero 4
.global gWfcNet
.type gWfcNet, %object
gWfcNet:
.size gWfcNet, 4
    .zero 4
.global data_0213d13c
.type data_0213d13c, %object
data_0213d13c:
.size data_0213d13c, 20
    .zero 20
.global data_0213d150
.type data_0213d150, %object
data_0213d150:
.size data_0213d150, 28
    .zero 28
.global data_0213d16c
.type data_0213d16c, %object
data_0213d16c:
.size data_0213d16c, 72
    .zero 72
.global gServerTimeSync
.type gServerTimeSync, %object
gServerTimeSync:
.size gServerTimeSync, 4
    .zero 4
.global gServerTimeNow
.type gServerTimeNow, %object
gServerTimeNow:
.size gServerTimeNow, 8
    .zero 8
.global gServerTimeOffset
.type gServerTimeOffset, %object
gServerTimeOffset:
.size gServerTimeOffset, 8
    .zero 8
.global gWfcMatchSession
.type gWfcMatchSession, %object
gWfcMatchSession:
.size gWfcMatchSession, 4
    .zero 4
.global gNetError
.type gNetError, %object
gNetError:
.size gNetError, 8
    .zero 8
.global gHeapCallbacks
.type gHeapCallbacks, %object
gHeapCallbacks:
.size gHeapCallbacks, 8
    .zero 8
.global gWfcConnection
.type gWfcConnection, %object
gWfcConnection:
.size gWfcConnection, 4
    .zero 4
.global data_0213d1e0
.type data_0213d1e0, %object
data_0213d1e0:
.size data_0213d1e0, 24
    .zero 24
.global gNetSession
.type gNetSession, %object
gNetSession:
.size gNetSession, 8
    .zero 8
