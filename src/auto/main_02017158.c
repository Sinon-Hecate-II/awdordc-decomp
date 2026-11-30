/* 12 functions from 0x02017158 to 0x020180C8 (main), found by ds-decomp. */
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
void Mb_HandleMatchCommand(void *packet) {
    void HandleMbChannelEvent(void *);
    s32 Mb_CloseLink(void);
    s32 WFC_SubmitConnectRequest(void *, u16, u16, u16, u16);
    s32 Mb_SendMatchProfile(void *, void *);
    s32 WFC_SendConnectionData(void *, s32, s32, s32, s32);
    s32 WFC_EndLink(void *);
    s32 Mb_SubmitLinkDataTask(void *, s32, u16, void *, u16, u16, u16, s32, s32, s32, s32);
    s32 Mb_ReportPacketResult(s32, s32);
    s32 WFC_SetChannelHandler(s32, void *, s32);
    s32 Mb_SelectNextPlayer(void *);
    s32 Mb_LinkExchangeReady(void);
    void Mb_CancelLink(void *);
    void DC_InvalidateRange(void *, s32);
    void DmaCopy16(u16, void *, void *, s32);
    void CopyU16(void *, void *, s32);
    void *event;
    u8 *ctx;
    u8 *matchRecords;
    event=packet;
    ctx=M2C_FIELD(&gMbState, u8 **, MB_STATE_CTX);
    switch ((s32)M2C_FIELD(event, u16 *, 0)) {
    case 0:
        if (M2C_FIELD(event,u16 *,2)) { M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event); return; }
        M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(21,event);
        Mb_ReportPacketResult(29,WFC_SubmitConnectRequest(Mb_HandleMatchCommand,M2C_FIELD(&gMbParam,u16 *,6),M2C_FIELD(&gMbParam,u16 *,2),M2C_FIELD(&gMbParam,u16 *,0),M2C_FIELD(&gMbParam,u16 *,4)));
        return;
    case 29:
        if (M2C_FIELD(event,u16 *,2)) { M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event); return; }
        M2C_FIELD(&gMbState,void **,0x20)=ctx+MB_CTX_RECV_BUFFER;
        if (!M2C_FIELD(&gMbState,u16 *,0x24)) M2C_FIELD(&gMbState,u16 *,0x24)=1;
        if (!M2C_FIELD(&gMbState,u16 *,0x26)) M2C_FIELD(&gMbState,u16 *,0x26)=200;
        M2C_FIELD(&gMbState,u8 *,0x28)=255;
        M2C_FIELD(&gMbState,u8 *,0x29)=255;
        M2C_FIELD(&gMbState,u8 *,0x2a)=255;
        M2C_FIELD(&gMbState,u8 *,0x2b)=255;
        M2C_FIELD(&gMbState,u8 *,0x2c)=255;
        M2C_FIELD(&gMbState,u8 *,0x2d)=255;
        M2C_FIELD(ctx,s32 *,MB_LINK_ALIVE)=1;
        M2C_FIELD(ctx,s32 *,MB_LINK_ROTATE_PLAYERS)=1;
        Mb_ReportPacketResult(10,Mb_SendMatchProfile(Mb_HandleMatchCommand,&gMbMatchProfile)); return;
    case 10:
        if (M2C_FIELD(event,u16 *,2)) { M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event); return; }
        switch((s32)M2C_FIELD(event,u16 *,8)) {
        case 3: return;
        case 5: {
            s32 matchRecordsIndex;
            matchRecords=ctx+MB_MATCH_RECORDS;
            for(matchRecordsIndex=0;matchRecordsIndex<M2C_FIELD(ctx,u16 *,MB_MATCH_RECORD_COUNT);matchRecordsIndex++){
                s32 same5,same4,same3,same2,same01;
                same5=0; same01=same5; same4=same5; same3=same5; same2=same5;
                if(M2C_FIELD(event,u8 *,10)==M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u8 *,MB_MATCH_RECORD_ID+0) && M2C_FIELD(event,u8 *,11)==M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u8 *,MB_MATCH_RECORD_ID+1))same01=1;
                if(same01 && M2C_FIELD(event,u8 *,12)==M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u8 *,MB_MATCH_RECORD_ID+2))same2=1;
                if(same2 && M2C_FIELD(event,u8 *,13)==M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u8 *,MB_MATCH_RECORD_ID+3))same3=1;
                if(same3 && M2C_FIELD(event,u8 *,14)==M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u8 *,MB_MATCH_RECORD_ID+4))same4=1;
                if(same4 && M2C_FIELD(event,u8 *,15)==M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u8 *,MB_MATCH_RECORD_ID+5))same5=1;
                if(same5) {
                    M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,u16 *,MB_MATCH_RECORD_VALUE)=M2C_FIELD(event,u16 *,0x36);
                    M2C_FIELD(matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE,DispatchBlock171 *,MB_MATCH_RECORD_BLOCK)=M2C_FIELD(event,DispatchBlock171 *,0x38);
                    DC_InvalidateRange(ctx+MB_MATCH_RECORDS+matchRecordsIndex*MB_MATCH_RECORD_SIZE,0xc0);
                    DmaCopy16(M2C_FIELD(&gMbState,u16 *,0),ctx+MB_CTX_RECV_BUFFER,ctx+MB_MATCH_RECORDS+matchRecordsIndex*MB_MATCH_RECORD_SIZE,0xc0);
                    M2C_FIELD(ctx,s32 *,MB_MATCH_RECORD_INDEX)=matchRecordsIndex;
                    goto found;
                }
            }
            if(matchRecordsIndex<MB_MATCH_RECORD_SLOTS) {
                M2C_FIELD(ctx,u16 *,MB_MATCH_RECORD_COUNT)=matchRecordsIndex+1;
                CopyU16(event,matchRecords+matchRecordsIndex*MB_MATCH_RECORD_SIZE+0xc0,0xb8);
                DC_InvalidateRange(ctx+MB_MATCH_RECORDS+matchRecordsIndex*MB_MATCH_RECORD_SIZE,0xc0);
                DmaCopy16(M2C_FIELD(&gMbState,u16 *,0),ctx+MB_CTX_RECV_BUFFER,ctx+MB_MATCH_RECORDS+matchRecordsIndex*MB_MATCH_RECORD_SIZE,0xc0);
                M2C_FIELD(ctx,s32 *,MB_MATCH_RECORD_INDEX)=matchRecordsIndex;
            }
