/* Split from main_0200FC58.c; original range 0x0200FE94–0x02010424. */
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
void func_0200fe94(s32 value){
extern void *gSaveDeviceState;void MI_CpuFill8(void *,s32,s32);
u8 *p=gSaveDeviceState;u32 bit; s32 kind;
MI_CpuFill8(p+0x18,0,0x48);
M2C_FIELD(p,s32 *,4)=value;M2C_FIELD(p,u32 *,0x4c)=0x3f;
if(value==0)return;
bit=1<<((value>>8)&255);kind=value&255;
M2C_FIELD(p,u32 *,0x18)=bit;p[0x48]=255;
if(kind==1){
switch(bit){
case 0x200:M2C_FIELD(p,s32 *,0x20)=16;M2C_FIELD(p,s32 *,0x24)=1;M2C_FIELD(p,s32 *,0x28)=5;p[0x48]=240;break;
case 0x2000:M2C_FIELD(p,s32 *,0x20)=32;M2C_FIELD(p,s32 *,0x24)=2;M2C_FIELD(p,s32 *,0x28)=5;p[0x48]=0;break;
case 0x10000:M2C_FIELD(p,s32 *,0x20)=128;M2C_FIELD(p,s32 *,0x24)=2;M2C_FIELD(p,s32 *,0x28)=10;p[0x48]=0;break;
default:goto fail;}
M2C_FIELD(p,s32 *,0x1c)=M2C_FIELD(p,s32 *,0x20);M2C_FIELD(p,u32 *,0x4c)|=0x340;return;
}else if(kind==2){
switch(bit){
case 0x40000:case 0x80000:case 0x100000:
M2C_FIELD(p,s32 *,0x2c)=25;M2C_FIELD(p,s32 *,0x30)=300;M2C_FIELD(p,s32 *,0x44)=300;M2C_FIELD(p,s32 *,0x3c)=5000;M2C_FIELD(p,u32 *,0x4c)|=0x480;break;
case 0x200000:
M2C_FIELD(p,s32 *,0x2c)=23;M2C_FIELD(p,s32 *,0x30)=300;{s32 delay=500;M2C_FIELD(p,s32 *,0x3c)=delay;}M2C_FIELD(p,s32 *,0x34)=(M2C_FIELD(p,s32 *,0x40)=5000)*2;M2C_FIELD(p,s32 *,0x38)=60000;p[0x48]=0;M2C_FIELD(p,u32 *,0x4c)|=0x1480;break;
case 0x400000:
M2C_FIELD(p,s32 *,0x3c)=600;M2C_FIELD(p,s32 *,0x40)=3000;M2C_FIELD(p,s32 *,0x34)=23000;M2C_FIELD(p,s32 *,0x38)=800000;p[0x48]=0;M2C_FIELD(p,u32 *,0x4c)|=0x1000;break;
case 0x800000:
M2C_FIELD(p,s32 *,0x3c)=1000;M2C_FIELD(p,s32 *,0x40)=3000;M2C_FIELD(p,s32 *,0x34)=68000;M2C_FIELD(p,s32 *,0x38)=160000;p[0x48]=0;M2C_FIELD(p,u32 *,0x4c)|=0x1000;break;
default:goto fail;
}
M2C_FIELD(p,s32 *,0x1c)=0x10000;M2C_FIELD(p,s32 *,0x20)=256;M2C_FIELD(p,s32 *,0x24)=3;M2C_FIELD(p,s32 *,0x28)=5;M2C_FIELD(p,u32 *,0x4c)|=0xb40;return;
}else if(kind==3){if(bit==0x2000||bit==0x8000){M2C_FIELD(p,u32 *,0x20)=bit;M2C_FIELD(p,u32 *,0x1c)=bit;M2C_FIELD(p,s32 *,0x24)=2;p[0x48]=0;M2C_FIELD(p,u32 *,0x4c)|=0x340;return;}}
fail:M2C_FIELD(p,s32 *,0x18)=M2C_FIELD(p,s32 *,4)=0;M2C_FIELD(gSaveDeviceState,s32 *,0)=3;
}
#pragma push
#pragma optimization_level 3
/* Task body of the chunked memory transfer: moves the task's remaining bytes between its source
 * and destination in chunks (through a bounce buffer for reads), then wakes the waiting thread
 * and calls the completion callback. */
