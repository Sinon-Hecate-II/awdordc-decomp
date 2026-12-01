/* Split from main_02012B70.c; original range 0x02012FAC–0x02013200. */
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
s32 WFC_OpenChannel(s32 buffer,s32 channel,s32 flags,s32 count,s32 option) {
s32 WFC_CheckChannelState();s32 WFC_GetLocalPlayerIndex(void);s32 WFC_GetConnectedPeerMask(void);
void MI_CpuFill32(s32,void *,s32);s32 CountBits(s32);s32 WFC_SetChannelHandler(u16,s32,s32);
void WFC_ParentChannelHandler(void *);void WFC_ChildChannelHandler(void *);void WFC_OnChannelSendComplete(void *);
s32 mode,mask=1,result,i,opt;u32 bits;u16 *p;u8 *block;
result=WFC_CheckChannelState(2,9,10);if(result)return result;
if(!buffer)return 6;if((u32)channel>=16)return 6;if(!flags)return 6;
mode=WFC_GetLocalPlayerIndex();if(!mode)mask=WFC_GetConnectedPeerMask();
MI_CpuFill32(0,(void *)buffer,0x820);
p=(u16 *)(buffer+0x800);
p[4]=0;p[5]=0;p[6]=0;p[8]=count;p[11]=channel;p[7]=0;
bits=flags|(1<<mode);
opt=option?1:0;((u16 *)(buffer+0x800))[12]=opt;
bits=(u16)bits;((u16 *)(buffer+0x800))[7]=bits;
result=CountBits(bits);p=(u16 *)(buffer+0x800);
p[9]=result;p[10]=count*result;
if((u32)p[10]>508){p[7]=0;return 6;}
p[10]+=4;p[14]=1;
if(!mode){
for(i=0;i<4;i++)*(u16 *)(buffer+(i<<9))=p[7]&(mask|1);
((s32 (*)(s32,s32,s32))WFC_SetChannelHandler)(channel,(s32)WFC_ParentChannelHandler,buffer);
p=(u16 *)(buffer+0x800);
block=(u8 *)buffer;
for(i=0;i<(p[12]==1?2:1);i++){
p[4]=(p[4]+1)&3;
result=WFC_SendChannelData((s32)WFC_OnChannelSendComplete,buffer,block,p[10],(u16)(p[7]&mask),p[11],1);
if(result==7){*(u16 *)(buffer+i*2+0x800)=0xffff;p[5]=(p[5]+1)&3;}
else if(result!=0&&result!=2){((u16 *)(buffer+0x800))[14]=5;return 1;}
block+=512;
}
}else{
p[5]=3;((s32 (*)(s32,s32,s32))WFC_SetChannelHandler)(channel,(s32)WFC_ChildChannelHandler,buffer);
}
return 0;
}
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
