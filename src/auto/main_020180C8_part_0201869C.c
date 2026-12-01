/* Split from main_020180C8.c; original range 0x0201869C–0x02018C84. */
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
void Mb_StartWorkerTask(M2C_UNK task, s32 workSize) {
    extern s32 gMbWorkerTask;
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void MbWorker_ClearJob(M2C_UNK);
    void TaskCreate(M2C_UNK, void (*)(void *), M2C_UNK, M2C_UNK, s32, s32);
    void TaskWake(M2C_UNK);
    void MbWorkerTask_Main(void *);
    s32 saved;
    saved = OS_DisableInterrupts();
    if (gMbWorkerTask == 0) {
        gMbWorkerTask = task;
        MbWorker_ClearJob(task + MB_TASK_JOB_BLOCK);
        M2C_FIELD(task, s32 *, MB_TASK_JOB) = 0;
        TaskCreate(task, MbWorkerTask_Main, task, task + 0xE4 + ((workSize - 0xE4) & ~3), (workSize - 0xE4) & ~3, 0);
        TaskWake(task);
    }
    OS_RestoreInterrupts(saved);
}

/* Whether the multiboot worker thread has been created: Mb_StartWorkerTask has
 * run and the worker has not been stopped again. */
s32 Mb_IsTaskCreated(void) {
    extern s32 gMbWorkerTask;
    if (gMbWorkerTask != 0) {
        return 1;
    }
    return 0;
}

/* Clear a link worker's own job record: the 0x20 bytes from MB_TASK_JOB_BLOCK
 * up to where the worker's stack begins (task + 0xE4). */
void MbWorker_ClearJob(M2C_UNK jobBlock) {
    M2C_UNK MI_CpuFill8(M2C_UNK, M2C_UNK, M2C_UNK);
    MI_CpuFill8(jobBlock, 0, 0x20);
}

/* Whether the multiboot worker request `request` is already on the worker's
 * queue: its queued flag is bit 0 of the status word at +0x04, which Mb_QueueTask
 * sets and the worker clears when it picks the request up. */
s32 Mb_IsTaskQueued(void *request) {
    if (((u32) (M2C_FIELD(request, s32 *, 4) << 0x1F) >> 0x1F) != 0) {
        return 1;
    }
    return 0;
}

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
void Mb_QueueTask(M2C_UNK requestNode, s32 run, M2C_UNK finish, s32 requestedPriority) {
    extern s32 gMbWorkerTask;
    s32 Mb_IsTaskCreated(void);
    s32 GetThreadPriority(void *);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    void TaskWake(M2C_UNK);
    void *worker;
    s32 saved;
    MbWorkerRequest *request;
    MbWorkerRequest *prev, *next;
    u32 priority;

    worker = (void *)gMbWorkerTask;
    request = (MbWorkerRequest *)requestNode;
    priority = requestedPriority;
    if (!Mb_IsTaskCreated() || request->queued) {
        return;
    }
    if (priority > MB_TASK_PRIORITY_MIN) {
        u32 current = GetThreadPriority(worker);
        if (priority == MB_TASK_PRIORITY_HIGHER) {
            priority = current != 0 ? current - 1 : 0;
        } else if (priority == MB_TASK_PRIORITY_LOWER) {
            priority = current < MB_TASK_PRIORITY_MIN ? current + 1 : MB_TASK_PRIORITY_MIN;
        } else if (priority == MB_TASK_PRIORITY_SAME) {
            priority = current;
        } else {
            priority = MB_TASK_PRIORITY_MIN;
        }
    }

    saved = OS_DisableInterrupts();
    request->queued = 1;
    request->priority = priority;
    request->run = (void (*)(void *))run;
    request->finish = (void (*)(void *))finish;
    if (M2C_FIELD(worker, MbWorkerRequest *volatile *, MB_TASK_JOB) == NULL) {
        if (request == (MbWorkerRequest *)((u8 *)worker + MB_TASK_JOB_BLOCK)) {
            gMbWorkerTask = 0;
        }
        M2C_FIELD(worker, MbWorkerRequest **, MB_TASK_JOB) = request;
        TaskWake((M2C_UNK)worker);
    } else {
        prev = M2C_FIELD(worker, MbWorkerRequest *volatile *, MB_TASK_JOB);
        if (request == (MbWorkerRequest *)((u8 *)worker + MB_TASK_JOB_BLOCK)) {
            while (prev->next != NULL) {
                prev = prev->next;
            }
            prev->next = request;
            gMbWorkerTask = 0;
        } else if (priority < prev->priority) {
            M2C_FIELD(worker, MbWorkerRequest **, MB_TASK_JOB) = request;
            request->next = prev;
        } else {
            goto checkNext;
        advance:
            prev = next;
        checkNext:
            next = prev->next;
            if (next != NULL && priority >= next->priority) {
                goto advance;
            }
            request->next = next;
            prev->next = request;
        }
    }
    OS_RestoreInterrupts(saved);
}

