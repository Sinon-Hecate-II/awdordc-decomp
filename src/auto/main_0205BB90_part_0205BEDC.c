/* Split from main_0205BB90.c; original range 0x0205BEDC–0x0205C344. */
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
s32 gti2HandleLargeMessage(void *session, s32 messageType, void *message, s32 size) {
    s32 gti2HandleResendRequest(void *, void *, s32);
    s32 len = size - 3;

    if (messageType == 100) {
        if (!gti2HandleAck((s32) session, (s32) ((char *) message + 3), len)) return 0;
    } else if (messageType == 101) {
        if (!gti2HandleResendRequest(session, (char *) message + 3, len)) return 0;
    } else if (messageType == 102) {
        if (!gti2SendPingAckThunk((s32) session, message, size)) return 0;
    } else if (messageType == 103) {
        if (!gti2HandlePing(session, (char *) message + 3, len)) return 0;
    } else if (messageType == 104) {
        if (!Gti2_CloseUnlessClosed(session)) return 0;
    }
    return 1;
}

/* GT2 message dispatcher for one received socket message: accept or reject new
   connections, close dead ones, and route the payload to the data handler or to
   the control-message handlers (small type < 8, large type >= 8). */
s32 gti2HandleMessage(void *socket,void *message,s32 len,M2C_UNK address,M2C_UNK port) {
void *gti2FindConnection(void *,M2C_UNK,M2C_UNK);
s32 gti2DumpCallback(void *,void *,M2C_UNK,M2C_UNK,s32,s32,s32,s32);
s32 ByteCompareN(void *,M2C_UNK *,s32);
s32 gti2UnrecognizedMessageCallback(void *,M2C_UNK,M2C_UNK,void *,s32,s32 *);
s32 gti2SendClosedOnSocket(s32,s32,u16);
s32 gti2CreateServerConnection(void *,void **,M2C_UNK,M2C_UNK);
void gti2SendClosed(void *);s32 gti2HandleData(void *,void *,s32);
s32 Gt2CloseConnection(); s32 gti2HandleSmallMessage(void *,s32,s32,s32);s32 gti2HandleLargeMessage(void *,s32,void *,s32);
extern M2C_UNK gGt2Magic;
void *connection,*connection2; s32 handled,isControl,acceptResult,msgType;
u8 *buf=message;
connection=gti2FindConnection(socket,address,port);
if(M2C_FIELD(socket,s32*,0x2c)!=0){
if(!gti2DumpCallback(socket,connection,address,port,0,(s32)buf,len,0))return 0;
}
if(len>2 && !ByteCompareN(buf,&gGt2Magic,2))isControl=1;else isControl=0;
if(connection==0){
if(!gti2UnrecognizedMessageCallback(socket,address,port,buf,len,&handled))return 0;
if(handled)return 1;
if(isControl && buf[2]==1)goto incoming;
if(isControl && buf[2]==104)goto accepted1;
if(!((s32 (*)(void *,s32,s32))gti2SendClosedOnSocket)(socket,address,port))return 0;
accepted1:return 1;
incoming:
if(M2C_FIELD(socket,s32*,0x20)==0)return 1;
acceptResult=gti2CreateServerConnection(socket,&connection,address,port);
if(acceptResult==0)goto connected;
if(acceptResult==5)goto accepted2;
if(!((s32 (*)(void *,s32,s32))gti2SendClosedOnSocket)(socket,address,port))return 0;
accepted2:return 1;
}
connected:
connection2=connection;
if(M2C_FIELD(connection2,s32*,0xc)==7){
if(isControl && buf[2]==104)goto accepted3;
if(!((s32 (*)(void *))gti2SendClosed)(connection2))return 0;
accepted3:return 1;
}
if(isControl && len>=4 && !ByteCompareN(buf+2,&gGt2Magic,2)){buf+=2;len-=2;isControl=0;}
if(!isControl)return gti2HandleData(connection2,buf,len)!=0;
msgType=buf[2];
if(msgType<0)return Gt2CloseConnection(connection2)!=0;
if(msgType<8)return gti2HandleSmallMessage(connection2,msgType,(s32)buf,len)!=0;
return gti2HandleLargeMessage(connection2,msgType,buf,len)!=0;
}

/* Looks up the entry for the given connection/key; validates or refreshes it. */
s32 func_0205c244(void *conn, M2C_UNK arg1, M2C_UNK arg2) {
    s32 GetSystemTickMilliseconds();
    s32 gti2DumpCallback(void *, void *, M2C_UNK, M2C_UNK, s32, s32, s32, s32);
    s32 gti2CloseConnection(void *, M2C_UNK, M2C_UNK);
    void *gti2FindConnection();
    void *entry;

    entry = gti2FindConnection();
    if ((M2C_FIELD(conn, s32 *, 0x2C) != 0) &&
        (gti2DumpCallback(conn, entry, arg1, arg2, 1, 0, 0, 0) == 0)) {
        return 0;
    }
    if (entry == NULL) {
        return 1;
    }
    if (M2C_FIELD(entry, s32 *, 0xC) == 0) {
        if ((M2C_FIELD(entry, u32 *, 0x20) == 0) ||
            ((u32)(GetSystemTickMilliseconds() - M2C_FIELD(entry, u32 *, 0x1C)) < M2C_FIELD(entry, u32 *, 0x20))) {
            return 1;
        }
        if (gti2CloseConnection(entry, 6, 1) == 0) {
            return 0;
        }
    } else {
        if (gti2CloseConnection(entry, 2, 1) == 0) {
            return 0;
        }
    }
    return 1;
}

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

