/* Split from main_0205ABB4.c; original range 0x0205B2E0–0x0205B758. */
#include "common.h"
#include "gt2.h"

/* Advance one GT2 connection: give up on a handshake that timed out, ping a
 * peer we have not sent to for a while, resend commands the peer has not
 * acknowledged, and send the delayed acknowledgement for received data.
 * Returns 0 when a callback freed the connection, 1 to keep thinking it. */
s32 gti2ThinkConnection(void *connection, u32 now);

/* Close a GT2 connection.  When `localClose` is set the connection is marked
 * closed, the peer is told with a CLOSED notice, the closed callback runs with
 * reason 0 (local) and the connection is dropped from its socket; otherwise the
 * peer closed, so the state becomes PEER_CLOSED and the reliable CLOSED
 * acknowledgement is sent.  A connection that is already closed is left alone. */
M2C_UNK gti2HandleConnectionClose(s32 connection, s32 localClose);

/* Mark a GT2 connection closed: leave it alone if it already is, otherwise set
 * its state and move it from its socket's connection hash table to the socket's
 * connection vector. */
void gti2MarkConnectionClosed(void *connection, ...);

/* Free a GT2 connection: its queued handshake data, receive and send buffers,
 * send and acknowledgement queues, message-callback and filter vectors, then
 * the connection itself. */
void gti2FreeConnection(void *connection);

/* Create a GameSpy GT2 socket bound to `localAddress` with the given incoming and
 * outgoing buffer sizes, storing it in *socket; the error callback is kept for
 * socket failures.  Returns the GT2 result code. */
s32 Gt2CreateSocket(void **socket, char *localAddress, s32 incomingBufferSize, s32 outgoingBufferSize, void (*errorCallback)(s32 *));

/* Close a GT2 socket: fail every connection it still owns, then free it. */
void GT2CloseSocket(void *socket);

/* Per-frame update of one GT2 socket: drain its incoming datagrams, advance the
 * timers and retries of every connection it owns, then reap the connections that
 * closed.  Stops early when a callback has freed the socket or a connection. */
void gti2SocketThink(void *socket);

/* GT2 wrapper: record the connect-attempt callback on the socket. */
void Gt2SocketSetConnectAttempt(void *socket, void (*connectAttempt)(void));

/* GT2 wrapper: accept the incoming connection and install its callbacks. */
s32 Gt2AcceptConnection(void *connection, GT2ConnectionCallbacks *callbacks);

/* GT2 wrapper: refuse the incoming connection with a reason message, forwarding
 * the arguments unchanged to gti2RejectConnection. */
void Gt2RejectConnection(void *connection, s32 message, s32 length);

#pragma scheduling off
s32 func_0205adcc(s32 a,void **b,s32 c,s32 d,s32 e,s32 f,s32 g,s32 h);
#pragma scheduling reset
/* Send a message on a connected GT2 peer, starting with the first send filter when present. */
void gt2Send(void *connection, const u8 *message, s32 length, s32 reliable);

/* Abort a connection attempt that has not finished its handshake by closing the
 * connection locally (the peer is not notified). */
void GT2FailConnectionAttempt(M2C_UNK connection);

/* TableMapSafe callback: fail the connection whose pointer the visited table
 * element (`connectionSlot`) holds. */
void gti2FailTableConnection(s32 *connectionSlot);

/* Fail every connection a GT2 socket owns (the socket is closing), run from a
 * reentry guard so a closed callback cannot start this pass again. */
void GT2NotifyConnectionClosed(void *socket);

/* The local port a GT2 socket is bound to (GT2_SOCKET_PORT). */
u16 GT2SocketPort(void *socket);

/* Bytes still free in a connection's send buffer. */
s32 gti2GetConnectionSendFreeSpace(void *connection);

/* GameSpy GT2 gt2SocketGetHandle: the OS socket handle owned by the GT2 socket. */
s32 GT2SocketHandle(void *socket);

/* GameSpy GT2 gt2SocketSetUnrecognizedMessageCallback: install the handler for
 * raw packets that no connection claims. */
