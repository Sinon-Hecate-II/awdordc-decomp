/* Split from main_0205BB90.c; original range 0x0205BB90–0x0205BEA4. */
#include "common.h"
#include "gt2.h"
typedef struct { u8 a,b; } Unk05Bytes;
typedef struct { s32 a,b; s16 c,pad; s32 d; } Unk05Record;
/* The first two words of a queued Gt2SentCommand, read as one 8-byte load:
 * a = offset of the command's bytes in the send buffer, b = its byte size. */
typedef union { struct { s32 a,b; }; u64 whole; } Unk05Pair;
Unk05Pair *Vector_GetItem(s32,s32);

/* Handles one received GTI2 message in the small control format (types 0-7):
 * acknowledges the peer's sequence, then dispatches the command when it is the
 * next one expected, drops it when it is stale, or buffers it until its turn. */
s32 gti2HandleSmallMessage(void *session, s32 command, s32 buf, s32 len) {
    s32 Gt2CompareSequence(u16, s32);
    s32 gti2SendClosedAndClose(s32);
    s32 Gt2DispatchCommand(void *, s32, s32, s32);
    s32 Gt2QueuePendingCommand(void *, s32, s32, s32, s32, s32 *);
    s32 Gt2DispatchPendingCommands(void *);
    void Gt2NoteDataReceived(void *);
    s32 queueError;
    s32 sequence;
    s32 ok;
    if (len < 7) {
 if (Gt2CloseConnection(session)) ok=1; else ok=0;
 return ok;
}
    sequence = Gt2ReadShort(buf, 3);
    if (!Gt2AckSentData((s32)session, Gt2ReadShort(buf, 5))) return 0;
    if (sequence == M2C_FIELD(session, u16 *, GT2_RECV_SEQUENCE)) {
        Gt2NoteDataReceived(session);
        if (!Gt2DispatchCommand(session,command,buf+7,len-7)) return 0;
        if (Gt2DispatchPendingCommands(session)) ok=1; else ok=0;
 return ok;
    }
    if (((s32 (*)(s32,s32))Gt2CompareSequence)(sequence,M2C_FIELD(session,u16 *,GT2_RECV_SEQUENCE)) < 0) {
        Gt2NoteDataReceived(session);
        return 1;
    }
    if (!Gt2QueuePendingCommand(session,command,sequence,buf+7,len-7,&queueError)) return 0;
    if (queueError && !gti2SendClosedAndClose((s32)session)) return 0;
    return 1;
}

/* Handle a GT2 acknowledgement control message (type 100): its two-byte payload
 * is the highest sequence number the peer acknowledged, so drop every sent command
 * up to it.  A message of any other length is malformed and closes the connection.
 * Returns 1 when it was handled, 0 when the close failed and the socket is gone. */
s32 gti2HandleAck(M2C_UNK connection, M2C_UNK message, s32 length) {
    s32 Gt2ReadShort(M2C_UNK, M2C_UNK);
    s32 Gt2CloseConnection(M2C_UNK);
    s32 Gt2AckSentData(M2C_UNK, s32);
    s32 ok;

    if (length != 2) {
        if (Gt2CloseConnection(connection) != 0) {
            ok = 1;
        } else {
            ok = 0;
        }
        return ok;
    }
    if (Gt2AckSentData(connection, Gt2ReadShort(message, 0)) != 0) {
        return 1;
    }
    return 0;
}

/* Handle a resend request (GT2 control message 101): the payload holds the first
 * sequence number to resend, and, when it is four bytes long, the last one.
 * Resend every unacknowledged sent command whose sequence lies in that range;
 * close the connection on a malformed length.  Returns 1 on success, 0 when a
 * resend fails. */
