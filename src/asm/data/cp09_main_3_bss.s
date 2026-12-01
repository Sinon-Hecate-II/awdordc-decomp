/* main .bss: 0x0212fb60–0x0212fb68 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gSoundCommandBufferPtr
.type gSoundCommandBufferPtr, %object
gSoundCommandBufferPtr:
.size gSoundCommandBufferPtr, 4
    .zero 4
.global gLinkInitialized
.type gLinkInitialized, %object
gLinkInitialized:
.size gLinkInitialized, 4
    .zero 4
