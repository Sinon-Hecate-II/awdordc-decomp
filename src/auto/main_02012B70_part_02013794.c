/* Split from main_02012B70.c; original range 0x02013794–0x02013B54. */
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

s32 func_02013248(s32 arg0, void *arg1, void *arg2);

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
void WFC_ChildChannelHandler(void *event) {
    void CopyU16(void *, void *, u32);
    s32 WFC_GetLocalPlayerIndex(void);
    void *state = M2C_FIELD(event, void **, WFC_EVENT_RECV_OBJECT);
    u32 length;
    u16 mask;
    u16 *data;
    s32 playerIndex;
    if (!state) return;
    if (M2C_FIELD(event, u16 *, WFC_EVENT_RESULT) == 0) {
        switch ((s32) M2C_FIELD(event, u16 *, WFC_EVENT_COMMAND)) {
        case 7:
        case 9:
        case 25:
        case 26:
            break;
        case 21:
            data = M2C_FIELD(event, u16 **, WFC_EVENT_DATA);
            length = M2C_FIELD(event, u16 *, WFC_EVENT_LENGTH);
            mask = *data;
            playerIndex = WFC_GetLocalPlayerIndex();
            if (length != M2C_FIELD(state, u16 *, WFC_CH_TRANSFER_LEN)) {
                if (length > WFC_CH_SLOT_SIZE) length = WFC_CH_SLOT_SIZE;
            }
            if (length < 4) return;
            if (!(mask & (1 << playerIndex))) return;
            CopyU16(data, state + (M2C_FIELD(state, u16 *, WFC_CH_SLOT_INDEX) << 9), length);
            M2C_FIELD(state + M2C_FIELD(state, u16 *, WFC_CH_SLOT_INDEX) * 2, u16 *, WFC_CH_SENT_SEQUENCE) = (s32) M2C_FIELD(event, u16 *, WFC_EVENT_SEQUENCE) >> 1;
            M2C_FIELD(state, u16 *, WFC_CH_SLOT_INDEX) = (M2C_FIELD(state, u16 *, WFC_CH_SLOT_INDEX) + 1) & 3;
            break;
        }
    } else M2C_FIELD(state, u16 *, WFC_CH_SEND_STATE) = WFC_CH_STATE_FAILED;
}

/* Stores a player's received payload into the channel's current transfer slot:
 * the payload goes to that player's copy of the slot's data; a null `src` zeroes
 * the copy instead. The player is then marked present in the slot and cleared
 * from the set of players the slot still misses. The host channel may hand the
 * data to the next slot when the current one is not marked for the player. */
void WFC_StoreReceiveData(void *state,u32 index,void *src) {
 void CopyU16(void *,void *,u32);void FillU16(s32,void *,u32);s32 OS_DisableInterrupts(void);void OS_RestoreInterrupts(s32);
 u16 playerBit=1<<index; u16 slot; void *dst; s32 irq;
 if(!(M2C_FIELD(state,u16 *,WFC_CH_PLAYER_MASK)&playerBit))return;
 slot=M2C_FIELD(state,u16 *,WFC_CH_SLOT_INDEX);
 if(!(((u16 (*)[256])state)[slot][0]&playerBit)) {
 if(M2C_FIELD(state,u16 *,WFC_CH_PARENT_MODE)!=1)return;
 slot=(slot+1)&3;
 if(!(M2C_FIELD(state,u16 *,slot<<9)&playerBit))return;
 }
 dst=(void *)WFC_PlayerDataOffset(state,M2C_FIELD(state,u16 *,WFC_CH_PLAYER_MASK),(s32)&((u16 (*)[256])state)[slot][2],index);
 if(src)CopyU16(src,dst,M2C_FIELD(state,u16 *,WFC_CH_PAYLOAD_LEN));
 else FillU16(0,dst,M2C_FIELD(state,u16 *,WFC_CH_PAYLOAD_LEN));
 irq=OS_DisableInterrupts();
 M2C_FIELD(state,u16 *,slot<<9)&=~playerBit;
 ((u16 (*)[256])((u8 *)state+2))[slot][0]|=playerBit;
 OS_RestoreInterrupts(irq);
}

/* Post the next slot of the WFC receive ring: when the slot currently being
 * received into is still free, clear the next slot, mark the freed slot ready
 * to be sent to every connected peer, advance the ring and submit a new
 * receive on the freed slot. dropSelf clears the self bit so the slot is not
 * looped back. */