void Gt2SocketSetUnrecognizedCallback(void *socket, s32 callback);

/* GameSpy GT2: attach the caller's data word to a connection (the connection
   must not be NULL). */
void gt2SetConnectionData(void *connection, s32 data);

/* Return the caller's user data attached to GT2 `connection` (the network layer
 * keeps its peer record there); a NULL connection is a bug. */
s32 gt2GetConnectionData(void *connection);

/* Read the 16-bit big-endian (network order) value at `offset` in `data`. */
s32 Gt2ReadShort(u8 *data, s32 offset);

/* Write the 16-bit big-endian (network order) value at `offset` in `data`. */
void Gt2WriteShort(u8 *data, s32 offset, s32 value);

/* Signed distance from `sequence2` to `sequence1` in GT2's wrapping 16-bit
 * sequence space: positive when sequence1 is ahead, negative when behind. */
s16 Gt2CompareSequence(u32 sequence1, u32 sequence2);

/* Shared teardown path of a GT2 connection.  A connection that is still
 * handshaking reports the failure through its connected callback with
 * `connectEvent` when this side opened it; one accepted from the peer is only
 * marked closed (and noted so that a late accept is refused).  A live connection
 * reports `closeReason` through its closed callback.  A connection that is
 * already closed is left alone.  Returns 0 when a callback freed the connection,
 * so the caller must not touch it any more. */
s32 gti2CloseConnection(M2C_UNK connection, M2C_UNK connectEvent, M2C_UNK closeReason);

/* Close GT2 connection `connection` on request: gti2CloseConnection tears it
 * down, failing a handshake in progress with connect event 7 and reporting close
 * reason 2 (a local close) to a live connection's closed callback. */
s32 Gt2CloseConnection(void *connection);

/* Send the CLOSED message on a connection and then close it, reporting connect
 * event 1 to its callback and close reason 4 to its closed callback. */
s32 gti2SendClosedAndClose(void *connection);

/* Drop the leading entries of the sorted list a->list whose key is below b,
   then rebase every remaining entry's index by the first entry's value and
   delete that many leading items from the object's backing store at a+0x50. */
#pragma opt_strength_reduction off
s32 Gt2AckSentData(void *a,s32 b);
/* Delivers application data that arrived on a GT2 connection to its receive
 * filters, or to the message callback when it has none.  Returns 1 when the data
 * was handled (or the connection is not receiving) and 0 when the callback freed
 * the socket. */
s32 gti2HandleData(void *connection, void *message, s32 length) {
    s32 Vector_GetCount(s32);
    s32 Gt2ConnectionCallMessageCallback(void *, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 gti2ReceiveFilterCallback(void *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    s32 state;
    s32 result;

    state = M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE);
    if ((state != GT2_STATE_CONNECTED) && (state != GT2_STATE_PEER_CLOSED)) {
        return 1;
    }
    if (Vector_GetCount(M2C_FIELD(connection, s32 *, GT2_CONNECTION_FILTERS)) != 0) {
        if (gti2ReceiveFilterCallback(connection, 0, message, length, 0) != 0) {
            result = 1;
        } else {
            result = 0;
        }
        return result;
    }
    if (Gt2ConnectionCallMessageCallback(connection, message, length, 0) != 0) {
        return 1;
    }
    return 0;
}

/* Handle command 0 (application data) received on a GT2 control channel: hand the
   payload to the connection's receive filters, or to its message callback when it
   has no filters, flagged as coming from the control channel. A connection that is
   neither connected nor closing is closed instead of receiving the data. */
s32 gti2HandleDataCommand(void *connection,s32 message,s32 length) {
s32 Vector_GetCount(s32);
s32 Gt2ConnectionCallMessageCallback(void *,s32,s32,s32);
s32 gti2ReceiveFilterCallback(void *,s32,s32,s32,s32);
s32 state=M2C_FIELD(connection,s32 *,GT2_CONNECTION_STATE),r;
if(state!=GT2_STATE_CONNECTED&&state!=GT2_STATE_PEER_CLOSED){if(!Gt2CloseConnection((s32)connection))return 0;}
else {
if(Vector_GetCount(M2C_FIELD(connection,s32 *,GT2_CONNECTION_FILTERS))){if(gti2ReceiveFilterCallback(connection,0,message,length,1))r=1;else r=0;return r;}
if(!Gt2ConnectionCallMessageCallback(connection,message,length,1))return 0;
}
return 1;
}

/* Server side of the GT2 handshake: answer a client's CONNECT with a
 * CONNECT_ACCEPT carrying the response to its challenge and our own challenge,
 * remember the response we expect back, then await the client's RESPONSE. */
s32 gti2HandleConnect(void *connection, void *message, s32 length) {
    void gti2ComputeResponse(void *, void *);
    void gti2GetChallenge(void *);
    s32 gti2SendConnectAccept(void *, void *, void *);
    u8 response[32], challenge[32];

    if (M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) != GT2_STATE_AWAIT_CLIENT_CONNECT) return Gt2CloseConnection((s32)connection) != 0;
    if (length < GT2_RESPONSE_SIZE) return Gt2CloseConnection((s32)connection) != 0;
    gti2ComputeResponse(response, message);
    gti2GetChallenge(challenge);
    gti2ComputeResponse((u8 *)connection + GT2_CONNECTION_RESPONSE, challenge);
    if (!gti2SendConnectAccept(connection, response, challenge)) return 0;
    M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) = GT2_STATE_AWAIT_CLIENT_RESPONSE;
    return 1;
}

