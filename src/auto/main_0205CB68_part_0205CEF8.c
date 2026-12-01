/* Split from main_0205CB68.c; original range 0x0205CEF8–0x0205D228. */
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
s32 gti2SendClosedOnSocket(s32 socket, s32 address, s32 port);
#pragma pop
/* Resend one queued sent command the peer has not acknowledged: write the
 * current receive sequence into the command's bytes, send them raw and record
 * the send time.  When the command was our CONNECT_ACCEPT, restart the
 * connection's start-time clock.  Returns 0 when the send fails. */
s32 gti2ResendPendingCommand(void *connection, Gt2SentCommand *command);

/* Forward an outgoing GT2 message to the reliable or the unreliable sender. */
void gti2Send(void *connection, const u8 *message, s32 length, s32 reliable);

/* Hash a connection-table key (remote address and port) into a bucket of the
 * socket's connection table: (address * port) modulo the bucket count. */
s32 HashConnectionLookup(void **key, s32 bucketCount);

/* Compare two connection-table keys (GT2ConnectionLookup) for the socket's
 * connection hash: by remote address, then by remote port.  Returns 0 when they
 * name the same peer, like a strcmp difference otherwise. */
s32 CompareConnectionLookups(void **a, void **b);

/* Element destructor of a GT2 socket's connection vector: free the connection
 * pointer the element holds. */
void gti2FreeConnectionElement(s32 *element);

/* Find this socket's connection to a remote address and port, or 0 when it has
 * none.  The socket's table is keyed by a pointer to the address/port pair. */
s32 gti2FindConnection(void *socket, s32 address, s32 port);

#pragma push
#pragma scheduling off
s32 gti2CreateSocket(void **a, char *b, s32 c, s32 d, s32 e);
#pragma pop
/* Free a GT2 socket: defer the free while one of its callbacks is running (the
 * outermost callback frees it), otherwise close its OS handle and free its
 * connection table, its connection vector and the socket itself. */
void gti2FreeSocket(void *socket) {
M2C_UNK gpiFree(void *);M2C_UNK TableFree(s32);M2C_UNK GpiCleanupNoop();M2C_UNK ghiCloseSocket(s32);
if(M2C_FIELD(socket,s32 *,GT2_SOCKET_CALLBACKS)!=0){M2C_FIELD(socket,s32 *,GT2_SOCKET_DIRTY)=1;return;}
ghiCloseSocket(M2C_FIELD(socket,s32 *,GT2_SOCKET_HANDLE));TableFree(M2C_FIELD(socket,s32 *,GT2_SOCKET_CONNECTION_TABLE));Vector_Free(M2C_FIELD(socket,s32 *,GT2_SOCKET_CONNECTIONS));gpiFree(socket);GpiCleanupNoop();
}

/* Set the callback an incoming connection attempt on `socket` is reported to. */
void gti2SocketSetConnectAttempt(void *socket, void (*connectAttempt)(void)) {
    M2C_FIELD(socket, void (**)(void), GT2_SOCKET_CONNECT_ATTEMPT) = connectAttempt;
}

/* Allocates a GT2 connection object (gti2CreateConnection zeroes and fills it). */
void *gti2AllocateConnection(void) {
    M2C_UNK gpiMalloc(M2C_UNK);
    return (void *)gpiMalloc(GT2_CONNECTION_SIZE);
}

/* Create a GT2 connection for remote address/port on the given owner (socket
 * or parent connection): reject it if one is already registered, otherwise
 * allocate and initialise it, create its two buffers and its hash tables, add
 * it to the owner's table and hand it back through connOut. Returns 0 on
 * success, 5 if the connection already exists and 1 on allocation failure. */
