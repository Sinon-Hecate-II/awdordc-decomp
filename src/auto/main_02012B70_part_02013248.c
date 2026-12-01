/* Split from main_02012B70.c; original range 0x02013248–0x02013590. */
#include "common.h"
#include "wfc_channel.h"
#include "ov001_wh.h"
#pragma push
#pragma optimization_level 0
static inline u16 InitTransferState(s32 buffer,s32 channel,s32 flags,s32 count,s32 option,s32 mode) {
u16 *p=(u16 *)(buffer+0x800);
u16 bits;
p[4]=0;p[5]=0;p[6]=0;p[8]=count;p[11]=channel;p[7]=0;
bits=flags|(1<<mode);
p[12]=option!=0;p[7]=bits;
return bits;
}
#pragma pop


/* Queue WFC command 0x23: install `callback` as its completion handler (the ov009
 * link overlay's link-event toggle), then send the 0x20-byte packet made of the
 * 0x23 command word followed by the 0x1c-byte `payload`.  Returns the Wi-Fi result
 * (2 once queued). */
s32 WFC_SendCommand23(s32 callback, void *payload);

/* Install (event 0) or remove (event 1) the link's event notification handler
 * `callback` through a WFC command 0x23 link-event request.  Returns the Wi-Fi
 * result (2 once the request is queued). */
s32 WFC_SetLinkEvents(s32 callback, s16 event);

/* Queue a WFC data-send event for `len` bytes at `buf`: refuse when the link is
   not up or not ready, when the buffer is null, oversized, empty or the link's
   own receive buffer, write the buffer back to memory, then post the event. */
s32 WFC_SendChannelData(s32 a,s32 b,void *buf,u32 len,u16 c,u16 d,u16 e);

/* Post WFC command 0x10 (only valid while the link is being torn down) with
 * `callback` as its completion handler.  Returns 3 when the link is not tearing
 * down, or the Wi-Fi result (2 once the command is queued). */
s32 WFC_SendTeardownCommand(s32 callback);

/* Send `length` bytes from `data` over the WFC data channel (command 17): refuse
 * when the link is not in the expected channel state, when it is in the request
 * mode, or when the payload is too small, write the buffer back to memory, then
 * post the command with `param` and the buffer. */
s32 WFC_SendDataBuffer(s32 param, void *data, u32 length);

/* Submit a WFC request: check the channel is in the expect-state, verify it is up
 * and the payload fits, clean the payload, store the request id as the command's
 * parameter and post command 18 with the 6-byte prefix and the payload. */
s32 WFC_SubmitRequest(s32 requestId,void *header,void *data,u32 length);

/* Submit the WFC link request: check the channel is in the linking state, verify
 * the link can take a request, store `requestId` as the command's parameter and
 * post command 19 with no payload. */
s32 WFC_SubmitLinkRequest(s32 requestId);

#pragma push
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 WFC_OpenChannel(s32 buffer,s32 channel,s32 flags,s32 count,s32 option);
#pragma pop
/* Close a WFC channel state object: detach its event handler and clear its player
 * mask and send state so the library stops using the channel. Returns 6 when there
 * is no object and 3 when the channel was already closed. */
s32 WFC_CloseChannel(void *channel);