/* Queue the multiboot worker's own exit job, with `finish` as its completion
 * callback, under an interrupt lock; nothing happens when no worker is running. */
void Mb_QueueTaskExit(void (*finish)(void)) {
    extern M2C_UNK gMbWorkerTask;
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    s32 Mb_IsTaskCreated(void);
    void Mb_QueueTask(M2C_UNK, s32, M2C_UNK, s32);
    s32 saved;

    saved = OS_DisableInterrupts();
    if (Mb_IsTaskCreated() != 0) {
        Mb_QueueTask((M2C_UNK)((u8 *)gMbWorkerTask + MB_TASK_JOB_BLOCK), 0, (M2C_UNK)finish, 0);
    }
    OS_RestoreInterrupts(saved);
}

/* Size the multiboot info-record reassembly from the parent's `packetSize`: a
 * command-7 packet carries a 2-byte header, so each fragment holds packetSize - 2
 * payload bytes and a full MB_RECORD_SIZE record needs that many fragments. */
void Mb_InitRecordReassembly(s32 packetSize) {
    extern M2C_UNK gMbRecordRx;
    s32 _s32_div_f(s32, s32);
    MB_RECORD_RX->fragmentSize = packetSize - 2;
    MB_RECORD_RX->fragmentCount = _s32_div_f(MB_RECORD_SIZE, packetSize - 2);
    MB_RECORD_RX->recordSize = MB_RECORD_SIZE;
}

/* Point the multiboot info-record reassembly at `buffer` and clear its player
 * slots and received-fragment masks. */
void Mb_SetRecordBuffer(u8 *buffer) {
    extern M2C_UNK gMbRecordRx;
    MB_RECORD_RX->buffer = buffer;
    MI_CpuFill8(buffer, 0, MB_RECORD_BUFFER_SIZE);
}

/* Clear a player's 30-byte reassembled multiboot record and its received-fragment mask. */
void MultiBoot_ClearRecordSlot(s32 playerId) {
    extern M2C_UNK gMbRecordRx;
    void *recordBuffer;
    s32 playerIndex;
    
    recordBuffer = M2C_FIELD(&gMbRecordRx, void **, 4);
    if (recordBuffer == NULL) {
        return;
    }
    playerIndex = playerId - 1;
    MI_CpuFill8((void *)((u8 *)recordBuffer + playerIndex * MB_RECORD_SLOT), 0, MB_RECORD_SIZE);
    recordBuffer = M2C_FIELD(&gMbRecordRx, void **, 4);
    M2C_FIELD((u8 *)recordBuffer + playerIndex * 4, u32 *, MB_RECORD_MASK) = 0;
}

/* Copy a multiboot command into a work buffer in its wire form: the one-byte
 * opcode followed, for opcode 4, by its two 16-bit fields little-endian.  Opcode
 * 0 and any unknown opcode are refused; otherwise the end of what was written is
 * returned. */
