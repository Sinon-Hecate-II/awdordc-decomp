/* Split from main_02012B70.c; original range 0x02012B70–0x02012FAC. */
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
s32 WFC_SendCommand23(s32 callback, void *payload) {
void *WFC_GetInfoBlock(); s32 WFC_CheckReady(void *); s32 WFC_SetChannelParam(s32,s32); void CpuFill(s32,void *,s32); void MIi_CpuCopy32(void *,void *,s32); s32 WFC_SendCommandPacket(void *,s32);
u32 packet[8]; s32 result;
result=WFC_CheckReady(WFC_GetInfoBlock()); if(result) return result;
WFC_SetChannelParam(0x23,callback); CpuFill(0,packet,0x20);
*(u16 *)packet=0x23; MIi_CpuCopy32(payload,&packet[1],0x1c);
result=WFC_SendCommandPacket(packet,0x20); if(!result) result=2; return result;
}

/* Install (event 0) or remove (event 1) the link's event notification handler
 * `callback` through a WFC command 0x23 link-event request.  Returns the Wi-Fi
 * result (2 once the request is queued). */
s32 WFC_SetLinkEvents(s32 callback, s16 event) {
    void CpuFill(s32, void *, s32);
    WfcLinkEventRequest request;
    CpuFill(0, &request, sizeof(request));
    request.command = WFC_LINK_EVENT_COMMAND;
    request.event = event;
    request.eventMirror = event;
    return WFC_SendCommand23(callback, &request);
}

/* Queue a WFC data-send event for `len` bytes at `buf`: refuse when the link is
   not up or not ready, when the buffer is null, oversized, empty or the link's
   own receive buffer, write the buffer back to memory, then post the event. */
s32 WFC_SendChannelData(s32 a,s32 b,void *buf,u32 len,u16 c,u16 d,u16 e) {
void *WFC_GetInfoBlock(void);s32 WFC_CheckChannelState(s32,s32);s32 DC_InvalidateRange(s32,s32);void DC_CleanRange(void *,u32);s32 WFC_SendCommand(s32,s32);
u16 ready=1;void *link=M2C_FIELD(WFC_GetInfoBlock(),void **,4);s32 r;
r=((s32 (*)(s32,s32,s32))WFC_CheckChannelState)(2,9,10);if(r)return r;
DC_InvalidateRange((s32)link+0x3c,2);DC_InvalidateRange((s32)link+0x188,2);
if(M2C_FIELD(link,u16 *,0x188)==0){
DC_InvalidateRange((s32)link+0x182,2);ready=M2C_FIELD(link,u16 *,0x182);DC_InvalidateRange((s32)link+0x86,2);
}
if(!buf)return 6;if(!ready)return 7;
DC_InvalidateRange((s32)link+0x7c,2);if(buf==M2C_FIELD(link,void **,0x7c))return 6;
if(len>512)return 6;if(len==0)return 6;
DC_CleanRange(buf,len);
r=((s32 (*)(s32,s32,void *,u32,u16,u16,u16,s32,s32))WFC_SendCommand)(15,7,buf,len,c,d,e,a,b);
if(!r)r=2;return r;
}

/* Post WFC command 0x10 (only valid while the link is being torn down) with
 * `callback` as its completion handler.  Returns 3 when the link is not tearing
 * down, or the Wi-Fi result (2 once the command is queued). */
s32 WFC_SendTeardownCommand(s32 callback) {
void *WFC_GetInfoBlock(); s32 WFC_CheckChannelState(s32,s32); s32 DC_InvalidateRange(s32,s32); s32 WFC_SetChannelParam(s32,s32); s32 WFC_SendCommand(s32,s32);
void *info; s32 result;
info=WFC_GetInfoBlock(); result=((s32 (*)(s32,s32,s32))WFC_CheckChannelState)(2,9,10); if(result) return result;
DC_InvalidateRange(M2C_FIELD(info,void **,WFC_INFO_LINK)+WFC_LINK_TEARDOWN,4);
if(M2C_FIELD(M2C_FIELD(info,void **,WFC_INFO_LINK),s32 *,WFC_LINK_TEARDOWN)==0) return 3;
WFC_SetChannelParam(16,callback); result=WFC_SendCommand(16,0); if(!result) result=2; return result;
}