found:
            M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(4,event);
            if(!M2C_FIELD(ctx,s32 *,MB_LINK_ALIVE))return;
            if(M2C_FIELD(ctx,s32 *,MB_LINK_ROTATE_PLAYERS) && !Mb_SelectNextPlayer(&gMbMatchProfile))Mb_CloseLink();
            Mb_ReportPacketResult(10,Mb_SendMatchProfile(Mb_HandleMatchCommand,&gMbMatchProfile)); return;
        }
        case 4:
            M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(5,event);
            if(!M2C_FIELD(ctx,s32 *,MB_LINK_ALIVE))return;
            if(M2C_FIELD(ctx,s32 *,MB_LINK_ROTATE_PLAYERS) && !Mb_SelectNextPlayer(&gMbMatchProfile))Mb_CloseLink();
            Mb_ReportPacketResult(10,Mb_SendMatchProfile(Mb_HandleMatchCommand,&gMbMatchProfile)); return;
        default: M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event);return;
        }
    case 11:
        if (M2C_FIELD(event,u16 *,2)) { M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event); return; }
        {s32 channel = M2C_FIELD(ctx,s32 *,MB_CTX_CHANNEL);
        Mb_ReportPacketResult(12,WFC_SendConnectionData(Mb_HandleMatchCommand,channel,0,1,0)); return;}
    case 12:
        if (M2C_FIELD(event,u16 *,2)) { M2C_FIELD(ctx,u16 *,MB_MATCH_RECORD_COUNT)=0; M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(11,event); return; }
        switch((s32)M2C_FIELD(event,u16 *,8)){
        case 6: M2C_FIELD(ctx,u16 *,MB_LINK_PLAYERS)=0;M2C_FIELD(ctx,u16 *,MB_LINK_EXCHANGE)=1;return;
        case 7:
            M2C_FIELD(ctx,u16 *,MB_MATCH_RECV_VALUE)=M2C_FIELD(event,u16 *,10);
            M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(6,event);
            M2C_FIELD(ctx,u16 *,MB_LINK_PLAYERS)=1;
            if(WFC_SetChannelHandler(1,HandleMbChannelEvent,0))return;
            {u32 flag;
            switch (M2C_FIELD(ctx,u16 *,MB_CTX_FLAG)) {default: flag=0; break; case 0: flag=1; break;}
            Mb_ReportPacketResult(14,Mb_SubmitLinkDataTask(Mb_HandleMatchCommand,M2C_FIELD(ctx,s32 *,MB_CTX_DATA),M2C_FIELD(ctx,u16 *,MB_CTX_DATA_SIZE),ctx+MB_CTX_EXTRA_BUFFER,M2C_FIELD(ctx,u16 *,MB_CTX_EXTRA_SIZE),(u16)flag,0,0,0,1,1));}return;
        case 9: M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(10,event); M2C_FIELD(ctx,u16 *,MB_LINK_PLAYERS)=0;M2C_FIELD(ctx,u16 *,MB_LINK_EXCHANGE)=0;return;
        case 26:return;
        default:M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event);return;
        }
    case 14:
        switch((s32)M2C_FIELD(event,u16 *,4)){
        case 10: M2C_FIELD(ctx,u16 *,MB_LINK_EXCHANGE)=1;if(Mb_LinkExchangeReady())M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(25,0);return;
        case 12:return;case 13:return;
        default:M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event);return;
        }
        return;
    case 15:
        M2C_FIELD(ctx,u8 *,MB_LINK_SEND_PENDING)=0;
        if(M2C_FIELD(event,u16 *,2)==0) M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(8,event);
        else if(M2C_FIELD(event,u16 *,2)==9)M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(41,event);
        else M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(18,event);
        if(!M2C_FIELD(M2C_FIELD(&gMbState,void **,MB_STATE_CTX),u16 *,MB_LINK_CLOSING))M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(25,0);return;
    case 1:
        if(M2C_FIELD(event,u16 *,2)){M2C_FIELD(ctx,u16 *,MB_LINK_CLOSING)=0;M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event);return;}
        M2C_FIELD(ctx,u16 *,MB_LINK_PLAYERS)=0;
        M2C_FIELD(M2C_FIELD(&gMbState,void **,MB_STATE_CTX),u16 *,MB_LINK_EXCHANGE)=0;
        Mb_ReportPacketResult(2,WFC_EndLink(Mb_HandleMatchCommand));return;
    case 2:
        if(M2C_FIELD(event,u16 *,2)){M2C_FIELD(ctx,u16 *,MB_LINK_CLOSING)=0;M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event);return;}Mb_CancelLink(event);return;
    case 21: if(Mb_LinkExchangeReady())M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(25,0);return;
    case 128: switch((s32)M2C_FIELD(event,u16 *,4)){case 22:SystemHalt();return;case 23:return;}return;
    default: M2C_FIELD(ctx,void (**)(s32,void *),MB_CTX_CALLBACK)(0x100,event);return;
    }
}
#pragma opt_strength_reduction reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* This console's download-play game group id, as an index below MB_GROUP_ID_COUNT:
 * the sum of the six MAC address bytes and the shared frame counter, times seven,
 * reduced modulo MB_GROUP_ID_COUNT.  Callers add MB_GROUP_ID_FIRST. */
