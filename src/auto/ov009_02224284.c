/* 36 functions from 0x02224284 to 0x0222525C (ov009), found by ds-decomp. */
#include "common.h"
#include "ov009_link.h"
typedef struct { s32 first, second; } Ov009MemberPair;
static inline void ov009SaveInterrupts(u32 *saved) {
    *saved = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
}
static inline u32 ov009DisableInterrupts(void) {
    u32 previous = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    return previous;
}
static inline u32 ov009RestoreInterrupts(u32 saved) {
    u32 previous = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = saved;
    return previous;
}
#pragma cplusplus on
class Ov009LinkPeer;
typedef void (Ov009LinkPeer::*Ov009PeerCallback)(void);

class Ov009InterruptGuard {
    u32 saved;
public:
    Ov009InterruptGuard() : saved(ov009DisableInterrupts()) {}
    ~Ov009InterruptGuard() { ov009RestoreInterrupts(saved); }
};
#pragma cplusplus off

/* Whether the single-card link is still announcing its players: 1 until the
 * link phase reaches LINK_PHASE_FOUND, the point where the local player is
 * picked and the player-list panels may animate. */
s32 IsLinkAnnouncePending(void) {
    s32 GetLinkPhase();
    if (GetLinkPhase() != LINK_PHASE_FOUND) {
        return 1;
    }
    return 0;
}

/* Move the link into its ready phase and pick one of the announced players at
 * random: the chosen slot (1-based, a random bit of LINK_STATE_PLAYER_MASK) is
 * stored in LINK_STATE_SELECTED_PLAYER and returned. */
u16 PickLinkPlayerSlot(void) {
    M2C_UNK SetLinkPhase(M2C_UNK);
    u16 PickRandomSetBit(u16);
    extern M2C_UNK gLinkState;
    SetLinkPhase(LINK_PHASE_READY);
    M2C_FIELD(&gLinkState, u16 *, LINK_STATE_SELECTED_PLAYER) = PickRandomSetBit(M2C_FIELD(&gLinkState, u16 *, LINK_STATE_PLAYER_MASK));
    return M2C_FIELD(&gLinkState, u16 *, LINK_STATE_SELECTED_PLAYER);
}

#pragma scheduling off
s32 func_ov009_022242c8(void) {
    s32 IsLinkResultFlagSet(s32);
    M2C_UNK ResetLinkQueues(void);
    M2C_UNK MI_CpuFill8(void *, M2C_UNK, M2C_UNK);
    void SetLocalPlayerInfoName(M2C_UNK, M2C_UNK);
    void *GetLocalPlayerName(void);
    M2C_UNK GetEarnedRecordTierTotal(void);
    M2C_UNK GetRecordRank(void);
    M2C_UNK GetFavouriteRecordGroup(void);
    M2C_UNK GetFavouriteRecordIndex(void);
    M2C_UNK SetLinkResultHandler(M2C_UNK);
    M2C_UNK func_ov009_02224718(M2C_UNK);
    M2C_UNK SetLinkEventHandler(M2C_UNK);
    M2C_UNK SetLinkPacketHandler(M2C_UNK);
    M2C_UNK func_ov009_02224bbc(M2C_UNK);
    M2C_UNK SetLinkPeerEventHandler(M2C_UNK);
    M2C_UNK SetLinkSendHandler(M2C_UNK);
    M2C_UNK SetLinkCommandCallback(M2C_UNK);
    M2C_UNK SetLinkMessageHandler(M2C_UNK);
    M2C_UNK func_ov009_02224b8c(M2C_UNK);
    M2C_UNK SetConnectedPlayers(M2C_UNK);
    void ClearLinkEventFlags(void);
    s32 StartLinkCommandChannel(void);
    extern M2C_UNK gLinkState;
    extern M2C_UNK gLinkLocalPlayerInfo;
    extern M2C_UNK data_ov009_02226a40;
    extern M2C_UNK gLinkSession;
    extern M2C_UNK gLinkPlayers;
    extern M2C_UNK gLinkPeerSlots;
    extern M2C_UNK gLinkDownloadHeader;
    extern M2C_UNK gLinkConnectionExtraData;

    s32 stk[8];
    register u8 *end;
    register s32 *sp18;
    register u8 *cur;
    s32 x;
    s32 y;
    s32 z = 0;
    s32 r4v;
    s32 r0v;

    if (IsLinkResultFlagSet(0) != 0) {
        return 1;
    }
    M2C_FIELD(&gLinkState, s32 *, 0x14) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x34) = 0;
    ResetLinkQueues();

    M2C_FIELD(&gLinkState, s32 *, 0x48) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x20) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x28) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x24) = 0;
    MI_CpuFill8(&gLinkLocalPlayerInfo, 0, 0x16);

    M2C_FIELD(&gLinkState, s8 *, 0x156) = 0;
    r4v = z - 1;
    M2C_FIELD(&gLinkState, s8 *, 0x157) = r4v;
    M2C_FIELD(&gLinkState, s8 *, 0x158) = r4v;
    r0v = z - 2;
    M2C_FIELD(&gLinkState, s8 *, 0x159) = r0v;
    M2C_FIELD(&gLinkState, s8 *, 0x15a) = r0v;
    M2C_FIELD(&gLinkState, s8 *, 0x15b) = 0;
    M2C_FIELD(&gLinkState, s8 *, 0x15c) = 0;
    M2C_FIELD(&gLinkState, s8 *, 0x15d) = r4v;
    MI_CpuFill8(&data_ov009_02226a40, 0, 0x40);

    y = M2C_FIELD(&gLinkSession, s32 *, 0x34);
    x = M2C_FIELD(&gLinkSession, s32 *, 0x30);

    stk[5] = y;
    stk[4] = x;
    stk[2] = x;
    stk[3] = y;
    stk[6] = x;
    stk[7] = y;

    sp18 = &stk[6];
    cur = (u8 *)&gLinkPlayers;
    end = (u8 *)&gLinkPeerSlots;
    for (;cur != end;) {
        s32 val = sp18[1];
        u8 *obj = cur + (val >> 1);
        s32 fn;
        if (val & 1) {
            fn = *(s32 *)(*(u8 **)obj + sp18[0]);
        } else { fn = sp18[0]; }
        ((void (*)(void *))fn)(obj);
        cur += 0x60;
    }
    stk[0] = stk[6];
    stk[1] = stk[7];

    SetLocalPlayerInfoName((s32)&gLinkLocalPlayerInfo, (s32)GetLocalPlayerName());

    GetEarnedRecordTierTotal();
    M2C_FIELD(&gLinkState, s8 *, 0x158) = (u8)GetRecordRank();
    M2C_FIELD(&gLinkState, s8 *, 0x159) = (u8)GetFavouriteRecordGroup();
    M2C_FIELD(&gLinkState, s8 *, 0x15a) = (u8)GetFavouriteRecordIndex();

    SetLinkResultHandler(0);
    func_ov009_02224718(0);
    SetLinkEventHandler(0);
    SetLinkPacketHandler(0);
    func_ov009_02224bbc(0);
    SetLinkPeerEventHandler(0);
    SetLinkSendHandler(0);
    SetLinkCommandCallback(0);
    SetLinkMessageHandler(0);
    func_ov009_02224b8c(0);
    SetConnectedPlayers(1);
    ClearLinkEventFlags();

    M2C_FIELD(&gLinkState, s32 *, 0xc) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x100) = 0;
    M2C_FIELD(&gLinkDownloadHeader, u16 *, 0x4) = 0;
    MI_CpuFill8(&gLinkConnectionExtraData, 0, 0x18);

    if (StartLinkCommandChannel() != 0) {
        return 1;
    }
    return 0;
}
#pragma scheduling reset
/* Clear every player slot's handled-result bit: all link results are pending again. */
void ClearLinkResultFlags(void) {
    extern M2C_UNK gLinkState;
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RESULT_FLAGS) = 0;
}

