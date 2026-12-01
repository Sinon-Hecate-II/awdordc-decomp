/* Split from main_0201CB4C.c; original range 0x0201D70C–0x0201DB20. */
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
s32 NetStackRandom(void);

/* Point the scheduler's running socket object at `connection`, the raw socket the
 * network stack sends and receives on. */
void SetCurrentRawConnection(s32 connection);

/* Clear the raw connection the scheduler's running socket object works on, so
 * the stack stops sending and receiving on it. */
void ClearCurrentRawConnection(void);

/* Open the current socket as a raw, connectionless one for a plain
 * request/response exchange (DHCP, DNS): mark it listening for a reply and drop
 * any received data still buffered. */
void OpenRawConnection(void);

/* Point the current socket's connection at the given peer: stage the peer port
 * and address and commit them (a loopback peer takes the link's own address),
 * then set the local port, allocating a free one when the caller passes none. */
void SetConnectionEndpoint(s32 localPort, s32 peerPort, s32 peerAddr);

/* Reset the current socket's connection so it can be reused: give it back its
 * owning socket object and clear its state, receive length, pending send data and
 * data callback. */
void ResetCurrentConnection(void);

/* Detach the current raw connection from its owning socket object by clearing the
 * connection's owner field. */
void CloseRawConnection(void);

/* Attach the raw socket the network stack is running on to `thread` (a send
 * connection's thread), so both directions work on the same socket. */
void SetThreadRawConnection(void *thread);

/* Prepare a socket connection to wait for its peer: hand it a fresh random initial
 * sequence number (used as the send position too), mark it listening, then wake
 * its socket task and block until the task has taken the connection. */
void SocketStartListen(void *conn);

/* Set the receive callback on the connection the running socket object works on. */
void SocketSetReceiveCallback(s32 callback);

/* Start listening on the running socket object's connection: run the TLS server
 * handshake when its payload is TLS-wrapped, a plain TCP listen otherwise. */
void ListenTransport(void);

/* Opens a TCP connection: pick an initial send sequence, enter SYN_SENT, note
 * the tick and send the SYN segment, then wait (under the interrupt lock) for
 * the peer to answer, retrying the handshake up to three times.  Returns 0 once
 * the connection is established, 1 when the link is down or every attempt
 * timed out. */
s32 TcpConnect(void *conn);

/* Connect the running socket object's socket on its own transport: TLS when the
 * socket wraps its payload in TLS records, a plain TCP connect otherwise.
 * Returns 1 when the socket object has no socket. */
s32 ConnectTransport(void);

/* Report the endpoint of the socket's connection once its transport is up (a TCP
 * stream established or a raw connection listening): *portOut gets the peer port,
 * *localAddrOut the local address, and the peer address is returned. 0 while the
 * socket has no such connection. */
s32 GetSocketEndpoints(u16 *portOut,u32 *localAddrOut);

/* Start closing a TCP connection: a connection in SYN_RCVD or ESTABLISHED sends
 * its FIN (with ACK) and moves to FIN_WAIT1, a closed one does nothing, and any
 * other state is answered with a bare ACK. */
void TcpCloseConnection(void *conn);

void CloseTransport(void);

void WaitForTlsCloseNotify(void);

/* Waits for a datagram connection's pending datagram (an ICMP reply): reports
 * the datagram's byte length in sizeOut and returns the connection's receive
 * buffer it sits in.  Sleeps until the connection has one, first asking its
 * task to service the connection. */
s32 PeekDatagramReceivedData(s32 *sizeOut, void *connection);

/* Peek at what a raw connection has received: when it has no data and is still
 * established, ask its task for some and sleep until the data arrives (or the
 * connection closes).  Reports the byte count in sizeOut and returns the
 * receive buffer, or reports 0 and returns 0 when nothing is available. */
s32 PeekReceivedData(u32 *sizeOut, M2C_UNK connection);

/* Peek at the current socket's received data without consuming it: a datagram
 * (UDP/ICMP) raw connection waits for and returns its pending datagram, a TLS
 * connection returns its pending record, and anything else returns its
 * established TCP receive window.  The byte count goes to sizeOut; a socket with
 * no current connection reports sizeOut 0 and returns 0. */
s32 PeekSocketReceivedData(s32 *sizeOut);

void ConsumeReceivedData(u32 arg0, void *arg1);

/* Consume `count` bytes of the current socket's received data: a TLS socket drops
 * them from its pending record, any other socket from its receive buffer. */
