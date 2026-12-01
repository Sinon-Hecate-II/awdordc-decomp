/* YW2E assembly reconstruction. Original C draft is retained separately.
 * This file preserves instructions and symbolic references; it is not a matched C implementation. */
    .syntax unified


    .text
    .global ProduceUnit

    .arm
    .type ProduceUnit, %function
ProduceUnit:
    push {r3, r4, r5, r6, r7, lr}
    ldr r3, .L_020a68d0
    mov r7, r0
    ldr r0, [r3, #0x0]
    mov r6, r2
    ldr r0, [r0, #0x0]
    mov r4, r1
    add r0, r0, #0x5200
    ldrh r0, [r0, #0xa4]
    mov r1, r6
    bl GetUnitBuildCost
    ldr r2, .L_020a68d0
    mov r1, #0xa
    ldr r3, [r2, #0x0]
    mul r5, r0, r1
    ldr ip, [r3, #0x0]
    mov r2, #0x8c
    add r0, ip, #0x5200
    ldrh r3, [r0, #0xa4]
    mla r0, r3, r2, ip
    add r0, r0, #0x6000
    ldr r0, [r0, #0x7a4]
    cmp r0, r5
    movlt r0, #0x0
    poplt {r3, r4, r5, r6, r7, pc}
    mov r0, r7
    mov r1, r4
    mov r2, r6
    bl CreateOwnedMapUnit
    movs r4, r0
    moveq r0, #0x0
    popeq {r3, r4, r5, r6, r7, pc}
    ldr r0, .L_020a68d0
    mov r1, r5
    ldr r0, [r0, #0x0]
    ldr r0, [r0, #0x0]
    add r0, r0, #0x5200
    ldrh r0, [r0, #0xa4]
    bl PayPlayerFunds
    ldr r0, .L_020a68d0
    ldr r0, [r0, #0x0]
    ldr r0, [r0, #0x0]
    add r0, r0, #0x5200
    ldrh r0, [r0, #0xa4]
    bl IsPlayerHuman
    cmp r0, #0x0
    beq .L_020a68c4
    add r0, r6, #0x28
    mov r1, #0x1
    bl AddRecordValue
.L_020a68c4:
    bl RefreshMapView
    mov r0, r4
    pop {r3, r4, r5, r6, r7, pc}
.L_020a68d0: .word gCurrentMap

.size ProduceUnit, 216
