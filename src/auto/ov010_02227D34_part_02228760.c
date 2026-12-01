/* Split from ov010_02227D34.c; original range 0x02228760–0x02228A38. */
#include "common.h"
#include "online_link.h"
#include "wfc.h"
M2C_UNK func_ov010_02226a88();
M2C_UNK ClearOnlineEventFlags();
#pragma cplusplus on
class Ov010Callback { public: void run(); };
typedef void (Ov010Callback::*Ov010CallbackFn)();
#pragma cplusplus off

/* NAS callback for a player record received by the ov010 online session:
 * base64-decode the message into a player record, store its name and option
 * bytes in the battle save block's slot `slot`, then pass the message on to
 * the session's installed record callback. */
void func_ov010_02227d34(s32 slot, void *data, char *text, s32 size);

/* Start callback of the ov010 online session's WFC match query: raise the
 * matchmaking flag once matchmaking has begun, unless a net error is pending
 * (then the session is already failing and must not look live). */
void Ov010Online_OnMatchmakingStarted(void);

/* Starts the ov010 online session: does nothing if it is already running,
 * otherwise raises the running flag, stores the owner id and installs the
 * transfer and frame callbacks; if a NAS error is pending, hands it to the
 * installed error handler. */
void Ov010Online_StartSession(s32 owner, s32 arg1);

/* Assigns a receive buffer to each connected peer, skipping the local player. */
void Ov010Online_SetupPeerReceiveBuffers(void);

/* Copy one 0x6C-byte online player record into slot `slotIndex` of the ov010
 * player-records array. */
void SetOnlinePlayerRecord(s32 slotIndex, M2C_UNK source);

/* Host/join match event callback: with no network error and the event not
 * aborted, mark the session running, record the local transport player id, copy
 * the local player status and start the transfer lists; otherwise mark the
 * start failed.  The event is then passed to the running match's callback. */
void Ov010Online_OnHostJoinEvent(s32 error, s32 aborted, s32 data);

/* Score a browsed matchmaking session: 1 plus the score the online session's
 * own score callback gives for session `index` (0 when none is installed), so
 * the connection layer's session filter keeps it unless the app scores it -1. */
s32 Ov010Online_ScoreMatch(s32 index, s32 callbackArg);

/* Handles the online session's start of a battle: lets the installed start
 * callback run the setup (waiting for the other player, or recording the local
 * player id and status before the first transfer), then forwards the start to
 * the session's registered callback. */
void func_ov010_0222807c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

/* Peer-joined callback of the ov010 connection layer: forward the joining
 * peer's `slot` and `data` to the handler the online session installed at
 * OV010_SESSION_PEER_JOINED_CALLBACK, if any. */
void Ov010Online_OnPeerJoined(s32 slot, s32 data);

/* Empty acknowledgment callback handed to RequestMatchStart by
 * Ov010Online_RequestMatchStart; the original build gives it no body. */
void Ov010Online_MatchStartNoop(void);

/* Brings up the ov010 online session: returns 0 when the session is already
 * running (mode 0 raised); otherwise checks the NAS player status in a temporary
 * 0x700-byte buffer, and unless that status is 3 frees it and allocates the
 * session's 0x10e0-byte work block, invalidates it, plays the online start sound
 * (0x5b9) and clears the session's callbacks so the session starts fresh.  The
 * status is returned (3 = not available here). */
s32 Ov010Online_BringUpSession(void);

/* Clear all of the online session's step flags. */
void Ov010Online_ResetStepFlags(void);

/* Replace the session's step-flag word with only step flag `flagIndex`
 * (OV010_FLAG_*) set, e.g. flag 0 (started) when a fresh session is set up. */
void Ov010Online_ReplaceStepFlags(s32 flagIndex);

/* Raise one step flag (OV010_FLAG_*) of the ov010 online session. */
void SetOnlineSessionFlag(s32 flag);

/* Returns 1 when step flag `flag` (OV010_FLAG_*) of the ov010 online session
 * is set, 0 otherwise. */
s32 IsOnlineSessionFlagSet(s32 flag);

/* Clear step-flag bit `flagIndex` (an OV010_FLAG_* index) in the online session's
 * step-flag word and return the new word. */
M2C_UNK Ov010Online_ClearStepFlag(M2C_UNK flagIndex);

/* The pending network error code (0 when none), read through GetNetError; its
 * error detail and type are fetched too but ignored here. */
