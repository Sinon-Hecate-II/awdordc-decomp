/* Split from main_02017158.c; original range 0x02017DAC–0x020180C8. */
#include "common.h"
#include "wfc.h"
/* Multiboot (DS Download Play) library state. */
typedef struct MbState {
    u16 field00;  /* +0x00 */
    u32 stackTop; /* +0x04 top of the task stack area */
    void *ctx;    /* +0x08 multiboot context */
    u8 *work;     /* +0x0c multiboot work area */
} MbState;
/* Front of the multiboot context: session sizes, the task entry and its callback. */
typedef struct MbContext {
    u8 pad00[0x32];
    u16 reason;   /* +0x32 start reason written by the caller */
    u16 field34;  /* +0x34 */
    u16 field36;  /* +0x36 */
    u8 pad38[0x500 - 0x38];
    u16 bufSize;  /* +0x500 parent buffer size */
    u16 field502; /* +0x502 */
    u8 pad504[0x508 - 0x504];
    s32 handler;   /* +0x508 task entry function */
    u8 pad50c[0x518 - 0x50C];
    u16 field518;  /* +0x518 */
    u16 field51A;  /* +0x51A */
    s32 callback;  /* +0x51C message callback */
    u8 pad520[0x524 - 0x520];
    u16 field524;  /* +0x524 */
} MbContext;
extern MbState gMbState;
extern M2C_UNK gMbParam;
extern M2C_UNK gMbMatchProfile;
typedef struct DispatchBlock171 { u32 words[32]; } DispatchBlock171;
typedef struct DispatchRecord171 { u8 pad[0xca]; u8 id[6]; u8 padD0[0x26]; u16 value; DispatchBlock171 block; u8 end[8]; } DispatchRecord171;

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* Handles a multiboot match command completion event: dispatches on the command
 * in the event's first word (connect, match-data receive, link send, group
 * exchange, close, ...), announces this console's match profile, stores the
 * match records received from peers in the context's record slots and drives
 * the group data exchange.  The event carries its result at +2, its
 * sub-command at +8 and the received match record at +0x36/+0x38. */
void Mb_HandleMatchCommand(void *packet);
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* This console's download-play game group id, as an index below MB_GROUP_ID_COUNT:
 * the sum of the six MAC address bytes and the shared frame counter, times seven,
 * reduced modulo MB_GROUP_ID_COUNT.  Callers add MB_GROUP_ID_FIRST. */
u32 GetGameGroupIdIndex(void);

#pragma opt_common_subs off
s32 MultiBoot_StartParent(u32 arg0, u8 *arg1, s32 arg2, u32 arg3, u32 arg4);
#pragma opt_common_subs reset
/* Check the packet size limits and the parent work area required for all children. */
s32 IsMultiBootParamValid(u32 parentPayloadSize, u32 childPayloadSize, s32 maxChildren);

/* Set the multiboot parent's transfer parameters before it starts: the block
 * size `blockSize` and the maximum number of children `children` must fit the
 * parent's work area (IsMultiBootParamValid checks the 8-block layout), and the
 * session context then remembers them for the transfer.  Fails once the
 * transfer has begun. */
s32 MultiBoot_SetParentParams(u32 blockSize, u32 children);

#pragma push
#pragma peephole off
s32 func_02017cd8(void);
#pragma pop
/* Resets the multiboot (DS Download Play) parent state: lays out its work buffers, sizes and
 * callbacks, clears the child slots, then runs the multiboot task until it finishes. */