/* Send `length` bytes from `data` over the WFC data channel (command 17): refuse
 * when the link is not in the expected channel state, when it is in the request
 * mode, or when the payload is too small, write the buffer back to memory, then
 * post the command with `param` and the buffer. */
s32 WFC_SendDataBuffer(s32 param, void *data, u32 length) {
void *WFC_GetInfoBlock(); s32 WFC_CheckChannelState(s32,s32); s32 DC_InvalidateRange(s32,s32); void DC_CleanRange(void *,u32); s32 WFC_SetChannelParam(s32,s32); s32 WFC_SendCommand(s32,s32);
void *info; s32 result;
info=WFC_GetInfoBlock(); result=WFC_CheckChannelState(1,8); if(result) return result;
DC_InvalidateRange(M2C_FIELD(info,void **,WFC_INFO_LINK)+16,4);
if(M2C_FIELD(M2C_FIELD(info,void **,WFC_INFO_LINK),s32 *,16)==1) return 3;
if(length<16) return 6; if(!data) return 6;
DC_CleanRange(data,length); WFC_SetChannelParam(17,param); result=((s32 (*)(s32,s32,void *,u32))WFC_SendCommand)(17,2,data,length); if(!result) result=2; return result;
}

/* Submit a WFC request: check the channel is in the expect-state, verify it is up
 * and the payload fits, clean the payload, store the request id as the command's
 * parameter and post command 18 with the 6-byte prefix and the payload. */
s32 WFC_SubmitRequest(s32 requestId,void *header,void *data,u32 length) {
 void *WFC_GetInfoBlock(); s32 WFC_CheckChannelState(s32,s32); s32 DC_InvalidateRange(s32,s32); void DC_CleanRange(void *,u32); s32 WFC_SetChannelParam(s32,s32); s32 WFC_SendCommand(s32,s32); void MI_CpuCopy8(void *,void *,u32);
 u32 prefix[2]; void *info; s32 result;
 info=WFC_GetInfoBlock();result=WFC_CheckChannelState(1,11);if(result)return result;
 DC_InvalidateRange(M2C_FIELD(info,void **,4)+16,4);
 if(M2C_FIELD(M2C_FIELD(info,void **,4),s32 *,16)==0)return 3;
 if(length>1508)return 6;
 DC_CleanRange(data,length);
 WFC_SetChannelParam(18,requestId);
 MI_CpuCopy8(header,prefix,6);
 result=((s32 (*)(s32,s32,u32,u32,void *,u32))WFC_SendCommand)(18,4,prefix[0],prefix[1],data,length);
 if(!result)result=2;return result;
}

/* Submit the WFC link request: check the channel is in the linking state, verify
 * the link can take a request, store `requestId` as the command's parameter and
 * post command 19 with no payload. */
s32 WFC_SubmitLinkRequest(s32 requestId) {
    s32 DC_InvalidateRange(s32, s32);
    s32 WFC_SetChannelParam(s32, s32);
    s32 WFC_SendCommand(s32, s32);
    void *WFC_GetInfoBlock();
    s32 WFC_CheckChannelState(s32, s32);
    s32 result;
    s32 commandResult;
    void *info;

    info = WFC_GetInfoBlock();
    result = WFC_CheckChannelState(1, 0xB);
    if (result != 0) {
        return result;
    }
    DC_InvalidateRange(M2C_FIELD(info, void **, WFC_INFO_LINK) + 0x10, 4);
    if (M2C_FIELD(M2C_FIELD(info, void **, WFC_INFO_LINK), s32 *, 0x10) == 0) {
        return 3;
    }
    WFC_SetChannelParam(0x13, requestId);
    commandResult = WFC_SendCommand(0x13, 0);
    if (commandResult == 0) {
        commandResult = 2;
    }
    return commandResult;
}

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