/* Replace the link's handled-result mask with only `playerSlot`'s bit: the slot
 * that has already handled its result, every other one still pending. */
void SetLinkResultFlagMask(s32 playerSlot) {
    extern M2C_UNK gLinkState;
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RESULT_FLAGS) = 1 << playerSlot;
}

/* Mark player slot `player`'s link result as handled. */
void SetLinkResultFlag(s32 player) {
    extern M2C_UNK gLinkState;
    M2C_FIELD(&gLinkState, s32 *, (unsigned)LINK_STATE_RESULT_FLAGS) =
        (M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RESULT_FLAGS) | (1 << player));
}

/* Whether the link result of player slot `player` has already been handled. */
s32 IsLinkResultFlagSet(s32 player) {
    extern M2C_UNK gLinkState;
    s32 result = 1;
    if (!(M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RESULT_FLAGS) & (1 << player))) {
        result = 0;
    }
    return result;
}

/* Clears the link-result bit of player slot `playerIndex` in gLinkState. */
void ClearLinkResultFlag(s32 playerIndex) {
    extern M2C_UNK gLinkState;
    s32 flags;

    flags = M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RESULT_FLAGS);
    flags = flags & (-1 ^ (1 << playerIndex));
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RESULT_FLAGS) = flags;
}

/* Stop forwarding the peer's connection-data blocks to the link's callback; the
 * name label calls this as it restarts the download-play link. */
void ClearLinkConnectionDataFlag(void) {
    extern M2C_UNK gLinkState;
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_CONNECTION_DATA) = 0;
}

