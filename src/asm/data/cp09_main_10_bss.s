/* main .bss: 0x021375b8–0x02138bbc (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global data_021375b8
.type data_021375b8, %object
data_021375b8:
.size data_021375b8, 448
    .zero 448
.global gLocalMacAddress
.type gLocalMacAddress, %object
gLocalMacAddress:
.size gLocalMacAddress, 42
    .zero 42
.global data_021377a2
.type data_021377a2, %object
data_021377a2:
.size data_021377a2, 26
    .zero 26
.global data_021377bc
.type data_021377bc, %object
data_021377bc:
.size data_021377bc, 42
    .zero 42
.global gDhcpPacketBuffer
.type gDhcpPacketBuffer, %object
gDhcpPacketBuffer:
.size gDhcpPacketBuffer, 342
    .zero 342
.global data_0213793c
.type data_0213793c, %object
data_0213793c:
.size data_0213793c, 2436
    .zero 2436
.global data_021382c0
.type data_021382c0, %object
data_021382c0:
.size data_021382c0, 2048
    .zero 2048
.global gNetTaskState
.type gNetTaskState, %object
gNetTaskState:
.size gNetTaskState, 4
    .zero 4
.global gNetSavedLocalIp
.type gNetSavedLocalIp, %object
gNetSavedLocalIp:
.size gNetSavedLocalIp, 4
    .zero 4
.global gNetInitStatus
.type gNetInitStatus, %object
gNetInitStatus:
.size gNetInitStatus, 4
    .zero 4
.global gClosingSocket
.type gClosingSocket, %object
gClosingSocket:
.size gClosingSocket, 4
    .zero 4
.global gNetStackState
.type gNetStackState, %object
gNetStackState:
.size gNetStackState, 48
    .zero 48
.global gSocketTaskPool
.type gSocketTaskPool, %object
gSocketTaskPool:
.size gSocketTaskPool, 4
    .zero 4
.global gSocketTaskQueue
.type gSocketTaskQueue, %object
gSocketTaskQueue:
.size gSocketTaskQueue, 32
    .zero 32
.global gSocketRecvStats
.type gSocketRecvStats, %object
gSocketRecvStats:
.size gSocketRecvStats, 8
    .zero 8
.global gActiveSocketList
.type gActiveSocketList, %object
gActiveSocketList:
.size gActiveSocketList, 4
    .zero 4
.global gClosedSocketList
.type gClosedSocketList, %object
gClosedSocketList:
.size gClosedSocketList, 4
    .zero 4
.global gHostRecord
.type gHostRecord, %object
gHostRecord:
.size gHostRecord, 24
    .zero 24
.global gHostAddressList
.type gHostAddressList, %object
gHostAddressList:
.size gHostAddressList, 8
    .zero 8
.global gHostEntry
.type gHostEntry, %object
gHostEntry:
.size gHostEntry, 32
    .zero 32
.global data_02138b74
.type data_02138b74, %object
data_02138b74:
.size data_02138b74, 56
    .zero 56
.global sIpToStringBuffer
.type sIpToStringBuffer, %object
sIpToStringBuffer:
.size sIpToStringBuffer, 16
    .zero 16
