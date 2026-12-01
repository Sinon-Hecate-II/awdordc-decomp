/* ov010 .bss: 0x0222d6b8–0x0222d8b4 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global data_ov010_0222d6b8
.type data_ov010_0222d6b8, %object
data_ov010_0222d6b8:
.size data_ov010_0222d6b8, 448
    .zero 448
.global gLinkPendingList
.type gLinkPendingList, %object
gLinkPendingList:
.size gLinkPendingList, 8
    .zero 8
.global gLinkPendingCounts
.type gLinkPendingCounts, %object
gLinkPendingCounts:
.size gLinkPendingCounts, 12
    .zero 12
.global gLinkQueueIrq
.type gLinkQueueIrq, %object
gLinkQueueIrq:
.size gLinkQueueIrq, 4
    .zero 4
.global gLinkQueueHead
.type gLinkQueueHead, %object
gLinkQueueHead:
.size gLinkQueueHead, 12
    .zero 12
.global gLinkQueueCount
.type gLinkQueueCount, %object
gLinkQueueCount:
.size gLinkQueueCount, 12
    .zero 12
.global gLinkQueueTail
.type gLinkQueueTail, %object
gLinkQueueTail:
.size gLinkQueueTail, 12
    .zero 12