s32 MultiBoot_Init(s32 reason) {
    s32 OS_DisableInterrupts(void);
    s32 OS_RestoreInterrupts(s32);
    void FillU16(s32, void *, s32);
    void Mb_SetMatchEventCallback(s32);
    void Mb_InitRecordReassembly(s32);
    void Mb_SetRecordBuffer(void *);
    void DownloadResetSender(void);
    s32 func_02017cd8(void);
    s32 IsFifoMessageReady(s32, s32);
    void func_020140c4(void);
    void Mb_HandleWfcEvent(void);
    void MI_CpuFill8(void *, s32, s32);

    s32 state;
    s32 i;
    s32 res;
    u8 *base;

    state = OS_DisableInterrupts();

    ((MbContext *)gMbState.ctx)->reason = reason;

    base = gMbState.work;
    gMbState.stackTop = ((u32)base + 0x1F + 0x7D00) & ~0x1FU;

    {
        s32 r6 = M2C_FIELD(base + 0x1000, s32 *, 0x4E4);
        FillU16(0, base + 0x1340, 0x69C0);
        Mb_SetMatchEventCallback(r6);
    }

    M2C_FIELD(gMbState.work + 0x1000, s32 *, 0x318) =
        ((MbContext *)gMbState.ctx)->bufSize - 6;

    Mb_InitRecordReassembly(((MbContext *)gMbState.ctx)->field502);

    Mb_SetRecordBuffer(gMbState.work + 0x1538);

    i = 0;
    do {
        M2C_FIELD(gMbState.work + i * 4 + 0x1000, s32 *, 0x4E8) = 0;
        M2C_FIELD(gMbState.work + i + 0x1000, s8 *, 0x526) = -1;
        i++;
    } while (i < 15);

    M2C_FIELD(gMbState.work + 0x1000, u8 *, 0x524) = 0;

    FillU16(0, gMbState.work + 0x1788, 0x5D40);

    MI_CpuFill8(gMbState.work + 0x1754, 0, 0x1E);

    ((MbContext *)gMbState.ctx)->field524 = 1;

    ((MbContext *)gMbState.ctx)->callback = (s32 *)func_020140c4;
    ((MbContext *)gMbState.ctx)->handler = (s32 *)Mb_HandleWfcEvent;

    ((MbContext *)gMbState.ctx)->field34 = ((MbContext *)gMbState.ctx)->bufSize;

    ((MbContext *)gMbState.ctx)->field518 =
        (((MbContext *)gMbState.ctx)->field34 + 0x23) & ~0x1FU;

    ((MbContext *)gMbState.ctx)->field36 = ((MbContext *)gMbState.ctx)->field502;

    ((MbContext *)gMbState.ctx)->field51A =
        (((( ((MbContext *)gMbState.ctx)->field36 + 0xE) * 15) + 0x29) & ~0x1FU) << 1;

    DownloadResetSender();
    res = func_02017cd8();
    OS_RestoreInterrupts(state);

    M2C_FIELD(gMbState.work + 0x7000, u32 *, 0x4C8) = IsFifoMessageReady(0xF, 0x1);

    (void)i;
    return res;
}

/* Start the multiboot (DS Download Play) library: mark it started so the link can
 * be closed later, then reset the parent state with `reason` and return its result. */
s32 MultiBoot_Start(s32 reason) {
    M2C_FIELD(gMbState.work, s32 *, MB_WORK_STARTED) = 1;
    return MultiBoot_Init(reason);
}

/* Close the download-play link: post the stop command (WFC command 1) to the
 * multiboot worker task's entry function and report its result; WFC_CMD_OK
 * means the command was queued, so it becomes 0 = success. */
s32 Mb_SendStopCommand(void) {
    s32 WFC_SendCommand1(s32);
    M2C_UNK Mb_ReportPacketResult(M2C_UNK, s32);
    s32 result;

    result = WFC_SendCommand1(((MbContext *)gMbState.ctx)->handler);
    Mb_ReportPacketResult(1, result);
    if (result == WFC_CMD_OK) {
        result = 0;
    }
    return result;
}

/* Task-exit callback that posts the multiboot stop command; its result is ignored. */
void Mb_StopCommandCallback(void) {
    Mb_SendStopCommand();
}

/* Close the multiboot link: cancel it when it never started, otherwise mark it
 * closing and send the stop command - on the worker task when one is running,
 * directly otherwise. Returns the stop command's result (0 = success, 1 = the
 * link was already closing or never started). */
s32 Mb_CloseLink(void) {
    s32 state;
    u32 result = 1;

    state = OS_DisableInterrupts();
    if (!M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u8 *, MB_LINK_STARTED))
        Mb_CancelLink(0);
    else if (!M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, MB_LINK_CLOSING)) {
        M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), s32 *, MB_LINK_ALIVE) = 0;
        M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, MB_LINK_CLOSING) = result;
        result = Mb_IsTaskCreated();
        if (result) {
            Mb_QueueTaskExit(Mb_StopCommandCallback);
            result = 0;
        } else result = Mb_SendStopCommand();
    }
    OS_RestoreInterrupts(state);
    return result;
}
#pragma pop
/* Close the download-play multiboot link for the link code: interrupts off, halt
 * unless the multiboot library was started, close the link, restore interrupts. */
void MultiBoot_CloseLink(void) {
    s32 OS_DisableInterrupts(void);
    s32 OS_RestoreInterrupts(s32);
    M2C_UNK SystemHalt();
    s32 Mb_CloseLink(void);
    s32 state = OS_DisableInterrupts();

    if (!M2C_FIELD(M2C_FIELD(&gMbState, void **, 12), s32 *, MB_WORK_STARTED)) SystemHalt();
    Mb_CloseLink();
    OS_RestoreInterrupts(state);
}

