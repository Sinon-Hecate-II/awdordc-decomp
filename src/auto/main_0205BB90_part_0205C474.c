/* Split from main_0205BB90.c; original range 0x0205C474–0x0205CA48. */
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
s32 gti2HandleSmallMessage(void *session, s32 command, s32 buf, s32 len);

/* Handle a GT2 acknowledgement control message (type 100): its two-byte payload
 * is the highest sequence number the peer acknowledged, so drop every sent command
 * up to it.  A message of any other length is malformed and closes the connection.
 * Returns 1 when it was handled, 0 when the close failed and the socket is gone. */
s32 gti2HandleAck(M2C_UNK connection, M2C_UNK message, s32 length);

/* Handle a resend request (GT2 control message 101): the payload holds the first
 * sequence number to resend, and, when it is four bytes long, the last one.
 * Resend every unacknowledged sent command whose sequence lies in that range;
 * close the connection on a malformed length.  Returns 1 on success, 0 when a
 * resend fails. */
s32 gti2HandleResendRequest(void *session, void *message, s32 size);

/* Thunk: sends a ping acknowledgement on `connection` over `message`, of
 * `length` bytes, forwarded through gti2SendPingAck. */
s32 gti2SendPingAckThunk(s32 connection, void *message, s32 length);

/* Handle a GT2 ping control message (type 103): the eight-byte payload is the
 * four-byte "time" magic followed by the sender's 32-bit timestamp.  Compute
 * the round-trip time from that timestamp and hand it to the connection's ping
 * callback.  Malformed or unexpected pings are ignored. */
s32 gti2HandlePing(void *connection, void *message, s32 length);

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
s32 gti2QueueSentCommand(void *connection, s16 sequence, s32 size) {
    Gt2SentCommand sent = {0};
    s32 count;

    sent.offset = M2C_FIELD(connection, s32 *, GT2_SEND_BUFFER_LEN);
    sent.size = size;
    sent.sequence = sequence;
    sent.lastSent = GetSystemTickMilliseconds();
    count = Vector_GetCount(M2C_FIELD(connection, s32 *, GT2_CONNECTION_ACK_QUEUE));
    Vector_Append(M2C_FIELD(connection, s32 *, GT2_CONNECTION_ACK_QUEUE), &sent);
    return count + 1 == Vector_GetCount(M2C_FIELD(connection, s32 *, GT2_CONNECTION_ACK_QUEUE));
}

/* Starts the next command in the connection's send buffer: queues the command's
 * acknowledgement record, then writes the GT2 magic, the command type, the
 * command's sequence number and the sequence number being acknowledged.  When
 * the buffer has no room for the command the connection is closed instead, and
 * *status is set to 1; *status is 0 when the command was started.  Returns 1
 * when the caller may go on, 0 when the connection was freed. */
s32 gti2BeginCommand(M2C_UNK p, M2C_UNK mode, M2C_UNK arg2, s32 *status) {
    extern M2C_UNK gGt2Magic;
    s32 gti2GetBufferFreeSpace(void *);
    s32 gti2SendClosedAndClose(M2C_UNK);
    s32 gti2QueueSentCommand(void *, s16, s32);
    void gti2BufferWriteData(void *, M2C_UNK, s32);
    void gti2BufferWriteByte(void *, s32);
    void gti2BufferWriteUShort(void *, s32);
    s32 free;

    free = gti2GetBufferFreeSpace((void *)((char *)p + GT2_CONNECTION_SEND_BUFFER));
    if (free < arg2) {
        s32 r = gti2SendClosedAndClose(p);
        if (r == 0) {
            return 0;
        }
        *status = 1;
        return 1;
    }
    if (!((s32 (*)(void *,u32,s32))gti2QueueSentCommand)((void *)p, M2C_FIELD(p, u16 *, GT2_CONNECTION_SEND_SEQUENCE), arg2)) {
        s32 r = gti2SendClosedAndClose(p);
        if (r == 0) {
            return 0;
        }
        *status = 1;
        return 1;
    }
    gti2BufferWriteData((void *)((char *)p + GT2_CONNECTION_SEND_BUFFER), &gGt2Magic, 2);
    gti2BufferWriteByte((void *)((char *)p + GT2_CONNECTION_SEND_BUFFER), (s32)(mode & 0xff));
    {
        u16 sequence = M2C_FIELD(p, u16 *, GT2_CONNECTION_SEND_SEQUENCE);
        M2C_FIELD(p, u16 *, GT2_CONNECTION_SEND_SEQUENCE) = sequence + 1;
        gti2BufferWriteUShort((void *)((char *)p + GT2_CONNECTION_SEND_BUFFER), sequence);
    }
    gti2BufferWriteUShort((void *)((char *)p + GT2_CONNECTION_SEND_BUFFER), M2C_FIELD(p, u16 *, GT2_RECV_SEQUENCE));
    *status = 0;
    return 1;
}