void RunTransferTask(void *arg0) {
    void Main_Noop(s32);
    void OS_WakeupThread(void *);
    void DC_InvalidateRange(void *, s32);
    void TaskWake(void *);
    void DC_FlushRange(void *, u32);
    void DC_Sync();
    s32 OS_DisableInterrupts();
    void OS_RestoreInterrupts(s32);
    void MI_CpuCopy8(void *, void *, u32);
    s32 SaveDevice_GetTransferChunk(void);
    void func_02010d14(void *, s32, s32);
    register u32 irq;
    s32 callbackArg;
    M2C_UNK (*callback)(s32);
    register u32 mode, chunk;
    register void *buffer;
    register s32 type;
    register u32 count;
    register s32 retries;

    u32 left;


    type = M2C_FIELD(arg0, s32 *, 0x2C);
    mode = M2C_FIELD(arg0, u32 *, 0x34);
    retries = M2C_FIELD(arg0, s32 *, 0x30);
    chunk = 0x100;
    Main_Noop(0x02000BC4);
    if (type == 0xB) {
        chunk = SaveDevice_GetTransferChunk();
    }
    buffer = arg0 + 0x120;
loop_3:
    count = M2C_FIELD(arg0, volatile u32 *, 0x24);
    if (chunk < count) {
        count = chunk;
    }
    M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), u32 *, 0x14) = count;
    if (M2C_FIELD(arg0, volatile s32 *, 0x114) & 0x40) {
        M2C_FIELD(arg0, volatile s32 *, 0x114) &= ~0x40;
        M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), s32 *, 0) = 7;
        goto done;
    }
    {
        switch (mode) {
        default:
            break;
        case 0:
            DC_InvalidateRange(buffer, count);
            M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), void **, 0xC) = (void *) M2C_FIELD((u32)arg0, void **, 0x1C);
            M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), void **, 0x10) = buffer;
            break;
        case 1:
        case 2:
            MI_CpuCopy8(M2C_FIELD(arg0, void **, 0x1C), buffer, count);
            DC_FlushRange(buffer, count);
            DC_Sync();
            M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), void **, 0xC) = buffer;
            M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), void **, 0x10) = (void *) M2C_FIELD(arg0, void *volatile *, 0x20);
            break;
        case 3:
            M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), void **, 0xC) = (void *) M2C_FIELD(arg0, void **, 0x1C);
            M2C_FIELD(M2C_FIELD(arg0, void *volatile *, 0), void **, 0x10) = (void *) M2C_FIELD(arg0, void **, 0x20);
            break;
        }
        if (!((s32 (*)(void *, s32, s32))func_02010d14)(arg0, type, retries)) goto done;
        if (mode == 2) {
            if (!((s32 (*)(void *, s32, s32))func_02010d14)(arg0, 9, 1)) goto done;
        } else if (mode == 0) {
            MI_CpuCopy8(buffer, M2C_FIELD(arg0, void **, 0x20), count);
        }
        M2C_FIELD(arg0, void *volatile *, 0x1C) = (u8 *)M2C_FIELD(arg0, void *volatile *, 0x1C) + count;
        M2C_FIELD(arg0, void *volatile *, 0x20) = (u8 *)M2C_FIELD(arg0, void *volatile *, 0x20) + count;
        left = M2C_FIELD(arg0, volatile u32 *, 0x24) - count;
        M2C_FIELD(arg0, volatile u32 *, 0x24) = left;
        if (left) goto loop_3;
    }
done:
    callback = M2C_FIELD(arg0, M2C_UNK (**)(s32), 0x38);
    callbackArg = M2C_FIELD(arg0, s32 *, 0x3C);
    irq = OS_DisableInterrupts();
    M2C_FIELD(arg0, s32 *, 0x114) = (s32) (M2C_FIELD(arg0, s32 *, 0x114) & ~0x4C);
    OS_WakeupThread(arg0 + 0x10C);
    if (M2C_FIELD(arg0, s32 *, 0x114) & 0x10) {
        TaskWake(arg0 + 0x44);
    }
    OS_RestoreInterrupts(irq);
    if (callback == NULL) {
        return;
    }
    callback(callbackArg);
}
#pragma pop
s32 SaveDevice_Transfer(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    extern void *gSaveDeviceState;
    extern M2C_UNK gSocketManager;
    void Main_Noop(s32);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void OS_SleepThread(void *);
    void func_0200fb0c(void *);
    void RunTransferTask(void *);
    void *p = &gSaveDeviceState;
    s32 state;
    s32 a6, a7, a8, a5;

    Main_Noop(0x2000bc4);
    state = OS_DisableInterrupts();
    while (M2C_FIELD(p, u32 *, 0x114) & 0x4) {
        OS_SleepThread((u8 *)p + 0x10c);
    }
    M2C_FIELD(p, u32 *, 0x114) |= 4;
    M2C_FIELD(p, s32 *, 0x38) = arg3;
    M2C_FIELD(p, s32 *, 0x3c) = arg4;
    OS_RestoreInterrupts(state);
    a6 = arg6;
    a7 = arg7;
    a8 = arg8;
    a5 = arg5;
    M2C_FIELD(p, s32 *, 0x1c) = arg0;
    M2C_FIELD(p, s32 *, 0x20) = arg1;
    M2C_FIELD(p, s32 *, 0x24) = arg2;
    M2C_FIELD(p, s32 *, 0x2c) = a6;
    M2C_FIELD(p, s32 *, 0x30) = a7;
    M2C_FIELD(p, s32 *, 0x34) = a8;
    if (a5 != 0) {
        func_0200fb0c((void *)RunTransferTask);
        return 1;
    }
    M2C_FIELD(&gSaveDeviceState, u32 *, 0x104) = M2C_FIELD(&gSocketManager, u32 *, 0x4);
    RunTransferTask(p);
    return *M2C_FIELD(p, s32 **, 0) == 0;
}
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

void StartCardArchiveRead(u32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, void *arg5, s32 arg6);

