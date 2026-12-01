/* main .bss: 0x0213daf4–0x0213dbe0 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gActivePlayerSlots
.type gActivePlayerSlots, %object
gActivePlayerSlots:
.size gActivePlayerSlots, 32
    .zero 32
.global gTransferManager
.type gTransferManager, %object
gTransferManager:
.size gTransferManager, 4
    .zero 4
.global gHttpRequestList
.type gHttpRequestList, %object
gHttpRequestList:
.size gHttpRequestList, 8
    .zero 8
.global gWebTransaction
.type gWebTransaction, %object
gWebTransaction:
.size gWebTransaction, 8
    .zero 8
.global gFifoBlockTransfer
.type gFifoBlockTransfer, %object
gFifoBlockTransfer:
.size gFifoBlockTransfer, 12
    .zero 12
.global gWfcProfileCode
.type gWfcProfileCode, %object
gWfcProfileCode:
.size gWfcProfileCode, 5
    .zero 5
.global data_0213db39
.type data_0213db39, %object
data_0213db39:
.size data_0213db39, 1
    .zero 1
.global data_0213db3a
.type data_0213db3a, %object
data_0213db3a:
.size data_0213db3a, 4
    .zero 4
.global data_0213db3e
.type data_0213db3e, %object
data_0213db3e:
.size data_0213db3e, 2
    .zero 2
.global data_0213db40
.type data_0213db40, %object
data_0213db40:
.size data_0213db40, 32
    .zero 32
.global data_0213db60
.type data_0213db60, %object
data_0213db60:
.size data_0213db60, 32
    .zero 32
.global sWebPrngState
.type sWebPrngState, %object
sWebPrngState:
.size sWebPrngState, 4
    .zero 4
.global gDnsQueryState
.type gDnsQueryState, %object
gDnsQueryState:
.size gDnsQueryState, 8
    .zero 8
.global gDnsServerAddress
.type gDnsServerAddress, %object
gDnsServerAddress:
.size gDnsServerAddress, 4
    .zero 4
.global data_0213db90
.type data_0213db90, %object
data_0213db90:
.size data_0213db90, 4
    .zero 4
.global gDnsQueryPacket
.type gDnsQueryPacket, %object
gDnsQueryPacket:
.size gDnsQueryPacket, 5
    .zero 5
.global gDnsQueryNameBuffer
.type gDnsQueryNameBuffer, %object
gDnsQueryNameBuffer:
.size gDnsQueryNameBuffer, 71
    .zero 71
