/* Split from main_02017158.c; original range 0x020179EC–0x02017BD0. */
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
s32 MultiBoot_StartParent(u32 arg0, u8 *arg1, s32 arg2, u32 arg3, u32 arg4) {
    void CpuFill(s32, void *, s32);
    void FillU16(s32, void *, s32);
    void MI_CpuCopy8(void *, void *, s32);
    u16 WM_GetNextTgid(void);
    s32 OS_DisableInterrupts(void);
    u32 GetGameGroupIdIndex(void);
    u32 a, b, id;
    u16 *d, *p, *s, *e;
    void *g;
    u16 v;
    s32 t, i, j;
    s32 n;

    if (M2C_FIELD(&gMbState, void **, 0xc) != NULL &&
        M2C_FIELD(M2C_FIELD(&gMbState, void **, 0xc), u16 *, 0x1316) != 0)
        return 2;
    a = (arg0 + 0x1f) & ~0x1f;
    b = (a + 0x1e1f) & ~0x1f;
    id = arg3;
    if (arg3 == 0x10000)
        id = WM_GetNextTgid();
    t = OS_DisableInterrupts();
    M2C_FIELD(&gMbParam, u16 *, 6) = 0xffff;
    M2C_FIELD(&gMbParam, u16 *, 0) = 5;
    M2C_FIELD(&gMbParam, u16 *, 2) = 0x28;
    M2C_FIELD(&gMbParam, u16 *, 4) = 0x28;
    M2C_FIELD(&gMbParam, s32 *, 0xc) = 1;
    M2C_FIELD(&gMbState, u16 *, 0) = arg4;
    M2C_FIELD(&gMbState, u32 *, 8) = a;
    M2C_FIELD(&gMbState, u32 *, 0xc) = b;
    CpuFill(0, (void *)a, 0x1e00);
    FillU16(0, (void *)b, 0x1340);
    i = 0;
    d = (u16 *)(a + 0x530);
    if ((n = arg1[1]) > i) {
        do {
            *d++ = M2C_FIELD(arg1 + 2, u16 *, i * 2);
            i++;
        } while ((n = arg1[1]) > i);
    }
    e = (u16 *)(a + 0x538);
    g = &gMbParam;
    i = 0;
    do {
        v = *M2C_FIELD(g, u16 **, 8);
        if (v == 0)
            break;
        i++;
        M2C_FIELD(g, u16 **, 8)++;
        *e++ = v;
    } while (i < 16);
    MI_CpuCopy8(arg1, (void *)(b + 0x1300), 0x16);
    if (arg1[1] < 10)
        M2C_FIELD((u8 *)b + 0x1302, u16 *, arg1[1] * 2) = 0;
    s = (u16 *)(a + 0x500);
    s[0] = 0x100;
    s[1] = 8;
    s[0xc] = 0;
    s[0xd] = 0;
    s[0x16] = 1;
    M2C_FIELD(a, u32 *, 0x504) = b + 0x400;
    M2C_FIELD(a, u16 *, 0xe) = 0;
    M2C_FIELD(a, u16 *, 0x12) = 0;
    M2C_FIELD(a, u16 *, 0x16) = 1;
    M2C_FIELD(a, u16 *, 0x14) = 0;
    M2C_FIELD(a, s32 *, 8) = arg2;
    M2C_FIELD(a, u16 *, 0xc) = id;
    M2C_FIELD(a, u16 *, 0x18) = GetGameGroupIdIndex() + 0xc8;
    M2C_FIELD(a, u16 *, 0x10) = 0xf;
    M2C_FIELD(a, u8 *, 0x50c) = 0;
    M2C_FIELD(a, u8 *, 0x50d) = 0;
    M2C_FIELD(b, u16 *, 0x1316) = 1;
    M2C_FIELD(b, s32 *, 0x131c) = 0;
    OS_RestoreInterrupts(t);
    return 0;
}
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
s32 MultiBoot_Init(s32 reason);

/* Start the multiboot (DS Download Play) library: mark it started so the link can
 * be closed later, then reset the parent state with `reason` and return its result. */
s32 MultiBoot_Start(s32 reason);

/* Close the download-play link: post the stop command (WFC command 1) to the
 * multiboot worker task's entry function and report its result; WFC_CMD_OK
 * means the command was queued, so it becomes 0 = success. */
s32 Mb_SendStopCommand(void);

/* Task-exit callback that posts the multiboot stop command; its result is ignored. */
void Mb_StopCommandCallback(void);

/* Close the multiboot link: cancel it when it never started, otherwise mark it
 * closing and send the stop command - on the worker task when one is running,
 * directly otherwise. Returns the stop command's result (0 = success, 1 = the
 * link was already closing or never started). */
s32 Mb_CloseLink(void);
#pragma pop
/* Close the download-play multiboot link for the link code: interrupts off, halt
 * unless the multiboot library was started, close the link, restore interrupts. */
void MultiBoot_CloseLink(void);