#pragma cplusplus on
extern "C" s32 func_ov009_02224560(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK SetLinkPhase(M2C_UNK);
    s32 func_ov009_02224718(s32);
    void CopyU16(void *, void *, s32);
    s32 MemSet(s32, s32, s32);
    s32 func_ov009_02222f84(void);
    extern M2C_UNK gLinkState;
    extern M2C_UNK data_ov009_02226968;
    extern M2C_UNK gLinkSession;
    extern M2C_UNK data_ov009_0222696e;
    extern M2C_UNK gLinkPeerSlots;
    extern M2C_UNK gLinkConnectionExtraData;

    s32 stk[8];
    u8 *end;
    s32 *sp18;
    u8 *cur;
    s32 x;
    s32 y;

    SetLinkPhase(2);
    func_ov009_02224718(arg0);
    M2C_FIELD(&gLinkState, u16 *, 6) = (u16)arg2;
    M2C_FIELD(&gLinkState, u16 *, 0x84) = 0;

    if (arg1 != 0) {
        CopyU16((void *)arg1, &data_ov009_02226968, 6);
    } else {
        s32 value;
        s32 count;
        value = (s32)(u8)M2C_FIELD(&gLinkSession, s32 *, 4);
        count = (s32)&data_ov009_0222696e - (s32)&data_ov009_02226968;
        if (count < 0) count = 0;
        MemSet((s32)&data_ov009_02226968, value, count);
    }

    sp18 = &stk[0];
    y = M2C_FIELD(&gLinkSession, s32 *, 0x24);
    x = M2C_FIELD(&gLinkSession, s32 *, 0x20);

    stk[3] = y;
    stk[2] = x;
    stk[4] = x;
    stk[5] = y;
    stk[0] = x;
    stk[1] = y;

    cur = (u8 *)&gLinkPeerSlots;
    end = (u8 *)&gLinkConnectionExtraData;
    goto test;
next:
    (((Ov009LinkPeer *)cur)->*(*(Ov009PeerCallback *)sp18))();
    cur += 0xc8;
test:
    if (cur != end) goto next;

    stk[6] = stk[0];
    stk[7] = stk[1];

    if (func_ov009_02222f84() != 0) {
        return 1;
    }
    SetLinkPhase(8);
    return 0;
}
#pragma cplusplus off
/* Move the link state machine from REQUEST to PENDING once a link request has
 * arrived, so the WFC command that carries it out can start; returns 0 when the
 * link is not in the request phase. */
s32 AdvanceLinkRequestToPending(void) {
    M2C_UNK SetLinkPhase(M2C_UNK);
    if (GetLinkPhase() != LINK_PHASE_REQUEST) {
        return 0;
    }
    SetLinkPhase(LINK_PHASE_PENDING);
    return 1;
}

#pragma cplusplus on
/* Return the unit record a Download Play peer slot carries, or 0 when the slot is
 * free, its block holds no usable transfer, or the record is not a unit. */
extern "C" s32 GetLinkPlayerUnit(s32 slot) {
    extern M2C_UNK gLinkPeerSlots;
    Ov009InterruptGuard guard;
    s32 unit = (s32)&gLinkPeerSlots + slot * LINK_PEER_SLOT_STRIDE;

    if (M2C_FIELD(unit, s32 *, LINK_PEER_SLOT_IN_USE) == 0 ||
        M2C_FIELD(unit, u16 *, LINK_PEER_DATA_LENGTH) < LINK_PEER_MIN_DATA ||
        M2C_FIELD(unit, u16 *, LINK_PEER_DATA_TYPE) != LINK_PEER_TYPE_UNIT) {
        unit = 0;
    }
    return unit;
}
#pragma cplusplus off
s32 func_ov009_02224718(s32 arg0) {
    extern M2C_UNK gLinkState;
    s32 temp_r2;
    temp_r2 = M2C_FIELD(&gLinkState, s32 *, 0x4C);
    M2C_FIELD(&gLinkState, s32 *, 0x4C) = arg0;
    return temp_r2;
}

