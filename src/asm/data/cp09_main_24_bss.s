/* main .bss: 0x0213e4b0–0x0213e4d4 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gQr2ParseState
.type gQr2ParseState, %object
gQr2ParseState:
.size gQr2ParseState, 4
    .zero 4
.global sSbNoServer
.type sSbNoServer, %object
sSbNoServer:
.size sSbNoServer, 8
    .zero 8
.global gSBServerListSorting
.type gSBServerListSorting, %object
gSBServerListSorting:
.size gSBServerListSorting, 8
    .zero 8
.global gSocketEventState
.type gSocketEventState, %object
gSocketEventState:
.size gSocketEventState, 16
    .zero 16
