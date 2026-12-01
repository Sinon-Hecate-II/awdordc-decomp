/* Split from main_0201F89C.c; original range 0x02020188–0x0202058C. */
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
s32 SocketRecvFromWindow(void *arg0, M2C_UNK arg1, s32 arg2, u16 *arg3, s32 *arg4);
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
s32 SocketReleaseRecvWindow(void *sock) {
    void SocketReleaseRecvWindowTask(void *);
    void *raw = M2C_FIELD(sock, void **, SOCK_RAW), *task;
    if (M2C_FIELD(raw, s32 *, CONN_RECV_PENDING) < M2C_FIELD(raw, u16 *, CONN_RECV_RELEASE_AT)) return 0;
    task = SocketAllocTask((s32 (*)(void *))SocketReleaseRecvWindowTask, sock, 0);
    if (!task) return SOCK_NO_MEMORY;
    return SocketSubmitRecvTask(sock, task);
}

/* Task half of SocketReleaseRecvWindow: hand the bytes the socket's raw
 * connection has queued to the connection's receive-data consumer. */
void SocketReleaseRecvWindowTask(void *task) {
    M2C_UNK ConsumeSocketReceivedBytes(s32);
    ConsumeSocketReceivedBytes(M2C_FIELD(task, s32 *, TASK_SOCKET));
}

#pragma dont_inline on
/* Take the bytes queued on a socket's raw connection: under an interrupt lock
 * read the pending received count (CONN_RECV_PENDING), clear it and hand it to the
 * active connection's receive-data consumer.  Returns the bytes that were
 * waiting, 0 when none were. */
s32 ConsumeSocketReceivedBytes(s32 sock) {
    s32 OS_DisableInterrupts(void);
    s32 OS_RestoreInterrupts(s32);
    void ConsumeConnectionReceivedData(s32);
    void *raw = M2C_FIELD(sock, void **, SOCK_RAW);
    s32 irq = OS_DisableInterrupts();
    s32 pending = M2C_FIELD(raw, s32 *, CONN_RECV_PENDING);
    if (pending) {
        M2C_FIELD(raw, s32 *, CONN_RECV_PENDING) = 0;
        ConsumeConnectionReceivedData(pending);
    }
    OS_RestoreInterrupts(irq);
    return pending;
}

/* Receive up to len bytes from a stream socket's queued receive records into
 * buf, reporting the record's peer port and address when asked.  With the wait
 * bit set in flags it sleeps until a record arrives; otherwise it fails with
 * SOCK_WOULD_BLOCK.  The record is dequeued and freed unless the socket is
 * being peeked at. */
s32 SocketRecv(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags) {
s32 OS_DisableInterrupts(); M2C_UNK OS_RestoreInterrupts(s32); M2C_UNK OS_SleepThread(void *); s32 SocketIsUnregistered(); M2C_UNK MI_CpuCopy8(M2C_UNK,M2C_UNK,s32); extern s32 gNetAllocator;
void *raw=M2C_FIELD(sock,void **,SOCK_RAW);
s32 irq=OS_DisableInterrupts(M2C_FIELD(raw,void **,CONN_RECV_HEAD));
void *rec=M2C_FIELD(raw,void **,CONN_RECV_HEAD);
s32 result;
if(rec==0) {
s32 wait=flags&1;
do {
if(!wait) {result=SOCK_WOULD_BLOCK; break;}

OS_SleepThread((char *)raw+CONN_RECV_THREAD);
if(SocketIsUnregistered(sock) == 0) {
s32 ready=0;
if(sock) ready=(M2C_FIELD(sock,s16 *,SOCK_FLAGS)&SOCK_FLAG_READY)!=0;
if(ready) goto next;
}
result=SOCK_ABORTED; break;
next:
rec=M2C_FIELD(raw,void **,CONN_RECV_HEAD);
} while(!rec);
}
if(rec) {
if(len>M2C_FIELD(rec,u16 *,REC_LEN)) len=M2C_FIELD(rec,u16 *,REC_LEN);
MI_CpuCopy8((char *)rec+REC_DATA,buf,len);
if(peerPort) M2C_FIELD(peerPort,u16 *,0)=M2C_FIELD(rec,u16 *,REC_PORT);
if(peerAddr) M2C_FIELD(peerAddr,s32 *,0)=M2C_FIELD(rec,s32 *,REC_ADDR);
result=M2C_FIELD(rec,u16 *,REC_LEN);
if(M2C_FIELD(raw,s8 *,CONN_RECV_HOLD)==0) {
M2C_FIELD(raw,void **,CONN_RECV_HEAD)=M2C_FIELD(rec,void **,REC_NEXT);
if(!M2C_FIELD(rec,void **,REC_NEXT)) M2C_FIELD(raw,void **,CONN_RECV_TAIL)=0;
((void (*)(void *))M2C_FIELD(gNetAllocator,void **,NET_ALLOC_FREE))(rec);
M2C_FIELD(raw,u16 *,CONN_RECV_COUNT)-=result;
}
}
OS_RestoreInterrupts(irq);return result;
}

/* Data-arrival callback for a stream socket: wrap the received payload in a
 * record (header REC_LEN/REC_PORT/REC_ADDR, then the data), append it to the
 * raw connection's receive queue unless it is full or the allocation fails,
 * update the socket's peer and local port, then wake the reader. */