s32 gti2HandleResendRequest(void *session, void *message, s32 size) {
    s32 Vector_GetCount(s32);
    s32 Gt2CompareSequence(u16, s32);
    s32 gti2ResendPendingCommand(void *, void *);
    s32 first;
    s32 last;
    s32 count;
    s32 i;
    void *command;

    first = Gt2ReadShort((s32)message, 0);
    if (size == 2) {
        last = first;
    } else if (size == 4) {
        last = Gt2ReadShort((s32)message, 2);
    } else {
        return Gt2CloseConnection(session) != 0;
    }
    count = Vector_GetCount(M2C_FIELD(session, s32 *, GT2_CONNECTION_ACK_QUEUE));
    for (i = 0; i < count; i++) {
        command = Vector_GetItem(M2C_FIELD(session, s32 *, GT2_CONNECTION_ACK_QUEUE), i);
        if ((Gt2CompareSequence(M2C_FIELD(command, u16 *, GT2_SENT_COMMAND_SEQUENCE), first) >= 0) &&
            (Gt2CompareSequence(M2C_FIELD(command, u16 *, GT2_SENT_COMMAND_SEQUENCE), last) <= 0) &&
            (gti2ResendPendingCommand(session, command) == 0)) {
            return 0;
        }
    }
    return 1;
}

/* Thunk: sends a ping acknowledgement on `connection` over `message`, of
 * `length` bytes, forwarded through gti2SendPingAck. */
s32 gti2SendPingAckThunk(s32 connection, void *message, s32 length) {
    s32 gti2SendPingAck(s32, void *, s32);
    return gti2SendPingAck(connection, message, length);
}

/* Handle a GT2 ping control message (type 103): the eight-byte payload is the
 * four-byte "time" magic followed by the sender's 32-bit timestamp.  Compute
 * the round-trip time from that timestamp and hand it to the connection's ping
 * callback.  Malformed or unexpected pings are ignored. */
s32 gti2HandlePing(void *connection, void *message, s32 length) {
    s32 GetSystemTickMilliseconds();
    s32 gti2PingCallback(void *, s32);
    s32 ByteCompareN(void *, M2C_UNK *, s32);
    extern M2C_UNK gti2PingMagic;
    s32 pingTimestamp;
    u8 b0, b1;
    volatile u8 *dst;
    if (!M2C_FIELD(connection, s32 *, GT2_CONNECTION_CALLBACK_PING)) return 1;
    if (length != 8) return 1;
    if (ByteCompareN(message, &gti2PingMagic, 4)) return 1;
    dst = (volatile u8 *)&pingTimestamp;
    b0 = M2C_FIELD(message, volatile u8 *, 4);
    b1 = M2C_FIELD(message, volatile u8 *, 5);
    M2C_FIELD(dst, volatile u8 *, 0) = b0;
    M2C_FIELD(dst, volatile u8 *, 1) = b1;
    b0 = M2C_FIELD(message, volatile u8 *, 6);
    b1 = M2C_FIELD(message, volatile u8 *, 7);
    M2C_FIELD(dst, volatile u8 *, 2) = b0;
    M2C_FIELD(dst, volatile u8 *, 3) = b1;
    return gti2PingCallback(connection, GetSystemTickMilliseconds() - pingTimestamp) != 0;
}

#pragma push
#pragma scheduling off
s32 Gti2_CloseUnlessClosed(void *arg0);
#pragma pop
/* Dispatch a GT2 control message to its handler: the type byte (100..104) follows
 * the two-byte magic and the control payload starts after it, so every handler
 * but 102 and 104 gets MESSAGE+3 with the length minus three.  Returns 0 when the
 * handler fails (the connection is then dropped) and 1 otherwise, unknown types
 * included. */
s32 gti2HandleLargeMessage(void *session, s32 messageType, void *message, s32 size);

/* GT2 message dispatcher for one received socket message: accept or reject new
   connections, close dead ones, and route the payload to the data handler or to
   the control-message handlers (small type < 8, large type >= 8). */
s32 gti2HandleMessage(void *socket,void *message,s32 len,M2C_UNK address,M2C_UNK port);

/* Looks up the entry for the given connection/key; validates or refreshes it. */
s32 func_0205c244(void *conn, M2C_UNK arg1, M2C_UNK arg2);

