/* main .bss: 0x0212fbe8–0x0212fc14 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gArchiveList
.type gArchiveList, %object
gArchiveList:
.size gArchiveList, 4
    .zero 4
.global gFileCurrentDirectory
.type gFileCurrentDirectory, %object
gFileCurrentDirectory:
.size gFileCurrentDirectory, 12
    .zero 12
.global gCardArchiveInitialized
.type gCardArchiveInitialized, %object
gCardArchiveInitialized:
.size gCardArchiveInitialized, 4
    .zero 4
.global gCardArchiveWork
.type gCardArchiveWork, %object
gCardArchiveWork:
.size gCardArchiveWork, 8
    .zero 8
.global data_0212fc04
.type data_0212fc04, %object
data_0212fc04:
.size data_0212fc04, 8
    .zero 8
.global data_0212fc0c
.type data_0212fc0c, %object
data_0212fc0c:
.size data_0212fc0c, 8
    .zero 8
