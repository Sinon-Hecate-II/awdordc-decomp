/* Split from ov010_02228D1C.c; original range 0x02229A08–0x02229D0C. */
#include "common.h"
#define ONLINE_USE_INTERRUPT_GUARD
#include "online_link.h"
typedef struct Ov010MemberCall { s32 function; s32 adjustment; } Ov010MemberCall;
static inline void ov010CallMember(void *object, volatile Ov010MemberCall *call) {
s32 adj=call->adjustment;
void *self=(u8 *)object+(adj>>1);
s32 fn;
fn=(adj&1)?*(s32 *)(*(u8 **)self+call->function):call->function;
((void (*)(void *))fn)(self);
}
static inline void ov010CallArray(u8 *first,s32 size,Ov010MemberCall call) {
Ov010MemberCall copy;
u8 *last=first+size;
copy.function=call.function;copy.adjustment=call.adjustment;
while(first!=last) { ov010CallMember(first,&copy); first+=0x6c; }
}
#pragma cplusplus on
class Ov010Callback { public: void run(); };
typedef void (Ov010Callback::*Ov010CallbackFn)();
static inline void ov010MarkActive(Ov010CallbackFn *dest,Ov010CallbackFn *src,u8 *state) { *dest=*src; state[0x107]=1; }
struct Ov010Functor {
 Ov010CallbackFn fn;
 explicit Ov010Functor(Ov010CallbackFn value):fn(value) {}
 void operator()(Ov010Callback *object) const { (object->*fn)(); }
};
static inline Ov010Functor ov010Apply(Ov010Callback *first, Ov010Callback *last, Ov010Functor fn) {
 for (; first != last; first=(Ov010Callback *)((u8 *)first+0x6c)) fn(first);
 return fn;
}
static inline Ov010CallbackFn ov010ForEach(Ov010Callback *first, Ov010Callback *last, Ov010CallbackFn fn) {
 for (; first != last; first = (Ov010Callback *)((u8 *)first + 0x6c)) (first->*fn)();
 return fn;
}
static inline Ov010MemberCall ov010VisitArray(u8 *first,u8 *last,Ov010MemberCall call) {
Ov010MemberCall copy=call;
while(first!=last){ov010CallMember(first,&copy);first+=0x6c;}
return copy;
}
typedef struct Ov010Member { s32 function; s32 delta; } Ov010Member;
#pragma cplusplus off
typedef struct QueueNode { struct QueueNode *next; u32 unk4; u8 kind; u8 low:4; u8 high:4; u16 value; s32 size; } QueueNode;

/* Create the online session's sprite object (owned by `owner`) once the session's
 * work block has been allocated (OV010_FLAG_STARTED); do nothing before that. */
void CreateOnlineSessionObject(M2C_UNK owner);

