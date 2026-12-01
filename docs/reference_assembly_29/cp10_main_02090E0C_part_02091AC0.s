/* YW2E matching ARM/Thumb source. C draft retained when available.
 * Exact encodings preserve legacy instructions; comments show disassembly.
 * Branch and pointer relocations remain symbolic. Embedded padding is untyped. */
.syntax unified
.section .text,"ax",%progbits
.balign 4
.arm
.global GetSpriteScriptFrameCount
.type GetSpriteScriptFrameCount, %function
GetSpriteScriptFrameCount:
.size GetSpriteScriptFrameCount, 52
    ldr r2, [r0, #0x8]
    mov r0, #0
    ldrh r1, [r2]
    cmp r1, #0
    .inst 0x1a000005 @ bne 0x2c <.L_02091aec>      @ imm = #0x14
    ldrh r1, [r2, #2]
    cmp r1, #0
    cmpne r1, #1
    cmpne r1, #255
    bxeq lr
    add r0, r0, #1
.arm
.L_02091aec:
    add r2, r2, #4
    .inst 0xeafffff4 @ b 0x8 <GetSpriteScriptFrameCount+0x8> @ imm = #-0x30
