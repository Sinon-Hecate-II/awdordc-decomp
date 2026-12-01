/* Split from main_02043E10.c; original range 0x02044CC0–0x02044E04. */
#include "common.h"
void MI_CpuCopy8(void *,void *,s32);
s32 GetConnection(void);
void SetConnectionState(s32);

/* Peer socket-connect callback: event 0 (re)starts the connect to the peer
   described by addr (address at +4, port at +2) and gives it a session slot; a
   nonzero event is the connect's error or timeout code.  On success the session
   advances (AdvancePeerConnection); otherwise the attempt is retried while its retry
   budget lasts, and the peer is dropped when it fails.  attempt is the
   connection's in-flight connect record. */
void OnPeerConnect(s32 event, s32 socketHandle, PeerAddress *addr, ConnAttempt *attempt);

/* Count a failed peer connect and report the error when the session cannot retry. */
s32 CheckPeerConnectRetryLimit(s32 skipRetryCheck);

/* Set the connection manager's active session context (CONN_MGR_CONNECTION),
 * which GetConnection returns; 0 means no connection is active. */
void SetActiveConnection(s32 connection);

/* Return the connection manager's current session context, or 0 when no
 * connection is active. */
s32 GetConnection(void);

/* Set the connection session's state (one of CONN_STATE_*); the context is the
 * one gConnectionMgr points at in its CONN_MGR_CONNECTION slot. */
void SetConnectionState(s32 state);

/* Whether a kind-1 (send) transfer can start on `channel` now; the answer is
 * CanStartTransfer's return value. */
s32 CanStartSend(s32 channel);

/* Returns whether a transfer of `kind` can start on `channel` now: no network
 * error, the player's connection present (and active when the caller needs it),
 * no transfer already sending on the channel, and enough room in the link's
 * send space for the transfer's first bytes. */
s32 CanStartTransfer(s32 channel, s32 kind);

/* Start a kind-1 data transfer of `size` bytes from `buffer` to peer `channel`
 * (the transfer slot index of the player the data goes to). */
s32 SendTransferToPeer(s32 channel, void *buffer, s32 size);

/* Start sending `size` bytes from `buffer` to `channel` as a transfer of `kind`:
 * queue the outgoing buffer in the connection's slot, send the 8-byte header
 * and as much of the payload as the link has room for. */
s32 SendTransfer(s32 kind,s32 channel,s32 buffer,s32 size);

/* Start a transfer of `size` bytes from `data` to every player whose identity
 * bit is set in `playerMask`, skipping the local player.  A player the transfer
 * is refused for is cleared from the mask.  Returns the players it started for. */
s32 SendTransferToPlayers(s32 playerMask, M2C_UNK data, M2C_UNK size);

/* Send raw data straight to one player's connection (no transfer slot): refused
 * on a network error, on an inactive connection, or when the size exceeds the
 * transfer manager's per-frame chunk.  The manager's onSent callback then
 * reports the completed send. */
s32 SendDataToPlayer(u8 playerId, M2C_UNK data, M2C_UNK size);

/* Send `data` of `size` bytes to every player whose identity bit is set in
 * `playerMask`, skipping the local player.  A player the send is refused for
 * (network error, inactive connection, or more than one frame's chunk) is
 * cleared from the mask.  Returns the players the data was accepted for. */
s32 SendDataToPlayers(s32 playerMask, M2C_UNK data, M2C_UNK size);

/* Point player `playerId`'s transfer slot at `buffer` for the next inbound
 * transfer of `size` bytes; refused while that slot is already receiving. */
s32 SetTransferReceiveBuffer(s32 playerId, void *buffer, s32 size);

/* Set the transfer manager's send-done callback: it is called with the number
 * of bytes sent and the channel once a transfer is fully queued.  Returns 0 when
 * there is no transfer manager. */
s32 Transfer_SetSentCallback(s32 callback);

/* Install the callback run with (player id, buffer, size) once an incoming
 * transfer completes; returns 0 when no transfer manager exists. */
s32 Transfer_SetReceiveCallback(void (*callback)(s32, void *, s32));

/* Set how many bytes of a transfer the manager sends per frame; returns 0 when
 * no transfer manager exists. */
s32 Transfer_SetChunkSize(u16 chunkSize);

/* Build the 8-byte header at `header` that opens a transfer of `size` bytes
 * of `kind`: the payload size, the transfer kind and the magic tag. */
void BuildTransferHeader(void *header, s16 kind, s32 size);

/* Decode an 8-byte transfer header: return its kind when the trailing magic tag
 * matches gTransferMagic, or 0 when the header is not a transfer header. */
u16 GetTransferPacketKind(void *header);

/* Free send-space, in bytes, a transfer of `kind` needs before it may start: one
 * 8-byte transfer header for a data transfer (kind 1), or the header plus a
 * 4-byte payload for the control kinds 2..4. */
s32 GetTransferStartSpace(s32 kind);

/* Point gTransferManager at `manager`, clear every slot and callback and set the
 * default number of bytes sent per frame. */
void InitTransferManager(void *manager);