s32 func_02013248(s32 arg0, void *arg1, void *arg2) {
    s32 WFC_CheckChannelState(s32, s32);
    s32 WFC_GetLocalPlayerIndex(void);
    s32 WFC_GetConnectedPeerMask(void);
    s32 WFC_SendChannelData(s32, s32, void *, u32, u16, u16, u16);
    void CopyU16(void *, void *, u32);
    void WFC_StoreReceiveData(void *, u32, void *);
    void WFC_PostReceive(void *, s32);
    void WFC_OnChannelSendComplete(void *);
    s32 r5;
    s32 r4;
    s32 r7;
    s32 r6;
    s32 r11;
    s32 r10 = arg0;
    s32 r9 = arg1;
    s32 r8 = arg2;
    s32 ret, state;
    u16 *slot;

    ret = ((s32 (*)(s32, s32, s32))WFC_CheckChannelState)(2, 9, 10);
    if (ret != 0) return ret;
    if (r10 == 0) return 6;
    if (r9 == 0) return 6;
    if (r8 == 0) return 6;
    r5 = WFC_GetLocalPlayerIndex();
    if (r5 == 0) r4 = WFC_GetConnectedPeerMask();
    state = M2C_FIELD(r10, u16 *, 0x81c);
    if (state == 5) return 1;
    if (state != 1 && state != 4) return 3;
    r7 = 5;
    if (r5 == 0) {
        r5 = 0;
        r11 = 0;
        if (state == 4) {
            M2C_FIELD(r10, u16 *, 0x81c) = 1;
            r6 = (M2C_FIELD(r10, u16 *, 0x808) + 3) & 3;
            ret = WFC_SendChannelData((s32)WFC_OnChannelSendComplete, r10, (void *)(r10 + (r6 << 9)), M2C_FIELD(r10, u16 *, 0x814), (u16)(M2C_FIELD(r10, u16 *, 0x80e) & r4), M2C_FIELD(r10, u16 *, 0x816), 1);
            if (ret == 7) {
                M2C_FIELD((void *)(r10 + (r6 << 1)), u16 *, 0x800) = 0xffff;
                M2C_FIELD(r10, u16 *, 0x80a) = (u16)((M2C_FIELD(r10, u16 *, 0x80a) + 1) & 3);
            } else if (ret != 0 && ret != 2) {
                M2C_FIELD(r10, u16 *, 0x81c) = 5;
                return 1;
            }
        }
        if (M2C_FIELD(r10, u16 *, 0x80c) != M2C_FIELD(r10, u16 *, 0x80a)) {
            r6 = M2C_FIELD(r10, u16 *, 0x80c);
            M2C_FIELD((void *)(r10 + (r6 << 9)), u16 *, 0) = (u16)(M2C_FIELD((void *)(r10 + (r6 << 9)), u16 *, 0) | 1);
            CopyU16((void *)(r10 + (M2C_FIELD(r10, u16 *, 0x80c) << 9)), r8, 0x200);
            M2C_FIELD(r10, u16 *, 0x81a) = M2C_FIELD((void *)(r10 + (M2C_FIELD(r10, u16 *, 0x80c) << 1)), u16 *, 0x800);
            M2C_FIELD(r10, u16 *, 0x80c) = (u16)((M2C_FIELD(r10, u16 *, 0x80c) + 1) & 3);
            r5 = 1;
            r7 = 0;
            if (M2C_FIELD(r10, u16 *, 0x818) == 0 && r4 != 0 && M2C_FIELD((void *)(r10 + (M2C_FIELD(r10, u16 *, 0x808) << 9)), u16 *, 0) == 1)
                r11 = r5;
        }
        WFC_PostReceive(r10, 0);
        if (r5 != 0) {
            WFC_StoreReceiveData(r10, 0, r9);
            if (M2C_FIELD(r10, u16 *, 0x818) == 0) WFC_PostReceive(r10, r11);
        }
    } else {
        r6 = 0;
        if (state == 4) {
            M2C_FIELD(r10, u16 *, 0x81c) = 1;
            r6 = 1;
        } else if (M2C_FIELD(r10, u16 *, 0x80c) != M2C_FIELD(r10, u16 *, 0x808)) {
            slot = (u16 *)(r10 + (M2C_FIELD(r10, u16 *, 0x80c) << 9));
            if ((*slot & 1) == 0) {
                *slot = (u16)(*slot | 1);
            } else {
                CopyU16(slot, r8, 0x200);
                M2C_FIELD(r10, u16 *, 0x81a) = M2C_FIELD((void *)(r10 + (M2C_FIELD(r10, u16 *, 0x80c) << 1)), u16 *, 0x800);
                M2C_FIELD(r10, u16 *, 0x80c) = (u16)((M2C_FIELD(r10, u16 *, 0x80c) + 1) & 3);
                r7 = 0;
                r6 = 1;
            }
        }
        if (r6 != 0) {
            slot = (u16 *)(r10 + (M2C_FIELD(r10, u16 *, 0x80a) << 9));
            CopyU16(r9, (u8 *)slot + 0x20, M2C_FIELD(r10, u16 *, 0x810));
            ret = WFC_SendChannelData((s32)WFC_OnChannelSendComplete, r10, (u8 *)slot + 0x20, M2C_FIELD(r10, u16 *, 0x810), M2C_FIELD(r10, u16 *, 0x80e), M2C_FIELD(r10, u16 *, 0x816), 1);
            M2C_FIELD(r10, u16 *, 0x80a) = (u16)((M2C_FIELD(r10, u16 *, 0x80a) + 1) & 3);
            if (ret != 0 && ret != 2) {
                M2C_FIELD(r10, u16 *, 0x81c) = 5;
                r7 = 1;
            }
        }
    }
    return r7;
}

/* Send-completion callback of a WFC channel: ignore events that are not for a
 * set-up channel; record the slot's start sequence when the parent's send went
 * through, rewind the slot when the receiver had no room, and mark the channel
 * failed on any other result. */
void WFC_OnChannelSendComplete(void *event);

void WFC_ParentChannelHandler(void *p);

/* Channel callback of a joining (child) peer: on a data event (command 21) it copies
 * the peer's payload into the ring's current receive slot when the slot's mask has
 * this player's bit, stamps the slot's start sequence and advances the ring; any
 * event that carries a nonzero result marks the channel failed. */
void WFC_ChildChannelHandler(void *event);

/* Stores a player's received payload into the channel's current transfer slot:
 * the payload goes to that player's copy of the slot's data; a null `src` zeroes
 * the copy instead. The player is then marked present in the slot and cleared
 * from the set of players the slot still misses. The host channel may hand the
 * data to the next slot when the current one is not marked for the player. */
void WFC_StoreReceiveData(void *state,u32 index,void *src);

/* Post the next slot of the WFC receive ring: when the slot currently being
 * received into is still free, clear the next slot, mark the freed slot ready
 * to be sent to every connected peer, advance the ring and submit a new
 * receive on the freed slot. dropSelf clears the self bit so the slot is not
 * looped back. */
void WFC_PostReceive(void *state, s32 dropSelf);

#pragma scheduling off
/* Address of player `playerIndex`'s data block in the WH data-sharing block, or 0
 * when the player is not both taking part (WH_DS_PLAYER_MASK) and known
 * (WH_DS_KNOWN_MASK). */
s32 WFC_GetPlayerData(void *state, void *players, s32 playerIndex);
#pragma scheduling reset
/* Return the address inside a channel state's player-data block at
 * `playerDataBase` of the copy that belongs to player `playerIndex`: the block
 * holds one WFC_CH_PAYLOAD_LEN-byte copy per connected player, in player order,
 * so the index's copy follows one copy for each player of `playerMask` below it. */
s32 WFC_PlayerDataOffset(void *state, s32 playerMask, s32 playerDataBase, s32 playerIndex);

/* Open the WH key-sharing channel: every player slot takes part, each transfers a
 * two-byte key, and the channel runs in parent mode. */
void WFC_StartChannel(M2C_UNK channelState, M2C_UNK channelIndex);

/* Close the WFC channel given by `channel` and return WFC_CloseChannel's status. */
s32 WFC_CloseChannelThunk(void *channel);
