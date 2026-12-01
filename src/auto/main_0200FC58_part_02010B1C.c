/* Split from main_0200FC58.c; original range 0x02010B1C–0x02010C14. */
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
void func_020106dc(void);

s32 func_020107ac(void *command);

void SaveDevice_TransferRom(void *arg0);

#pragma opt_propagation off
s32 SaveDevice_ReadChipId(void);
#pragma opt_propagation on
/* Finishes a backup transfer in the calling thread: drains what is left of the
 * data through the device's bounce buffer one chunk at a time, reads the save
 * chip's ID and checks it, then clears the transfer flags, wakes the threads
 * asleep on the transfer and calls its completion callback. */
void SaveDevice_FinishTransfer(void);

void StartCardArchiveRead(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6) {
    extern u32 data_02130420[];
    extern void *data_0212fde0;
    extern u32 data_02130400[];
    extern M2C_UNK data_0212dca4;
    void SaveDevice_AssertEnabled(void);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void OS_SleepThread(void *);
    s32 DmaStopChannel(s32);
    s32 func_020107ac(void *);
    void SaveDevice_WaitForTransferDone2(void);
    void func_0200fb0c(void *);
    void SaveDevice_FinishTransfer(void);

    void *r4 = data_02130420;
    void *r5 = &data_0212fde0;
    u32 r10 = arg0;
    s32 r9 = arg1;
    s32 r8 = arg2;
    s32 r7 = arg3;
    s32 state;
    s32 r;

    SaveDevice_AssertEnabled();
    state = OS_DisableInterrupts();
    goto test;
loop:
    OS_SleepThread((u8 *)r5 + 0x10c);
test:
    if (M2C_FIELD(r5, volatile u32 *, 0x114) & 4) goto loop;
    {
        volatile u32 *_fp = (volatile u32 *)((u8 *)r5 + 0x114);
        u32 _v = *_fp;
        *_fp = _v | 4;
    }
    M2C_FIELD(r5, s32 *, 0x38) = arg4;
    M2C_FIELD(r5, void **, 0x3c) = arg5;
    OS_RestoreInterrupts(state);
    {
        u32 *_dp = data_02130400;
        M2C_FIELD(r5, u32 *, 0x28) = r10;
        {
            u32 _dv = _dp[0];
            M2C_FIELD(r5, u32 *, 0x20) = r8;
            M2C_FIELD(r5, u32 *, 0x1c) = r9 + _dv;
        }
    }
    M2C_FIELD(r5, u32 *, 0x24) = r7;
    if (r10 <= 3) {
        DmaStopChannel(r10);
    }
    r = func_020107ac(r4);
    if (r != 0) {
        if (arg6 != 0) {
            return;
        }
        SaveDevice_WaitForTransferDone2();
        return;
    }
    if (arg6 != 0) {
        func_0200fb0c((void *)SaveDevice_FinishTransfer);
        return;
    }
    M2C_FIELD(r5, u32 *, 0x104) = M2C_FIELD(&data_0212dca4, u32 *, 4);
    SaveDevice_FinishTransfer();
}