#pragma optimization_level 3
s32 gti2SocketReceiveData(void *conn);
#pragma optimization_level reset
/* Queue a sent command on the connection's acknowledgement list: record where its
 * bytes start in the send buffer, its length, its sequence number and when it was
 * sent. Returns 1 when the list grew, 0 when the entry was not added. */
s32 gti2QueueSentCommand(void *connection, s16 sequence, s32 size);

/* Starts the next command in the connection's send buffer: queues the command's
 * acknowledgement record, then writes the GT2 magic, the command type, the
 * command's sequence number and the sequence number being acknowledged.  When
 * the buffer has no room for the command the connection is closed instead, and
 * *status is set to 1; *status is 0 when the command was started.  Returns 1
 * when the caller may go on, 0 when the connection was freed. */
s32 gti2BeginCommand(M2C_UNK p, M2C_UNK mode, M2C_UNK arg2, s32 *status);

#pragma scheduling off
/* Send the command most recently queued on the connection's acknowledgement
 * list: gti2BeginCommand queues each reliable command there, and this sends its
 * bytes from the send buffer, which also clears the pending-acknowledgement
 * flag.  Returns 1 when the command was sent, 0 otherwise. */
s32 gti2EndReliableMessage(s32 connection);
#pragma scheduling reset
/* Send an application message as a reliable GT2 data command: start the command
 * with room for its 7-byte header, append the payload to the send buffer and
 * queue it.  A command that could not be started ends the connection and still
 * reports success. */
s32 gti2SendReliableMessage(s32 connection, M2C_UNK message, s32 length);

/* Client side of the GT2 handshake: send the CONNECT command carrying our 32-byte
 * challenge.  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendConnect(s32 connection, M2C_UNK challenge);

/* Server side of the GT2 handshake: send the CONNECT_ACCEPT command carrying
 * our response to the client's challenge followed by our own 32-byte challenge,
 * then start the connection's clock from the tick the command was sent at. */
s32 gti2SendConnectAccept(s32 connection, s32 response, s32 challenge);

/* Client side of the GT2 handshake: send the CLIENT_RESPONSE command carrying
 * our 32-byte response to the server's challenge followed by the caller's
 * connection data.  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendClientResponse(s32 connection, s32 response, s32 data, s32 len);

/* Accept the connection: send the payload-less GTI2_ACCEPT command (its command
 * header only).  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendAccept(M2C_UNK connection);

/* Send the CLOSE command carrying the reason string `reason` of `length` bytes:
 * start a GTI2_CLOSE command with room for the seven-byte command header plus
 * the reason, write the reason after the header and queue it for sending.
 * Returns 0 when the connection was freed, 1 otherwise (a command with no room
 * in the send buffer is dropped and *status stays 0). */
s32 gti2SendClose(s32 connection, M2C_UNK reason, s32 length);

/* Acknowledge the peer's close with a payload-less GTI2_CLOSED command (its
 * command header only).  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendClosedAck(M2C_UNK connection);

/* Send an empty GTI2_PING command (its command header only); the peer answers it
 * with a sequence acknowledgement.  Returns 0 when the connection was freed, 1
 * otherwise. */
s32 gti2SendPing(M2C_UNK connection);

/* Send an application message the unreliable way, as a single datagram with no
 * acknowledgement: a message that does not begin with the GT2 magic is sent
 * exactly as given, while one that does is escaped with an extra magic first (so
 * the peer does not take it for a control message) by copying it into the
 * connection's send buffer, sending it from there and removing it again. */
s32 gti2SendUnreliable(void *connection, M2C_UNK *message, s32 len);

s32 gti2SendDelayedAck(void *p);

s32 func_0205caac(void *p, s32 arg1, s32 arg2);

/* Answer a GT2 ping request: send the received message (its magic, then the
 * request's "time" payload) back with the ping-acknowledgement command id in
 * place of the request's, so the peer can time the round trip.  Returns 1 when
 * the send succeeded, 0 when it failed. */
s32 gti2SendPingAck(s32 connection, void *message, s32 length);

/* Send a "connection closed" control message to a peer the connection has,
 * through its socket at the connection's remote address and port. */
void gti2SendClosed(void *connection);

