/* Split from ov010_02225F60.c; original range 0x02226BE8–0x02226D9C. */
#include "common.h"
#include "wfc.h"
#define ONLINE_USE_INTERRUPT_GUARD
#include "online_link.h"
#include "ghttp.h"
extern s32 gWebRequestError;
typedef struct Ov010MemberCall { s32 function; s32 adjustment; } Ov010MemberCall;
static inline void ov010CallMember(void *object, Ov010MemberCall *call) {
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
while(first!=last) { ov010CallMember(first,&copy); first+=12; }
}

/* Initializes/starts the overlay 010 subsystem: allocates its working buffers, sets callbacks and enables it. */
s32 Ov010_InitVoiceChat(void);

/* Per-frame entry thunk: advance the voice-chat stream by tail-calling VoiceChat_Tick. */
void TickVoiceStream(void);

/* Open the voice-chat link's exchange with `peerId`: when no context is
 * attached, create one and send its connect packet.  Returns 0 when no context
 * could be opened, 1 once one is attached. */
s32 VoiceChat_ConnectPeer(s32 peerId);

/* Shut down the ov010 voice-chat link: stop its streamed sound and voice stream,
 * clear the online session's voice-chat callback, reset the voice-chat session,
 * then free the link's work buffer and mark the link closed. */
void Ov010_ShutdownVoiceChat(void);

/* Allocate a size-byte buffer aligned to `alignment` from the game heap
 * (tail-call thunk; forwards to AllocGameHeap). */
s32 AllocAlignedBuffer(s32 size, s32 alignment);

/* Free an allocation made by AllocAlignedBuffer (a NULL block is left alone). */
void FreeBuffer(s32 buffer);

/* Store `error` as the last web request error and return the error recorded
 * before it (the accessor is read first by the original). */
s32 SetWebRequestError(s32 error);

/* Entry thunk: poll the online web transaction (tail-call thunk). */
void PollWebTransactionEntry(void);

/* Submit the NAS player-registration request for the local profile, create the
 * waiting indicator sprite of sOv010RegisterSpriteClass and mark online step 5.
 * Returns 1 once the request is under way (or was already submitted), 0 when it
 * failed; the status codes other than 0 and 3 are recorded as the web error. */
s32 SubmitWebRegisterRequest(void);

/* Return the code of the last failed online web request (0 when the last one
 * succeeded); SetWebRequestError records it. */
s32 GetWebRequestError(void);

/* Reset the last web request error to 0 (no error). */
void ClearWebRequestError(void);

/* Refresh the clock from the server, then send a put.asp request with the given
 * fields and record its error: returns 0 when the request failed (statuses 1, 2,
 * 7, 8 and 9), 1 once it is on its way. */
s32 SubmitWebPutRequest(s32 playerId, s32 field2, s32 field3, s32 payload, s32 payloadSize);

/* Poll the web transaction of a profile PUT upload: report 1 while the put is
 * still in flight (WEB_TXN_PUT_SENT); when it completes, record the server's
 * date/time as the profile's sync time.  An idle, failed or other-request
 * transaction reports 0. */
s32 CompleteWebPutRequest(void);

/* Submit a profile PUT request with the given fields and create the request's
 * waiting sprite, owned by `owner`: returns 0 when the request could not be
 * sent, else the new sprite's id. */
s32 SubmitWebPutRequestAndCreateSprite(s32 playerId, s32 field2, s32 field3, s32 payload, s32 payloadSize, void *owner);

/* Whether the local profile's sync time is out of date: the server's time must be
 * known and lie at least a minute (SERVER_TIME_RESYNC_SECONDS) after the time the
 * profile was last synced. */
s32 IsProfileSyncOverdue(void);

/* Fills the request payload's kind marker for `kind`, submits it as a web GET
 * request, and records any error status. Returns 0 when the kind is unknown. */
s32 SendWebGetForKind(u32 kind,s32 playerId,s32 field2,s32 *payload);

/* Step of the get.asp request sprite: returns 1 while the request is still on its
 * way (status GET_SENT) and 0 once it has completed or failed.  On completion it
 * records the current server date/time in the profile save block, so the elapsed
 * age of the stored snapshot can be measured before the next request. */
s32 IsWebGetRequestPending(void);

/* Submit a web GET request of `kind` for `playerId` with `field2` and the
 * `payload` buffer, then create the request's waiting sprite owned by `owner`.
 * Returns 0 when the request could not be sent, else the new sprite's id. */
s32 SubmitWebGetRequestAndCreateSprite(s32 kind, s32 playerId, s32 field2, s32 *payload, void *owner);