#pragma push
#pragma optimization_level 2
s32 func_ov009_02224730(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4) {
    M2C_UNK SetLinkPhase(M2C_UNK);
    M2C_UNK ResetLinkQueues(void);
    void *CreateSpriteFromClass(M2C_UNK, M2C_UNK);
    void MI_CpuFill32(s32, void *, s32);
    void ConstructArray(s32, s32, s32, M2C_UNK (*)(s32), s32);
    void MI_CpuCopy8(s32, void *, s32);
    M2C_UNK DC_FlushRange(M2C_UNK, M2C_UNK);
    M2C_UNK DC_Sync(void);
    M2C_UNK StartDownloadPlayLinkConnection(void);
    void InitLinkReceiveSlot(void *);
    void *FreeLinkReceiveSlot(void *);
    s32 GetGameGroupId(void);
    s32 StartLinkDownloadPlay(void);
    extern M2C_UNK gLinkDownloadHeader;
    extern M2C_UNK gLinkLocalPlayerInfo;
    extern M2C_UNK gLinkState;
    extern M2C_UNK gLinkSession;
    extern M2C_UNK gLinkPlayers;
    extern M2C_UNK gLinkPeerSlots;
    extern M2C_UNK gLinkActorClass;
    extern M2C_UNK gLinkActorVtbl;
    extern M2C_UNK gLinkSenderClass;
    extern M2C_UNK data_ov009_02226688;
    extern M2C_UNK gLinkReceiverClass;
    extern M2C_UNK data_ov009_02226714;
    extern M2C_UNK gLinkConnectionData;

    Ov009MemberPair stk[4];
    register s32 y, x;
    s32 val;
    register s32 *slotptr;
    register s32 *base;
    s32 *end;
    void *ptr;
    s32 result;

    M2C_FIELD(&gLinkState, s32 *, 0x14) = 0xe0;
    M2C_FIELD(&gLinkState, s32 *, 0x34) = 0x6c0;
    M2C_FIELD(&gLinkState, s32 *, 0x38) = arg0;

    SetLinkPhase(3);
    ResetLinkQueues();

    slotptr = (s32 *)&stk[3];
    y = M2C_FIELD(&gLinkSession, s32 *, 0x34);
    x = M2C_FIELD(&gLinkSession, s32 *, 0x30);
    stk[2].second = y;
    stk[2].first = x;
    stk[1] = stk[2];
    stk[3] = stk[1];

    base = (s32 *)&gLinkPlayers;
    
    goto test;
loop:
    {
        void **tbl;
        val = slotptr[1];
        tbl = (void **)((u8 *)base + (val >> 1));
        {
        void (*cb)(void *);
        if (val & 1) {
            void **base_tbl = (void **)*tbl;
            cb = (void (*)(void *))*(void **)((u8 *)base_tbl + slotptr[0]);
        } else { cb = (void (*)(void *))slotptr[0]; }
        cb(tbl);
        }
        base = (s32 *)((u8 *)base + 0x60);
    }
test:
    if (base != (s32 *)&gLinkPeerSlots) goto loop;


    x = stk[3].first;
    y = stk[3].second;
    {
        u8 b = (u8)M2C_FIELD(&gLinkState, u8 *, 0x156);
        b = (u8)(b | 0x2);
        M2C_FIELD(&gLinkState, u8 *, 0x156) = b;
    }
    M2C_FIELD(&gLinkState,u8 *,0x15b)=1;
    M2C_FIELD(&gLinkState,u8 *,0x15c)=arg4;
    M2C_FIELD(&gLinkState, u8 *, 0x15d) = (u8)arg1;
    M2C_FIELD(&gLinkState, s32 *, 0x48) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x20) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x28) = 0;

    M2C_FIELD(&gLinkState, s32 *, 0x24) = 0;

    M2C_FIELD(&gLinkDownloadHeader,u16 *,0xc)=arg2;
    stk[0].first = x;
    stk[0].second = y;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x32)=arg3;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x18)=GetGameGroupId();
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x34)=0xc0;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x36)=0xc0;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x10)=arg4-1;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x16)=0;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x12)=0;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0xe)=1;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,0x14)=0;
    M2C_FIELD(&gLinkState,s32 *,0x100)=(s32)&gLinkLocalPlayerInfo;
    M2C_FIELD(&gLinkDownloadHeader,u16 *,4)=0x60;
    ptr = CreateSpriteFromClass((s32)&gLinkActorClass, 3);
    if (ptr != 0) {
        M2C_FIELD(ptr, M2C_UNK *, 0) = (s32)&gLinkActorVtbl;
        M2C_FIELD(ptr, u16 *, 0x34) = 0;
        M2C_FIELD(ptr, u32 *, 0x38) = 0;
        MI_CpuFill32(0, (u8 *)ptr + 0x3c, 0x10);
    }
    ptr = CreateSpriteFromClass((s32)&gLinkSenderClass, 3);
    if (ptr != 0) {
        M2C_FIELD(ptr, M2C_UNK *, 0) = (s32)&data_ov009_02226688;
        M2C_FIELD(ptr, s32 *, 0x34) = 0;
        M2C_FIELD(ptr, s32 *, 0x38) = 0;
        M2C_FIELD(ptr, s32 *, 0x3c) = 0;
        M2C_FIELD(ptr, s32 *, 0x40) = 0;
        M2C_FIELD(ptr, u16 *, 0x44) = 0;
        M2C_FIELD(ptr, u16 *, 0x46) = 0;
    }
    ptr = CreateSpriteFromClass((s32)&gLinkReceiverClass, 3);
    if (ptr != 0) {
        M2C_FIELD(ptr, M2C_UNK *, 0) = (s32)&data_ov009_02226714;
        ptr = (u8 *)ptr + 0x34;
        ConstructArray((s32)ptr, 4, 8, (M2C_UNK (*)(s32))FreeLinkReceiveSlot, (s32)InitLinkReceiveSlot);
    }

    result = 0;
    if (arg0 == 0) result = StartLinkDownloadPlay();
    return result;
}
#pragma pop
/* Clear a link receive-assembly slot: no packet bytes assembled and no pending packet. */
void InitLinkReceiveSlot(void *slot) {
    M2C_FIELD(slot, s32 *, LINK_RECEIVER_OFFSET) = 0;
    M2C_FIELD(slot, void **, LINK_RECEIVER_PACKET) = 0;
}

/* Reset a link receive-assembly slot: free the packet it was piecing together
 * (LINK_RECEIVER_PACKET) and clear the slot.  Returns the slot. */
void *FreeLinkReceiveSlot(void *slot) {
    void FreeLinkPacket(void *packet);

    if (M2C_FIELD(slot, void **, LINK_RECEIVER_PACKET) != NULL) {
        FreeLinkPacket(M2C_FIELD(slot, void **, LINK_RECEIVER_PACKET));
        M2C_FIELD(slot, s32 *, LINK_RECEIVER_PACKET) = 0;
    }
    return slot;
}