#pragma scheduling off
/* Send the command most recently queued on the connection's acknowledgement
 * list: gti2BeginCommand queues each reliable command there, and this sends its
 * bytes from the send buffer, which also clears the pending-acknowledgement
 * flag.  Returns 1 when the command was sent, 0 otherwise. */
s32 gti2EndReliableMessage(s32 connection) {
    extern M2C_UNK gAssertExprAckLen, gAssertMessageFileName, gAssertNameEndReliableMessage;
    s32 count = Vector_GetCount(M2C_FIELD(connection, s32 *, GT2_CONNECTION_ACK_QUEUE));
    Unk05Pair *command;
    s32 sent;

    if (count <= 0) AssertFailed(&gAssertExprAckLen, &gAssertMessageFileName, &gAssertNameEndReliableMessage, 0x475);
    command = Vector_GetItem(M2C_FIELD(connection, s32 *, GT2_CONNECTION_ACK_QUEUE), count - 1);
    if (gti2SendRaw(connection, M2C_FIELD(connection, s32 *, GT2_CONNECTION_SEND_BUFFER) + command->a, command->b)) {
        M2C_FIELD(connection, s32 *, GT2_CONNECTION_ACK_PENDING) = 0;
        sent = 1;
    } else {
        sent = 0;
    }
    return sent;
}
#pragma scheduling reset
/* Send an application message as a reliable GT2 data command: start the command
 * with room for its 7-byte header, append the payload to the send buffer and
 * queue it.  A command that could not be started ends the connection and still
 * reports success. */
