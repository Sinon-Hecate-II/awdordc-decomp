/* Split from main_020180C8.c; original range 0x02018DA8–0x02018FF0. */
#include "common.h"

typedef struct MbCartridgeState {
    u16 checksum;
    u8 reserved[3];
    u8 compareGameCode : 1;
    u8 changed : 1;
    u8 otherFlags : 6;
    u8 padding[2];
    u32 gameCode;
} MbCartridgeState;

#pragma optimization_level 2
void Mb_RemovePlayer(s32 arg0);
#pragma optimization_level reset
/* Set the multiboot state's word at gMbState+0x26: the match setup defaults it
 * to 200 when it is zero, and the command-channel setup lowers it to 10. */
void Mb_SetStateParam(s16 value);

/* Send one multiboot channel packet: queue `data` (length bytes) for the players
 * in playerMask through the WFC channel transport (channel 1, mode 3) with
 * `callback` as its completion handler, then report the send result as multiboot
 * message 0xF.  `timeout` is unused here: multiboot sends always use the fixed
 * channel and mode. */
s32 Mb_SendChannelPacket(M2C_UNK callback, M2C_UNK data, M2C_UNK length, M2C_UNK timeout, u16 playerMask);

/* Send one match packet (buffer `data`, `len` bytes, channel `chan`, flags `flags`)
 * over the multiboot link. Returns 1 when the link is not up or the player has
 * given up, otherwise the channel send's result; a result of 2 means the send is
 * queued, so the pending flag is set and 0 is returned. */
s32 Mb_SendMatchPacket(s32 arg0, s32 arg1, s32 arg2);

/* The download-play parent's send code (its link group id), handed to WFC with
 * every download submission. */
s32 GetDownloadSendCode(void);

/* The sequence word the DS Download Play sender stamps into its next packet,
 * kept in the multiboot context (MB_CTX_SEQUENCE). */
u16 Mb_GetDownloadSequence(void);

/* Pack the multiboot parent context's four send-status words into the flag byte
 * of a download send: bit n is set when the word at MB_CTX_STATUSn is nonzero. */
u8 Mb_GetDownloadSendFlags(void);

/* Whether the multiboot link has started: the parent context's MB_LINK_STARTED
 * flag is set to exactly 1 once the link is up. */
s32 MultiBoot_IsLinkStarted(void);

void Mb_ReportPacketResult(s32 arg0, s32 arg1);

/* Clear a multiboot download load queue: no pending reads, no archive name and
 * every block cache slot empty. */
void Mb_InitLoadQueue(MbLoadQueue *queue);

/* Adds a block to a multiboot load queue's block cache under an interrupt
 * lock: the first free slot records the block's image offset, size, buffer and
 * state; the system halts when every slot is in use. */
void Mb_AddImageBlock(MbLoadQueue *queue, u32 offset, u32 size, u8 *data, s32 state);

/* Serves one read of the multiboot download image from the queue's cache: finds
 * the resident (or fixed) block that holds the requested range, copies it into
 * the caller's buffer and clears the queue's pending count.  Returns 1 when the
 * range was copied, 0 when no cached block covers it. */
s32 Mb_CopyImageRange(MbLoadQueue *queue, u32 offset, void *dest, s32 length);

#pragma optimization_level 3
void MbWorkerTask_Main(void *worker);
#pragma optimization_level reset
/* Start the multiboot worker thread on `task`, once: remember it as the current
 * worker, empty its own job record, give it the rest of the work area as its
 * stack and wake it. */
void Mb_StartWorkerTask(M2C_UNK task, s32 workSize);

/* Whether the multiboot worker thread has been created: Mb_StartWorkerTask has
 * run and the worker has not been stopped again. */
s32 Mb_IsTaskCreated(void);

/* Clear a link worker's own job record: the 0x20 bytes from MB_TASK_JOB_BLOCK
 * up to where the worker's stack begins (task + 0xE4). */
void MbWorker_ClearJob(M2C_UNK jobBlock);

/* Whether the multiboot worker request `request` is already on the worker's
 * queue: its queued flag is bit 0 of the status word at +0x04, which Mb_QueueTask
 * sets and the worker clears when it picks the request up. */
s32 Mb_IsTaskQueued(void *request);

typedef struct MbWorkerRequest {
    struct MbWorkerRequest *next;
    u32 queued : 1;
    u32 priority : 31;
    void (*run)(void *request);
    void (*finish)(void *request);
} MbWorkerRequest;

/* Queue a job on the multiboot worker: resolve its priority (codes 32..34
 * select a priority relative to the worker thread's own), fill in the job
 * record, then link it into the worker's priority-ordered queue and wake the
 * worker.  The worker's own job record ends the worker when it runs. */
