/* Split from main_0200FC58.c; original range 0x020106DC–0x02010A84. */
#include "common.h"

static inline s32 SaveDevice_IsMultiboot(void)
{
    return *(volatile u16 *)0x027FFC40 == 2;
}


#pragma optimization_level 2
void func_0200fc58(void);
#pragma optimization_level reset
/* Whether the save device is up: SaveDevice_Init enables it on a non-multiboot
 * boot, and SaveDevice_AssertEnabled halts the system when this is clear. */
s32 SaveDevice_IsEnabled(void);

/* Halt the system unless the save device has been brought up (its enabled flag
 * is set).  SaveDevice_Configure and StartCardArchiveRead call it first. */
void SaveDevice_AssertEnabled(void);

/* Set the save device's enabled flag: SaveDevice_Init turns it on at boot and the
 * save path checks it (SaveDevice_AssertEnabled) before touching the save chip. */
void SaveDevice_SetEnabled(s32 enabled);

#pragma optimization_level 2
/* Waits for the running backup transfer: sleeps on the device's thread queue
 * while the busy flag is set, then reports whether the ARM7 answered successfully
 * (the response's first word is 0). */
s32 SaveDevice_WaitForTransfer(void);
#pragma optimization_level reset
/* Whether no save-chip transfer is running: the device's busy flag is clear. */
s32 SaveDevice_IsTransferIdle(void);

/* Whether the save-chip device has been brought up: SaveDevice_Init sets its flag
 * word to 1, and the word stays nonzero while the device is in use. */
s32 SaveDevice_IsReady(void);

/* Take the card's ROM lock for `lockId`: first this lock id's ROM access lock
 * in the save-device layer, then the card's own lock word (0x027FFFE0), which
 * nothing else may take until CARD_UnlockRom releases it. */
void CARD_LockRom(u16 lockId);

/* Release the card ROM/archive lock held by lockId: free the card lock word
 * through its unlock helper, then unlock the save device's ROM access. */
void CARD_UnlockRom(M2C_UNK lockId);

/* Take the backup (save chip) lock for `lockId` in the save-device layer. */
void CARD_LockBackup(u16 lockId);

/* Unlock the backup device for the caller's `lockId`: if a save transfer is still
 * running, wait for it to finish, then release the lock. */
void CARD_UnlockBackup(M2C_UNK lockId);

#pragma opt_common_subs off
void func_0200fe94(s32 value);
#pragma push
#pragma optimization_level 3
/* Task body of the chunked memory transfer: moves the task's remaining bytes between its source
 * and destination in chunks (through a bounce buffer for reads), then wakes the waiting thread
 * and calls the completion callback. */