u32 GetGameGroupIdIndex(void) {
    void GetMacAddress(u8 *);
    u8 mac[6];
    s32 i;
    u32 sum;
    u8 *p;

    GetMacAddress(mac);
    i = 0;
    p = &mac[i];
    sum = 0;
    do {
        sum += *p++;
        i++;
    } while (i < 6);
    return ((sum + *(u32 *)SHARED_FRAME_COUNTER) * 7) % MB_GROUP_ID_COUNT;
}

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
s32 IsMultiBootParamValid(u32 parentPayloadSize, u32 childPayloadSize, s32 maxChildren) {
    if ((parentPayloadSize > MB_PARENT_PAYLOAD_MAX) || (parentPayloadSize < MB_PARENT_PAYLOAD_MIN)) {
        return 0;
    }
    if ((childPayloadSize > MB_CHILD_PAYLOAD_MAX) || (childPayloadSize < MB_CHILD_PAYLOAD_MIN)) {
        return 0;
    }
    if ((s32)(maxChildren * (((childPayloadSize + MB_CHILD_PACKET_OVERHEAD) * 4) + MB_PER_CHILD_BUFFER_OVERHEAD) +
              (((parentPayloadSize + MB_PARENT_PACKET_OVERHEAD) * 4) + MB_PARENT_BUFFER_OVERHEAD)) < MB_LINK_BUFFER_LIMIT) {
        return 1;
    }
    return 0;
}