void Mb_QueueTask(M2C_UNK requestNode, s32 run, M2C_UNK finish, s32 requestedPriority);

/* Queue the multiboot worker's own exit job, with `finish` as its completion
 * callback, under an interrupt lock; nothing happens when no worker is running. */
void Mb_QueueTaskExit(void (*finish)(void));

/* Size the multiboot info-record reassembly from the parent's `packetSize`: a
 * command-7 packet carries a 2-byte header, so each fragment holds packetSize - 2
 * payload bytes and a full MB_RECORD_SIZE record needs that many fragments. */
void Mb_InitRecordReassembly(s32 packetSize);

/* Point the multiboot info-record reassembly at `buffer` and clear its player
 * slots and received-fragment masks. */
void Mb_SetRecordBuffer(u8 *buffer);

/* Clear a player's 30-byte reassembled multiboot record and its received-fragment mask. */
void MultiBoot_ClearRecordSlot(s32 playerId);

/* Copy a multiboot command into a work buffer in its wire form: the one-byte
 * opcode followed, for opcode 4, by its two 16-bit fields little-endian.  Opcode
 * 0 and any unknown opcode are refused; otherwise the end of what was written is
 * returned. */
void *SerializeCommand(void *command, void *out);

/* Decode one received multiboot command packet into `header`. A type-7 packet
 * carries a numbered fragment of `player`'s MB_RECORD_SIZE-byte info record:
 * accumulate it and return the finished record (0 while fragments are still
 * missing). Types 8/9 copy the packet's embedded 16-bit value into the header
 * and return a pointer to the packet payload. */
void *MultiBoot_DecodePacket(u8 *packet, u8 *header, s32 player);

/* Store fragment `header[2]` of `player`'s multiboot info record (its payload
 * follows the header) into that player's slot and mark the fragment received.
 * Returns the finished record once every fragment has arrived, otherwise 0. */
s32 MultiBoot_StoreRecordFragment(u8 *header, s32 player);

/* Whether `player`'s multiboot info record has received every fragment: its
 * per-player bitmask has all `fragmentCount` low bits set.  A record with no
 * fragments to collect is complete. */
s32 MultiBoot_RecordComplete(s32 player);

/* Initialise the DS Download Play boot state: clear the ARM7 boot sync word and
 * remember the OS lock id that guards cartridge-bus access during boot. */
void Mb_InitBootState(void);

/* Returns 1 when the cartridge in the slot still holds the header recorded at
 * boot (Mb_CheckCartridgeHeader) and no game-code comparison was requested
 * (Mb_IsGameCodeCompared), 0 otherwise. */
s32 Mb_IsCartridgeUnchanged(void);

/* True when the boot state asks for the cartridge's game code to be compared
 * against the header recorded at boot. */
u32 Mb_IsGameCodeCompared(void);

#pragma opt_strength_reduction off
s32 Mb_CheckCartridgeHeader(void);
#pragma opt_strength_reduction reset
/* Save EXMEMCNT's main-RAM arbitration bits and VRAM priority in `saved`, then
   switch them to the values a multiboot cartridge-header read needs: RAM bits 2-3
   set and the VRAM priority bit cleared. */
void Mb_SaveCartridgeBusConfig(void *saved) {
    M2C_FIELD(saved, s32 *, 0) = (s32) ((s32) (*(u16 *)REG_EXMEMCNT & EXMEMCNT_RAM_MASK) >> 2);
    M2C_FIELD(saved, s32 *, 4) = (s32) ((s32) (*(u16 *)REG_EXMEMCNT & EXMEMCNT_VRAM_PRIORITY) >> 4);
    *(u16 *)REG_EXMEMCNT = (*(u16 *)REG_EXMEMCNT & ~EXMEMCNT_RAM_MASK) | EXMEMCNT_RAM_MASK;
    *(u16 *)REG_EXMEMCNT &= ~EXMEMCNT_VRAM_PRIORITY;
}

#pragma opt_propagation off
/* Put back the EXMEMCNT main-RAM arbitration bits and VRAM priority that
   Mb_SaveCartridgeBusConfig saved in `saved`. */
void Mb_RestoreCartridgeBusConfig(void *saved) {
 u32 value,reg;
 value=M2C_FIELD(saved,u32 *,0);
 reg=*(volatile u16 *)REG_EXMEMCNT;
 reg &=~EXMEMCNT_RAM_MASK;
 reg |=value<<2;
 *(volatile u16 *)REG_EXMEMCNT=reg;
 value=M2C_FIELD(saved,u32 *,4);
 reg=*(volatile u16 *)REG_EXMEMCNT;
 reg &=~EXMEMCNT_VRAM_PRIORITY;
 reg |=value<<4;
 *(volatile u16 *)REG_EXMEMCNT=reg;
}
#pragma opt_propagation reset
/* Take the cartridge-access lock `lockId` if it is free: if the shared OS lock
 * word at 0x027FFFE8 is already owned, leave it alone and only record that.
 * Otherwise keep trying to take it (restoring interrupts while waiting), and
 * save the caller's interrupt mask in `state` for Mb_UnlockCartridgeAccess. */
