/* Split from ov009_02223290.c; original range 0x02223744–0x02223A24. */
#include "common.h"
#include "ov009_link.h"
#include "wfc_channel.h"

/* Submit the Download Play connection data unless the link is already active. */
s32 StartDownloadPlayLinkConnection(void);

/* Handle an event from the Download Play link task: report a dropped link,
 * retry a timing-out player through the link actor, or start the transfer. */
void HandleLinkTaskEvent(void *event);

/* StartLinkTransfer: registers the link event handler on WFC channels 4 and 12,
   then starts the download-play transfer (WFC command 14) of the two link
   buffers, whose lengths are held in gLinkState at +0x34 and +0x14.  Returns 1
   once the transfer is queued, or signals a link error and returns 0. */
s32 StartLinkTransfer(void);

/* Completion callback of the Download Play transfer task that StartLinkTransfer
 * starts: a failed status signals the link error and moves to the error phase, and
 * the task's data-done command (LINK_TASK_CMD_DATA_DONE) marks the link up - it
 * enters the active phase, records this console's player slot, tells the peers
 * about itself and announces the local player again.  The benign statuses 9, 13
 * and 15 and the progress commands 11..13 are ignored. */
void HandleLinkTransferTaskEvent(void *event);

/* Queues one link packet for the players in `playerMask` on a WFC channel
 * (4 or 12), flushing the shared extra transfer buffer first.  Returns 1 when
 * the send was queued; otherwise returns 0, signalling a link error unless the
 * channel was simply not ready (result 7). */
s32 SendLinkChannelData(s32 channel, s32 playerMask, void *packet, s32 length, M2C_UNK completion);

/* WFC completion of a link channel send: a transfer that ended or was dropped
 * by the library (result 0 or 15) goes on to the completion registered with the
 * send, any other result signals the link event. */
void HandleLinkChannelSendResult(void *completion);

/* Hand link packet `packet` to the overlay's registered packet handler, after
 * copying its 12-byte packet header (which reads the header back into memory).
 * Nothing happens when no handler is installed. */
