/* ov011 .bss: 0x02228ce0–0x02228d00 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gIntroAnimState
.type gIntroAnimState, %object
gIntroAnimState:
.size gIntroAnimState, 12
    .zero 12
.global gIntroMenuTextureOffset
.type gIntroMenuTextureOffset, %object
gIntroMenuTextureOffset:
.size gIntroMenuTextureOffset, 20
    .zero 20