/* Returns 1 once the server clock has run WEB_REQUEST_STALE_SECONDS past the
 * time stored when the last get.asp request was answered (the profile save's
 * +0x74 record), so the sprite waiting on that request may resume; 0 while the
 * server time is unavailable or the record is still fresh. */
s32 HasWebGetRequestTimedOut(void);

/* Refresh the clock from the server, then send a sync web request for `kind`,
 * `playerId` and `recordCount` with `payload` and record its error: returns 0
 * when the request failed (statuses 1, 2, 7, 8 and 9), 1 once it is on its way. */
s32 SubmitWebSyncRequest(s32 kind, s32 playerId, u32 recordCount, s32 payload);

/* Poll the web transaction of a record sync request: report 1 while the sync is
 * still in flight (WEB_TXN_SYNC_SENT); when it completes, record the server's
 * date/time as the profile's sync time.  An idle, failed or other-request
 * transaction reports 0. */
s32 CompleteWebSyncRequest(void);

/* Submit a web sync request of `kind` for `playerId` over `recordCount`
 * records with `payload`, then create its waiting sprite owned by `owner`.
 * Returns 0 when the request could not be sent, else the new sprite's id. */
s32 SubmitWebSyncRequestAndCreateSprite(s32 kind, s32 playerId, s32 recordCount, s32 payload, void *owner);

/* Copy of IsProfileSyncOverdue used by the record-sync wait state: whether the
 * profile's sync time is out of date, that is the server's time is known and lies
 * at least a minute (SERVER_TIME_RESYNC_SECONDS) after the time of the last sync. */
s32 IsProfileSyncOverdueAlt(void);

/* Entry thunk: read the online web transaction's status (tail-call thunk). */
s32 Ov010_GetWebTransactionStatus(void);

/* Number of online players (the player records) reported by the last web
 * response; -1 when the response is not usable, and its status is then recorded
 * as the web error. */
s32 GetOnlinePlayerTotal(void);

/* Read player record `index` of the last get.asp reply into `entry`: returns 1
 * when it was read, 0 otherwise, recording any nonzero status as the web error. */
s32 Ov010_GetWebPlayerEntry(s32 index, s32 *entry);

/* Read the number of players online from the current web response: return the
 * count when the read succeeds (status 0), otherwise -1, recording the read's
 * status as the web error. */
s32 GetOnlinePlayerCount(void);

/* Tear down a submitted NAS player registration: if online step 5 is not
 * pending, report it done; otherwise free the pending web request, drop the
 * waiting-indicator sprite, record any teardown error and clear the step.
 * Returns 1 on success, 0 when tearing the request down failed. */
s32 FinishWebRegisterRequest(void);

/* Non-deleting destructor of the online register-waiting sprite (slot 0 of
 * sOv010RegisterSpriteVtable): the sprite owns nothing, so this is empty. */
void Ov010RegisterSprite_Destructor(void);

/* Deleting destructor of the online register-waiting sprite (slot 1 of
 * sOv010RegisterSpriteVtable): the sprite owns nothing, so only free it. */
s32 Ov010RegisterSprite_Delete(s32 sprite);

/* Heap-allocator callback: allocate `size` bytes aligned to `alignment` from the
 * game heap (the callback's heap handle is unused). */
M2C_UNK Ov010_AllocBlock(M2C_UNK unusedHeap, M2C_UNK size, M2C_UNK alignment);

/* Free the heap block `block`, ignoring a null pointer. */
M2C_UNK Ov010_FreeBlock(M2C_UNK unused0, s32 block, M2C_UNK unused2);

/* Reinitialize a 0x6C-byte online player record: clear its name area, mark it
 * not connected with no player id, default its rating to RATING_DEFAULT, set the
 * per-slot state bytes to their unset values and clear its network panel record.
 * The void-returning twin of InitOnlinePlayerRecord. */
void ResetOnlinePlayerRecord(void *record);

/* Prepare a 0x6C-byte online player record for a new player: mark it not
 * connected with no player id, default its skill rating to RATING_DEFAULT, set
 * the per-slot state bytes to their unset values, and clear the name area and
 * the network panel record that follows it. */
void *InitOnlinePlayerRecord(void *record);

/* Copy the local player's name into the online local-player status record,
 * ahead of the status flags the session fills in. */
void CopyPlayerNameToStatus(void *status, void *name);

/* Copy `size` bytes of a network panel record from `source` into the local
 * player status record's ONLINE_PLAYER_PANEL block. */