void DispatchLinkPacket(s32 packet, u16 arg1, u16 arg2);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 HandleLinkChannelCommand(u16 arg0,u8 arg1,s32 arg2,u16 arg3) {
void *FindObjectByClass(M2C_UNK *);
M2C_UNK MI_CpuCopy8(s32,s32,s32);
s32 IsLinkHost(void);
u16 GetConnectedPlayers(void);
s8 GetLinkLocalPlayerId(void);
void func_ov009_02224fec(s32,s32,s32,s32,u32,s32);
void *AllocLinkBuffer(u32,s32);
M2C_UNK MI_CpuFill8(void *,s32,s32);
void WriteLinkPacketHeader(void *,u8,u8,u8,s32,u32,u16);
extern M2C_UNK gLinkActorClass,gLinkState,data_ov009_02226980,data_ov009_022269b0;
u8 buffer[12]; void *task; u8 *p;s32 mask;u8 type;u32 size;u16 all;
M2C_UNK (*callback)(u8,s32,u16);
if(arg0==21){
MI_CpuCopy8(arg2,(s32)buffer,12);
p=buffer;
if(M2C_FIELD(p,u32 *,0)==0x5f574c4d){
mask=(u32)(p[5]<<28)>>28;
task=FindObjectByClass(&gLinkActorClass);
if(task) M2C_FIELD(task+mask*4,s32 *,0x3c)=0;
if(IsLinkHost()){
mask=(u16)(M2C_FIELD(p,u16 *,6)^0);mask=(u16)(mask&(-1^(1<<arg1)));
mask=GetConnectedPlayers()&mask;
mask = (u16)(mask & (-1^(1<<GetLinkLocalPlayerId())));
if(mask)func_ov009_02224fec(p[4],(u32)(p[5]<<28)>>28,(u32)(p[5]<<24)>>28,M2C_FIELD(p,u32 *,8)?arg2+12:0,M2C_FIELD(p,u32 *,8),mask);
}
all=M2C_FIELD(p,u16 *,6);
if((all&(1<<GetLinkLocalPlayerId())) && (type=p[4])!=0 && type!=1){
size=M2C_FIELD(p,u32 *,8);
if(type<16){s32 low=(u32)(p[5]<<28)>>28;s32 high=(u32)(p[5]<<24)>>28;
u32 irq=*(volatile u16 *)0x04000208; void *list;void *node; s32 payload;payload=size?arg2+12:0;
*(volatile u16 *)0x04000208=0;
list=(u8 *)&data_ov009_02226980+low*12;
node=AllocLinkBuffer(size+16,32);
if(node==0){u16 old=*(volatile u16 *)0x04000208;*(volatile u16 *)0x04000208=irq;}
else{
MI_CpuFill8(node,0,16);
WriteLinkPacketHeader(node+4,type,low,high,payload,size,all);
if(M2C_FIELD(list,void **,4)==0){M2C_FIELD(list,void **,4)=node;M2C_FIELD(list,void **,0)=node;}
else{M2C_FIELD(M2C_FIELD(list,void **,4),void **,0)=node;M2C_FIELD(list,void **,4)=node;}
M2C_FIELD(list,s32 *,8)++;
{u16 old=*(volatile u16 *)0x04000208;*(volatile u16 *)0x04000208=irq;}
}}else{s32 low=(u32)(p[5]<<28)>>28;s32 high=(u32)(p[5]<<24)>>28;
u32 irq=*(volatile u16 *)0x04000208; void *list;void *node; s32 payload;payload=size?arg2+12:0;
*(volatile u16 *)0x04000208=0;
list=(u8 *)&data_ov009_022269b0+low*12;
node=AllocLinkBuffer(size+16,32);
if(node==0){u16 old=*(volatile u16 *)0x04000208;*(volatile u16 *)0x04000208=irq;}
else{
MI_CpuFill8(node,0,16);
WriteLinkPacketHeader(node+4,type,low,high,payload,size,all);
if(M2C_FIELD(list,void **,4)==0){M2C_FIELD(list,void **,4)=node;M2C_FIELD(list,void **,0)=node;}
else{M2C_FIELD(M2C_FIELD(list,void **,4),void **,0)=node;M2C_FIELD(list,void **,4)=node;}
M2C_FIELD(list,s32 *,8)++;
{u16 old=*(volatile u16 *)0x04000208;*(volatile u16 *)0x04000208=irq;}
}}
}
}}
callback=M2C_FIELD(&gLinkState,M2C_UNK (**)(u8,s32,u16),0x40);
if(callback)callback(arg1,arg2,arg3);
}
#pragma pop
/* Restart the link session after a remote peer stops reporting in (the
 * timed-out player is not needed by the restart). */
void RestartLinkSessionAfterPeerTimeout(u8 player);

void ClearPlayerActive(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4);

/* Deliver the packet a completed link channel transfer carried to the link's
 * registered packet handler: a failed result only signals the link event, and a
 * completion with no payload does nothing. */
void DeliverLinkSendResult(void *completion);

/* Callback of the Download Play link channels 4 and 12: a failed event reports
 * the link error, otherwise the received-data command 21 (with its payload and
 * length) and command 9 (with no payload) go to the link command handler, while
 * the completion commands 7, 25 and 26 are ignored. */
void HandleLinkChannelEvent(void *event);

/* Restart the link session this console hosts: tear the Download Play link down
 * and reset its channel, so the session can start over.  The teardown's
 * completion (HandleLinkHostTeardown) closes the channel when a step fails;
 * returns 0 when the teardown itself cannot be queued. */
s32 RestartLinkHostSession(void);

/* Completion of the host session's teardown command: a reported failure signals
 * the link event and closes the channel; otherwise the link's channel is reset
 * (returning it to the ready phase), and closing it is the fallback when that
 * reset cannot be queued. */
void HandleLinkHostTeardown(void *event);

