/* Split from main_0201CB4C.c; original range 0x0201D0F4–0x0201D67C. */
#include "common.h"
#include "net_socket.h"
#include "tcp_socket.h"

#pragma scheduling off
void *IpReassemblePacket(void *packet,s32 *done);
#pragma scheduling on
/* Receives one IPv4 packet (ipHeader, packetLength bytes) from the link layer:
 * drops a packet whose destination is not this host, whose length or header
 * checksum is wrong, refreshes the ARP cache for the sender, reassembles the
 * fragments and hands the payload to the UDP, ICMP or TCP receive path. */
void IpReceivePacket(u8 *ipHeader, s32 packetLength);

/* The network receive thread's body: take the next Ethernet frame from the
 * stack's receive ring, hand an IPv4 or ARP frame to its handler, consume the
 * record, forever. */
void NetReceiveThreadMain(void);

u16 AllocateLocalPort(void);

/* Advance the network stack's 64-bit LCG and return the high 32 bits of the new state. */
s32 NetStackRandom(void) {
    extern M2C_UNK gNetStack;
    u64 multiplier;
    u64 state;
    u64 increment;
    u64 next;

    multiplier = M2C_FIELD(&gNetStack, u64 *, NETSTACK_RANDOM_MULT);
    state = M2C_FIELD(&gNetStack, u64 *, NETSTACK_RANDOM_STATE);
    increment = M2C_FIELD(&gNetStack, u64 *, NETSTACK_RANDOM_ADD);
    next = multiplier * state + increment;
    M2C_FIELD(&gNetStack, u64 *, NETSTACK_RANDOM_STATE) = next;
    return (s32)(next >> 32);
}

/* Point the scheduler's running socket object at `connection`, the raw socket the
 * network stack sends and receives on. */
void SetCurrentRawConnection(s32 connection) {
    extern M2C_UNK gSocketManager;
    M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), s32 *, SOCK_OBJECT_RAW) = connection;
}

/* Clear the raw connection the scheduler's running socket object works on, so
 * the stack stops sending and receiving on it. */
void ClearCurrentRawConnection(void) {
    extern M2C_UNK gSocketManager;
    void *socketObject = M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD);

    M2C_FIELD(socketObject, void **, SOCK_OBJECT_RAW) = 0;
}

/* Open the current socket as a raw, connectionless one for a plain
 * request/response exchange (DHCP, DNS): mark it listening for a reply and drop
 * any received data still buffered. */
void OpenRawConnection(void) {
    extern M2C_UNK gSocketManager;
    void *socketObject;
    void *socket;

    socketObject = M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD);
    socket = M2C_FIELD(socketObject, void **, SOCK_OBJECT_RAW);
    if (socket == 0) {
        return;
    }
    M2C_FIELD(socket, u8 *, SOCKET_STATE) = SOCKET_STATE_UDP_LISTEN;
    M2C_FIELD(socket, s32 *, SOCKET_RX_LENGTH) = 0;
}

/* Point the current socket's connection at the given peer: stage the peer port
 * and address and commit them (a loopback peer takes the link's own address),
 * then set the local port, allocating a free one when the caller passes none. */
void SetConnectionEndpoint(s32 localPort, s32 peerPort, s32 peerAddr) {
    extern M2C_UNK gSocketManager;
    extern M2C_UNK gNetStack;
    u16 AllocateLocalPort(void);
    M2C_UNK *thread;
    M2C_UNK *socket;
    s32 resolvedAddr;
    thread = (M2C_UNK *)M2C_FIELD(&gSocketManager, void **, 4);
    socket = (M2C_UNK *)M2C_FIELD(thread, void **, 0xA4);
    if (socket == 0) {
        return;
    }
    if (peerAddr == IP_LOOPBACK) {
        resolvedAddr = M2C_FIELD(&gNetStack, s32 *, NETSTACK_LOCAL_IP);
    } else {
        resolvedAddr = peerAddr;
    }
    M2C_FIELD(socket, u16 *, SOCKET_NEXT_PEER_PORT) = (u16)peerPort;
    M2C_FIELD(socket, u16 *, SOCKET_PEER_PORT) = M2C_FIELD(socket, u16 *, SOCKET_NEXT_PEER_PORT);
    M2C_FIELD(socket, s32 *, SOCKET_NEXT_PEER_ADDR) = resolvedAddr;
    M2C_FIELD(socket, s32 *, SOCKET_PEER_ADDR) = resolvedAddr;
    if (localPort != 0) {
        M2C_FIELD(socket, s16 *, SOCKET_LOCAL_PORT) = (s16)localPort;
        return;
    }
    M2C_FIELD(socket, s16 *, SOCKET_LOCAL_PORT) = AllocateLocalPort();
}