void *SerializeCommand(void *command, void *out) {
    u8 *p = out;
    *p++ = M2C_FIELD(command, u8 *, 0);
    switch (M2C_FIELD(command, u8 *, 0)) {
    case 4:
        p[0] = M2C_FIELD(command, u16 *, 2);
        p[1] = (M2C_FIELD(command, u16 *, 2) & 0xff00) >> 8;
        p[2] = M2C_FIELD(command, u16 *, 4);
        p[3] = (M2C_FIELD(command, u16 *, 4) & 0xff00) >> 8;
        p += 4;
        break;
    default:
    case 0:
        return 0;
    case 1:
    case 2:
    case 3:
    case 5:
    case 6:
        break;
    }
    return p;
}

/* Decode one received multiboot command packet into `header`. A type-7 packet
 * carries a numbered fragment of `player`'s MB_RECORD_SIZE-byte info record:
 * accumulate it and return the finished record (0 while fragments are still
 * missing). Types 8/9 copy the packet's embedded 16-bit value into the header
 * and return a pointer to the packet payload. */
void *MultiBoot_DecodePacket(u8 *packet, u8 *header, s32 player) {
    extern M2C_UNK gMbRecordRx;
    s32 MultiBoot_RecordComplete(s32);
    s32 MultiBoot_StoreRecordFragment(u8 *, s32);
    void MI_CpuCopy8(M2C_UNK, M2C_UNK, s32);

    s32 p = player;
    u8 type = packet[0];

    header[0] = type;
    switch (type) {
    case 7:
        if (MultiBoot_RecordComplete(p) != 0) {
            return (void *)(MB_RECORD_RX->buffer + (p - 1) * MB_RECORD_SLOT);
        }
        {
            u8 fragment = packet[1];
            header[2] = fragment;
            if (fragment > MB_RECORD_RX->fragmentCount) {
                return (void *)0;
            }
            MI_CpuCopy8((M2C_UNK)(packet + 2), (M2C_UNK)(header + 3), MB_RECORD_RX->fragmentSize);
            p = MultiBoot_StoreRecordFragment(header, p);
        }
        break;
    case 8:
        p = (s32)(packet + 3);
        *(u16 *)(header + 2) = packet[1];
        *(u16 *)(header + 2) = (u16)(*(u16 *)(header + 2) | ((packet[2] << 8) & 0xFF00));
        break;
    case 9:
        p = (s32)(packet + 3);
        *(u16 *)(header + 2) = packet[1];
        *(u16 *)(header + 2) = (u16)(*(u16 *)(header + 2) | ((packet[2] << 8) & 0xFF00));
        MI_CpuCopy8((M2C_UNK)p, (M2C_UNK)(header + 4), MB_RECORD_RX->fragmentSize);
        p = p + MB_RECORD_RX->fragmentSize;
        break;
    default:
        return (void *)0;
    }
    return (void *)p;
}

/* Store fragment `header[2]` of `player`'s multiboot info record (its payload
 * follows the header) into that player's slot and mark the fragment received.
 * Returns the finished record once every fragment has arrived, otherwise 0. */
s32 MultiBoot_StoreRecordFragment(u8 *header, s32 player) {
    extern M2C_UNK gMbRecordRx;
    void MI_CpuCopy8(M2C_UNK, M2C_UNK, s32);
    s32 MultiBoot_RecordComplete(s32);

    if (MB_RECORD_RX->buffer == 0) return 0;
    {
        u8 fragment = header[2];
        s32 index;
        if (fragment > MB_RECORD_RX->fragmentCount) return 0;
        index = player - 1;
        MI_CpuCopy8((M2C_UNK)(header + 3), (M2C_UNK)(MB_RECORD_RX->buffer + index * MB_RECORD_SLOT + fragment * MB_RECORD_RX->fragmentSize), MB_RECORD_RX->fragmentSize);
        *(u32 *)(MB_RECORD_RX->buffer + MB_RECORD_MASK + index * 4) |= (1U << fragment);
        if (!MultiBoot_RecordComplete(player)) return 0;
        return (s32)(MB_RECORD_RX->buffer + index * MB_RECORD_SLOT);
    }
}

/* Whether `player`'s multiboot info record has received every fragment: its
 * per-player bitmask has all `fragmentCount` low bits set.  A record with no
 * fragments to collect is complete. */