/* Set the multiboot parent's transfer parameters before it starts: the block
 * size `blockSize` and the maximum number of children `children` must fit the
 * parent's work area (IsMultiBootParamValid checks the 8-block layout), and the
 * session context then remembers them for the transfer.  Fails once the
 * transfer has begun. */
s32 MultiBoot_SetParentParams(u32 blockSize, u32 children) {
    s32 irq;
    irq = OS_DisableInterrupts();
    if (M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u8 *, 0x50d)) { OS_RestoreInterrupts(irq); return 0; }
    if (!IsMultiBootParamValid(blockSize, 8, children)) { OS_RestoreInterrupts(irq); return 0; }
    M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, 16) = children;
    M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, 0x500) = blockSize;
    M2C_FIELD(M2C_FIELD(&gMbState, void **, 8), u16 *, 0x502) = 8;
    OS_RestoreInterrupts(irq);
    return 1;
}

#pragma push
#pragma peephole off
s32 func_02017cd8(void) {
s32 v; void *p;
M2C_FIELD(M2C_FIELD(&gMbState,void **,8),u16 *,0x528)=0;
M2C_FIELD(M2C_FIELD(&gMbState,void **,8),u16 *,0x52a)=0;
M2C_FIELD(M2C_FIELD(&gMbState,void **,8),u16 *,0x526)=0;
M2C_FIELD(M2C_FIELD(&gMbState,void **,8),u16 *,0x548)=0;
Mb_SetStateParam(10); p=&gMbState;
if(!M2C_FIELD(M2C_FIELD(p,void **,12),s32 *,0x1320)) {
do { v=WFC_StartCommandChannel(M2C_FIELD(&gMbState,s32 *,4),M2C_FIELD(M2C_FIELD(&gMbState,void **,8),s32 *,0x508),M2C_FIELD(&gMbState,u16 *,0)); } while(v==4);
if(v!=2)return 8;
WFC_SetGeneralHandler(M2C_FIELD(M2C_FIELD(&gMbState,void **,8),s32 *,0x508));
M2C_FIELD(M2C_FIELD(&gMbState,void **,8),u8 *,0x50d)=1;
return 0;
}
WFC_SetGeneralHandler(M2C_FIELD(M2C_FIELD(p,void **,8),s32 *,0x508));
M2C_FIELD(M2C_FIELD(p,void **,8),u8 *,0x50d)=1;
Mb_StartConnect(); return 0;
}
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