/* A transfer packet arrived for peer connection `channel`: a reliable packet is
   run through the transfer protocol (TransferReceivePacket), an unreliable one
   is copied straight into the slot's preset receive buffer
   (TransferReceiveBuffer).  Ignored with no transfer manager or an empty packet. */
void HandleTransferReceive(s32 channel, s32 data, s32 size, s32 reliable);

/* Forward a connection error code to the transfer manager's onError callback,
 * together with the player id of the connection it came from. */
void ReportTransferError(s32 connection, s32 errorCode);

/* Per-frame poll of the transfer slots: time out idle connections and send the
 * next chunk of each outgoing buffer whose destination has room. */
void UpdateTransferSlots(void);

/* Resets one player's transfer slot after the player dropped: clears the
 * progress of both directions, stops sending, clears the transfer kind and puts
 * a transfer that was still active back to its idle state. */
void ResetTransferSlot(s32 playerId);

/* Detach the multiplayer data-transfer manager (gTransferManager = NULL); part of
 * shutting the network session down. */
void ClearTransferManager(void);

/* Returns the transfer slot for `playerId`. */
void *GetTransferSlot(s32 playerId);

/* Whether player `playerId`'s transfer slot has an outgoing transfer in
 * progress. */
s32 IsTransferSending(s32 playerId);

/* Returns the transfer state of slot `playerId` (a TRANSFER_STATE_* value). */
s32 GetTransferState(s32 playerId);

/* Send `size` bytes of `data` to player `playerId`'s GameSpy connection,
 * reliable or not (falls through gt2Send with a null connection when the player
 * has no connection). */
void SendConnectionData(s32 playerId, s32 data, s32 size, s32 reliable);

/* Handle an inbound transfer request for slot `a`: dispatch by the slot's state. */
void TransferReceivePacket(s32 a, s32 b, s32 c);

/* Deliver one whole inbound transfer buffer for the connection's slot: copy size
 * bytes into the slot's inbound buffer, report the completed buffer through the
 * manager's onReceived, and restart the slot's idle timer when it has one. */
void TransferReceiveBuffer(s32 channel,s32 data,s32 size);

void func_02044bf8(s32 a,s32 b,s32 c);

/* Append one inbound chunk of an incoming transfer to its slot's buffer; when
 * the expected byte count arrives, flag the transfer done, reset the slot and
 * call the manager's onReceived. Any activity restarts the slot's idle timer. */
void TransferReceiveData(s32 id, void *data, s32 size) {
extern s32 gTransferManager; s32 GetTransferState(s32); void MI_CpuCopy8(void *,void *,s32);void SetNetError(s32,s32);u64 GetSystemTick(void);
void *p;void (*cb)(s32,void *,s32);s32 pos,len;
p=(void *)(gTransferManager+id*0x30);
if(GetTransferState(id)==2){
pos=M2C_FIELD(p,s32 *,0x10);
if(pos+size>M2C_FIELD(p,s32 *,8)){SetNetError(6,0xfffe82ac);return;}
MI_CpuCopy8(data,M2C_FIELD(p,u8 **,4)+pos,size);
}
M2C_FIELD(p,s32 *,0x10)+=size;
len=M2C_FIELD(p,s32 *,0x18);
if(M2C_FIELD(p,s32 *,0x10)==len){
M2C_FIELD(p,u8 *,0x1d)=1;M2C_FIELD(p,s32 *,0x10)=0;M2C_FIELD(p,s32 *,0x18)=0;
cb=M2C_FIELD(gTransferManager,void (**)(s32,void *,s32),0x604);
if(cb)cb(id,M2C_FIELD(p,void **,4),len);
}
if(!M2C_FIELD(gTransferManager,s32 *,0x608)||!M2C_FIELD(p,s32 *,0x2c))return;
M2C_FIELD(p,u64 *,0x24)=GetSystemTick();
}

/* An inbound transfer turned out to be a connection notice (slot claim, sync
 * status or sync done): restore the slot's state from before the transfer and
 * hand the packet to the connection handshake handler ReceiveConnectionPacket. */
void DispatchConnectionNotice(s32 playerId, s32 packet) {
    M2C_UNK ReceiveConnectionPacket(s32, u16, s32);
    void *GetTransferSlot(s32);
    TransferSlot *slot;
    u16 kind;

    slot = GetTransferSlot(playerId);
    slot->state = (u8) slot->prevState;
    kind = slot->kind;
    if ((kind != CONN_NOTICE_PLAYER_SLOT) && (kind != CONN_NOTICE_SYNC_STATUS) && (kind != CONN_NOTICE_SYNC_DONE)) {
        return;
    }
    ReceiveConnectionPacket(playerId, kind, packet);
}

/* Room left for a transfer chunk in playerId's GT2 send buffer: the buffer's
 * free space less TRANSFER_SEND_MARGIN, reported as 0 when that would be
 * negative. */
s32 GetSendSpace(s32 playerId) {
    s32 FindPlayerConnection(s32);
    s32 gti2GetConnectionSendFreeSpace(void *);
    s32 space;

    space = gti2GetConnectionSendFreeSpace((void *)FindPlayerConnection(playerId)) + TRANSFER_SEND_MARGIN;
    if (space <= 0) {
        space = 0;
    }
    return space;
}