s32 GetNetErrorCode(void);

/* Entry thunk: fetch the pending network error, forwarding its detail and type
 * output pointers (already in r0/r1) through to GetNetError. */
void GetNetErrorVeneer(s32 *outParam, s32 *outType);

/* Veneer: clear the network error unless it is the fatal code (tail-call thunk). */
void ClearNetErrorVeneer(void);

#pragma optimize_ifs off
s32 func_ov010_0222832c(s32 arg0, s32 arg1);
#pragma optimize_ifs reset
/* Start the ov010 online session's WFC connection: the session is no longer
 * connected, so clear the connected flag, tear the old session blocks down, create
 * the 12-byte connection object and start WFC on the production NAS server. */
void Ov010Online_StartWfcConnection(void);

/* WFC connection start step: while there is no connection object to poll yet,
 * drive the connection update and keep waiting (return 1); once polling can
 * start, mark the online session connected and return 0. */
s32 Ov010Online_WaitForConnection(void);

/* Entry thunk: open the WFC HTTP connection with `timeout` (0 picks the default)
 * for the ov010 online session; returns 1 once the attempt is under way. */
s32 Ov010Online_OpenHttpConnection(s32 timeout);

/* Step the matchmaking HTTP request: return 1 while it is still running, else
 * store the outcome in *outSuccess (1 = matched, 0 = failed) and return 0.
 * The step codes are the WFC_HTTP_STEP_* values PollWfcMatchmakingHttp returns. */
s32 Ov010Online_PollMatchmaking(M2C_UNK *outSuccess);

/* HTTP-connect sprite step: open the WFC HTTP connection with the timeout the
 * sprite stores at +0x34 and, when the connection could not be started, delete
 * the sprite. */
void Ov010HttpConnectSprite_Update(void *sprite);

/* Update of the status sprite shown while the matchmaking HTTP request runs:
 * keep the sprite's animation paused for as long as the request is still
 * running, then resume it once the request has finished. */
void Ov010MatchmakingSprite_Update(void *sprite);

/* Entry thunk: poll the WFC session's shutdown, dropping the result; used by the
 * online label's session-end action. */
void Wfc_PollSessionEndThunk(void);

/* Poll the WFC session for its end: once it has ended, clear the session's
 * connected flag.  Returns 1 while the session is still up, 0 once it ended. */
s32 Ov010Online_PollSessionEnd(void);

/* Create the online reconnect object, owned by `owner`: its class script waits
 * for the old WFC session to end, then starts a new WFC connection and waits for
 * it to come up. */
void CreateOnlineReconnectObject(void *owner);

