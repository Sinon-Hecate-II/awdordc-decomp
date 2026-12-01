/* Split from ov009_02224284.c; original range 0x02224D9C–0x0222525C. */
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
s32 func_ov009_022242c8(void);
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
s32 QueueHostLinkPacket(s8 arg0, s32 arg1, s32 arg2, s32 arg3) {
    M2C_UNK GetLinkPhase(void);
    M2C_UNK IsLinkHost(void);
    M2C_UNK GetConnectedPlayers(void);
    M2C_UNK GetLinkLocalPlayerId(void);
    M2C_UNK AllocLinkBuffer(M2C_UNK, M2C_UNK);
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

    ptr = (void *)AllocLinkBuffer((M2C_UNK)(arg2 + 0x10), 0x20);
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
    M2C_UNK AllocLinkBuffer(M2C_UNK, M2C_UNK);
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

    ptr = (void *)AllocLinkBuffer((M2C_UNK)(arg2 + 0x10), 0x20);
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
    M2C_UNK AllocLinkBuffer(M2C_UNK, M2C_UNK);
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

    ptr = (void *)AllocLinkBuffer(size + 0x10, 0x20);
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