/* Queue the link's WFC reset command (WFC command 9), whose completion goes to
 * HandleLinkResetResult; returns 1 once queued, or signals the link error and
 * returns 0. */
s32 SendLinkResetCommand(void);

/* Completion handler of the link reset command: a nonzero task state is passed on
 * as the pending link event, otherwise the link moves on to the READY phase so the
 * next setup step can start. */
void HandleLinkResetResult(void *event);

/* Tear the link's session down before it is set up again: put the link in
 * LINK_PHASE_PENDING and post the WFC teardown command, whose completion
 * HandleTeardownSetupResult picks up.  Returns 1 once the command is queued
 * (WFC_CMD_OK, 2); a failure signals the link error and returns 0. */
s32 TeardownLinkAndQueueSetup(void);

/* Completion of the WFC teardown command posted by TeardownLinkAndQueueSetup: a
 * failed teardown (a nonzero status) signals the link event and restarts the
 * session, a good one queues the link's next setup command. */
void HandleTeardownSetupResult(void *result);

/* Queue the link's next setup command, a WFC command whose completion callback
 * FinishLinkSetupCommand continues the state machine: the link is marked pending
 * first; when the command cannot be queued the link error is signalled and the
 * channel closed.  Returns 1 once the command is queued, 0 on failure. */
s32 QueueLinkSetupCommand(void);

/* Completion of the link's setup command: a failed status (a nonzero task
 * state) raises the pending link event, otherwise the link moves on to the
 * READY phase. */
void FinishLinkSetupCommand(void *event);

/* Completion callback of the link-end task: a failed status aborts the link,
 * otherwise the link returns to idle. */
void HandleLinkEndTaskEvent(void *event);

/* Queue the WFC stop command that ends the link session: mark the link pending
 * first, and signal the link error when the command cannot be queued.  Returns 1
 * once the command is queued, 0 on failure. */
s32 SendLinkStopCommand(void);

/* Completion of the WFC stop command queued by SendLinkStopCommand: a failed
 * stop signals the link event and moves the link to the error phase; a successful
 * one makes the link ready for the next setup step. */
void FinishLinkStopCommand(void *event);

#pragma opt_common_subs off
/* Set or clear the link's download-transfer mode (LINK_STATE_FLAG_DOWNLOAD) and
 * hand the resulting flag to the WFC link command; a command result other than
 * 2 or 3 signals a link error.  Returns 1 when the command was queued. */
s32 SetLinkDownloadMode(s32 download);
#pragma opt_common_subs reset
/* Completion of the WFC download-mode command submitted by SetLinkDownloadMode:
 * a nonzero task status is passed on as the link event and moves the link to
 * the error phase. */
void HandleLinkDownloadModeEvent(void *event);

/* Submit the link's download-play data block: send the payload with the transfer
 * code, the header's sequence word and the download flag; WFC results 2 and 3
 * mean the request was queued. */
s32 SubmitLinkDownloadData(void);

/* Download Play data event: a status other than 0 or 1 means the transfer
 * failed, so signal it and move on to the error phase. */
void HandleLinkDownloadDataEvent(void *event);

/* Add a user of the link's event notifications: bump the listener count at
 * gLinkState+0 and, when it is the first user, install the handler
 * HandleLinkEventsAdded through WFC command 0x23 (mode 0).  Returns 1 once the
 * listener is installed, or signals a link error and returns 0. */
s32 AddLinkEventListener(void);

/* Completion of the WFC event-notification install command (command 0x23, mode 0)
 * queued by AddLinkEventListener: a nonzero task status is passed on as the link
 * event and moves the link to the error phase. */
void HandleLinkEventsAdded(void *event);

/* Drop one user of the link's event notifications: decrement the listener count
 * and, with the last user gone, uninstall the handler through WFC command 0x23
 * (mode 1).  Returns 1 while listeners remain or once it is uninstalled, or
 * signals a link error and returns 0 when the command is not queued. */
s32 RemoveLinkEventListener(void);

/* Completion of the WFC event-notification uninstall command (command 0x23, mode 1)
 * queued by RemoveLinkEventListener: a nonzero task status is passed on as the link
 * event and moves the link to the error phase. */