void Mb_LockCartridgeAccess(M2C_UNK lockId, void *stateBuf) {
    M2C_UNK OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    M2C_UNK OSi_GetLockOwnerId(void *);
    M2C_UNK OSi_TryLockWord(M2C_UNK);
    M2C_UNK WaitByLoop(M2C_UNK);
    MbLockState *state = (MbLockState *)stateBuf;

    for (;;) {
        state->interrupts = OS_DisableInterrupts();
        state->busy = OSi_GetLockOwnerId((void *)0x027FFFE8) & OS_LOCK_WORD_OWNED;
        if (state->busy != 0) return;
        if (OSi_TryLockWord(lockId) == 0) return;
        OS_RestoreInterrupts(state->interrupts);
        WaitByLoop(1);
    }
}

/* Releases the cartridge-access lock `lockId` taken by Mb_LockCartridgeAccess
 * (unless that call found it already owned) and restores the caller's interrupts. */
void Mb_UnlockCartridgeAccess(M2C_UNK lockId, void *stateBuf) {
    M2C_UNK OSi_UnlockWord(M2C_UNK);
    void OS_RestoreInterrupts(s32);
    MbLockState *state = (MbLockState *)stateBuf;

    if (state->busy == 0) {
        OSi_UnlockWord(lockId);
    }
    OS_RestoreInterrupts(state->interrupts);
}

/* Posts the multiboot control message `command` on the boot-handshake FIFO
 * channel, waiting until the FIFO accepts it. */
void Mb_SendControlMessage(M2C_UNK command) {
    M2C_UNK WaitByLoop(M2C_UNK);
    s32 SendFifoMessage(M2C_UNK, M2C_UNK, M2C_UNK);
    if (SendFifoMessage(MB_FIFO_TAG, command, 0) == 0) {
        return;
    }
    do {
        WaitByLoop(1);
    } while (SendFifoMessage(MB_FIFO_TAG, command, 0) != 0);
}

/* Sets the multiboot boot mode: record it in the boot config and, while the
 * cartridge state is not the saved one, switch the boot-mode access bits. */
void Mb_SetBootMode(s32 mode) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    s32 Mb_IsCartridgeUnchanged(void);
    void func_02006cc0(s32, s32);
    extern M2C_UNK gMbBootConfig;
    s32 irq;
    irq = OS_DisableInterrupts();
    gMbBootConfig = (M2C_UNK)mode;
    if (Mb_IsCartridgeUnchanged() == 0) {
        s32 bits;
        if (mode != 0) {
            bits = 0x1000;
        } else {
            bits = 0x5000;
        }
        func_02006cc0(0xf000, bits);
    }
    OS_RestoreInterrupts(irq);
}

/* Bring up DS Download Play once: initialise the boot state and the ARM7 link,
 * wait for the ARM7's channel 13 to come up, install the boot handshake
 * handler, send the boot parameters, then swap in the boot-complete handler,
 * start the multiboot task and register the channel-17 ready handler. */
void Mb_BootInit(void) {
    M2C_UNK PXI_Init();
    s32 SetFifoMessageHandler(s32, M2C_UNK *);
    s32 IsFifoMessageReady(s32, s32);
    void Mb_InitBootState(void);
    void Mb_SetBootMode(s32);
    M2C_UNK Mb_SendBootParams();
    M2C_UNK Mb_StartTask(M2C_UNK *);
    extern MbBootState gMbBootState;
    extern M2C_UNK gMbTask;
    extern M2C_UNK Mb_BootHandshakeHandler;
    extern M2C_UNK Mb_BootCompleteHandler;
    extern M2C_UNK Mb_RemoteReadyHandler;
    if (gMbBootState.initialised != 0) {
        return;
    }
    gMbBootState.initialised = 1;
    Mb_InitBootState();
    gMbBootState.complete = 0;
    PXI_Init();
    do {

    } while (IsFifoMessageReady(0xD, 1) == 0);
    SetFifoMessageHandler(0xD, &Mb_BootHandshakeHandler);
    Mb_SendBootParams();
    SetFifoMessageHandler(0xD, NULL);
    SetFifoMessageHandler(0xD, &Mb_BootCompleteHandler);
    gMbBootState.onComplete = 0;
    Mb_StartTask(&gMbTask);
    SetFifoMessageHandler(0x11, &Mb_RemoteReadyHandler);
    Mb_SetBootMode(0);
}