/* Client side of the GT2 handshake: handle the server's CONNECT_ACCEPT (the
 * response to our challenge plus the server's own challenge) and answer it with
 * our challenge response and the data queued for this connection. */
s32 gti2HandleConnectAccept(void *connection,void *message,s32 length) {
void gti2ComputeResponse(void *,void *);s32 gti2CheckResponse(void *,void *);s32 gti2SendClientResponse(void *,void *,s32,s32);
u8 response[32];
if(M2C_FIELD(connection,s32 *,GT2_CONNECTION_STATE)!=GT2_STATE_AWAIT_CONNECT_ACCEPT)return Gt2CloseConnection((s32)connection)!=0;
if(length<GT2_CONNECT_ACCEPT_SIZE)return Gt2CloseConnection((s32)connection)!=0;
if(!gti2CheckResponse(message,(u8 *)connection+GT2_CONNECTION_RESPONSE))return Gt2CloseConnection((s32)connection)!=0;
gti2ComputeResponse(response,(u8 *)message+GT2_RESPONSE_SIZE);
if(!gti2SendClientResponse(connection,response,M2C_FIELD(connection,s32 *,GT2_CONNECTION_DATA),M2C_FIELD(connection,s32 *,GT2_CONNECTION_DATA_LEN)))return 0;
if(M2C_FIELD(connection,void **,GT2_CONNECTION_DATA)){gpiFree(M2C_FIELD(connection,void **,GT2_CONNECTION_DATA));M2C_FIELD(connection,void **,GT2_CONNECTION_DATA)=0;}
M2C_FIELD(connection,s32 *,GT2_CONNECTION_STATE)=GT2_STATE_AWAIT_SERVER_ACCEPT;return 1;
}

/* Validate an incoming client's response and pass its payload to the connection-attempt callback. */
s32 gti2HandleClientResponse(void *connection, s32 message, s32 length) {
    s32 gti2CheckResponse(void *, void *); s32 gti2SendClosed(void *); s32 GetSystemTickMilliseconds(void); s32 Gt2InvokeConnectAttempt(void *, void *, s32, u16, s32, s32, s32);
    if (M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) != GT2_STATE_AWAIT_CLIENT_RESPONSE) return Gt2CloseConnection((s32)connection) != 0;
    if (length < GT2_RESPONSE_SIZE) return Gt2CloseConnection((s32)connection) != 0;
    if (!gti2CheckResponse((void *)message, connection + GT2_CONNECTION_RESPONSE)) return Gt2CloseConnection((s32)connection) != 0;
    if (!M2C_FIELD(M2C_FIELD(connection, void **, GT2_CONNECTION_SOCKET), s32 *, GT2_SOCKET_CONNECT_ATTEMPT)) {
        if (!gti2SendClosed(connection)) return 0;
        gti2MarkConnectionClosed(connection); return 1;
    }
    M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) = GT2_STATE_AWAIT_ACCEPT;
    return Gt2InvokeConnectAttempt(M2C_FIELD(connection, void **, GT2_CONNECTION_SOCKET), connection, M2C_FIELD(connection, s32 *, GT2_CONNECTION_IP), M2C_FIELD(connection, u16 *, GT2_CONNECTION_PORT), GetSystemTickMilliseconds() - M2C_FIELD(connection, s32 *, GT2_CONNECTION_START_TIME), message + GT2_RESPONSE_SIZE, length - GT2_RESPONSE_SIZE) != 0;
}

