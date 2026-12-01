/* main .bss: 0x0213e5d4–0x0213e61c (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gStreamLockOwner
.type gStreamLockOwner, %object
gStreamLockOwner:
.size gStreamLockOwner, 36
    .zero 36
.global gStreamLockDepth
.type gStreamLockDepth, %object
gStreamLockDepth:
.size gStreamLockDepth, 36
    .zero 36