#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_ov009_022249a4(s32 arg0, s32 arg1, s32 arg2) {
    M2C_UNK SetLinkPhase(M2C_UNK);
    M2C_UNK ResetLinkQueues(void);
    void *CreateSpriteFromClass(M2C_UNK, M2C_UNK);
    void MI_CpuFill32(s32, void *, s32);
    void ConstructArray(s32, s32, s32, M2C_UNK (*)(s32), s32);
    void MI_CpuCopy8(s32, void *, s32);
    M2C_UNK DC_FlushRange(M2C_UNK, M2C_UNK);
    M2C_UNK DC_Sync(void);
    M2C_UNK StartDownloadPlayLinkConnection(void);
    void InitLinkReceiveSlot(void *);
    void *FreeLinkReceiveSlot(void *);
    extern M2C_UNK gLinkState;
    extern M2C_UNK gLinkSession;
    extern M2C_UNK gLinkPlayers;
    extern M2C_UNK gLinkPeerSlots;
    extern M2C_UNK gLinkActorClass;
    extern M2C_UNK gLinkActorVtbl;
    extern M2C_UNK gLinkSenderClass;
    extern M2C_UNK data_ov009_02226688;
    extern M2C_UNK gLinkReceiverClass;
    extern M2C_UNK data_ov009_02226714;
    extern M2C_UNK gLinkConnectionData;

    Ov009MemberPair stk[4];
    register s32 y, x;
    s32 val;
    register s32 *slotptr;
    register s32 *base;
    s32 *end;
    void *ptr;

    M2C_FIELD(&gLinkState, s32 *, 0x14) = 0xe0;
    M2C_FIELD(&gLinkState, s32 *, 0x34) = 0x200;
    M2C_FIELD(&gLinkState, s32 *, 0x38) = arg0;

    SetLinkPhase(3);
    ResetLinkQueues();

    slotptr = (s32 *)&stk[3];
    y = M2C_FIELD(&gLinkSession, s32 *, 0x34);
    x = M2C_FIELD(&gLinkSession, s32 *, 0x30);
    stk[2].second = y;
    stk[2].first = x;
    stk[1] = stk[2];
    stk[3] = stk[1];

    base = (s32 *)&gLinkPlayers;
    
    goto test;
loop:
    {
        void **tbl;
        val = slotptr[1];
        tbl = (void **)((u8 *)base + (val >> 1));
        {
        void (*cb)(void *);
        if (val & 1) {
            void **base_tbl = (void **)*tbl;
            cb = (void (*)(void *))*(void **)((u8 *)base_tbl + slotptr[0]);
        } else { cb = (void (*)(void *))slotptr[0]; }
        cb(tbl);
        }
        base = (s32 *)((u8 *)base + 0x60);
    }
test:
    if (base != (s32 *)&gLinkPeerSlots) goto loop;


    {
        u8 b = (u8)M2C_FIELD(&gLinkState, u8 *, 0x156);
        b = (u8)(b & ~0x2);
        M2C_FIELD(&gLinkState, u8 *, 0x156) = b;
    }
    M2C_FIELD(&gLinkState, u8 *, 0x15d) = (u8)arg1;
    M2C_FIELD(&gLinkState, s32 *, 0x48) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x20) = 0;
    M2C_FIELD(&gLinkState, s32 *, 0x28) = 0;
    x = stk[3].first;
    y = stk[3].second;
    stk[0].first = x;
    stk[0].second = y;
    M2C_FIELD(&gLinkState, s32 *, 0x24) = 0;

    ptr = CreateSpriteFromClass((s32)&gLinkActorClass, 3);
    if (ptr != 0) {
        M2C_FIELD(ptr, M2C_UNK *, 0) = (s32)&gLinkActorVtbl;
        M2C_FIELD(ptr, u16 *, 0x34) = 0;
        M2C_FIELD(ptr, u32 *, 0x38) = 0;
        MI_CpuFill32(0, (u8 *)ptr + 0x3c, 0x10);
    }
    ptr = CreateSpriteFromClass((s32)&gLinkSenderClass, 3);
    if (ptr != 0) {
        M2C_FIELD(ptr, M2C_UNK *, 0) = (s32)&data_ov009_02226688;
        M2C_FIELD(ptr, s32 *, 0x34) = 0;
        M2C_FIELD(ptr, s32 *, 0x38) = 0;
        M2C_FIELD(ptr, s32 *, 0x3c) = 0;
        M2C_FIELD(ptr, s32 *, 0x40) = 0;
        M2C_FIELD(ptr, u16 *, 0x44) = 0;
        M2C_FIELD(ptr, u16 *, 0x46) = 0;
    }
    ptr = CreateSpriteFromClass((s32)&gLinkReceiverClass, 3);
    if (ptr != 0) {
        M2C_FIELD(ptr, M2C_UNK *, 0) = (s32)&data_ov009_02226714;
        ptr = (u8 *)ptr + 0x34;
        ConstructArray((s32)ptr, 4, 8, (M2C_UNK (*)(s32))FreeLinkReceiveSlot, (s32)InitLinkReceiveSlot);
    }

    if (arg0 == 1) {
        MI_CpuCopy8(arg2, &gLinkConnectionData, 0xc0);
        DC_FlushRange((s32)&gLinkConnectionData, 0xc0);
        DC_Sync();
        return StartDownloadPlayLinkConnection();
    }
    return 0;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
s32 func_ov009_02224b8c(s32 arg0) {
    extern M2C_UNK gLinkState;
    s32 temp_r2;
    temp_r2 = M2C_FIELD(&gLinkState, s32 *, 0x58);
    M2C_FIELD(&gLinkState, s32 *, 0x58) = arg0;
    return temp_r2;
}

/* Install `handler` as the callback the overlay hands each received link packet
 * to (LINK_STATE_PACKET_HANDLER); return the handler it replaces. */
s32 SetLinkPacketHandler(s32 handler) {
    extern M2C_UNK gLinkState;
    s32 previous = M2C_FIELD(&gLinkState, s32 *, LINK_STATE_PACKET_HANDLER);
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_PACKET_HANDLER) = handler;
    return previous;
}

/* Set the callback told about each link channel command
 * (LINK_STATE_RECEIVE_CALLBACK); returns the previous callback, so a caller can
 * put it back. */