#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_dead_code off
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void func_ov010_02228d48(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma cplusplus off

#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_dead_code off
#pragma opt_common_subs off
#pragma opt_propagation off
extern "C" void func_ov010_02228f80(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);
#pragma cplusplus on
#pragma optimization_level 2
#pragma opt_dead_code off
#pragma opt_common_subs on
#pragma opt_propagation off
#pragma opt_dead_assignments off
extern "C" void func_ov010_02229190(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4,s32 arg5);
#pragma opt_dead_assignments reset
extern "C" void func_ov010_022292e4(s32 arg0,s32 arg1,s32 arg2,s32 arg3,s32 arg4,s32 arg5);
#pragma cplusplus off

/* Install `callback` as the online session's matchmaking score callback
 * (OV010_SESSION_SCORE_CALLBACK); returns the callback it replaces. */
s32 SetOnlineScoreCallback(s32 callback);

/* Install `callback` as the running online match's event callback
 * (OV010_SESSION_CALLBACK) and return the callback it replaces. */
s32 Ov010_SetMatchEventCallback(s32 callback);

/* Install `callback` as the online session's match event handler
 * (OV010_SESSION_MATCH_CALLBACK) and return the callback it replaces. */
s32 Ov010_SetMatchCallback(s32 callback);

/* Install `callback` as the online session's peer-joined callback
 * (OV010_SESSION_PEER_JOINED_CALLBACK); returns the callback it replaces. */
s32 Ov010_SetPeerJoinedCallback(s32 callback);

/* Install `callback` as the online session's outgoing-packet callback
 * (OV010_SESSION_SEND_CALLBACK); returns the callback it replaces. */
s32 Ov010_SetSendCallback(s32 callback);

/* Install `handler` as the online session's received-packet handler
 * (OV010_SESSION_RECEIVE_HANDLER, offered each packet from a channel's receive
 * queue); returns the handler it replaces. */
s32 Ov010_SetReceiveHandler(s32 handler);

/* Install `handler` as the online session's assembled-message handler
 * (OV010_SESSION_MESSAGE_HANDLER); returns the handler it replaces. */
s32 SetOnlineMessageHandler(s32 handler);

// Tail-call thunk: forwards the online session's leave check to the shared helper.
s32 Ov010Online_CanLeaveSession(void);

/* Leave the running online match: clear the session's match flag, publish the
 * local player's record to the peers and close the match connection. */
s32 Ov010Online_LeaveMatch(void);

/* Ask the network layer to start the online match from the ready screen: drop
 * the previous match's running flag, publish the local player's record to the
 * peers and request the start (the empty callback acknowledges nothing). */
void Ov010Online_RequestMatchStart(void);

/* Allocate `size` bytes from the online overlay's heap, 32-byte aligned: the
 * block every queued online packet and session record is built in. */
void *Ov010_AllocBlock32(s32 size);

/* Free a queued online packet: its payload bytes plus the 12-byte header. */
void Ov010Online_FreePacket(Ov010Packet *packet);

/* Write a queued online packet's 12-byte header (magic, kind, channel/flags
 * nibbles, id and payload size), then copy `size` payload bytes in after it. */
Ov010Packet *Ov010Online_InitPacketHeader(void *packet, u8 kind, s32 channel, s32 flags, void *payload, s32 size, u16 id);

s32 QueueOnlineLinkPacket(u8 arg0, void *arg1, s32 arg2, u16 arg3);

s32 QueueOnlinePacket(u8 arg0, void *arg1, s32 arg2, s32 arg3);

/* Whether the online session's outbound packet queue is empty.  an empty result
 * counts as empty.  The queue head (ONLINE_SESSION_QUEUE) is read with
 * interrupts disabled so a queued packet cannot slip in mid-check. */
s32 Ov010Online_IsSendQueueEmpty(void);

#pragma cplusplus on
static inline unsigned int ReadQueuedPayloadSize(QueueNode **entry) {
    Ov010InterruptGuard guard;
    if (*entry == NULL)
        return 0;
    return (*entry)->size;
}
#pragma cplusplus off
extern struct QueueNode *data_ov010_0222ef88;
#pragma cplusplus on
/* Bytes needed to pop the next packet queued for `channel`: 0 when that
 * channel's queue (the 12-byte entry data_ov010_0222ef88[channel]) is empty,
 * otherwise the queued payload size plus the 12-byte Ov010Packet header. */
extern "C" unsigned int Ov010Online_GetQueuedPacketSize(unsigned int channel);
#pragma cplusplus off
s32 func_ov010_02229920(s32 a, void *b);

// Tail-call thunk: online transport's player id resolves to the local player id.
s32 GetOnlineTransportPlayerId(void) {
    s32 GetLocalPlayerId();
    return GetLocalPlayerId();
}

/* Player slot of this console in the online match, as recorded by the
 * connection layer (0 until the peer link comes up). */
u8 GetOnlineLocalPlayerSlot(void) {
    extern u16 gOv010OnlineSession;
    return M2C_FIELD(&gOv010OnlineSession, u8 *, OV010_SESSION_LOCAL_PLAYER);
}

/* One bit per player slot of the peers in the online session's active
 * connection list, as a 16-bit mask; 0 when no session is running. */
u16 GetOnlinePeerMask(void) {
    s32 GetOnlinePlayerMask(void);
    return (u16)GetOnlinePlayerMask();
}

/* Number of players in a DS local/wireless link session (always two). */
s32 GetLinkPlayerCount(void) {
    return 2;
}

/* Number of players in the current online session (see
 * GetNetSessionPlayerCount), narrowed to its low byte. */
s32 GetConnectedPlayerCount(void) {
    s32 GetNetSessionPlayerCount();
    return GetNetSessionPlayerCount() & 0xFF;
}

/* Clear the online session's pending event flags: one bit per player whose
 * connection changed (OV010_SESSION_CHANGED_PLAYERS). */
void ClearOnlineEventFlags(void) {
    extern u16 gOv010OnlineSession;
    gOv010OnlineSession = 0;
}

/* The online session's pending per-player change flags: one bit per player whose
 * connection changed (OV010_SESSION_CHANGED_PLAYERS), cleared by
 * ClearOnlineEventFlags once the app has handled them. */
u16 GetOnlineEventFlags(void) {
    extern u16 gOv010OnlineSession;
    return M2C_FIELD(&gOv010OnlineSession, u16 *, OV010_SESSION_CHANGED_PLAYERS);
}

/* Online overlay's Link_SendPacket path: stage a buffer of `size` bytes as this
 * console's player panel in the online local-player record. */
void StageOnlineLocalPlayerRecord(void *source, u32 size) {
    M2C_UNK CopyLocalPlayerPanel(M2C_UNK *, M2C_UNK, M2C_UNK);
    extern M2C_UNK gLocalPlayerStatus;
    CopyLocalPlayerPanel(&gLocalPlayerStatus, source, size);
}

/* Publish the local player's status: while matchmaking has started, store it in
 * the online player record array; once the session is running, also record it
 * under the local player's id and broadcast it to every peer. */
s32 PublishLocalPlayerStatus(void) {
extern M2C_UNK gLocalPlayerStatus;
if(IsOnlineSessionFlagSet(OV010_FLAG_MATCHMAKING)) {
if(!PublishPlayerStatusLocation(&gLocalPlayerStatus,ONLINE_PLAYER_RECORD_SIZE))return 0;
}
if(IsOnlineSessionFlagSet(OV010_FLAG_RUNNING)) {
SetOnlinePlayerRecord(GetOnlineTransportPlayerId(),&gLocalPlayerStatus);
QueueOnlineLinkPacket(ONLINE_PACKET_PLAYER_STATUS,&gLocalPlayerStatus,ONLINE_PLAYER_RECORD_SIZE,0xffff);
}
return 1;
}

/* The local player's online status record (gLocalPlayerStatus), a 44-byte
 * ONLINE_PLAYER_RECORD. */
void *GetLocalPlayerStatus(void) {
    extern M2C_UNK gLocalPlayerStatus;
    return &gLocalPlayerStatus;
}

/* Online player record of `playerId`: NULL when that player is not a connected
 * peer or its record is not marked connected. */
s32 GetOnlinePlayerRecord(s32 playerId) {
extern M2C_UNK gOv010PlayerRecords;
s32 record;
if(!(GetOnlinePeerMask()&(1<<playerId)))return 0;
record=(s32)&gOv010PlayerRecords+playerId*ONLINE_PLAYER_RECORD_SIZE;
if(!(M2C_FIELD(record,u8 *,ONLINE_PLAYER_FLAGS)&ONLINE_PLAYER_FLAG_CONNECTED))record=0;
return record;
}

/* Address of the online player record kept for player slot `slotIndex`. */
s32 GetOnlinePlayerSlot(s32 slotIndex) {
    extern M2C_UNK gOv010PlayerRecords;
    return (ONLINE_PLAYER_RECORD_SIZE * slotIndex) + (s32) &gOv010PlayerRecords;
}

/* Copy the local player's network panel record (the ONLINE_PLAYER_PANEL block of
 * the player status) into `buffer`, `length` bytes, and return `buffer`; 0 when
 * there is no local player status. */
s32 CopyOnlineLocalPlayerRecord(s32 buffer, M2C_UNK length) {
    M2C_UNK MI_CpuCopy8(s32, s32, M2C_UNK);
    s32 panel;

    panel = GetLocalPlayerStatus();
    if (panel == 0) {
        return 0;
    }
    MI_CpuCopy8(panel + ONLINE_PLAYER_PANEL, buffer, length);
    return buffer;
}

/* Network panel record of the active online player (the record of the player
 * this console plays as), or NULL when that player has no connected record. */
s32 GetActiveOnlinePlayerRecord(void) {
    s32 GetOnlinePlayerRecord();
    s32 record;

    record = GetOnlinePlayerRecord();
    if (record != 0) {
        return record + ONLINE_PLAYER_PANEL;
    }
    return 0;
}

/* Copy the network panel record (the ONLINE_PLAYER_PANEL block) of player
 * `playerId` into `buffer`, `length` bytes, and return `buffer`; 0 when that
 * player has no connected record. */
s32 CopyActiveOnlinePlayerRecord(s32 playerId, s32 buffer, s32 length) {
    M2C_UNK MI_CpuCopy8(s32, s32, M2C_UNK);
    s32 record;

    record = GetOnlinePlayerRecord(playerId);
    if (record == 0) {
        return 0;
    }
    MI_CpuCopy8(record + ONLINE_PLAYER_PANEL, buffer, length);
    return buffer;
}

/* Whether this console is the online session's host: the host is the transport
 * player with id 0 (see IsOnlineGuest for the other side of the check). */
s32 IsOnlineSessionHost(void) {
    if (GetOnlineTransportPlayerId() == 0) {
        return 1;
    }
    return 0;
}

/* Whether this console joins the online session as a guest rather than hosting
 * it: any transport player id other than 0 (see IsOnlineSessionHost). */
s32 IsOnlineGuest(void) {
    if (GetOnlineTransportPlayerId() != 0) {
        return 1;
    }
    return 0;
}

/* Fills the online match-start record for match `matchId`: marks this console's
 * acknowledgement bit, records it as the session's start record and, when this
 * console is the host, sends the start request to the peers. */
void Ov010Online_SubmitStartRecord(void *record, s32 matchId) {
    extern u16 gOv010OnlineSession;
    if (!IsOnlineSessionFlagSet(OV010_FLAG_RUNNING)) return;
    M2C_FIELD(record, s32 *, OV010_START_RECORD_ID) = matchId;
    M2C_FIELD(record, u16 *, OV010_START_RECORD_ACKS) = 1 << GetOnlineTransportPlayerId();
    M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_START_RECORD) = record;
    if (!IsOnlineSessionHost()) return;
    QueueOnlineLinkPacket(ONLINE_PACKET_START_REQUEST, M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_START_RECORD), 8, 0xffff);
}

