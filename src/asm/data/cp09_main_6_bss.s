/* main .bss: 0x02130640–0x02131100 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSystemShutdownState
.type gSystemShutdownState, %object
gSystemShutdownState:
.size gSystemShutdownState, 32
    .zero 32
.global gWfcChannelState
.type gWfcChannelState, %object
gWfcChannelState:
.size gWfcChannelState, 8
    .zero 8
.global gWfcFreeBufferQueue
.type gWfcFreeBufferQueue, %object
gWfcFreeBufferQueue:
.size gWfcFreeBufferQueue, 32
    .zero 32
.global data_02130688
.type data_02130688, %object
data_02130688:
.size data_02130688, 40
    .zero 40
.global gWfcEventPacket
.type gWfcEventPacket, %object
gWfcEventPacket:
.size gWfcEventPacket, 20
    .zero 20
.global gWfcEventMac
.type gWfcEventMac, %object
gWfcEventMac:
.size gWfcEventMac, 16
    .zero 16
.global gWfcEventPayload
.type gWfcEventPayload, %object
gWfcEventPayload:
.size gWfcEventPayload, 44
    .zero 44
.global data_02130700
.type data_02130700, %object
data_02130700:
.size data_02130700, 2304
    .zero 2304
.global data_02131000
.type data_02131000, %object
data_02131000:
.size data_02131000, 256
    .zero 256