s32 gti2CreateConnection(void *owner, s32 connOut, s32 address, s16 port) {
    s32 gti2FindConnection(void *, s32, s32);
    void *gti2AllocateConnection(void);
    void MemSet(void *, s32, s32);
    s32 GetSystemTickMilliseconds(void);
    s32 gti2AllocateBuffer(void *, s32);
    s32 Vector_New(s32, s32, void (*)(void *));
    void TableEnter(void *, void **);
    s32 gpiFree(void *);
    s32 Vector_Free(s32);

    void *conn = 0;
    s32 timestamp;
    s32 result;

    if (((s32 (*)(void *, s32, s16, s32))gti2FindConnection)(owner, address, (s16)port, 0) != 0) {
        return 5;
    }

    conn = gti2AllocateConnection();
    if (conn == 0) {
        goto fail;
    }

    MemSet(conn, 0, 0xA0);
    *(s32 *)conn = address;
    *(u16 *)((u8 *)conn + 4) = (u16)port;
    *(void **)((u8 *)conn + 8) = owner;
    timestamp = GetSystemTickMilliseconds();
    *(s32 *)((u8 *)conn + 0x1C) = timestamp;
    *(s32 *)((u8 *)conn + 0x88) = *(s32 *)((u8 *)conn + 0x1C);
    *(u16 *)((u8 *)conn + 0x64) = 0;
    *(u16 *)((u8 *)conn + 0x66) = 0;

    /* receive and send buffers sized from the owner's limits */
    if (gti2AllocateBuffer((u8 *)conn + 0x44, *(s32 *)((u8 *)owner + 0x3C)) == 0) {
        goto fail;
    }
    if (gti2AllocateBuffer((u8 *)conn + 0x50, *(s32 *)((u8 *)owner + 0x38)) == 0) {
        goto fail;
    }

    result = Vector_New(0x10, 0x40, 0);
    *(s32 *)((u8 *)conn + 0x5C) = result;
    if (*(s32 *)((u8 *)conn + 0x5C) == 0) {
        goto fail;
    }

    result = Vector_New(0x10, 0x40, 0);
    *(s32 *)((u8 *)conn + 0x60) = result;
    if (*(s32 *)((u8 *)conn + 0x60) == 0) {
        goto fail;
    }

    result = Vector_New(0x4, 0x2, 0);
    *(s32 *)((u8 *)conn + 0x98) = result;
    if (*(s32 *)((u8 *)conn + 0x98) == 0) {
        goto fail;
    }

    result = Vector_New(0x4, 0x2, 0);
    *(s32 *)((u8 *)conn + 0x9C) = result;
    if (*(s32 *)((u8 *)conn + 0x9C) == 0) {
        goto fail;
    }

    TableEnter(*(void **)((u8 *)owner + 0xC), &conn);
    result = gti2FindConnection(owner, address, (s16)port);
    *(s32 *)connOut = result;
    if (result != 0) {
        return 0;
    }

fail:
    if (conn == 0) {
        goto done;
    }

    gpiFree(*(void **)((u8 *)conn + 0x44));
    gpiFree(*(void **)((u8 *)conn + 0x50));

    result = *(s32 *)((u8 *)conn + 0x5C);
    if (result != 0) {
        Vector_Free(result);
    }
    result = *(s32 *)((u8 *)conn + 0x60);
    if (result != 0) {
        Vector_Free(result);
    }
    result = *(s32 *)((u8 *)conn + 0x98);
    if (result != 0) {
        Vector_Free(result);
    }
    result = *(s32 *)((u8 *)conn + 0x9C);
    if (result != 0) {
        Vector_Free(result);
    }

    gpiFree(conn);

done:
    return 1;

}

#pragma scheduling off
/* Remove a GT2 connection from the structures tracking it on its owning socket:
 * a closed connection is dropped from the socket's connection vector, any other
 * from its address/port table.  Does nothing while a close is pending or a
 * callback is still running on the connection. */
void gti2RemoveConnection(s32 conn)
{
    s32 Vector_GetCount(s32);
    s32 *Vector_GetItem(s32, s32);
    void Vector_RemoveItem(s32, s32);
    void TableRemove(s32, void *);
    if (M2C_FIELD((void *)conn, s32 *, GT2_CONNECTION_CLOSE_PENDING) || M2C_FIELD((void *)conn, s32 *, GT2_CONNECTION_CALLBACKS)) {
        return;
    }
    if (M2C_FIELD((void *)conn, s32 *, GT2_CONNECTION_STATE) == GT2_STATE_CLOSED) {
        s32 count = Vector_GetCount(M2C_FIELD(M2C_FIELD((void *)conn, void **, GT2_CONNECTION_SOCKET), s32 *, GT2_SOCKET_CONNECTIONS));
        s32 i = 0;
        if (count <= 0) return;
        do {
            if (conn == *Vector_GetItem(M2C_FIELD(M2C_FIELD((void *)conn, void **, GT2_CONNECTION_SOCKET), s32 *, GT2_SOCKET_CONNECTIONS), i)) {
                Vector_RemoveItem(M2C_FIELD(M2C_FIELD((void *)conn, void **, GT2_CONNECTION_SOCKET), s32 *, GT2_SOCKET_CONNECTIONS), i);
                return;
            }
            i++;
        } while (i < count);
        return;
    } else {
        TableRemove(M2C_FIELD(M2C_FIELD((void *)conn, void **, GT2_CONNECTION_SOCKET), s32 *, GT2_SOCKET_CONNECTION_TABLE), &conn);
    }
    return;
}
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

