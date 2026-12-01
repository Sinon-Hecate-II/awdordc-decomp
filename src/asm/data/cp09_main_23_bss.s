/* main .bss: 0x0213e358–0x0213e370 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gLocalIpCount
.type gLocalIpCount, %object
gLocalIpCount:
.size gLocalIpCount, 4
    .zero 4
.global gLocalIps
.type gLocalIps, %object
gLocalIps:
.size gLocalIps, 20
    .zero 20