void ConsumeConnectionReceivedData(u32 count) {
    void TlsConsumeReceivedData(u32, void *);
    void ConsumeReceivedData(u32, void *);
    extern M2C_UNK gSocketManager;
    void *connection = M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), void **, SOCK_OBJECT_RAW);

    if (connection == 0) return;
    if (M2C_FIELD(connection, u8 *, SOCK_TLS_ACTIVE) != 0)
        TlsConsumeReceivedData(count, connection);
    else
        ConsumeReceivedData(count, connection);
}

s32 TcpSendBuffer(M2C_UNK data, s32 length, M2C_UNK socket, s32 probe) {
    extern M2C_UNK gNetStack;
    M2C_UNK TcpSendSegment(M2C_UNK, s32, M2C_UNK, s32, s32);
    M2C_UNK TaskYield(void);

    M2C_UNK sock;
    s32 probeMode;
    M2C_UNK cursor;
    u32 remaining;
    u32 segmentLength;
    u32 available;
    u32 previousResult;
    u32 budget;
    u32 currentResult;
    u16 stackLimit;
    s32 zero;

    sock = socket;
    previousResult = M2C_FIELD(sock, s32 *, TCP_SOCK_RESULT);
    probeMode = probe;
    cursor = data;
    remaining = length;
    if (probeMode != 0) {
        available = 1;
    } else {
        available = M2C_FIELD(sock, u16 *, TCP_SOCK_ACKFLAG);
    }
    budget = (previousResult << 1) + 4;

    /* The send path enters with nonzero length and an established socket. */
    while (remaining != 0 && M2C_FIELD(sock, u8 *, TCP_SOCK_STATE) == 4) {
        segmentLength = M2C_FIELD(sock, u16 *, 0x2E);
        stackLimit = M2C_FIELD(&gNetStack, u16 *, 0x2);
        currentResult = M2C_FIELD(sock, s32 *, TCP_SOCK_RESULT);
        if ((u32)segmentLength >= (u32)available) {
            segmentLength = available;
        }
        if ((u32)stackLimit < (u32)segmentLength) {
            segmentLength = stackLimit;
        }
        if (probeMode == 0) {
            segmentLength &= ~1;
        }
        if (remaining < (u32)segmentLength) {
            segmentLength = remaining;
        }
        budget += currentResult - previousResult;
        previousResult = currentResult;
        if (budget-- == 0) {
            segmentLength = 0;
        }
        if (segmentLength == 0) {
            break;
        }
        zero = 0;
        available = available - segmentLength;
        TcpSendSegment(cursor, segmentLength, sock, 0x18, zero);
        TaskYield();
        cursor = (M2C_UNK)((u8 *)cursor + segmentLength);
        remaining = remaining - segmentLength;
    }
    return segmentLength;
}

/* Send the first buffer through the TCP socket; when that made progress and a
 * second buffer is given, send that one too (in normal, non-probe mode). */