void WFC_PostReceive(void *state, s32 dropSelf) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    s32 WFC_GetConnectedPeerMask(void);
    void FillU16(s32, void *, u32);
    s32 savedIrq = OS_DisableInterrupts();
    s32 freeSlot, nextSlot, curSlot, peerMask, result;
    if (((u16 (*)[256])state)[M2C_FIELD(state, u16 *, 0x808)][0] == 0) {
        peerMask = WFC_GetConnectedPeerMask();
        curSlot = M2C_FIELD(state, u16 *, 0x808);
        nextSlot = (curSlot + 1) & 3;
        if (M2C_FIELD(state, u16 *, 0x818) == 1) freeSlot = (nextSlot + 1) & 3;
        else freeSlot = nextSlot;
        FillU16(0, state + (freeSlot << 9), 512);
        ((u16 (*)[256])state)[freeSlot][0] = M2C_FIELD(state, u16 *, 0x80e) & (peerMask | 1);
        M2C_FIELD(state, u16 *, 0x808) = nextSlot;
        ((u16 (*)[256])state)[curSlot][0] = M2C_FIELD(state, u16 *, 0x80e);
        if (dropSelf == 1) ((u16 (*)[256])state)[curSlot][0] &= ~1;
        OS_RestoreInterrupts(savedIrq);
        result = WFC_SendChannelData((s32)WFC_OnChannelSendComplete, (s32)state, state + (curSlot << 9), M2C_FIELD(state, u16 *, 0x814), (u16)(M2C_FIELD(state, u16 *, 0x80e) & peerMask), M2C_FIELD(state, u16 *, 0x816), 1);
        if (result == 7) {
            M2C_FIELD(state + curSlot * 2, u16 *, 0x800) = 0xffff;
            M2C_FIELD(state, u16 *, 0x80a) = (M2C_FIELD(state, u16 *, 0x80a) + 1) & 3;
            return;
        }
        if (result == 0 || result == 2) return;
        M2C_FIELD(state, u16 *, 0x81c) = 5;
    } else OS_RestoreInterrupts(savedIrq);
}

#pragma scheduling off
/* Address of player `playerIndex`'s data block in the WH data-sharing block, or 0
 * when the player is not both taking part (WH_DS_PLAYER_MASK) and known
 * (WH_DS_KNOWN_MASK). */
s32 WFC_GetPlayerData(void *state, void *players, s32 playerIndex) {
u16 playerMask=M2C_FIELD(players,u16 *,WH_DS_PLAYER_MASK); u16 knownMask=M2C_FIELD(players,u16 *,WH_DS_KNOWN_MASK);
u32 playerBit=1u<<playerIndex;
if(!state) return 0; if(!players) return 0;
if(!(playerMask & playerBit)) return 0;
if(!(knownMask & playerBit)) return 0;
return WFC_PlayerDataOffset(state,playerMask,(s32)players+WH_DS_DATA,playerIndex);
}
#pragma scheduling reset
/* Return the address inside a channel state's player-data block at
 * `playerDataBase` of the copy that belongs to player `playerIndex`: the block
 * holds one WFC_CH_PAYLOAD_LEN-byte copy per connected player, in player order,
 * so the index's copy follows one copy for each player of `playerMask` below it. */
s32 WFC_PlayerDataOffset(void *state, s32 playerMask, s32 playerDataBase, s32 playerIndex) {
    s32 CountBits(s32);
    return (M2C_FIELD(state, u16 *, WFC_CH_PAYLOAD_LEN) * CountBits(playerMask & ((1 << playerIndex) - 1))) + playerDataBase;
}

/* Open the WH key-sharing channel: every player slot takes part, each transfers a
 * two-byte key, and the channel runs in parent mode. */
void WFC_StartChannel(M2C_UNK channelState, M2C_UNK channelIndex) {
    M2C_UNK WFC_OpenChannel(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    WFC_OpenChannel(channelState, channelIndex, WH_KEY_CHANNEL_MASK, WH_KEY_CHANNEL_PAYLOAD, 1);
}

/* Close the WFC channel given by `channel` and return WFC_CloseChannel's status. */
s32 WFC_CloseChannelThunk(void *channel) {
    return WFC_CloseChannel(channel);
}