void CopyLocalPlayerPanel(s32 record, s32 source, s32 size);

/* Free every queued packet node of the outbound queue `queue`, then reset its
 * head, tail and count, with interrupts disabled so a producer cannot enqueue
 * while the list is being unlinked. */
void FreeOnlinePacketQueue(void *queue);

void func_ov010_02226a88(void);

#pragma cplusplus on
/* Whether a packet of the given kind (ONLINE_PACKET_*) is already waiting in
 * the online session's outbound queue. */
extern "C" s32 IsOnlinePacketKindQueued(s32 kind) {
    extern M2C_UNK gOv010OnlineSession;
    Ov010InterruptGuard guard;
    void *node = M2C_FIELD(&gOv010OnlineSession, void **, ONLINE_SESSION_QUEUE);
    while (node != NULL) {
        if (kind == M2C_FIELD(node, u8 *, ONLINE_QUEUE_NODE_KIND)) return 1;
        node = M2C_FIELD(node, void **, ONLINE_QUEUE_NODE_NEXT);
    }
    return 0;
}
#pragma cplusplus off
/* Send periodic heartbeats, disconnect silent peers, and advance the network session. */
void TickOnlinePeerKeepAlive(void *link) {
    s32 FX_Div(s32, s32);
    s32 Divide(s32, s32);
    s32 IsConnectionActive(u8);
    void TickNetSession(void);
    s32 IsOnlinePacketKindQueued(s32);
    void DisconnectOnlinePeer(u8);
    void QueueOnlinePacket(s32, void *, s32, u16);
    s32 GetOnlineTransportPlayerId(void);
    s32 GetOnlinePeerMask(void);
    s32 elapsedMs, frames, timeoutFrames, connectedPeers;
    u16 remotePeers;
    u8 peer;

    elapsedMs = FX_Div(ONLINE_MS_PER_SECOND_FX12, ONLINE_TICK_RATE_FX12);
    frames = M2C_FIELD(link, s32 *, ONLINE_HEARTBEAT_FRAMES) + 1;
    elapsedMs = (frames * elapsedMs) >> 12;
    M2C_FIELD(link, s32 *, ONLINE_HEARTBEAT_FRAMES) = frames;
    if (elapsedMs > ONLINE_HEARTBEAT_INTERVAL_MS) {
        connectedPeers = GetOnlinePeerMask();
        remotePeers = connectedPeers & (-1 ^ (1U << GetOnlineTransportPlayerId()));
        if (remotePeers && (remotePeers & GetOnlinePeerMask()) && !IsOnlinePacketKindQueued(ONLINE_PACKET_HEARTBEAT))
            QueueOnlinePacket(ONLINE_PACKET_HEARTBEAT, link + ONLINE_HEARTBEAT_FRAMES, 4, remotePeers);
        M2C_FIELD(link, s32 *, ONLINE_HEARTBEAT_FRAMES) = 0;
    }
    timeoutFrames = Divide(ONLINE_PEER_TIMEOUT_NUMERATOR, ONLINE_MILLISECONDS_PER_SECOND);
    peer = 0;
    do {
        if (IsConnectionActive(peer)) {
            {
                void *entry = link + peer * 4;
                frames = M2C_FIELD(entry, s32 *, ONLINE_PEER_IDLE_FRAMES) + 1;
                M2C_FIELD(entry, s32 *, ONLINE_PEER_IDLE_FRAMES) = frames;
            }
            if (frames > timeoutFrames) {
                DisconnectOnlinePeer(peer);
                ((s32 *)(link + ONLINE_PEER_IDLE_FRAMES))[peer] = 0;
            }
        } else
            ((s32 *)(link + ONLINE_PEER_IDLE_FRAMES))[peer] = 0;
        peer++;
    } while (peer < ONLINE_PEER_COUNT);
    TickNetSession();
}

/* Release the packet an ov010 online connection is currently sending
 * (OV010_CONNECTION_PACKET) and clear its slot and byte count. */
void Ov010Connection_ResetPacket(void *connection) {
    M2C_UNK Ov010_FreeBlock(M2C_UNK, s32, s32);
    Ov010_FreeBlock(0, M2C_FIELD(connection, s32 *, OV010_CONNECTION_PACKET), M2C_FIELD(connection, s32 *, OV010_CONNECTION_PACKET_SIZE));
    M2C_FIELD(connection, s32 *, OV010_CONNECTION_PACKET) = 0;
    M2C_FIELD(connection, s32 *, OV010_CONNECTION_PACKET_SIZE) = 0;
}

