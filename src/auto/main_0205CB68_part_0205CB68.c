/* Split from main_0205CB68.c; original range 0x0205CB68–0x0205CCD8. */
#include "common.h"
#include "gt2.h"
#include "natneg.h"
#include "ghttp.h"
struct BytePair_0205 { u8 v[2]; };
struct Packet_0205 { u8 a,b; u16 c; s32 d; };
struct SocketInit_0205 { u16 port; s32 len; s32 addr; struct Packet_0205 pkt; };

#pragma push
#pragma opt_global_reg off
/* Send a bare "connection closed" control message - the two magic bytes and the
 * long-form closed id - to a peer the socket has no connection for, so it drops
 * whatever it thinks it has. */
s32 gti2SendClosedOnSocket(s32 socket, s32 address, s32 port) {
    s32 gti2SocketSend(void *, s32, s32, void *, s32);
    extern u8 gGt2Magic[];
    u8 buffer[3];
    struct BytePair_0205 *magic = (struct BytePair_0205 *)buffer;

    const struct BytePair_0205 *header = (const struct BytePair_0205 *)gGt2Magic;
    u8 first = header->v[0], second = header->v[1];
    buffer[2] = GTI2_LARGE_CLOSED;
    magic->v[0] = first;
    magic->v[1] = second;
    return gti2SocketSend((void *)socket, address, port, magic, 3) != 0;
}
#pragma pop
/* Resend one queued sent command the peer has not acknowledged: write the
 * current receive sequence into the command's bytes, send them raw and record
 * the send time.  When the command was our CONNECT_ACCEPT, restart the
 * connection's start-time clock.  Returns 0 when the send fails. */
s32 gti2ResendPendingCommand(void *connection, Gt2SentCommand *command) {
    void Gt2WriteShort(void *, s32, u16);
    s32 gti2SendRaw(void *, void *, s32);
    Gt2WriteShort(M2C_FIELD(connection, void **, GT2_CONNECTION_SEND_BUFFER), command->offset + 5,
                  M2C_FIELD(connection, u16 *, GT2_RECV_SEQUENCE));
    if (!gti2SendRaw(connection, M2C_FIELD(connection, u8 **, GT2_CONNECTION_SEND_BUFFER) + command->offset, command->size)) return 0;
    command->lastSent = M2C_FIELD(connection, s32 *, GT2_CONNECTION_LAST_SENT);
    if (M2C_FIELD(connection, u8 **, GT2_CONNECTION_SEND_BUFFER)[command->offset + 2] == GTI2_CONNECT_ACCEPT)
        M2C_FIELD(connection, s32 *, GT2_CONNECTION_START_TIME) = M2C_FIELD(connection, s32 *, GT2_CONNECTION_LAST_SENT);
    return 1;
}

/* Forward an outgoing GT2 message to the reliable or the unreliable sender. */
void gti2Send(void *connection, const u8 *message, s32 length, s32 reliable) {
    s32 gti2SendReliableMessage(void *, const u8 *, s32);
    s32 gti2SendUnreliable(void *, const u8 *, s32);
    if (reliable) {
        gti2SendReliableMessage(connection, message, length);
        return;
    }
    gti2SendUnreliable(connection, message, length);
}

/* Hash a connection-table key (remote address and port) into a bucket of the
 * socket's connection table: (address * port) modulo the bucket count. */
s32 HashConnectionLookup(void **key, s32 bucketCount) {
    GT2ConnectionLookup *lookup = *key;
    s64 _u32_div_f(s32, s32);
    return (s32)(_u32_div_f(M2C_FIELD(lookup, s32 *, GT2_CONNECTION_IP) * (s32)M2C_FIELD(lookup, u16 *, GT2_CONNECTION_PORT), bucketCount) >> 32);
}

/* Compare two connection-table keys (GT2ConnectionLookup) for the socket's
 * connection hash: by remote address, then by remote port.  Returns 0 when they
 * name the same peer, like a strcmp difference otherwise. */
s32 CompareConnectionLookups(void **a, void **b) {
GT2ConnectionLookup *key=*a,*other=*b; s32 otherAddress=M2C_FIELD(other,s32 *,0),address=M2C_FIELD(key,s32 *,0);
if(address!=otherAddress)return address-otherAddress;
return (s16)(M2C_FIELD(key,u16 *,GT2_CONNECTION_PORT)-M2C_FIELD(other,u16 *,GT2_CONNECTION_PORT));
}

/* Element destructor of a GT2 socket's connection vector: free the connection
 * pointer the element holds. */
void gti2FreeConnectionElement(s32 *element) {
    M2C_UNK gti2FreeConnection(s32);
    gti2FreeConnection(*element);
}

/* Find this socket's connection to a remote address and port, or 0 when it has
 * none.  The socket's table is keyed by a pointer to the address/port pair. */
