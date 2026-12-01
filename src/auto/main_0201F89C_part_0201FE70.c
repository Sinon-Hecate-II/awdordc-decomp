/* Split from main_0201F89C.c; original range 0x0201FE70–0x0201FF78. */
#include "common.h"
#include "net_socket.h"

/* Put the socket into listen on its receive port: the socket's task binds that
 * port to the connection and starts the transport listening, then reports the
 * peer endpoint the connection ends up with through peerPort and peerAddr.
 * Fails with -28 when the network or the socket is gone, uninitialised or busy
 * or has no receive port yet, -39 when the socket is not ready, and -6 when it
 * is not a blocking stream socket. */
s32 SocketListen(void *sock, u16 *peerPort, s32 *peerAddr);

/* Task half of SocketListen: bind the socket's receive port to its raw connection
 * and start the transport listening, drop the connection's pending receive bytes,
 * then report the peer endpoint back through the task's out-pointers and mark the
 * socket's operation done, all under the connection mutex. */
s32 SocketListenTask(void *task);

/* Bind a local receive port to the socket and, when the socket is receive-only,
 * start connecting it to its peer.  Fails with SOCK_ERROR when the network or the
 * socket is unavailable, SOCK_NOT_READY when the socket is not initialised, and
 * SOCK_ALREADY when a task is already running on it. */
s32 SocketBind(void *sock,s32 port);

/* Start a connect to the peer port and IPv4 address: refuse when the network
 * stack is down, the socket is torn down or busy, or an operation is already
 * running.  A finished operation reports its result, a running one its progress,
 * and an idle socket points its raw connection at the peer and queues the
 * connect task. */
s32 SocketConnect(void *sock, s16 peerPort, s32 peerAddr);

/* Queue a connect task for the socket: its callback gets the local port bound to
 * the connection and the peer port/address the connect goes to, and the socket is
 * marked busy until the task reports. Returns SOCK_NO_MEMORY when no task record
 * could be allocated, else the result of posting the task. */
s32 SocketSubmitConnectTask(void *sock);

/* Connect task of a socket: point the raw connection at the peer from the task
 * record and run the transport's connect under the connection mutex.  On failure
 * the socket is flagged and SOCK_CONNECT_FAILED reported; otherwise the operation
 * is marked done. */
s32 SocketConnectTask(void *task);

#pragma optimization_level 2
/* Receive up to len bytes from sock into buf, taking the receive connection's
 * mutex around the call and reporting the sender through peerPort/peerAddr.
 * A non-blocking call (SOCK_RECV_NONBLOCK, or a socket whose blocking mode was
 * cleared) only try-locks the connection and fails with SOCK_WOULD_BLOCK when no
 * data can be read, and a blocking call is refused inside an IRQ handler.
 * Returns the received byte count, or SOCK_ERROR / SOCK_NOT_READY / SOCK_ABORTED
 * when the network, the socket or its state is not usable. */
s32 SocketRecvFrom(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags);
#pragma optimization_level reset
/* Receive up to len bytes from sock into buf with the socket's mutex already
 * held, through the path its state selects: a receive-only socket takes the
 * next queued record, while a duplex socket reads the connection's receive
 * window and releases it once the read finished.  With the peek bit (2) set in
 * flags the raw connection is told to keep the record for the duration of the
 * call; wait is passed on as the receive flags (bit 0: wait for data). */
s32 SocketRecvLocked(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 wait, s32 flags);

/* Receive up to len bytes from a duplex socket into buf.  A connected socket
 * always runs the receive through a task; a socket that is still handshaking
 * reads the transport's receive window first, and only when nothing is queued
 * (SOCK_WOULD_BLOCK) and the caller asked to wait does it start the receive
 * task, which sleeps until data arrives. */
s32 SocketRecvData(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags);