/* Reset the current socket's connection so it can be reused: give it back its
 * owning socket object and clear its state, receive length, pending send data and
 * data callback. */
void ResetCurrentConnection(void) {
    extern M2C_UNK gSocketManager;
    void *socketObject;
    void *connection;

    socketObject = M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD);
    connection = M2C_FIELD(socketObject, void **, SOCK_OBJECT_RAW);
    if (connection == 0) {
        return;
    }
    M2C_FIELD(connection, void **, SOCKET_OWNER) = socketObject;
    M2C_FIELD(connection, u8 *, SOCKET_STATE) = TCP_STATE_CLOSED;
    M2C_FIELD(connection, s32 *, SOCKET_RX_LENGTH) = 0;
    M2C_FIELD(connection, s32 *, CONN_PENDING_TX_LEN) = 0;
    M2C_FIELD(connection, s32 *, SOCKET_DATA_CB) = 0;
}

/* Detach the current raw connection from its owning socket object by clearing the
 * connection's owner field. */
void CloseRawConnection(void) {
    extern M2C_UNK gSocketManager;
    void *socketObject = M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD);
    s32 *connection = M2C_FIELD(socketObject, s32 **, SOCK_OBJECT_RAW);
    if (connection != 0) {
        M2C_FIELD(connection, s32 *, SOCKET_OWNER) = 0;
    }
}

/* Attach the raw socket the network stack is running on to `thread` (a send
 * connection's thread), so both directions work on the same socket. */
void SetThreadRawConnection(void *thread) {
    extern M2C_UNK gSocketManager;
    M2C_FIELD(thread, void **, SOCK_OBJECT_RAW) =
        M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), void **, SOCK_OBJECT_RAW);
}

/* Prepare a socket connection to wait for its peer: hand it a fresh random initial
 * sequence number (used as the send position too), mark it listening, then wake
 * its socket task and block until the task has taken the connection. */
void SocketStartListen(void *conn) {
    M2C_UNK OS_SleepThread(M2C_UNK);
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    s32 NetStackRandom();
    s32 sequence;
    s32 irqState;

    sequence = NetStackRandom();
    M2C_FIELD(conn, s32 *, TCP_CONN_SEND_SEQ) = sequence;
    M2C_FIELD(conn, s32 *, TCP_SOCK_SENTPOS) = sequence;
    M2C_FIELD(conn, s8 *, SOCKET_STATE) = CONN_STATE_LISTEN;
    irqState = OS_DisableInterrupts();
    M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 1;
    OS_SleepThread(0);
    OS_RestoreInterrupts(irqState);
}

/* Set the receive callback on the connection the running socket object works on. */
void SocketSetReceiveCallback(s32 callback) {
    extern M2C_UNK gSocketManager;
    void *thread = M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD);
    s32 *connection = M2C_FIELD(thread, s32 **, SOCK_OBJECT_RAW);
    if (connection != 0) {
        M2C_FIELD(connection, s32 *, SOCKET_DATA_CB) = callback;
    }
}

/* Start listening on the running socket object's connection: run the TLS server
 * handshake when its payload is TLS-wrapped, a plain TCP listen otherwise. */
void ListenTransport(void) {
    void func_02024b24();
    void SocketStartListen(void *);
    extern M2C_UNK gSocketManager;
    void *conn = (void *) M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), void **, SOCK_OBJECT_RAW);
    if (conn == 0) {
        return;
    }
    if (M2C_FIELD(conn, u8 *, SOCK_TLS_ACTIVE) != 0) {
        func_02024b24(conn);
    } else {
        SocketStartListen(conn);
    }
}