/* Client side of the GT2 handshake: handle the server's ACCEPT.  A connection
 * still waiting for it becomes connected and reports the connect event through
 * its callback; any other state is closed.  Returns 0 when a callback freed the
 * connection. */
s32 gti2HandleAccept(void *connection) {
    s32 Gt2ConnectionCallCallback();
    s32 closed;

    if (M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) != GT2_STATE_AWAIT_SERVER_ACCEPT) {
        if (Gt2CloseConnection(connection)) closed = 1;
        else closed = 0;
        return closed;
    }
    M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) = GT2_STATE_CONNECTED;
    if (Gt2ConnectionCallCallback(connection, GT2_EVENT_CONNECTED, 0, 0)) return 1;
    return 0;
}

/* GT2 command 5 handler (GTI2_CLOSE): the peer asked to close. A connection
 * still waiting for the server's ACCEPT is torn down normally; otherwise it is
 * marked closed, the peer's CLOSED is sent back, and the closure is reported to
 * the connection callback with the reason the peer gave. Returns 0 when the
 * callback freed the connection. */
s32 gti2HandleClose(void *connection, s32 reason, s32 length) {
s32 Gt2ConnectionCallCallback();
s32 gti2SendClosed();
s32 closed;
if (M2C_FIELD(connection,s32 *,GT2_CONNECTION_STATE)!=GT2_STATE_AWAIT_SERVER_ACCEPT) {
if (Gt2CloseConnection(connection)) closed=1; else closed=0;
return closed;
}
gti2MarkConnectionClosed(connection);
if (!gti2SendClosed(connection)) return 0;
if (Gt2ConnectionCallCallback(connection,2,reason,length)) return 1;
return 0;
}

#pragma push
#pragma opt_propagation off
s32 func_0205b758(void *arg0);
#pragma pop
/* Increment the object's command counter and dispatch one of its commands (0-6). */
s32 Gt2DispatchCommand(void *object, s32 command, s32 param_a, s32 param_b);

/* Compare two queued received commands by their sequence numbers, the order
 * Vector_InsertSorted keeps GT2_CONNECTION_PENDING_QUEUE in. */
s16 ComparePendingCommands(Gt2PendingCommand *command, Gt2PendingCommand *other);

/* Enqueue an outgoing command: insert a header record (offset/size/command/
   sequence) for command/sequence into the send queue kept sorted by sequence,
   copy the payload into the session's ring buffer, and acknowledge any numbered
   sequence gap that was filled. Returns 0 to retry, 1 when finished; *error is
   set when the sequence already exists or the queue rejected the record. */
s32 Gt2QueuePendingCommand(void *session,s32 command,u16 sequence,void *data,s32 size,s32 *error);

/* Drop a command the dispatch loop has finished with: remove it from the
 * connection's pending-command queue, slide the queued commands that sit after it
 * in the buffer back over its bytes, then drop those bytes from the buffer. */
void Gt2RemovePendingCommand(void *connection, Gt2PendingCommand *command, s32 index);

/* Dispatches, newest entry first, every queued incoming command whose sequence
 * is next due; a command whose dispatch fails stops the connection. */
s32 Gt2DispatchPendingCommands(void *connection);

/* Note that the connection has received data: set its pending-acknowledgement
 * flag and record when, unless that has already been done. */
void Gt2NoteDataReceived(void *connection);

