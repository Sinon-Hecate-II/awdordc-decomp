/* YW2E assembly reconstruction. Original C draft is retained separately.
 * This file preserves instructions and symbolic references; it is not a matched C implementation. */
    .syntax unified


    .text
    .global CountMovePathSteps

    .arm
    .type CountMovePathSteps, %function
CountMovePathSteps:
    mov r2, #0x0
.L_021697a4:
    ldrsb r1, [r0], #0x1
    add r1, r1, #0x1
    cmp r1, #0xb
    addls pc, pc, r1, lsl #0x2
    b .L_021697a4
.L_021697b8:
    b .L_021697f0
    b .L_021697f8
    b .L_021697f8
    b .L_021697f8
    b .L_021697f8
    b .L_021697f0
    b .L_021697a4
    b .L_021697a4
    b .L_021697a4
    b .L_021697a4
    b .L_021697e8
    b .L_021697f0
.L_021697e8:
    add r0, r0, #0x1
    b .L_021697a4
.L_021697f0:
    mov r0, r2
    bx lr
.L_021697f8:
    add r2, r2, #0x1
    b .L_021697a4

.size CountMovePathSteps, 96
