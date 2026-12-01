/* main .bss: 0x02136e68–0x02137390 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gMbJobTask
.type gMbJobTask, %object
gMbJobTask:
.size gMbJobTask, 4
    .zero 4
.global data_02136e6c
.type data_02136e6c, %object
data_02136e6c:
.size data_02136e6c, 1060
    .zero 1060
.global gNetStack
.type gNetStack, %object
gNetStack:
.size gNetStack, 20
    .zero 20
.global gAlloc
.type gAlloc, %object
gAlloc:
.size gAlloc, 8
    .zero 8
.global data_021372ac
.type data_021372ac, %object
data_021372ac:
.size data_021372ac, 16
    .zero 16
.global data_021372bc
.type data_021372bc, %object
data_021372bc:
.size data_021372bc, 20
    .zero 20
.global gFree
.type gFree, %object
gFree:
.size gFree, 16
    .zero 16
.global gLocalIpAddress
.type gLocalIpAddress, %object
gLocalIpAddress:
.size gLocalIpAddress, 16
    .zero 16
.global gDnsServerAddresses
.type gDnsServerAddresses, %object
gDnsServerAddresses:
.size gDnsServerAddresses, 8
    .zero 8
.global gRandomSeedState
.type gRandomSeedState, %object
gRandomSeedState:
.size gRandomSeedState, 24
    .zero 24
.global gArpCache
.type gArpCache, %object
gArpCache:
.size gArpCache, 10
    .zero 10
.global gArpCacheAge
.type gArpCacheAge, %object
gArpCacheAge:
.size gArpCacheAge, 86
    .zero 86
.global data_02137370
.type data_02137370, %object
data_02137370:
.size data_02137370, 32
    .zero 32