s32 gti2SendReliableMessage(s32 connection, M2C_UNK message, s32 length) {
    s32 status;

    if (gti2BeginCommand(connection, GTI2_DATA, length + 7, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, message, length);
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Client side of the GT2 handshake: send the CONNECT command carrying our 32-byte
 * challenge.  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendConnect(s32 connection, M2C_UNK challenge) {
    M2C_UNK gti2BufferWriteData(s32, M2C_UNK, M2C_UNK);
    s32 status;

    if (gti2BeginCommand(connection, GTI2_CONNECT, GT2_CONNECT_SIZE, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, challenge, GT2_RESPONSE_SIZE);
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Server side of the GT2 handshake: send the CONNECT_ACCEPT command carrying
 * our response to the client's challenge followed by our own 32-byte challenge,
 * then start the connection's clock from the tick the command was sent at. */
s32 gti2SendConnectAccept(s32 connection, s32 response, s32 challenge) {
    s32 status;
    s32 sent;
    if (!gti2BeginCommand(connection, 2, 0x47, &status)) return 0;
    if (status) return 1;
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, response, GT2_RESPONSE_SIZE);
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, challenge, GT2_RESPONSE_SIZE);
    if (gti2EndReliableMessage(connection) == 0) sent = 0;
    else {
        M2C_FIELD(connection, s32 *, GT2_CONNECTION_START_TIME) = M2C_FIELD(connection, s32 *, GT2_CONNECTION_LAST_SENT);
        sent = 1;
    }
    return sent;
}

/* Client side of the GT2 handshake: send the CLIENT_RESPONSE command carrying
 * our 32-byte response to the server's challenge followed by the caller's
 * connection data.  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendClientResponse(s32 connection, s32 response, s32 data, s32 len) {
    s32 status;

    if (gti2BeginCommand(connection, GTI2_CLIENT_RESPONSE, len + 7 + GT2_RESPONSE_SIZE, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, response, GT2_RESPONSE_SIZE);
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, data, len);
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Accept the connection: send the payload-less GTI2_ACCEPT command (its command
 * header only).  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendAccept(M2C_UNK connection) {
    s32 gti2BeginCommand(M2C_UNK, M2C_UNK, M2C_UNK, s32 *);
    s32 gti2EndReliableMessage(M2C_UNK);
    s32 status;

    if (gti2BeginCommand(connection, GTI2_ACCEPT, GT2_COMMAND_HEADER_SIZE, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Send the CLOSE command carrying the reason string `reason` of `length` bytes:
 * start a GTI2_CLOSE command with room for the seven-byte command header plus
 * the reason, write the reason after the header and queue it for sending.
 * Returns 0 when the connection was freed, 1 otherwise (a command with no room
 * in the send buffer is dropped and *status stays 0). */
s32 gti2SendClose(s32 connection, M2C_UNK reason, s32 length) {
    s32 status;

    if (gti2BeginCommand(connection, GTI2_CLOSE, length + 7, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    gti2BufferWriteData(connection + GT2_CONNECTION_SEND_BUFFER, reason, length);
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Acknowledge the peer's close with a payload-less GTI2_CLOSED command (its
 * command header only).  Returns 0 when the connection was freed, 1 otherwise. */
s32 gti2SendClosedAck(M2C_UNK connection) {
    s32 status;

    if (gti2BeginCommand(connection, GTI2_CLOSED, GT2_COMMAND_HEADER_SIZE, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Send an empty GTI2_PING command (its command header only); the peer answers it
 * with a sequence acknowledgement.  Returns 0 when the connection was freed, 1
 * otherwise. */
s32 gti2SendPing(M2C_UNK connection) {
    s32 status;

    if (gti2BeginCommand(connection, GTI2_PING, GT2_COMMAND_HEADER_SIZE, &status) == 0) {
        return 0;
    }
    if (status != 0) {
        return 1;
    }
    if (gti2EndReliableMessage(connection) != 0) {
        return 1;
    }
    return 0;
}

/* Send an application message the unreliable way, as a single datagram with no
 * acknowledgement: a message that does not begin with the GT2 magic is sent
 * exactly as given, while one that does is escaped with an extra magic first (so
 * the peer does not take it for a control message) by copying it into the
 * connection's send buffer, sending it from there and removing it again. */
s32 gti2SendUnreliable(void *connection, M2C_UNK *message, s32 len) {
    s32 gti2GetBufferFreeSpace(void *);
    s32 ByteCompareN(void *, M2C_UNK *, s32);
    s32 gti2SendRaw(s32, void *, s32);
    M2C_UNK gti2BufferWriteData(M2C_UNK, M2C_UNK, M2C_UNK);
    void gti2RemoveFromBuffer(void *, M2C_UNK, s32);
    extern M2C_UNK gGt2Magic;
    s32 sendPos;
    s32 sendBase;
    s32 escapedLen;

    if ((len < 2) || (ByteCompareN(message, &gGt2Magic, 2) != 0)) {
        if (gti2SendRaw((s32)connection, message, len) == 0) {
            return 0;
        }
        return 1;
    }
    escapedLen = len + 2;
    if (gti2GetBufferFreeSpace((Gt2Buffer *)((char *)connection + GT2_CONNECTION_SEND_BUFFER)) < escapedLen) {
        return 1;
    }
    sendBase = M2C_FIELD(connection, s32 *, 0x50);
    sendPos = M2C_FIELD(connection, s32 *, 0x58);
    gti2BufferWriteData((M2C_UNK)((char *)connection + GT2_CONNECTION_SEND_BUFFER), (M2C_UNK)&gGt2Magic, 2);
    gti2BufferWriteData((M2C_UNK)((char *)connection + GT2_CONNECTION_SEND_BUFFER), (M2C_UNK)message, len);
    if (gti2SendRaw((s32)connection, (void *)(sendBase + sendPos), escapedLen) == 0) {
        return 0;
    }
    gti2RemoveFromBuffer((Gt2Buffer *)((char *)connection + GT2_CONNECTION_SEND_BUFFER), -1, escapedLen);
    return 1;
}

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