s32 SocketQueueReceivedData(void *data, s16 len, void *sock) {
    s32 OS_DisableInterrupts();
    M2C_UNK OS_RestoreInterrupts(s32);
    M2C_UNK MI_CpuCopy8(M2C_UNK, M2C_UNK, s32);
    void OS_WakeupThread(void *);
    extern s32 gNetAllocator;
    extern M2C_UNK gSocketRecvStats;
    void *raw;
    void *rec;
    s32 irq;

    raw = M2C_FIELD(sock, void **, SOCK_RAW);
    irq = OS_DisableInterrupts();
    if (M2C_FIELD(raw, u16 *, CONN_RECV_LIMIT) >= (u32) (M2C_FIELD(raw, u16 *, CONN_RECV_COUNT) + len)) {
        rec = M2C_FIELD(gNetAllocator, void *(**)(s32), NET_ALLOC_ALLOC)(len + REC_DATA);
        if (rec != NULL) {
            M2C_FIELD(raw, u16 *, CONN_RECV_COUNT) = (u16) (M2C_FIELD(raw, u16 *, CONN_RECV_COUNT) + len);
            M2C_FIELD(rec, M2C_UNK **, REC_NEXT) = NULL;
            M2C_FIELD(rec, s16 *, REC_LEN) = len;
            M2C_FIELD(rec, u16 *, REC_PORT) = M2C_FIELD(sock, u16 *, SOCK_PEER_PORT);
            M2C_FIELD(rec, s32 *, REC_ADDR) = M2C_FIELD(sock, s32 *, SOCK_PEER_ADDR);
            MI_CpuCopy8(data, (char *) rec + REC_DATA, len);
            if (M2C_FIELD(raw, void *volatile *, CONN_RECV_TAIL) != NULL) {
                *(M2C_UNK **) M2C_FIELD(raw, void *volatile *, CONN_RECV_TAIL) = rec;
            }
            M2C_FIELD(raw, void **, CONN_RECV_TAIL) = rec;
            if (M2C_FIELD(raw, void **, CONN_RECV_HEAD) == NULL) {
                M2C_FIELD(raw, void **, CONN_RECV_HEAD) = rec;
            }
        } else {
            M2C_FIELD(&gSocketRecvStats, s32 *, RECV_STAT_NO_MEMORY) = (s32) (M2C_FIELD(&gSocketRecvStats, s32 *, RECV_STAT_NO_MEMORY) + 1);
        }
    } else {
        M2C_FIELD(&gSocketRecvStats, s32 *, RECV_STAT_QUEUE_FULL) = (s32) (M2C_FIELD(&gSocketRecvStats, s32 *, RECV_STAT_QUEUE_FULL) + 1);
    }
    if (M2C_FIELD(sock, u16 *, SOCK_RECV_PORT) == 0) {
        M2C_FIELD(sock, u16 *, SOCK_RECV_PORT) = (u16) M2C_FIELD(sock, u16 *, SOCK_LINK_PORT);
    }
    M2C_FIELD(sock, u16 *, SOCK_PEER_PORT) = (u16) M2C_FIELD(sock, u16 *, SOCK_NEXT_PEER_PORT);
    M2C_FIELD(sock, s32 *, SOCK_PEER_ADDR) = M2C_FIELD(sock, s32 *, SOCK_NEXT_PEER_ADDR);
    OS_WakeupThread((char *) raw + CONN_RECV_THREAD);
    OS_RestoreInterrupts(irq);
    return 1;
}

/* Send up to len bytes from buf to peerPort/peerAddr — or to the socket's own
 * peer when both are 0 — taking the send connection's mutex around the call.
 * A non-blocking call (SOCK_RECV_NONBLOCK, or a socket whose blocking mode was
 * cleared) only try-locks the connection and fails with SOCK_WOULD_BLOCK when it
 * is busy.  Returns the bytes sent, or SOCK_ERROR / SOCK_NOT_READY /
 * SOCK_ABORTED when the network, the socket or its state is not usable. */
s32 SocketSendTo(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags) {
    s32 LockMutex();
    s32 UnlockMutex();
    s32 TryLockMutex();
    s32 SocketIsUnregistered();
    s32 SocketSendLocked(void *, s32, s32, s32, s32, s32);
    void *sendConn;
    s32 sent;
    s32 wait;
    s32 ready;
    s32 usable;
    s8 state;

    if (SocketIsUnregistered(sock) != 0) {
        return SOCK_ERROR;
    }
    ready = 0;
    if (sock != NULL) {
        ready = (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_READY) != 0;
    }
    if (ready == 0) {
        return SOCK_NOT_READY;
    }
    state = M2C_FIELD(sock, s8 *, SOCK_STATE);
    usable = 1;
    if (state != SOCK_STATE_IDLE && state != SOCK_STATE_CONNECTED) {
        usable = 0;
    }
    if (usable != 0) {
        if (!(M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_DONE) || (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_ERROR)) {
            return SOCK_ABORTED;
        }
    }
    sendConn = M2C_FIELD(sock, void **, SOCK_TX_CONN);
    if (flags & SOCK_RECV_NONBLOCK) {
        goto nonblocking;
    }
    if (M2C_FIELD(sock, s8 *, SOCK_BLOCKING) == 0) {
nonblocking:
        if (TryLockMutex(sendConn + CONN_MUTEX) == 0) {
            return SOCK_WOULD_BLOCK;
        }
        wait = 0;
    } else {
        LockMutex(sendConn + CONN_MUTEX);
        wait = 1;
    }
    sent = SocketSendLocked(sock, buf, len, peerPort, peerAddr, wait);
    UnlockMutex(sendConn + CONN_MUTEX);
    return sent;
}

s32 SocketSendLocked(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 wait);

#pragma dont_inline reset

/* Get a writable span's starting index and size, sleeping until enough room opens if requested. */
s32 SocketGetSendRingSpace(void *socket, s32 requestedBytes, s32 minimumBytes, s32 *writePosition, s32 flags);

/* Bytes free in the socket's send ring: the gap between the read and write
 * positions, minus the one slot that tells a full ring from an empty one. */
s32 SocketGetSendRingFreeBytes(void *sock);