/* Opens a TCP connection: pick an initial send sequence, enter SYN_SENT, note
 * the tick and send the SYN segment, then wait (under the interrupt lock) for
 * the peer to answer, retrying the handshake up to three times.  Returns 0 once
 * the connection is established, 1 when the link is down or every attempt
 * timed out. */
s32 TcpConnect(void *conn) {
    u64 GetSystemTick();
    M2C_UNK TcpTransmitSegment(void *, M2C_UNK, M2C_UNK);
    extern M2C_UNK gNetStack;
    u32 attempts;
    s32 initialSequence;
    s32 irqState;

    initialSequence = NetStackRandom();
    attempts = 0;
loop_1:
    M2C_FIELD(conn, s32 *, TCP_CONN_SEND_SEQ) = initialSequence;
    M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_SYN_SENT;
    M2C_FIELD(conn, s32 *, SOCKET_STATE_TICK) = (s32)(GetSystemTick() >> 16);
    TcpTransmitSegment(conn, TCP_FLAG_SYN, 0x18);
    irqState = OS_DisableInterrupts();
    if ((M2C_FIELD(conn, u8 *, SOCKET_STATE) == TCP_STATE_SYN_SENT) && (M2C_FIELD(&gNetStack, s32 *, NETSTACK_LOCAL_IP) != 0)) {
        M2C_FIELD(conn, s32 *, SOCKET_TASK_STATE) = 1;
        OS_SleepThread(0);
    }
    OS_RestoreInterrupts(irqState);
    if (M2C_FIELD(conn, u8 *, SOCKET_STATE) == TCP_STATE_ESTABLISHED) {
        return 0;
    }
    if ((M2C_FIELD(&gNetStack, s32 *, NETSTACK_LOCAL_IP) == 0) || (++attempts >= 3U)) {
        return 1;
    }
    goto loop_1;
}

/* Connect the running socket object's socket on its own transport: TLS when the
 * socket wraps its payload in TLS records, a plain TCP connect otherwise.
 * Returns 1 when the socket object has no socket. */
s32 ConnectTransport(void){
extern M2C_UNK gSocketManager;
s32 TlsClientConnect(void*);
void *socket;
socket=M2C_FIELD(M2C_FIELD(&gSocketManager,void**,SOCKMGR_RUNNING_THREAD),void**,SOCK_OBJECT_RAW);
if(socket){
if(M2C_FIELD(socket,u8*,SOCK_TLS_ACTIVE))return TlsClientConnect(socket);
return TcpConnect(socket);
}
return 1;
}

/* Report the endpoint of the socket's connection once its transport is up (a TCP
 * stream established or a raw connection listening): *portOut gets the peer port,
 * *localAddrOut the local address, and the peer address is returned. 0 while the
 * socket has no such connection. */
s32 GetSocketEndpoints(u16 *portOut,u32 *localAddrOut) {
extern M2C_UNK gSocketManager;
void *conn=M2C_FIELD(M2C_FIELD(&gSocketManager,void**,4),void**,SOCK_OBJECT_RAW);
if(conn!=0&&(M2C_FIELD(conn,u8*,SOCKET_STATE)==TCP_STATE_ESTABLISHED||M2C_FIELD(conn,u8*,SOCKET_STATE)==SOCKET_STATE_UDP_LISTEN)){
if(portOut!=0)*portOut=M2C_FIELD(conn,u16*,SOCKET_PEER_PORT);
if(localAddrOut!=0)*localAddrOut=M2C_FIELD(conn,u32*,SOCKET_LOCAL_ADDR);
return M2C_FIELD(conn,s32*,SOCKET_PEER_ADDR);
}
return 0;
}

/* Start closing a TCP connection: a connection in SYN_RCVD or ESTABLISHED sends
 * its FIN (with ACK) and moves to FIN_WAIT1, a closed one does nothing, and any
 * other state is answered with a bare ACK. */
