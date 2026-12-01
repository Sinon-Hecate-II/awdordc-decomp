/* Split from main_0205CB68.c; original range 0x0205D3D0–0x0205D7F4. */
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
s32 gti2ThinkAndReapConnection(void **connectionArg, void **nowArg) {
    void *connection = *connectionArg;
    void *now = *nowArg;

    if (M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) != GT2_STATE_CLOSED) {
        if (!gti2ThinkConnection(connection, now)) return 0;
    }
    if (M2C_FIELD(connection, s32 *, GT2_CONNECTION_STATE) == GT2_STATE_CLOSED &&
        M2C_FIELD(connection, s32 *, GT2_CONNECTION_CLOSE_PENDING) == 0 &&
        M2C_FIELD(connection, s32 *, GT2_CONNECTION_CALLBACKS) == 0) {
        gti2RemoveConnection((s32)connection);
    }
    return 1;
}

/* Advance every connection the socket owns: walk its connection table with the
 * current tick, letting gti2ThinkAndReapConnection run each one's timers and
 * retries and reap the connections that closed.  Returns 1 on success, 0 when
 * the table walk was interrupted. */
s32 gti2ThinkSocketConnections(void *socket) {
    s32 TableMapSafe2(s32, s32 (*)(void **,void **), s32 *);
    s32 GetSystemTickMilliseconds();
    s32 gti2ThinkAndReapConnection(void **,void **);
    s32 now;

    now = GetSystemTickMilliseconds();
    if (TableMapSafe2(M2C_FIELD(socket, s32 *, GT2_SOCKET_CONNECTION_TABLE), &gti2ThinkAndReapConnection, &now) == 0) {
        return 1;
    }
    return 0;
}

/* Remove every connection of the socket that has been closed: walk the socket's
 * closed-connection vector from the end and remove each connection from it. */
void gti2RemoveClosedConnections(void *socket) {
    s32 Vector_GetCount(s32);
    s32 *Vector_GetItem(s32, s32);
    s32 index;

    index = Vector_GetCount(M2C_FIELD(socket, s32 *, GT2_SOCKET_CONNECTIONS)) - 1;
    if (index < 0) {
        return;
    }
    do {
        gti2RemoveConnection(*Vector_GetItem(M2C_FIELD(socket, s32 *, GT2_SOCKET_CONNECTIONS), index));
        index -= 1;
    } while (index >= 0);
}

/* Fail a GT2 socket once, when a raw send or receive hit an unrecoverable
 * error: fail every connection the socket owns through the closed notification,
 * run the socket's error callback (which may free it) and free the socket if the
 * callback left it in place. */
void gti2SocketError(void *socket) {
    void GT2NotifyConnectionClosed(void *);
    s32 gti2SocketErrorCallback(void *);

    if (M2C_FIELD(socket, s32 *, GT2_SOCKET_ERROR)) return;
    M2C_FIELD(socket, s32 *, GT2_SOCKET_ERROR) = 1;
    GT2NotifyConnectionClosed(socket);
    if (!gti2SocketErrorCallback(socket)) return;
    gti2FreeSocket(socket);
}

/* GameSpy GT2 gt2AddressToString: format an IPv4 address and/or a port as
   "ip:port", "ip" or ":port" into buf, or into the next of the two rotating
   static buffers when buf is 0, and return the buffer used. */
char *gt2AddressToString(s32 ip, s32 port, char *buf) {
    s32 IpToString(s32);
    s32 StringFormat(char *, const char *, ...);
    extern s32 gGt2AddressStringIndex;
    extern char gGt2AddressStringBuffers[], sGt2AddressAndPortFormat[], sGt2AddressFormat[], sGt2PortFormat[];
    volatile s32 saved;
    if (!buf) {
        gGt2AddressStringIndex ^= 1;
        buf = gGt2AddressStringBuffers + gGt2AddressStringIndex * 22;
    }
    if (ip) {
        saved = ip;
        if (port) StringFormat(buf, sGt2AddressAndPortFormat, IpToString(ip), port);
        else StringFormat(buf, sGt2AddressFormat, IpToString(ip));
    } else {
        if (!port) *buf = 0;
        else StringFormat(buf, sGt2PortFormat, port);
    }
    return buf;
}

#pragma opt_common_subs off
/* GameSpy GT2 gt2StringToAddress: split "host:port" into a 32-bit IPv4 address
   (resolving the host when it is not a dotted quad) and a 16-bit port.  Returns
   1 when the string was parsed, 0 otherwise. */