#pragma push
#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_dead_assignments off
extern "C" void Ov010Online_InitSession(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j) {
    extern M2C_UNK data_ov010_0222c3fc;
    extern M2C_UNK data_ov010_0222f1dc;
    extern M2C_UNK data_ov010_0222c3f0;
    extern M2C_UNK gOv010OnlineSession;
    extern M2C_UNK gLocalPlayerStatus;
    extern M2C_UNK data_ov010_0222efec;
    extern M2C_UNK data_ov010_0222c128;
    extern M2C_UNK gOv010PlayerRecords;
    extern M2C_UNK gOv010SessionStateClass;
    extern M2C_UNK gOv010SessionStateVtbl;
    extern M2C_UNK gOv010ConnectionClass;
    extern M2C_UNK data_ov010_0222c3a8;
    M2C_UNK Ov010Online_ClearStepFlag(M2C_UNK);
    void Ov010Online_SetErrorHandler(M2C_UNK);
    void *GetProfileSaveBlock(void);
    void *GetBattleSaveBlock(void);
    M2C_UNK SetOnlineTransferStartCallback(M2C_UNK);
    M2C_UNK Ov010_SetPacketCallback(M2C_UNK);
    M2C_UNK Ov010_SetPeerCallback(M2C_UNK);
    M2C_UNK Ov010_SetSlotCallback(M2C_UNK);
    M2C_UNK Ov010_SetStatsCallback(M2C_UNK);
    M2C_UNK Ov010_SetPlayerRecordCallback(M2C_UNK);
    void Ov010_SetSendCallback(M2C_UNK);
    void Ov010_SetReceiveHandler(M2C_UNK);
    void SetOnlineMessageHandler(M2C_UNK);
    s32 GetEarnedRecordTierTotal(void);
    s32 GetRecordRank(void);
    s32 GetFavouriteRecordGroup(void);
    s32 GetFavouriteRecordIndex(void);
    void *CreateSpriteFromClass(void *, s32);
    void MI_CpuFill8(void *, s32, s32);
    void InitNetSession(void *, void *, s32, void *, void *, s32, s32, void *, s32);
    void StartNetLogin(void *, s32, void *, s32);
    void ConstructArray(void *, s32, s32, void *, void *);


    void *GetLocalPlayerName(void);
    void CopyPlayerNameToStatus(void *, void *);
    void MI_CpuFill32(s32, void *, s32);
    void InitPacketAssemblySlot(void *);
    void *FreePacketAssemblySlot(void *);
    extern M2C_UNK gOv010PacketAssemblyClass, data_ov010_0222c3d0;
    void *r4;
    void *obj;
    void *state;
    u8 *p;
    Ov010CallbackFn cc, aa, bb;
    volatile Ov010CallbackFn dd;
    Ov010Online_ClearStepFlag(2);
    Ov010Online_SetErrorHandler(a);
    func_ov010_02226a88();
    r4=GetProfileSaveBlock();
    obj=GetBattleSaveBlock();
    InitNetSession(&data_ov010_0222f1dc,(u8 *)r4+4,0x2b96,&data_ov010_0222c3f0,&data_ov010_0222c3fc,0,0,(u8 *)obj+4,60);
    SetOnlineTransferStartCallback(b);
    Ov010_SetPacketCallback(c);
    Ov010_SetPeerCallback(d);
    Ov010_SetSlotCallback(e);
    Ov010_SetStatsCallback(f);
    Ov010_SetPlayerRecordCallback(g);
    Ov010_SetSendCallback(h);
    Ov010_SetReceiveHandler(i);
    SetOnlineMessageHandler(j);
    ClearOnlineEventFlags();
    state=&gOv010OnlineSession;
    M2C_FIELD(state,s32 *,0x18)=0;
    M2C_FIELD(state,s32 *,0x24)=0;
    MI_CpuFill8(&gLocalPlayerStatus,0,0x1a);
    M2C_FIELD(&gOv010OnlineSession,s8 *,0xfa)=0;
    M2C_FIELD(&gOv010OnlineSession,s8 *,0xfb)=-1;
    M2C_FIELD(&gOv010OnlineSession,s32 *,0xfc)=-1;
    M2C_FIELD(&gOv010OnlineSession,s32 *,0x100)=0x5dc000;
    M2C_FIELD(&gOv010OnlineSession,s8 *,0x104)=-1;
    M2C_FIELD(&gOv010OnlineSession,s8 *,0x105)=-2;
    M2C_FIELD(&gOv010OnlineSession,s8 *,0x106)=-2;
    M2C_FIELD(&gOv010OnlineSession,s8 *,0x107)=-1;
    M2C_FIELD(&gOv010OnlineSession,s8 *,0x108)=-1;
    MI_CpuFill8(&data_ov010_0222efec,0,0x40);
    aa=*(Ov010CallbackFn *)&data_ov010_0222c128;
    bb=aa;
    cc=bb;
    for(p=(u8 *)&gOv010PlayerRecords;p!=(u8 *)&data_ov010_0222f1dc;p+=0x6c) {
        (((Ov010Callback *)p)->*cc)();
    }
    dd=cc;
    CopyPlayerNameToStatus(&gLocalPlayerStatus,GetLocalPlayerName());
    GetEarnedRecordTierTotal();
    M2C_FIELD(&gOv010OnlineSession,u8 *,0x104)=GetRecordRank();
    M2C_FIELD(&gOv010OnlineSession,u8 *,0x105)=GetFavouriteRecordGroup();
    M2C_FIELD(&gOv010OnlineSession,u8 *,0x106)=GetFavouriteRecordIndex();
    M2C_FIELD(&gOv010OnlineSession,s32 *,0x100)=M2C_FIELD(r4,s32 *,0x54);
    StartNetLogin(&gLocalPlayerStatus,0,(void *)Ov010Online_StartSession,0);
    obj=CreateSpriteFromClass(&gOv010SessionStateClass,3);
    if(obj) {
        M2C_FIELD(obj,void **,0)=&gOv010SessionStateVtbl;
        M2C_FIELD(obj,s32 *,0x34)=0;
        MI_CpuFill32(0,(u8 *)obj+0x38,0x10);
    }
    obj=CreateSpriteFromClass(&gOv010ConnectionClass,3);
    if(obj) {
        M2C_FIELD(obj,void **,0)=&data_ov010_0222c3a8;
        M2C_FIELD(obj,s32 *,0x34)=0;
        M2C_FIELD(obj,s32 *,0x38)=0;
        M2C_FIELD(obj,s32 *,0x3c)=0;
        M2C_FIELD(obj,s32 *,0x40)=0;
        M2C_FIELD(obj,u16 *,0x44)=0;
    }
    obj=CreateSpriteFromClass(&gOv010PacketAssemblyClass,3);
    if(obj) {
        M2C_FIELD(obj,void **,0)=&data_ov010_0222c3d0;
        ConstructArray((u8 *)obj+0x34,4,8,(void *)InitPacketAssemblySlot,(void *)FreePacketAssemblySlot);
    }
}
#pragma pop
/* Construct an empty per-peer packet-assembly slot: no bytes assembled and
 * no packet attached. */