#pragma optimize_for_speed off
s32 SocketRecvFromWindow(void *arg0, M2C_UNK arg1, s32 arg2, u16 *arg3, s32 *arg4) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    M2C_UNK MI_CpuCopy8(s32, M2C_UNK, s32);
    s32 GetRecvWindowData(void *, s32 *, u16 *, u16 *, s32 *);
    s32 spC;
    s32 sp8;
    u16 sp6;
    u16 sp4;
    s32 temp_r0;
    s32 temp_r4;
    s8 temp_r1;
    s32 var_r2;
    s32 var_r5;
    s32 var_r7;
    void *temp_r1_2;

    var_r7 = arg2;
    temp_r4 = OS_DisableInterrupts();
    temp_r0 = GetRecvWindowData(arg0, &spC, &sp6, &sp4, &sp8);
    if (temp_r0 != 0) {
        var_r5 = spC;
        if (var_r5 == 0) {
            var_r5 = -6;
        } else {
            temp_r1 = M2C_FIELD(arg0, s8 *, 0x73);
            var_r2 = 1;
            if (var_r7 > var_r5) {
                var_r7 = var_r5;
            }
            if (temp_r1 != 0 && temp_r1 != 4) {
                var_r2 = 0;
            }
            if (var_r2 != 0) {
                var_r5 = var_r7;
            }
            MI_CpuCopy8(temp_r0, arg1, var_r7);
            temp_r1_2 = M2C_FIELD(arg0, void **, 0x64);
            if (M2C_FIELD(temp_r1_2, s8 *, 0xFE) == 0) {
                *(s32 *)((char *)temp_r1_2 + 0xF8) = *(s32 *)((char *)temp_r1_2 + 0xF8) + var_r5;
            }
        }
    } else {
        if (spC == 0) {
            var_r5 = 0;
        } else {
            var_r5 = -0x1C;
        }
        M2C_FIELD(arg0, s16 *, 0x70) = (s16)(M2C_FIELD(arg0, s16 *, 0x70) & ~6);
    }
    if (var_r5 >= 0) {
        if (arg3 != 0 && arg4 != 0) {
            *arg3 = sp4;
            *arg4 = sp8;
        }
        if (M2C_FIELD(arg0, u16 *, 0x74) == 0) {
            M2C_FIELD(arg0, u16 *, 0x74) = sp6;
        }
    }
    OS_RestoreInterrupts(temp_r4);
    return var_r5;
}
#pragma optimize_for_speed reset
/* Report the next unread bytes of a duplex socket's transport connection: return
 * the connection's receive buffer advanced by the bytes already consumed (the raw
 * connection's pending count), set *remaining to the bytes left (-1 when the
 * pending count ran past it) and fill in the connection's local and remote
 * endpoint.  When exactly caught up on a connection that is not established there
 * is nothing to read and 0 is returned. */
s32 GetRecvWindowData(void *sock,s32 *remaining,u16 *localPort,u16 *remotePort,s32 *remoteIp);

/* Start an asynchronous receive of up to len bytes into buf: allocate a receive
 * task record, fill in its buffer, length and the two peer-endpoint out-pointers,
 * and post it to the socket. */
s32 SocketStartRecvTask(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr);

s32 SocketRecvFromTask(void *arg0);

/* Queue the task that consumes the connection's pending receive data once enough
 * of it has arrived: nothing happens while the pending byte count is below the
 * connection's receive-window release threshold. */
s32 SocketReleaseRecvWindow(void *sock);

/* Task half of SocketReleaseRecvWindow: hand the bytes the socket's raw
 * connection has queued to the connection's receive-data consumer. */
void SocketReleaseRecvWindowTask(void *task);

#pragma dont_inline on
/* Take the bytes queued on a socket's raw connection: under an interrupt lock
 * read the pending received count (CONN_RECV_PENDING), clear it and hand it to the
 * active connection's receive-data consumer.  Returns the bytes that were
 * waiting, 0 when none were. */
s32 ConsumeSocketReceivedBytes(s32 sock);

/* Receive up to len bytes from a stream socket's queued receive records into
 * buf, reporting the record's peer port and address when asked.  With the wait
 * bit set in flags it sleeps until a record arrives; otherwise it fails with
 * SOCK_WOULD_BLOCK.  The record is dequeued and freed unless the socket is
 * being peeked at. */
s32 SocketRecv(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags);

/* Data-arrival callback for a stream socket: wrap the received payload in a
 * record (header REC_LEN/REC_PORT/REC_ADDR, then the data), append it to the
 * raw connection's receive queue unless it is full or the allocation fails,
 * update the socket's peer and local port, then wake the reader. */
s32 SocketQueueReceivedData(void *data, s16 len, void *sock);

/* Send up to len bytes from buf to peerPort/peerAddr — or to the socket's own
 * peer when both are 0 — taking the send connection's mutex around the call.
 * A non-blocking call (SOCK_RECV_NONBLOCK, or a socket whose blocking mode was
 * cleared) only try-locks the connection and fails with SOCK_WOULD_BLOCK when it
 * is busy.  Returns the bytes sent, or SOCK_ERROR / SOCK_NOT_READY /
 * SOCK_ABORTED when the network, the socket or its state is not usable. */
s32 SocketSendTo(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags);

s32 SocketSendLocked(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 wait);

#pragma dont_inline reset

/* Get a writable span's starting index and size, sleeping until enough room opens if requested. */
s32 SocketGetSendRingSpace(void *socket, s32 requestedBytes, s32 minimumBytes, s32 *writePosition, s32 flags);

/* Bytes free in the socket's send ring: the gap between the read and write
 * positions, minus the one slot that tells a full ring from an empty one. */
s32 SocketGetSendRingFreeBytes(void *sock);