s32 func_ov009_02224bbc(s32 callback) {
    extern M2C_UNK gLinkState;
    s32 previous;

    previous = M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RECEIVE_CALLBACK);
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_RECEIVE_CALLBACK) = callback;
    return previous;
}

/* Install `handler` as the link's peer connection-event callback
 * (LINK_STATE_PEER_EVENT); returns the callback it replaces. */
s32 SetLinkPeerEventHandler(s32 handler) {
    extern M2C_UNK gLinkState;
    s32 old = M2C_FIELD(&gLinkState, s32 *, LINK_STATE_PEER_EVENT);
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_PEER_EVENT) = handler;
    return old;
}

/* Install `handler` as the callback told about each packet the link actor
 * prepares to send (LINK_STATE_SEND_HANDLER); returns the previous callback. */
s32 SetLinkSendHandler(s32 handler) {
    extern M2C_UNK gLinkState;
    s32 old = M2C_FIELD(&gLinkState, s32 *, LINK_STATE_SEND_HANDLER);
    M2C_FIELD(&gLinkState, s32 *, LINK_STATE_SEND_HANDLER) = handler;
    return old;
}

/* Install `callback` as the callback offered each received link command packet
 * (LINK_STATE_COMMAND_CALLBACK); return the callback it replaces. */
s32 SetLinkCommandCallback(s32 callback) {
 extern M2C_UNK gLinkState;
 s32 old = M2C_FIELD(&gLinkState,s32 *,LINK_STATE_COMMAND_CALLBACK);
 M2C_FIELD(&gLinkState,s32 *,LINK_STATE_COMMAND_CALLBACK) = callback;
 return old;
}

/* Install `handler` as the handler offered every assembled link message packet
 * (LINK_STATE_MESSAGE_HANDLER); return the handler it replaces. */
s32 SetLinkMessageHandler(s32 handler) {
 extern M2C_UNK gLinkState;
 s32 old = M2C_FIELD(&gLinkState,s32 *,LINK_STATE_MESSAGE_HANDLER);
 M2C_FIELD(&gLinkState,s32 *,LINK_STATE_MESSAGE_HANDLER) = handler;
 return old;
}

/* Ask the link layer to switch the session being set up into download play
 * (`download` != 0) or normal play.  Returns 0 when a link request has already
 * arrived or the WFC command could not be queued (which puts the link in
 * LINK_PHASE_ERROR), 1 once it is queued. */
s32 RequestLinkDownloadMode(s32 download) {
    s32 SetLinkDownloadMode(M2C_UNK);
    if (GetLinkRequestKind() != 0) {
        return 0;
    }
    if (SetLinkDownloadMode(download) != 0) {
        return 1;
    }
    SetLinkPhase(LINK_PHASE_ERROR);
    return 0;
}

/* Publish this console's player record as the link's download-play data: give
 * up (0) when a link request has already arrived; otherwise submit the data and
 * report 1 once WFC queues it, or put the link in LINK_PHASE_ERROR and 0. */
s32 PublishLinkPlayerRecord(void) {
    s32 SubmitLinkDownloadData();
    s32 GetLinkRequestKind();
    if (GetLinkRequestKind() != 0) {
        return 0;
    }
    if (SubmitLinkDownloadData() != 0) {
        return 1;
    }
    SetLinkPhase(LINK_PHASE_ERROR);
    return 0;
}

/* Ask the link layer to install its event notifications (the worker in
 * ov009_02223290 does the work, this checks the request gate first): 0 when a
 * link request has already arrived or the install failed (which raises
 * LINK_PHASE_ERROR), 1 once the listener is installed. */
s32 RequestAddLinkEventListener(void) {
    s32 AddLinkEventListener(void);
    if (GetLinkRequestKind() != 0) {
        return 0;
    }
    if (AddLinkEventListener() != 0) {
        return 1;
    }
    SetLinkPhase(LINK_PHASE_ERROR);
    return 0;
}

/* Ask the link layer to uninstall its event notifications (the worker in
 * ov009_02223290 does the work, this checks the request gate first): 0 when a
 * link request has already arrived or the uninstall failed (which raises
 * LINK_PHASE_ERROR), 1 once the listener is removed. */
s32 RequestRemoveLinkEventListener(void) {
    s32 RemoveLinkEventListener();
    if (GetLinkRequestKind() != 0) {
        return 0;
    }
    if (RemoveLinkEventListener() != 0) {
        return 1;
    }
    SetLinkPhase(LINK_PHASE_ERROR);
    return 0;
}

/* Allocate a link packet buffer of `size` bytes, aligned to 0x20; the returned
 * pointer is the packet the link layer fills in. */
s32 AllocLinkPacket(u32 size) {
    M2C_UNK func_ov009_0222132c(M2C_UNK, M2C_UNK);
    return func_ov009_0222132c(size, 0x20);
}

/* Free a link packet block: its 12-byte header plus the payload it carries. */
void FreeLinkPacket(void *packet) {
    M2C_UNK FreeLinkBlock(void *, s32);
    FreeLinkBlock(packet, M2C_FIELD(packet, s32 *, LINK_PACKET_LENGTH) + LINK_PACKET_PAYLOAD);
}

/* Fill in the 12-byte link packet header at `packet` (tag, message id, the two
 * 4-bit flags, recipient mask and payload length) and copy the payload in behind
 * it; returns `packet`. */
