/* Split from ov009_02224284.c; original range 0x022242C8–0x022244C0. */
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
s32 IsLinkAnnouncePending(void);

/* Move the link into its ready phase and pick one of the announced players at
 * random: the chosen slot (1-based, a random bit of LINK_STATE_PLAYER_MASK) is
 * stored in LINK_STATE_SELECTED_PLAYER and returned. */
u16 PickLinkPlayerSlot(void);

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
void ClearLinkResultFlags(void);

/* Replace the link's handled-result mask with only `playerSlot`'s bit: the slot
 * that has already handled its result, every other one still pending. */
void SetLinkResultFlagMask(s32 playerSlot);

/* Mark player slot `player`'s link result as handled. */
void SetLinkResultFlag(s32 player);

/* Whether the link result of player slot `player` has already been handled. */
s32 IsLinkResultFlagSet(s32 player);

/* Clears the link-result bit of player slot `playerIndex` in gLinkState. */
void ClearLinkResultFlag(s32 playerIndex);

/* Stop forwarding the peer's connection-data blocks to the link's callback; the
 * name label calls this as it restarts the download-play link. */
void ClearLinkConnectionDataFlag(void);

#pragma cplusplus on
extern "C" s32 PrepareLinkRequest(s32 arg0, s32 arg1, s32 arg2);
#pragma cplusplus off
/* Move the link state machine from REQUEST to PENDING once a link request has
 * arrived, so the WFC command that carries it out can start; returns 0 when the
 * link is not in the request phase. */
s32 AdvanceLinkRequestToPending(void);

#pragma cplusplus on
/* Return the unit record a Download Play peer slot carries, or 0 when the slot is
 * free, its block holds no usable transfer, or the record is not a unit. */
extern "C" s32 GetLinkPlayerUnit(s32 slot);
#pragma cplusplus off
s32 func_ov009_02224718(s32 arg0);

#pragma push
#pragma optimization_level 2
s32 func_ov009_02224730(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4);
#pragma pop
/* Clear a link receive-assembly slot: no packet bytes assembled and no pending packet. */
void InitLinkReceiveSlot(void *slot);

/* Reset a link receive-assembly slot: free the packet it was piecing together
 * (LINK_RECEIVER_PACKET) and clear the slot.  Returns the slot. */
void *FreeLinkReceiveSlot(void *slot);

#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_ov009_022249a4(s32 arg0, s32 arg1, s32 arg2);
#pragma opt_propagation reset
#pragma opt_common_subs reset
s32 func_ov009_02224b8c(s32 arg0);

/* Install `handler` as the callback the overlay hands each received link packet
 * to (LINK_STATE_PACKET_HANDLER); return the handler it replaces. */
s32 SetLinkPacketHandler(s32 handler);

/* Set the callback told about each link channel command
 * (LINK_STATE_RECEIVE_CALLBACK); returns the previous callback, so a caller can
 * put it back. */
s32 func_ov009_02224bbc(s32 callback);

/* Install `handler` as the link's peer connection-event callback
 * (LINK_STATE_PEER_EVENT); returns the callback it replaces. */
s32 SetLinkPeerEventHandler(s32 handler);

/* Install `handler` as the callback told about each packet the link actor
 * prepares to send (LINK_STATE_SEND_HANDLER); returns the previous callback. */
s32 SetLinkSendHandler(s32 handler);

/* Install `callback` as the callback offered each received link command packet
 * (LINK_STATE_COMMAND_CALLBACK); return the callback it replaces. */
s32 SetLinkCommandCallback(s32 callback);

/* Install `handler` as the handler offered every assembled link message packet
 * (LINK_STATE_MESSAGE_HANDLER); return the handler it replaces. */
s32 SetLinkMessageHandler(s32 handler);

/* Ask the link layer to switch the session being set up into download play
 * (`download` != 0) or normal play.  Returns 0 when a link request has already
 * arrived or the WFC command could not be queued (which puts the link in
 * LINK_PHASE_ERROR), 1 once it is queued. */
s32 RequestLinkDownloadMode(s32 download);

/* Publish this console's player record as the link's download-play data: give
 * up (0) when a link request has already arrived; otherwise submit the data and
 * report 1 once WFC queues it, or put the link in LINK_PHASE_ERROR and 0. */
s32 PublishLinkPlayerRecord(void);

/* Ask the link layer to install its event notifications (the worker in
 * ov009_02223290 does the work, this checks the request gate first): 0 when a
 * link request has already arrived or the install failed (which raises
 * LINK_PHASE_ERROR), 1 once the listener is installed. */
s32 RequestAddLinkEventListener(void);

/* Ask the link layer to uninstall its event notifications (the worker in
 * ov009_02223290 does the work, this checks the request gate first): 0 when a
 * link request has already arrived or the uninstall failed (which raises
 * LINK_PHASE_ERROR), 1 once the listener is removed. */
s32 RequestRemoveLinkEventListener(void);

/* Allocate a link packet buffer of `size` bytes, aligned to 0x20; the returned
 * pointer is the packet the link layer fills in. */
s32 AllocLinkPacket(u32 size);

/* Free a link packet block: its 12-byte header plus the payload it carries. */
void FreeLinkPacket(void *packet);

/* Fill in the 12-byte link packet header at `packet` (tag, message id, the two
 * 4-bit flags, recipient mask and payload length) and copy the payload in behind
 * it; returns `packet`. */
void *WriteLinkPacketHeader(void *packet, s8 type, s32 flagsLow, s32 flagsHigh, s32 payload, s32 size, u16 recipients);

#pragma push
#pragma optimization_level 3
s32 QueueHostLinkPacket(s8 arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
s32 QueueLinkPacket(s8 arg0, s32 arg1, s32 arg2, s32 arg3);

#pragma cplusplus on
#pragma opt_lifetimes off
extern "C" s32 func_ov009_02224fec(s8 arg0, s32 arg1, s32 arg2, s32 arg3, s32 size, u32 arg5);
#pragma opt_lifetimes reset
#pragma cplusplus off
s32 func_ov009_022250f8(s32 arg0);
#pragma push
#pragma opt_strength_reduction off
void *func_ov009_02225178(s32 arg0, void *arg1);
#pragma pop