s32 gt2StringToAddress(char *string, s32 *ipOut, u16 *portOut) {
    char *StringFindChar(char *, s32);
    M2C_UNK AssertFailed(M2C_UNK, M2C_UNK, M2C_UNK, s32);
    void MemCopy(void *, const void *, s32);
    s32 ParseInt(char *);
    s32 ghiInetAddr(void *);
    void *ghiResolveHostname(void *);
    extern u16 gCharClassTable[];
    extern char sAssertLenHostLenMax[];
    extern char sGt2UtilityFile[];
    extern char sGt2StringToAddressFunc[];
    char hostBuf[0x104];
    char *host;
    s32 *ip;
    u16 *port;
    s32 portValue;
    s32 ipValue;

    host = string;
    ip = ipOut;
    port = portOut;
    if (host == 0 || *host == 0) { ipValue = 0; portValue = ipValue; } else {
        char *colon = StringFindChar(host, ':');
        portValue = (s32)colon;
        if (colon == 0) { portValue = 0; } else {
            if (colon == host) { host = 0; ipValue = 0; } else {
                s32 len = (s32)colon - (s32)host;
                if (len >= 0x100) {
                    AssertFailed((M2C_UNK)sAssertLenHostLenMax, (M2C_UNK)sGt2UtilityFile, (M2C_UNK)sGt2StringToAddressFunc, 0x81);
                }
                    MemCopy(hostBuf, host, len);
                    host = hostBuf;
                    hostBuf[len] = 0;
            }
                {
                    char *p = colon + 1;
                    signed char ch = *p;
                    while (ch != 0) {
                        s32 digit = (ch < 0 || ch >= 0x80) ? 0 : gCharClassTable[ch] & 8;
                        if (digit == 0) return 0;
                        p++;
                        ch = *p;
                    }
                }
            {
                s32 value = ParseInt((char *)(portValue + 1));
                if (value < 0 || value > 0xffff) {
                    return 0;
                }
                portValue = (u16)value;
            }
        }
        if (host != 0) {
            ipValue = ghiInetAddr(host);
            if (ipValue == -1) {
                void *hostent = ghiResolveHostname(host);
                if (hostent == 0) {
                    return 0;
                }
                {
                    void *addrList = *(void **)((char *)hostent + 0xc);
                    void *addr = *(void **)((char *)addrList + 0);
                    ipValue = *(s32 *)((char *)addr + 0);
                }
            }
        }
    }
    if (ip != 0) {
        *ip = ipValue;
    }
    if (port != 0) {
        *port = (u16)portValue;
    }
    return 1;
}
#pragma opt_common_subs reset
/* GameSpy GT2's gti2NormalizeMessage: fill a message passed as a null pointer in
 * with the shared empty message, and a length of -1 with the message's byte
 * length including its terminator; any other length is left alone. */
void gti2NormalizeMessage(M2C_UNK **message, s32 *length) {
    s32 StringLength(M2C_UNK *);
    extern M2C_UNK sGt2EmptyMessage;
    M2C_UNK *text;

    text = *message;
    if (text == NULL) {
        *message = &sGt2EmptyMessage;
        *length = 0;
        return;
    }
    if (*length != -1) {
        return;
    }
    *length = StringLength(text) + 1;
}

/* Find the NAT-negotiation peer record with the given address in the manager's
 * peer vector, or NULL when no peer has it. */
void *FindNatNegPeer(s32 address) {
    s32 Vector_GetCount(s32);
    s32 *Vector_GetItem(s32, s32);
    extern M2C_UNK gNatNegManager;
    s32 i;
    s32 *peer;

    if (!M2C_FIELD(&gNatNegManager, s32 *, NATNEG_PEERS)) return 0;
    for (i = 0; i < Vector_GetCount(M2C_FIELD(&gNatNegManager, s32 *, NATNEG_PEERS)); i++) {
        peer = Vector_GetItem(M2C_FIELD(&gNatNegManager, s32 *, NATNEG_PEERS), i);
        if (M2C_FIELD(peer, s32 *, NATNEG_PEER_ADDRESS) == address) return peer;
    }
    return 0;
}

/* The peer vector's element destructor: close the peer's socket, mark the handle
 * invalid and put the record's state at DONE so it cannot be reused. */
void NatNeg_DestroyPeer(void *peer) {
    s32 ghiCloseSocket(s32);
    if (M2C_FIELD(peer, s32 *, NATNEG_PEER_SOCKET) != -1) ghiCloseSocket(M2C_FIELD(peer, s32 *, NATNEG_PEER_SOCKET));
    M2C_FIELD(peer, s32 *, NATNEG_PEER_SOCKET) = -1;
    M2C_FIELD(peer, s32 *, NATNEG_PEER_STATE) = NATNEG_STATE_DONE;
}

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