void RunTransferTask(void *arg0);
#pragma pop
s32 SaveDevice_Transfer(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
#pragma scheduling reset
/* The save-chip device's state word: SAVE_DEVICE_STATE_READY once
 * SaveDevice_Configure has set the chip up, a status/error code before that. */
s32 SaveDevice_GetState(void);

/* Bytes a type-0xB backup transfer moves per chunk: the unit size the device
 * reports in the reply block it keeps at the start of its state. */
s32 SaveDevice_GetTransferChunk(void);

#pragma opt_common_subs off
#pragma opt_copy_propagation off
s32 SaveDevice_Configure(s32 arg0);
#pragma opt_copy_propagation reset
#pragma opt_common_subs reset
/* Block until the save chip's running transfer has completed. */
void SaveDevice_WaitForTransferDone(void);

/* Whether the save device is idle: no save-chip transfer is running. */
s32 SaveDevice_IsIdle(void);

#pragma optimization_level 3
s32 SaveDevice_TransferChunk(void *arg0);
#pragma optimization_level 4
/* Loads a raw card command into the command registers once the card is idle:
   byte 0 gets the transfer mode, then the opcode (in the top byte of `command`)
   and the four address bytes are written big-endian, the address split across
   `command`'s low bits and `address`.  The caller starts the transfer by writing
   CARD_REG_ROMCTRL. */
void CARD_SetCommand(u32 command, u32 address);

#pragma opt_propagation off
/* Starts the DMA read of the next 512-byte backup-chip block: arms the
 * transfer's DMA channel to pull the block from the card data port into the
 * destination, queues the block's command, then starts it through ROM control. */
void SaveDevice_StartTransferDma(void);
#pragma opt_propagation on
void func_020106dc(void) {
    s32 DmaStopChannel(s32);
    void OS_DisableIrqMask(s32);
    void OS_SetIrqMask(s32);
    s32 SaveDevice_ReadChipId(void);
    void SaveDevice_CheckChipId(s32);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void OS_WakeupThread(void *);
    void TaskWake(void *);
    void SaveDevice_StartTransferDma(void);
    extern void *gSaveDeviceState;
    s32 a;
    s32 c;
    s32 b;
    s32 flag;
    s32 r;
    s32 r5;
    s32 r6;
    s32 state;
    void *q;
    void *p;

    DmaStopChannel(M2C_FIELD(&gSaveDeviceState, s32 *, 0x28));
    q = &gSaveDeviceState;
    a = M2C_FIELD(q, s32 *, 0x24);
    b = M2C_FIELD(q, s32 *, 0x1c) + 0x200;
    c = M2C_FIELD(q, s32 *, 0x20) + 0x200;
    a = a - 0x200;
    M2C_FIELD(q, s32 *, 0x24) = a;
    if (a != 0) {
        flag = 1;
    } else {
        flag = 0;
    }
    M2C_FIELD(q, s32 *, 0x1c) = b;
    M2C_FIELD(q, s32 *, 0x20) = c;
    if (flag) goto fail;
    OS_DisableIrqMask(0x80000);
    OS_SetIrqMask(0x80000);
    p = &gSaveDeviceState;
    r = SaveDevice_ReadChipId();
    SaveDevice_CheckChipId(r);
    M2C_FIELD(M2C_FIELD(p, s32 **, 0), s32 *, 0) = 0;
    r5 = M2C_FIELD(p, s32 *, 0x38);
    r6 = M2C_FIELD(p, s32 *, 0x3c);
    state = OS_DisableInterrupts();
    M2C_FIELD(p, u32 *, 0x114) = M2C_FIELD(p, u32 *, 0x114) & ~0x4c;
    OS_WakeupThread((u8 *)p + 0x10c);
    if (M2C_FIELD(p, u32 *, 0x114) & 0x10) {
        TaskWake((u8 *)p + 0x44);
    }
    OS_RestoreInterrupts(state);
    if (r5 != 0) {
        ((void (*)(s32))r5)(r6);
    }
    return;
fail:
    SaveDevice_StartTransferDma();
}

s32 func_020107ac(void *command) {
    extern void *data_020f553c, *gSaveDeviceState;
    void func_01ff8000(void);
    u32 func_02006c8c(void);
    void IC_InvalidateRange(u32, u32);
    void func_02006810(void);
    void DC_Sync(void);
    void DC_FlushAll(void);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void OS_SetIrqHandler(u32, void (*)(void));
    void OS_SetIrqMask(s32);
    void OS_EnableIrqMask(u32);
    void DC_CleanRange(void *, u32);
    void DC_InvalidateRange(void *, s32);
    void *state = &gSaveDeviceState;
    u32 length;
    s32 started;
    s32 alignedTransfer, validRange, validMode;
    u32 dest, misalignment;
    u32 dtcm, end, irq;
    s32 invalidRange, overlapsItcm;

    started = 0;
    dest = M2C_FIELD(state, u32 *, 0x20);
    alignedTransfer = 0;
    validRange = 0;
    validMode = 0;
    misalignment = dest & 31;
    length = M2C_FIELD(state, u32 *, 0x24);

    if (misalignment == 0 && M2C_FIELD(state, u32 *, 0x28) <= 3) validMode = 1;
    if (validMode) {
        dtcm = func_02006c8c();
        invalidRange = 1;
        overlapsItcm = 0;
        end = dest + length;
        if (end > (u32)func_01ff8000) overlapsItcm = (dest < 0x02000000) ? invalidRange : 0;
        if (!overlapsItcm && (dtcm >= end || dtcm + 0x4000 <= dest)) invalidRange = 0;
        if (!invalidRange) validRange = 1;
    }
    if (validRange && ((M2C_FIELD(state, u32 *, 0x1c) | length) & 511) == 0) alignedTransfer = 1;
    if (alignedTransfer && length != 0) started = 1;
    M2C_FIELD(command, u32 *, 4) = (M2C_FIELD(data_020f553c, u32 *, 0x60) & ~0x07000000) | 0xa1000000;

    if (started) {
        irq = OS_DisableInterrupts();
        if (length < M2C_FIELD(state, u32 *, 0x118)) IC_InvalidateRange(dest, length);
        else func_02006810();
        if (length < M2C_FIELD(state, u32 *, 0x11c)) {
            if (misalignment != 0) {
                dest -= misalignment;
                DC_CleanRange((void *)dest, 32);
                DC_CleanRange((void *)(dest + length), 32);
                length += 32;
            }
            DC_InvalidateRange((void *)dest, length);
            DC_Sync();
        } else {
            DC_FlushAll();
        }
        OS_SetIrqHandler(0x80000, func_020106dc);
        OS_SetIrqMask(0x80000);
        OS_EnableIrqMask(0x80000);
        OS_RestoreInterrupts(irq);
        SaveDevice_StartTransferDma();
    }
    return started;
}

void SaveDevice_TransferRom(void *arg0) {
    void CARD_SetCommand(u32, u32);
    s32 SaveDevice_TransferChunk(void *);
    extern void *gSaveDeviceState;
    void *state = &gSaveDeviceState;
    u32 *dst;
    u32 address, aligned;
    register u32 remaining;
    register u32 status, index, bytes;
    u32 value;
    volatile u32 *control = (volatile u32 *)0x040001A4;
    volatile u32 *fifo = (volatile u32 *)0x04100010;

    do {
retry:
        address = M2C_FIELD(state, u32 *, 0x1c);
        aligned = address & ~0x1ff;
        if (aligned == address && ((u32)(dst = M2C_FIELD(state, u32 **, 0x20)) & 3) == 0 &&
            M2C_FIELD(state, u32 *, 0x24) >= 0x200) {
            /* Transfer directly into the destination. */
        } else {
            M2C_FIELD(arg0, u32 *, 0x8) = aligned;
            dst = (u32 *)((u8 *)arg0 + 0x20);
        }

        CARD_SetCommand((aligned >> 8) | 0xB7000000, aligned << 24);
        index = 0;
        bytes = 0;
        *control = M2C_FIELD(arg0, u32 *, 0x4);
        do {
            status = *control;
            if (status & 0x00800000) {
                value = *fifo;
                if (bytes < 0x200) {
                    dst[index] = value;
                    bytes += 4;
                    index++;
                }
            }
        } while (status & 0x80000000);
        if (dst == M2C_FIELD(state, u32 **, 0x20)) {
            void *device = &gSaveDeviceState;
            M2C_FIELD(device, u32 *, 0x1c) += 0x200;
            M2C_FIELD(device, u32 *, 0x20) += 0x200;
            remaining = M2C_FIELD(device, u32 *, 0x24) - 0x200;
            M2C_FIELD(device, u32 *, 0x24) = remaining;
            if (remaining == 0) return;
            goto retry;
        }
    } while (SaveDevice_TransferChunk(arg0));
}

#pragma opt_propagation off
s32 SaveDevice_ReadChipId(void) {
    extern void *data_020f553c;
    u32 control;
    register u32 mask;

    CARD_SetCommand(0xB8000000, 0);
    mask = 0x2000;
    control = M2C_FIELD(data_020f553c, u32 *, 0x60);
    control &= ~0x07000000;
    control |= 0xA7000000;
    *(volatile u32 *)0x040001A4 = control & -mask;
    while (!(*(volatile u32 *)0x040001A4 & 0x800000)) {
    }
    return *(volatile s32 *)0x04100010;
}
#pragma opt_propagation on
/* Finishes a backup transfer in the calling thread: drains what is left of the
 * data through the device's bounce buffer one chunk at a time, reads the save
 * chip's ID and checks it, then clears the transfer flags, wakes the threads
 * asleep on the transfer and calls its completion callback. */
void SaveDevice_FinishTransfer(void);

void StartCardArchiveRead(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6);