s32 MultiBoot_RecordComplete(s32 player) {
    extern M2C_UNK gMbRecordRx;
    u16 fragment;
    u32 received;
    s32 fragmentCount;

    fragment = 0;
    fragmentCount = MB_RECORD_RX->fragmentCount;
    if (fragmentCount > 0) {
        received = M2C_FIELD(MB_RECORD_RX->buffer + (player - 1) * 4, u32 *, MB_RECORD_MASK);
        do {
            if (!(received & (1u << fragment))) return 0;
            fragment++;
        } while (fragmentCount > fragment);
    }
    return 1;
}

/* Initialise the DS Download Play boot state: clear the ARM7 boot sync word and
 * remember the OS lock id that guards cartridge-bus access during boot. */
void Mb_InitBootState(void) {
    M2C_UNK CpuSet(s32 *, M2C_UNK *, s32);
    s16 OS_GetLockID(void);
    extern M2C_UNK gMbBootConfig;
    extern M2C_UNK gMbBootSync;
    s32 zero;

    zero = 0;
    /* 32-bit fill of one word with zero (bits 26 and 24 of the CpuSet control). */
    CpuSet(&zero, &gMbBootSync, 0x05000001);
    M2C_FIELD(&gMbBootConfig, s16 *, 6) = OS_GetLockID();
}

/* Returns 1 when the cartridge in the slot still holds the header recorded at
 * boot (Mb_CheckCartridgeHeader) and no game-code comparison was requested
 * (Mb_IsGameCodeCompared), 0 otherwise. */
s32 Mb_IsCartridgeUnchanged(void) {
    u32 Mb_IsGameCodeCompared(void);
    s32 Mb_CheckCartridgeHeader();
    if ((Mb_CheckCartridgeHeader() != 0) && (Mb_IsGameCodeCompared() == 0)) {
        return 1;
    }
    return 0;
}

/* True when the boot state asks for the cartridge's game code to be compared
 * against the header recorded at boot. */
u32 Mb_IsGameCodeCompared(void);

#pragma opt_strength_reduction off
s32 Mb_CheckCartridgeHeader(void);
#pragma opt_strength_reduction reset
/* Save EXMEMCNT's main-RAM arbitration bits and VRAM priority in `saved`, then
   switch them to the values a multiboot cartridge-header read needs: RAM bits 2-3
   set and the VRAM priority bit cleared. */
void Mb_SaveCartridgeBusConfig(void *saved);

#pragma opt_propagation off
/* Put back the EXMEMCNT main-RAM arbitration bits and VRAM priority that
   Mb_SaveCartridgeBusConfig saved in `saved`. */
void Mb_RestoreCartridgeBusConfig(void *saved);
#pragma opt_propagation reset
/* Take the cartridge-access lock `lockId` if it is free: if the shared OS lock
 * word at 0x027FFFE8 is already owned, leave it alone and only record that.
 * Otherwise keep trying to take it (restoring interrupts while waiting), and
 * save the caller's interrupt mask in `state` for Mb_UnlockCartridgeAccess. */
void Mb_LockCartridgeAccess(M2C_UNK lockId, void *stateBuf);

/* Releases the cartridge-access lock `lockId` taken by Mb_LockCartridgeAccess
 * (unless that call found it already owned) and restores the caller's interrupts. */
void Mb_UnlockCartridgeAccess(M2C_UNK lockId, void *stateBuf);

/* Posts the multiboot control message `command` on the boot-handshake FIFO
 * channel, waiting until the FIFO accepts it. */
void Mb_SendControlMessage(M2C_UNK command);

/* Sets the multiboot boot mode: record it in the boot config and, while the
 * cartridge state is not the saved one, switch the boot-mode access bits. */
void Mb_SetBootMode(s32 mode);

/* Bring up DS Download Play once: initialise the boot state and the ARM7 link,
 * wait for the ARM7's channel 13 to come up, install the boot handshake
 * handler, send the boot parameters, then swap in the boot-complete handler,
 * start the multiboot task and register the channel-17 ready handler. */
void Mb_BootInit(void);