/* Reports whether the online match-start request has been acknowledged by every
 * connected player: there must be a start record whose ack mask covers the
 * connected peers, the session must be running, there must be no network error
 * and this console must be connected as player 0.  When that is not the case,
 * the session's host re-sends the pending start packet to everyone. */
s32 Ov010Online_IsStartAcknowledged(void) {
    u16 GetOnlinePeerMask();
    s32 IsOnlineSessionFlagSet(s32);
    s32 GetNetErrorCode();
    s32 IsOnlineSessionHost();
    extern u16 gOv010OnlineSession;
    s32 peerMask;
    s32 acknowledged;
    s32 netError;

    peerMask = GetOnlinePeerMask();
    acknowledged = 0;
    if (M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_START_RECORD) != NULL &&
        peerMask != (peerMask & M2C_FIELD(M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_START_RECORD), u16 *, OV010_START_RECORD_ACKS))) acknowledged = 1;
    if (IsOnlineSessionFlagSet(3) == 0) acknowledged = 0;
    netError = (GetNetErrorCode() != 0);
    if (netError) acknowledged = 0;
    if (!(peerMask & 1)) acknowledged = 0;
    if (acknowledged == 0 && IsOnlineSessionHost() != 0)
        QueueOnlineLinkPacket(3, M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_START_RECORD), 8, 0xFFFF);
    return acknowledged;
}