void *WriteLinkPacketHeader(void *packet, s8 type, s32 flagsLow, s32 flagsHigh, s32 payload, s32 size, u16 recipients) {
    void MI_CpuCopy8(s32, void *, s32);
    M2C_FIELD(packet, s32 *, LINK_PACKET_MAGIC) = LINK_PACKET_TAG;
    M2C_FIELD(packet, s8 *, LINK_PACKET_TYPE) = type;
    M2C_FIELD(packet, u8 *, LINK_PACKET_FLAGS) = (M2C_FIELD(packet, u8 *, LINK_PACKET_FLAGS) & ~0xF) | (flagsLow & 0xF);
    M2C_FIELD(packet, u8 *, LINK_PACKET_FLAGS) = (M2C_FIELD(packet, u8 *, LINK_PACKET_FLAGS) & ~0xF0) | ((flagsHigh & 0xF) << 4);
    M2C_FIELD(packet, u16 *, LINK_PACKET_RECIPIENTS) = recipients;
    M2C_FIELD(packet, s32 *, LINK_PACKET_LENGTH) = size;
    if (payload != 0 && size != 0) MI_CpuCopy8(payload, (u8 *)packet + LINK_PACKET_PAYLOAD, size);
    return packet;
}

#pragma push
#pragma optimization_level 3
s32 QueueHostLinkPacket(s8 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK GetLinkPhase(void);
    M2C_UNK IsLinkHost(void);
    M2C_UNK GetConnectedPlayers(void);
    M2C_UNK GetLinkLocalPlayerId(void);
    M2C_UNK func_ov009_0222132c(M2C_UNK, M2C_UNK);
    M2C_UNK MI_CpuFill8(void *, s32, s32);
    void *WriteLinkPacketHeader(void *, s8, s32, s32, s32, s32, u16);
    extern M2C_UNK gLinkState;

    volatile u32 saved;
    s32 r5;
    void *ptr;

    if (GetLinkPhase() != 4) {
        if (GetLinkPhase() != 5) {
            return 0;
        }
    }
    if (IsLinkHost() != 0) {
        arg3 &= GetConnectedPlayers();
    }
    arg3 = (u16)(arg3 & (-1 ^ (1 << GetLinkLocalPlayerId())));
    r5 = GetLinkLocalPlayerId();

    {
        u32 previous = *(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = 0;
        saved = previous;
    }

    ptr = (void *)func_ov009_0222132c((M2C_UNK)(arg2 + 0x10), 0x20);
    if (ptr == 0) {
        u32 previous = saved;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = previous;
        goto done;
    }

    MI_CpuFill8(ptr, 0, 0x10);
    ((void *(*)(void *, s8, s32, s32, s32, s32, s32))WriteLinkPacketHeader)((u8 *)ptr + 4, arg0, r5, 0, arg1, arg2, arg3);

    if (M2C_FIELD(&gLinkState, void **, 0x68) == 0) {
        M2C_FIELD(&gLinkState, void **, 0x68) = ptr;
        M2C_FIELD(&gLinkState, void **, 0x64) = ptr;
    } else {
        M2C_FIELD(M2C_FIELD(&gLinkState, void **, 0x68), void **, 0) = ptr;
        M2C_FIELD(&gLinkState, void **, 0x68) = ptr;
    }
    {
        u32 previous = saved;
        M2C_FIELD(&gLinkState, s32 *, 0x6c)++;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = previous;
    }
done:
    return 1;
}
#pragma pop
s32 QueueLinkPacket(s8 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK GetLinkPhase(void);
    M2C_UNK IsLinkHost(void);
    M2C_UNK GetConnectedPlayers(void);
    M2C_UNK GetLinkLocalPlayerId(void);
    M2C_UNK func_ov009_0222132c(M2C_UNK, M2C_UNK);
    M2C_UNK MI_CpuFill8(void *, s32, s32);
    void *WriteLinkPacketHeader(void *, s8, s32, s32, s32, s32, u16);
    extern M2C_UNK gLinkState;

    volatile u32 saved;
    s32 r5;
    void *ptr;

    if (GetLinkPhase() != 4) {
        if (GetLinkPhase() != 5) {
            return 0;
        }
    }
    if (IsLinkHost() != 0) {
        arg3 &= GetConnectedPlayers();
    }
    arg3 = (u16)(arg3 & (-1 ^ (1 << GetLinkLocalPlayerId())));
    r5 = GetLinkLocalPlayerId();

    {
        u32 previous = *(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = 0;
        saved = previous;
    }

    ptr = (void *)func_ov009_0222132c((M2C_UNK)(arg2 + 0x10), 0x20);
    if (ptr == 0) {
        u32 previous = saved;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = previous;
        goto done;
    }

    MI_CpuFill8(ptr, 0, 0x10);
    ((void *(*)(void *, s8, s32, s32, s32, s32, s32))WriteLinkPacketHeader)((u8 *)ptr + 4, arg0, r5, 1, arg1, arg2, arg3);

    if (M2C_FIELD(&gLinkState, void **, 0x68) == 0) {
        M2C_FIELD(&gLinkState, void **, 0x68) = ptr;
        M2C_FIELD(&gLinkState, void **, 0x64) = ptr;
    } else {
        M2C_FIELD(M2C_FIELD(&gLinkState, void **, 0x68), void **, 0) = ptr;
        M2C_FIELD(&gLinkState, void **, 0x68) = ptr;
    }
    {
        u32 previous = saved;
        M2C_FIELD(&gLinkState, s32 *, 0x6c)++;
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = previous;
    }
done:
    return 1;
}

#pragma cplusplus on
#pragma opt_lifetimes off
extern "C" s32 func_ov009_02224fec(s8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 size, u32 arg5) {
    M2C_UNK IsLinkHost(void);
    M2C_UNK GetConnectedPlayers(void);
    M2C_UNK GetLinkLocalPlayerId(void);
    M2C_UNK func_ov009_0222132c(M2C_UNK, M2C_UNK);
    M2C_UNK MI_CpuFill8(void *, s32, s32);
    void *WriteLinkPacketHeader(void *, s8, s32, s32, s32, s32, u16);
    extern M2C_UNK gLinkState;

    register u32 mask = arg5;
    register u16 recipients;
    s32 allPlayers = -1;
    void *ptr;

    if (IsLinkHost()) {
        mask &= GetConnectedPlayers();
    }
    recipients = (u16)(mask & (allPlayers ^ (1U << GetLinkLocalPlayerId())));

    {
    Ov009InterruptGuard guard;

    ptr = (void *)func_ov009_0222132c(size + 0x10, 0x20);
    if (ptr == 0) {
        goto done;
    }

    MI_CpuFill8(ptr, 0, 0x10);
    WriteLinkPacketHeader((u8 *)ptr + 4, arg0, arg1, arg2, arg3, size, recipients);

    if (M2C_FIELD(&gLinkState, void **, 0x68) == 0) {
        M2C_FIELD(&gLinkState, void **, 0x68) = ptr;
        M2C_FIELD(&gLinkState, void **, 0x64) = ptr;
    } else {
        M2C_FIELD(M2C_FIELD(&gLinkState, void **, 0x68), void **, 0) = ptr;
        M2C_FIELD(&gLinkState, void **, 0x68) = ptr;
    }
    M2C_FIELD(&gLinkState, s32 *, 0x6c) =
        M2C_FIELD(&gLinkState, s32 *, 0x6c) + 1;

    }
done:
    return 1;
}
#pragma opt_lifetimes reset
#pragma cplusplus off
s32 func_ov009_022250f8(s32 arg0) {
    extern M2C_UNK data_ov009_022269b0;
    s32 offset = arg0 * 12;
    u16 saved = *(volatile u16 *)0x04000208;
    s32 result = 0;
    u16 nested;
    void *ptr;
    *(volatile u16 *)0x04000208 = 0;
    if (M2C_FIELD(&data_ov009_022269b0, void **, offset) == NULL) {
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = saved;
        return 0;
    }
    nested = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    ptr = M2C_FIELD(&data_ov009_022269b0, void **, offset);
    if (ptr == NULL) {
        (void)*(volatile u16 *)0x04000208;
        *(volatile u16 *)0x04000208 = nested;
    } else {
        (void)*(volatile u16 *)0x04000208;
        result = M2C_FIELD(ptr, s32 *, 12);
        *(volatile u16 *)0x04000208 = nested;
    }
    result += 12;
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = saved;
    return result;
}
#pragma push
#pragma opt_strength_reduction off
void *func_ov009_02225178(s32 arg0, void *arg1) {
    void *WriteLinkPacketHeader(void *, s8, s32, s32, s32, s32, u16);
    M2C_UNK FreeLinkBlock(void *, s32);
    extern M2C_UNK data_ov009_022269b0;
    extern M2C_UNK data_ov009_022269b4;
    extern M2C_UNK data_ov009_022269b8;
    s32 off;
    volatile u16 *ime;
    volatile u32 saved;
    u32 previous;
    void *result;
    void *entry;
    void *next;
    void *p10;
    s32 cval;
    u16 aval;
    u8 b8;
    u32 b9;

    off = arg0 * 0xc;
    ime = (volatile u16 *)0x04000208;
    previous = *ime;
    *ime = 0;
    entry = M2C_FIELD(&data_ov009_022269b0, void **, off);
    saved = previous;
    if (entry == (void *)0) {
        (void)*ime;
        *ime = previous;
        return (void *)0;
    }
    p10 = (void *)((u8 *)entry + 0x10);
    cval = M2C_FIELD(entry, volatile s32 *, 0xc);
    aval = M2C_FIELD(entry, volatile u16 *, 0xa);
    b9 = M2C_FIELD(entry, volatile u8 *, 9);
    b8 = M2C_FIELD(entry, volatile u8 *, 8);
    ((void *(*)(void *, u32, u32, u32, s32, s32, u16))WriteLinkPacketHeader)(arg1, b8, (b9 << 28) >> 28, (b9 << 24) >> 28, (s32)p10, cval, aval);
    next = M2C_FIELD(entry, void **, 0);
    M2C_FIELD(&data_ov009_022269b0, void **, off) = next;
    if (next == (void *)0) {
        M2C_FIELD(&data_ov009_022269b4, void **, off) = (void *)0;
    }
    FreeLinkBlock(entry, M2C_FIELD(entry, s32 *, 0xc) + 0x10);
    previous = saved;
    M2C_FIELD(&data_ov009_022269b8, s32 *, off) -= 1;
    result = (void *)(M2C_FIELD(arg1, s32 *, 8) + 0xc);
    (void)*ime;
    *ime = previous;
    return result;
}
#pragma pop