void TcpCloseConnection(void *conn) {
    M2C_UNK TaskYield();
    M2C_UNK TcpSendAck(void *, M2C_UNK);
    M2C_UNK TcpSendFinAck(void *, M2C_UNK);
    u8 state;

    TaskYield();
    state = M2C_FIELD(conn, u8 *, SOCKET_STATE);
    if ((u32)(u8)(state + 0xFD) <= 1U) {
        TcpSendFinAck(conn, 0x19);
        M2C_FIELD(conn, u8 *, SOCKET_STATE) = TCP_STATE_FIN_WAIT1;
        return;
    }
    if (state == TCP_STATE_CLOSED) {
        return;
    }
    TcpSendAck(conn, 0x1A);
}

void CloseTransport(void) {
    void TlsSendCloseNotify(void *);
    void TcpCloseConnection(void *);
    extern M2C_UNK gSocketManager;
    void *transportSocket = M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), void **, SOCK_OBJECT_RAW);

    /* Send TLS shutdown notification when needed, then close the active TCP transport. */
    if (transportSocket == 0) {
        return;
    }
    if (M2C_FIELD(transportSocket, u8 *, SOCK_TLS_ACTIVE) != 0) {
        TlsSendCloseNotify(transportSocket);
    }
    TcpCloseConnection(transportSocket);
}

void WaitForTlsCloseNotify(void) {
    extern M2C_UNK gSocketManager, gNetStack;
    void TlsResetChannel(void *);
    M2C_UNK NetStackWaitIdle();
    u64 GetSystemTick(void);
    void *socketManagerEntry = M2C_FIELD(&gSocketManager, void **, 4);
    void *rawConnection = M2C_FIELD(socketManagerEntry, void **, NETSTACK_SOCKET_RAW_CONNECTION);
    s32 startTick;

    /* Wait briefly for a TLS close alert to drain, then close the transport. */
    if (!rawConnection) return;
    if (M2C_FIELD(rawConnection, u8 *, SOCK_TLS_ACTIVE)) {
        TlsResetChannel(rawConnection);
    }
    startTick = (u32)(GetSystemTick() >> 16);
    goto check;
loop:
    NetStackWaitIdle();
check:
    if (!M2C_FIELD(&gNetStack, s32 (**)(void), NETSTACK_POLL)() || !M2C_FIELD(rawConnection, u8 *, TCP_SOCK_STATE)) goto done;
    if ((s32)((u32)(GetSystemTick() >> 16) - startTick) < NETSTACK_TLS_CLOSE_WAIT) goto loop;
done:
    M2C_FIELD(rawConnection, u8 *, TCP_SOCK_STATE) = 0;
}

/* Waits for a datagram connection's pending datagram (an ICMP reply): reports
 * the datagram's byte length in sizeOut and returns the connection's receive
 * buffer it sits in.  Sleeps until the connection has one, first asking its
 * task to service the connection. */
s32 PeekDatagramReceivedData(s32 *sizeOut, void *connection) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_SleepThread(M2C_UNK);
    M2C_UNK OS_RestoreInterrupts(s32);
    s32 length;
    s32 saved;

    saved = OS_DisableInterrupts();
    length = M2C_FIELD(connection, s32 *, CONN_RX_PENDING_LEN);
    while (length == 0) {
        M2C_FIELD(connection, s32 *, CONN_TASK_ID) = 3;
        OS_SleepThread(0);
        length = M2C_FIELD(connection, s32 *, CONN_RX_PENDING_LEN);
    }
    OS_RestoreInterrupts(saved);
    *sizeOut = length;
    return M2C_FIELD(connection, s32 *, CONN_RX_BUFFER);
}

/* Peek at what a raw connection has received: when it has no data and is still
 * established, ask its task for some and sleep until the data arrives (or the
 * connection closes).  Reports the byte count in sizeOut and returns the
 * receive buffer, or reports 0 and returns 0 when nothing is available. */