void HandleLinkEventsRemoved(void *event);

/* Set the send code (the transfer id handed to WFC) of the link's download
 * transfer (LINK_STATE_DOWNLOAD_CODE). */
void SetLinkDownloadCode(s32 code);

/* Store the local player's name in the Download Play connection request's
 * extra-data block: copy at most LINK_CONNECTION_NAME_SIZE bytes and zero the
 * remainder of the name area. */
void SetLinkPlayerName(s32 name,u32 length);

/* Stage a buffer as this console's local-player record: copy it into the payload
 * area of gLinkLocalPlayerInfo, point the link's download-play data at that block
 * and set the transfer header's length to the full announce record size. */
void StageLinkLocalPlayerRecord(s32 src, s32 size);

/* Announce this console's player record to the link: the host first publishes its
 * record as the download data, then, once the link is up, the local player's
 * record is stored in its slot and broadcast as LINK_MSG_PLAYER_ANNOUNCE. */
s32 AnnounceLinkPlayer(void);

/* While this console is a guest in an active link, ask the host (player slot 0)
 * for the connected-player mask again. */
void RequestConnectedPlayers(void);

/* Return this console's link player record (gLinkLocalPlayerInfo), the
 * LINK_PLAYER_ANNOUNCE_SIZE-byte slot the link announces and stores. */
M2C_UNK *GetLinkLocalPlayerInfo(void);

/* Return player slot `player`'s record when the link lists it as connected and its
 * slot flag still says it holds a player, otherwise NULL. */
s32 GetActiveLinkPlayerSlot(s32 player);

/* The gLinkPlayers slot belonging to player `player`. */
s32 GetLinkPlayerSlot(s32 player);

/* Copy the local link player's record (the LINK_PLAYER_SLOT_RECORD bytes of the
 * local announce block) into `dest` for `length` bytes.  Returns `dest`, or 0 when
 * there is no local player info. */
s32 CopyLinkLocalPlayerRecord(s32 dest, M2C_UNK length);

/* The 0x40-byte player record of the connected player in link slot `player`,
 * or NULL when that slot has no connected player. */
s32 GetActiveLinkPlayerRecord(s32 player);

/* Copy the LINK_PLAYER_SLOT_RECORD bytes of an active player's link record into
 * `dest` for `length` bytes; `dest` is returned, or 0 when the player slot is not
 * active. */
s32 CopyActiveLinkPlayerRecord(s32 player, s32 dest, s32 length);

/* Set the handler the overlay's general WFC events are forwarded to
 * (LINK_STATE_EVENT_HANDLER) and return the previous one. */
s32 SetLinkEventHandler(s32 handler);

/* The Download Play link's status value (the WFC link status used to pick the
 * link signal sprite). */
u16 GetLinkStatusValue(void);

/* Set the mask of player slots with a live link connection in the link
 * session block (LINK_SESSION_CONNECTED_PLAYERS). */
s32 SetConnectedPlayers(s32 connectedPlayers);

/* The mask of player slots with a live link connection (LINK_SESSION_CONNECTED_PLAYERS). */
u16 GetConnectedPlayers(void);

/* Write the link state machine's phase (LINK_PHASE_*) without the side effects
 * SetLinkPhase runs before and after it. */
void SetLinkPhaseRaw(s32 phase);

/* The link state machine's current phase (a LINK_PHASE_* value). */
s32 GetLinkPhase(void);

/* Which setup the console requested for the link session (LINK_STATE_REQUEST_KIND):
 * 0 = the host session's setup, 1 = the unit-record setup. */
s32 GetLinkRequestKind(void);

/* The result code the link state machine last signalled (0 = success). */
s32 GetLinkResultCode(void);

/* Install `handler` as the link's result handler (LINK_STATE_RESULT_HANDLER)
 * and return the handler it replaces. */
s32 SetLinkResultHandler(s32 handler);

s32 func_ov009_022241dc(void);

