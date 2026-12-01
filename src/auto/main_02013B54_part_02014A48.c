/* Split from main_02013B54.c; original range 0x02014A48–0x02014B34. */
#include "common.h"
#include "wfc.h"
typedef struct { u8 low:4; u8 high:4; } Packet14564;

/* Submit the local player's user info to the WFC firmware as command 20 request
 * 2: the user type (0..3) and, unless that type is 0, the 0x50-byte display name
 * to announce. Refuses until the command channel is open, flushes the name out
 * of the data cache, then posts the type and the name. Returns 2 once queued. */
s32 WFC_SubmitUserInfo(M2C_UNK channelHandler, u32 userType, s32 name);

/* Submit the local player's match settings (mode, sub-mode and display name) to
 * the WFC server as command 39 request 3: refuse unless the command channel is
 * open and the mode is one of 0..3, flush the name out of the data cache, then
 * post the mode, the name and the sub-mode.  Returns 2 once the request is
 * queued. */
s32 WFC_SubmitMatchSettings(M2C_UNK channelHandler, u32 mode, s32 subMode, s32 name);

/* Submit a download-play data block to the WFC channel: require the channel to be
 * in one of the states this request may be sent from, copy the caller's block
 * into the shared request buffer and hand it to the WFC driver as command 24. */
s32 WFC_SubmitDownloadData(s32 channelParam, void *data, u32 length, s32 sendCode, u16 sequence, u8 flags);

/* Tell the WFC firmware whether this console is the match's parent (host) via
 * command WFC_CMD_PARENT request 1.  Download play posts 1 (host), the online
 * session 0.  Refuses until the command channel is open and the flag is 0 or 1;
 * returns the channel's error, or WFC_CMD_OK once the request is queued. */
s32 WFC_SubmitParentMode(M2C_UNK channelHandler, s32 parentMode);

/* Post the WFC connection request (command WFC_CMD_CONNECT, request 4) with its
 * four connection parameters. Refuses until the command channel is open; returns
 * the channel's error, or WFC_CMD_OK once the request is queued. */
s32 WFC_SubmitConnectRequest(M2C_UNK channelHandler, M2C_UNK arg1, M2C_UNK arg2, s32 arg3, u16 arg4);

/* Queue a channel occupancy measurement while the wireless manager is idle. */
s32 WFC_MeasureChannel(s32 callback, s16 ccaMode, s16 edThreshold, s16 channel, u16 measureTime);

/* Switch the link's download-transfer mode through WFC command 0x21: refuse
 * until the link is in one of the states the request may be sent from, install
 * `callback` as the command's completion handler and post the download flag.
 * Returns the channel's error, or WFC_CMD_OK once the request is queued. */
s32 WFC_SubmitDownloadMode(M2C_UNK callback, s32 downloadMode);

/* Set the multiboot match's event callback in the match work area, with
 * interrupts off so the link task cannot see a half-written pointer. */
void Mb_SetMatchEventCallback(void (*callback)(s32, s32, void *));

#pragma opt_strength_reduction off
/* Returns a copy of player `player`'s multiboot info block, or NULL when the
 * match work area is gone or the player id is not a valid one.  The copy is
 * made with interrupts off so the block cannot change under the caller. */
void *MultiBoot_GetPlayerInfo(s32 player);
#pragma opt_strength_reduction reset
/* True while the multiboot match work area is live and player `player` has
 * finished its setup (its slot state is MB_PLAYER_STATE_READY). */
s32 Mb_IsPlayerReady(s32 player);

/* Notes that player `player` has acknowledged a step of the multiboot match
 * setup (phase 0..3): only if the player is in the expected state does its
 * per-player pending value change. Returns 1 when it did. */
s32 Mb_AckPlayerPhase(s32 player, u32 phase);

/* Store player `player`'s multiboot state and dispatch the matching event to the
 * work area's command callback: the state is only written for a valid player but
 * the event is dispatched either way. */
void Mb_SetPlayerState(s32 player, s32 state, M2C_UNK packet);

/* Run the match's multiboot event callback (installed by
 * Mb_SetMatchEventCallback) for `player` with one of the MB_EVENT_* events,
 * passing `packet` along; nothing happens while no callback is installed. */
M2C_UNK Mb_DispatchPlayerEvent(s32 player, s32 event, M2C_UNK packet);

#pragma opt_scheduling off
#pragma opt_common_subs off
void func_020140c4(s32 a, void *b);
#pragma opt_scheduling on
#pragma opt_common_subs on
void MultiBoot_HandlePlayerPacket(void *arg0,u16 n);
#pragma opt_strength_reduction reset
/* Group-start event: forgets each active group's pending chunk transfer, then
   hands every player's queued multiboot message to the packet handler. */
void ProcessGroupStartMessages(s32 batch) {
 extern s32 gMbWork; extern s32 gGroupChunkPendingMask;
 void *MultiBoot_FindPlayerMessage(s32,u16); void MultiBoot_HandlePlayerPacket(void *,u16);
 u16 i; void *p;
 for(i=0;i<16;i++) {
 p=(void *)(gMbWork+i*MB_GROUP_STRIDE);
 if(M2C_FIELD(p,u8 *,MB_GROUPS+MB_GROUP_ACTIVE)) M2C_FIELD(p,u16 *,MB_GROUPS+MB_GROUP_CHUNK_GOAL)=0;
 }
 gGroupChunkPendingMask=0;
 for(i=1;i<=15;i++) {
 p=MultiBoot_FindPlayerMessage(batch,i);
 if(p && M2C_FIELD(p,u16 *,0)!=0xffff && M2C_FIELD(p,u16 *,0)!=0) MultiBoot_HandlePlayerPacket(p,i);
 }
}

/* Send a bare multiboot control command (only its type byte set) to every player
 * in `playerMask`: serialize the command into the work area's outgoing command
 * buffer and send the resulting 6-byte packet. */
void Mb_SendPlayerCommand(u8 command, u16 playerMask) {
 void SerializeCommand(u8 *,s32); s32 SendMatchPacket(s32,s32,s32);
 extern s32 gMbWork;
 u8 packet[8];
 packet[0]=command;
 SerializeCommand(packet,gMbWork);
 SendMatchPacket(6,playerMask,gMbWork);
}