void TcpSendBuffers(M2C_UNK src1, s32 len1, M2C_UNK src2, s32 len2, s32 sock, s32 probe) {
    s32 TcpSendBuffer(M2C_UNK, s32, M2C_UNK, s32);
    if ((TcpSendBuffer(src1, len1, sock, probe) != 0) && (len2 != 0)) {
        TcpSendBuffer(src2, len2, sock, 0);
    }
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Sends up to two buffers through the TCP socket until the link stops accepting
 * data or 0x9F ticks pass without progress; returns the number of bytes sent. */
s32 TcpSendData(s32 src1, s32 len1, s32 src2, s32 len2, void *sock) {
    u64 GetSystemTick();
    M2C_UNK NetStackWaitIdle();
    extern M2C_UNK gNetStack;
    s32 total;
    u32 lastSend;
    s32 left2;
    s32 split;
    s32 sendStart;
    s32 waitStart;
    s32 ptr1;
    u32 progress;
    s32 waited;
    u32 pollStart;
    s32 ptr2;
    u32 now1;
    u32 now2;
    s32 left1;

    ptr1 = src1;
    total = 0;
    left1 = len1;
    ptr2 = src2;
    left2 = len2;
    waited = 0;
    M2C_FIELD(sock, s32 *, TCP_SOCK_RESULT) = 0;
    lastSend = (u32)(GetSystemTick() >> 16);
    goto gate;
body:
    sendStart = M2C_FIELD(sock, s32 *, TCP_SOCK_SENDPOS);
    TcpSendBuffers(ptr1, left1, ptr2, left2, sock, waited);
    pollStart = (u32)(GetSystemTick() >> 16);
loop_2:
    NetStackWaitIdle();
    if ((M2C_FIELD(&gNetStack, s32 (**)(), NETSTACK_POLL)() != 0) && (M2C_FIELD(sock, u8 *, TCP_SOCK_STATE) == 4) && (M2C_FIELD(sock, s32 *, TCP_SOCK_SENDPOS) != M2C_FIELD(sock, s32 *, TCP_SOCK_SENTPOS))) {
        now1 = (u32)(GetSystemTick() >> 16);
        if ((s32)(now1 - pollStart) < 0xF) {
            if (!((waited != 0) && (M2C_FIELD(sock, u16 *, TCP_SOCK_ACKFLAG) != 0))) {
                goto loop_2;
            }
        }
    }
    progress = M2C_FIELD(sock, s32 *, TCP_SOCK_SENTPOS) - sendStart;
    if (progress > (u32)(M2C_FIELD(sock, s32 *, TCP_SOCK_SENDPOS) - sendStart)) {
        progress = 0;
    }
    total += progress;
    if (progress != 0) {
        lastSend = (u32)(GetSystemTick() >> 16);
    }
    M2C_FIELD(sock, s32 *, TCP_SOCK_SENDPOS) = (s32)M2C_FIELD(sock, s32 *, TCP_SOCK_SENTPOS);
    if ((M2C_FIELD(sock, u8 *, TCP_SOCK_STATE) == 4) && (M2C_FIELD(sock, u16 *, TCP_SOCK_ACKFLAG) == 0) && (progress == 0)) {
        if (waited == 0) {
            waitStart = (s32)(u32)(GetSystemTick() >> 16);
            goto check_22;
loop_22:
            NetStackWaitIdle();
            if (M2C_FIELD(sock, u16 *, TCP_SOCK_ACKFLAG) != 0) goto done_22;
check_22:
            if (M2C_FIELD(&gNetStack, s32 (**)(), NETSTACK_POLL)() != 0) {
                now2 = (u32)(GetSystemTick() >> 16);
                if ((s32)(now2 - waitStart) < 0xF) {
                    goto loop_22;
                }
            }
done_22:
            if (M2C_FIELD(sock, u16 *, TCP_SOCK_ACKFLAG) == 0) {
                waited = 1;
            }
        }
    } else {
        waited = 0;
    }
    if (progress < (u32)left1) {
        ptr1 += (s32)progress;
        left1 -= (s32)progress;
    } else {
        split = (s32)progress - left1;
        ptr1 = ptr2 + split;
        ptr2 = 0;
        left1 = left2 - split;
        left2 = 0;
    }
    goto gate;
gate:
    if ((M2C_FIELD(&gNetStack, s32 (**)(), NETSTACK_POLL)() == 0) || (left1 == 0)) {
        goto ret;
    }
    if (M2C_FIELD(sock, u8 *, TCP_SOCK_STATE) != 4) {
        goto ret;
    }
    progress = (u32)(GetSystemTick() >> 16);
    if ((s32)(progress - lastSend) >= 0x9F) {
        goto ret;
    }
    goto body;
ret:
    return total;
}
#pragma pop
/* Send up to two buffers through the current socket: a UDP (kind 10) or ICMP
 * (kind 11) socket sends each buffer as its own datagram, while a stream socket
 * (TLS or plain TCP) sends both in one call.  Returns the bytes sent, or 0 when
 * the socket or the link is unavailable. */
s32 SendSocketData(s32 src1,s32 len1,s32 src2,s32 len2){
extern M2C_UNK gSocketManager;extern M2C_UNK gNetStack;
void UdpSendSegment(s32,s32,void *);void func_0201b338(s32,s32,void *);s32 TlsSendAppData(s32,s32,s32,s32,void *);s32 TcpSendData(s32,s32,s32,s32,void *);
void *sock; s32 sent;
sock=M2C_FIELD(M2C_FIELD(&gSocketManager,void **,4),void **,0xa4);
if(sock!=0){
if(M2C_FIELD(sock,u8 *,SOCK_TRANSPORT)==10){if(len1)UdpSendSegment(src1,len1,sock);if(len2)UdpSendSegment(src2,len2,sock);sent=len1+len2;}
 else if(M2C_FIELD(sock,u8 *,SOCK_TRANSPORT)==11){if(len1)func_0201b338(src1,len1,sock);if(len2)func_0201b338(src2,len2,sock);sent=len1+len2;}
else if(M2C_FIELD(sock,u8 *,SOCK_TLS_ACTIVE))sent=TlsSendAppData(src1,len1,src2,len2,sock);
else sent=TcpSendData(src1,len1,src2,len2,sock);
if(M2C_FIELD(&gNetStack,u8 *,0)==0)return sent;
}return 0;
}