s32 gti2FindConnection(void *socket, s32 address, s32 port) {
    s32 *TableLookup(s32, void *);
    s32 keyStorage[40]; /* the key, plus the spare stack the original build keeps */
    void *keyPtr;
    s32 *connection;

    keyStorage[0] = address;
    M2C_FIELD(keyStorage, s16 *, 4) = port;
    keyPtr = keyStorage;
    connection = TableLookup(M2C_FIELD(socket, s32 *, GT2_SOCKET_CONNECTION_TABLE), &keyPtr);
    if (connection) return *connection;
    return 0;
}

#pragma push
#pragma scheduling off
s32 gti2CreateSocket(void **a, char *b, s32 c, s32 d, s32 e);
#pragma pop
/* Free a GT2 socket: defer the free while one of its callbacks is running (the
 * outermost callback frees it), otherwise close its OS handle and free its
 * connection table, its connection vector and the socket itself. */
void gti2FreeSocket(void *socket);

/* Set the callback an incoming connection attempt on `socket` is reported to. */
void gti2SocketSetConnectAttempt(void *socket, void (*connectAttempt)(void));

/* Allocates a GT2 connection object (gti2CreateConnection zeroes and fills it). */
void *gti2AllocateConnection(void);

/* Create a GT2 connection for remote address/port on the given owner (socket
 * or parent connection): reject it if one is already registered, otherwise
 * allocate and initialise it, create its two buffers and its hash tables, add
 * it to the owner's table and hand it back through connOut. Returns 0 on
 * success, 5 if the connection already exists and 1 on allocation failure. */
s32 gti2CreateConnection(void *owner, s32 connOut, s32 address, s16 port);

#pragma scheduling off
/* Remove a GT2 connection from the structures tracking it on its owning socket:
 * a closed connection is dropped from the socket's connection vector, any other
 * from its address/port table.  Does nothing while a close is pending or a
 * callback is still running on the connection. */
void gti2RemoveConnection(s32 conn);
#pragma scheduling reset
s32 gti2SocketSend(void *p, s32 arg1, s32 arg2, void *arg3, s32 arg4);

/* Advance a connection's timers and retries, then remove it once closed and no callbacks remain. */
s32 gti2ThinkAndReapConnection(void **connectionArg, void **nowArg);

/* Advance every connection the socket owns: walk its connection table with the
 * current tick, letting gti2ThinkAndReapConnection run each one's timers and
 * retries and reap the connections that closed.  Returns 1 on success, 0 when
 * the table walk was interrupted. */
s32 gti2ThinkSocketConnections(void *socket);

/* Remove every connection of the socket that has been closed: walk the socket's
 * closed-connection vector from the end and remove each connection from it. */
void gti2RemoveClosedConnections(void *socket);

/* Fail a GT2 socket once, when a raw send or receive hit an unrecoverable
 * error: fail every connection the socket owns through the closed notification,
 * run the socket's error callback (which may free it) and free the socket if the
 * callback left it in place. */
void gti2SocketError(void *socket);

/* GameSpy GT2 gt2AddressToString: format an IPv4 address and/or a port as
   "ip:port", "ip" or ":port" into buf, or into the next of the two rotating
   static buffers when buf is 0, and return the buffer used. */
char *gt2AddressToString(s32 ip, s32 port, char *buf);

#pragma opt_common_subs off
/* GameSpy GT2 gt2StringToAddress: split "host:port" into a 32-bit IPv4 address
   (resolving the host when it is not a dotted quad) and a 16-bit port.  Returns
   1 when the string was parsed, 0 otherwise. */
s32 gt2StringToAddress(char *string, s32 *ipOut, u16 *portOut);
#pragma opt_common_subs reset
/* GameSpy GT2's gti2NormalizeMessage: fill a message passed as a null pointer in
 * with the shared empty message, and a length of -1 with the message's byte
 * length including its terminator; any other length is left alone. */
void gti2NormalizeMessage(M2C_UNK **message, s32 *length);

/* Find the NAT-negotiation peer record with the given address in the manager's
 * peer vector, or NULL when no peer has it. */
void *FindNatNegPeer(s32 address);

/* The peer vector's element destructor: close the peer's socket, mark the handle
 * invalid and put the record's state at DONE so it cannot be reused. */
void NatNeg_DestroyPeer(void *peer);

s32 *NatNeg_NewPeer(void);

/* Removes a peer from the NAT-negotiation manager's peer list. */
void NatNeg_FreePeer(s32 *peer);

/* Shut the NAT-negotiation manager down: free the vector holding the peer
 * records and clear the manager's peer handle.  Nothing happens while no peer
 * vector exists. */
void NatNeg_Shutdown(void);

/* TRUE when `packet` starts with the GameSpy NAT-negotiation magic bytes. */
s32 IsNatNegPacket(M2C_UNK packet);

#pragma scheduling off
void func_0205d944(s32 a,s32 b,s32 c,s32 d,s32 e);
#pragma scheduling reset
/* Return the first private LAN address (10/8, 172.16/12 or 192.168/16) among the
 * console's local interface addresses, skipping the loopback address 127.0.0.1;
 * when none is private, the last non-loopback address, or 0 when there is none. */
s32 GetPreferredLocalIp(void);

/* The local port the socket is bound to, in network byte order: read from the
 * socket's name record, or 0 when that fails. */
u16 GetSocketLocalPort(s32 socket);

