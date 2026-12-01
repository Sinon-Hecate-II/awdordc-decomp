/* main .bss: 0x0213d380–0x0213d3c4 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gNasLogin
.type gNasLogin, %object
gNasLogin:
.size gNasLogin, 12
    .zero 12
.global gMatchSessionMgr
.type gMatchSessionMgr, %object
gMatchSessionMgr:
.size gMatchSessionMgr, 16
    .zero 16
.global gConnectionMgr
.type gConnectionMgr, %object
gConnectionMgr:
.size gConnectionMgr, 32
    .zero 32
.global gSessionPlayers
.type gSessionPlayers, %object
gSessionPlayers:
.size gSessionPlayers, 1
    .zero 1
.global gSessionPlayerIsString
.type gSessionPlayerIsString, %object
gSessionPlayerIsString:
.size gSessionPlayerIsString, 1
    .zero 1
.global data_0213d3be
.type data_0213d3be, %object
data_0213d3be:
.size data_0213d3be, 2
    .zero 2
.global data_0213d3c0
.type data_0213d3c0, %object
data_0213d3c0:
.size data_0213d3c0, 4
    .zero 4
