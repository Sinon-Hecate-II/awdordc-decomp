/* ov010 .bss: 0x0222c960–0x0222c998 (end exclusive).
 * Symbolic storage layout; fields are not yet fully reverse-engineered. */
.syntax unified
.section .bss,"aw",%nobits
.global gVoiceChatState
.type gVoiceChatState, %object
gVoiceChatState:
.size gVoiceChatState, 16
    .zero 16
.global gLinkCodecState
.type gLinkCodecState, %object
gLinkCodecState:
.size gLinkCodecState, 28
    .zero 28
.global gVoiceChatContexts
.type gVoiceChatContexts, %object
gVoiceChatContexts:
.size gVoiceChatContexts, 12
    .zero 12