s32 PeekReceivedData(u32 *sizeOut, M2C_UNK connection) {
    s32 OS_DisableInterrupts(void);
    M2C_UNK OS_SleepThread(M2C_UNK);
    M2C_UNK OS_RestoreInterrupts(s32);
    M2C_UNK TaskYield(void);
    s32 saved;
    s32 available;

    if (M2C_FIELD((void *)connection, u32 *, CONN_RX_POS) == 0 &&
        M2C_FIELD((void *)connection, u8 *, CONN_STATE) == CONN_STATE_ESTABLISHED) {
        saved = OS_DisableInterrupts();
        while (M2C_FIELD((void *)connection, u32 *, CONN_RX_POS) == 0 &&
               M2C_FIELD((void *)connection, u8 *, CONN_STATE) == CONN_STATE_ESTABLISHED) {
            M2C_FIELD((void *)connection, s32 *, CONN_TASK_ID) = 2;
            OS_SleepThread(0);
        }
        OS_RestoreInterrupts(saved);
    } else {
        TaskYield();
    }
    available = M2C_FIELD((void *)connection, u32 *, CONN_RX_POS);
    *sizeOut = (u32)available;
    if (available != 0) {
        return (s32)M2C_FIELD((void *)connection, void **, CONN_RX_BUFFER);
    }
    return 0;
}

/* Peek at the current socket's received data without consuming it: a datagram
 * (UDP/ICMP) raw connection waits for and returns its pending datagram, a TLS
 * connection returns its pending record, and anything else returns its
 * established TCP receive window.  The byte count goes to sizeOut; a socket with
 * no current connection reports sizeOut 0 and returns 0. */
s32 PeekSocketReceivedData(s32 *sizeOut) {
    s32 PeekDatagramReceivedData(s32 *, void *);
    s32 PeekReceivedData(u32 *, M2C_UNK);
    s32 TlsPeekReceivedData(s32 *, void *);
    extern M2C_UNK gSocketManager;
    void *socket;
    void *connection;
    u8 datagramState;

    socket = M2C_FIELD(&gSocketManager, void **, 0x4);
    connection = M2C_FIELD(socket, void **, SOCK_OBJECT_RAW);
    if (connection == 0) goto fail;
    /* CONN_STATE 10 (raw/UDP) or 11 (ICMP): a datagram connection */
    datagramState = (u8)(M2C_FIELD(connection, u8 *, CONN_STATE) + 0xF6);
    if (datagramState <= 1) {
        return PeekDatagramReceivedData(sizeOut, connection);
    }
    if (M2C_FIELD(connection, u8 *, SOCK_TLS_ACTIVE) != 0) {
        return TlsPeekReceivedData(sizeOut, connection);
    }
    return PeekReceivedData((u32 *)sizeOut, (M2C_UNK)connection);

fail:
    *sizeOut = 0;
    return 0;
}

void ConsumeReceivedData(u32 arg0, void *arg1);

/* Consume `count` bytes of the current socket's received data: a TLS socket drops
 * them from its pending record, any other socket from its receive buffer. */
void ConsumeConnectionReceivedData(u32 count);

s32 TcpSendBuffer(M2C_UNK data, s32 length, M2C_UNK socket, s32 probe);

/* Send the first buffer through the TCP socket; when that made progress and a
 * second buffer is given, send that one too (in normal, non-probe mode). */
void TcpSendBuffers(M2C_UNK src1, s32 len1, M2C_UNK src2, s32 len2, s32 sock, s32 probe);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Sends up to two buffers through the TCP socket until the link stops accepting
 * data or 0x9F ticks pass without progress; returns the number of bytes sent. */
s32 TcpSendData(s32 src1, s32 len1, s32 src2, s32 len2, void *sock);
#pragma pop
/* Send up to two buffers through the current socket: a UDP (kind 10) or ICMP
 * (kind 11) socket sends each buffer as its own datagram, while a stream socket
 * (TLS or plain TCP) sends both in one call.  Returns the bytes sent, or 0 when
 * the socket or the link is unavailable. */
s32 SendSocketData(s32 src1,s32 len1,s32 src2,s32 len2);