void InitPacketAssemblySlot(void *slot);

/* Clear one per-peer packet-assembly slot: free the packet it was assembling
 * (OV010_ASSEMBLY_SLOT_PACKET) and clear the slot.  Returns the slot. */
void *FreePacketAssemblySlot(void *slot);

/* Tear down the ov010 online session: delete its state, connection and packet
 * reassembly screen objects, close the global net session, then clear the
 * session's callbacks and per-peer state (each setter below resets one field)
 * and leave the in-match step. */
void Ov010Online_EndSession(void);

/* Install the online session's transfer-start callback (called with the size of a
 * starting transfer and the destination player id) and return the previous one. */
s32 SetOnlineTransferStartCallback(s32 callback);

/* Install `callback` as the online session's per-received-packet hook
 * (OV010_SESSION_PACKET_CALLBACK) and return the callback it replaces. */
s32 Ov010_SetPacketCallback(s32 callback);

/* Install `handler` as the online session's voice-chat packet handler and return
 * the handler it replaces (0 when none was installed). */
s32 Ov010_SetVoiceChatCallback(s32 handler);

/* Install `callback` as the online session's peer connection event handler
 * (OV010_SESSION_PEER_CALLBACK) and return the handler it replaces. */
s32 Ov010_SetPeerCallback(s32 callback);

/* Install `callback` as the online session's player-slot change handler
 * (OV010_SESSION_SLOT_CALLBACK) and return the handler it replaces. */
s32 Ov010_SetSlotCallback(s32 callback);

/* Install `callback` as the online session's battle-stats callback (called with
 * two player slots to fold one player's stats into the other) and return the
 * callback it replaces. */
s32 Ov010_SetStatsCallback(s32 callback);

/* Install `callback` as the online session's NAS player-record handler (called
 * with a player slot, the raw message, its text and its size) and return the
 * handler it replaces. */
s32 Ov010_SetPlayerRecordCallback(s32 callback);

/* Leave the online network match, then clear the session's running flag. */
void Ov010Online_LeaveNetMatch(void);

/* One per-frame step of the ov010 online transfer sprite: while a packet is
 * still queued, or any remote peer's send slot is busy, the sprite's animation
 * is held on its current frame; once the link is idle it resumes.
 * (1 - 2) is -1, which drops the local player's own bit from the peer mask. */
void Ov010Online_AdvanceTransferSprite(void *sprite);

/* Leave the online match: tell every peer the local player is departing, then
 * create the departure sprite (owned by `owner`) that tears the session down. */
void CreateOnlineDepartureObject(M2C_UNK owner);

/* Entry thunk: disconnect the player/peer whose slot is in r0, forwarding it to
 * DisconnectPeerSlot. */
s32 DisconnectPeerSlotEntry(s32 playerId);

/* Entry thunk: return the ov010 online session's link signal grade, forwarding to
 * WFC_GetLinkSignalLevelThunk. */
void Ov010Online_GetLinkSignalLevel(void);

/* Abort the online session: clear any pending network error, then tear the
 * session down. */
void Ov010Online_AbortSession(void);

/* Tear down the online session's own work: flush its queued packets and reset
 * its objects, hand the session's work block back to the allocator, and clear
 * the session's step flags. */
void Ov010Online_FreeWorkBlock(void);

