/* Split from main_0201F89C.c; original range 0x0201F89C–0x0201FE70. */
#include "common.h"
#include "net_socket.h"

/* Put the socket into listen on its receive port: the socket's task binds that
 * port to the connection and starts the transport listening, then reports the
 * peer endpoint the connection ends up with through peerPort and peerAddr.
 * Fails with -28 when the network or the socket is gone, uninitialised or busy
 * or has no receive port yet, -39 when the socket is not ready, and -6 when it
 * is not a blocking stream socket. */
s32 SocketListen(void *sock, u16 *peerPort, s32 *peerAddr) {
    s32 SocketIsUnregistered();
    void *SocketAllocTask(s32 (*)(void *), void *, s8);
    s32 SocketSubmitRecvTask(void *, void *);
    s32 SocketListenTask(void *);
    s32 ready, usable;
    s8 state;
    void *request;

    if (SocketIsUnregistered() != 0) {
        return -28;
    }
    ready = 0;
    if (sock != 0) {
        ready = (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_READY) != 0;
    }
    if (ready == 0) {
        return -39;
    }
    if (M2C_FIELD(sock, s16 *, SOCK_FLAGS) & SOCK_FLAG_BUSY) {
        return -28;
    }
    state = M2C_FIELD(sock, s8 *, SOCK_STATE);
    usable = 1;
    if (state != 0 && state != 4) {
        usable = 0;
    }
    if (usable == 0) {
        return -28;
    }
    if (M2C_FIELD(sock, s8 *, SOCK_BLOCKING) != SOCK_BLOCKING_ON) {
        return -6;
    }
    if (M2C_FIELD(sock, u16 *, SOCK_RECV_PORT) == 0) {
        return -28;
    }
    request = SocketAllocTask((s32 (*)(void *))SocketListenTask, sock, (s8)M2C_FIELD(sock, s8 *, SOCK_BLOCKING));
    M2C_FIELD(request, u16 *, 0x10) = M2C_FIELD(sock, u16 *, SOCK_RECV_PORT);
    M2C_FIELD(request, s32 *, 0x14) = (s32)peerPort;
    M2C_FIELD(request, s32 *, 0x18) = (s32)peerAddr;
    M2C_FIELD(sock, s16 *, SOCK_FLAGS) = (s16)(M2C_FIELD(sock, s16 *, SOCK_FLAGS) | SOCK_FLAG_BUSY);
    return SocketSubmitRecvTask(sock, request);
}

/* Task half of SocketListen: bind the socket's receive port to its raw connection
 * and start the transport listening, drop the connection's pending receive bytes,
 * then report the peer endpoint back through the task's out-pointers and mark the
 * socket's operation done, all under the connection mutex. */
s32 SocketListenTask(void *task) {
    M2C_UNK LockMutex(s32);
    M2C_UNK UnlockMutex(void *);
    M2C_UNK SetConnectionEndpoint(u16, M2C_UNK, M2C_UNK);
    M2C_UNK ListenTransport();
    s32 GetSocketEndpoints(u16 *, M2C_UNK *);
    M2C_UNK peerAddr;
    u16 peerPort;
    s32 result;
    void *socket;
    void *raw;

    socket = M2C_FIELD(task, void **, TASK_SOCKET);
    raw = M2C_FIELD(socket, void **, SOCK_RAW);
    LockMutex(raw + CONN_MUTEX);
    SetConnectionEndpoint(M2C_FIELD(task, u16 *, LISTEN_TASK_LOCAL_PORT), 0, 0);
    ListenTransport();
    M2C_FIELD(raw, s32 *, CONN_RECV_PENDING) = 0;
    result = GetSocketEndpoints(&peerPort, &peerAddr);
    *M2C_FIELD(task, u16 **, LISTEN_TASK_PEER_PORT_PTR) = peerPort;
    *M2C_FIELD(task, s32 **, LISTEN_TASK_PEER_ADDR_PTR) = result;
    M2C_FIELD(socket, s16 *, SOCK_FLAGS) = (s16) (M2C_FIELD(socket, s16 *, SOCK_FLAGS) | SOCK_FLAG_DONE);
    UnlockMutex(raw + CONN_MUTEX);
    return 0;
}

/* Bind a local receive port to the socket and, when the socket is receive-only,
 * start connecting it to its peer.  Fails with SOCK_ERROR when the network or the
 * socket is unavailable, SOCK_NOT_READY when the socket is not initialised, and
 * SOCK_ALREADY when a task is already running on it. */
s32 SocketBind(void *sock,s32 port) {
s32 SocketIsUnregistered(); s32 SocketSubmitConnectTask(void *);s32 ready;
if(SocketIsUnregistered()!=0)return SOCK_ERROR;
ready=0;if(sock)ready=(M2C_FIELD(sock,volatile s16 *,SOCK_FLAGS)&SOCK_FLAG_READY)!=0;
if(!ready)return SOCK_NOT_READY;
if(M2C_FIELD(sock,s16 *,SOCK_FLAGS)&SOCK_FLAG_BUSY)return SOCK_ALREADY;
M2C_FIELD(sock,u16 *,SOCK_RECV_PORT)=port;
if(M2C_FIELD(sock,s8 *,SOCK_STATE)!=SOCK_STATE_RECV_ONLY)return 0;
return SocketSubmitConnectTask(sock);
}

/* Start a connect to the peer port and IPv4 address: refuse when the network
 * stack is down, the socket is torn down or busy, or an operation is already
 * running.  A finished operation reports its result, a running one its progress,
 * and an idle socket points its raw connection at the peer and queues the
 * connect task. */
s32 SocketConnect(void *sock, s16 peerPort, s32 peerAddr) {
    s32 SocketIsUnregistered();
    s32 SocketSubmitConnectTask(void *);
    extern s32 gSocketDefaultRecvTimeout;
    s32 ready, usable, result;
    s8 state;

    if (SocketIsUnregistered() != 0 || (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_ERROR)) return -28;
    ready = 0;
    if (sock != 0) {
        ready = (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_READY) != 0;
    }
    if (ready == 0) return -39;
    state = M2C_FIELD(sock, s8 *, SOCK_STATE);
    usable = 1;
    if (state != 0 && state != 4) {
        usable = 0;
    }
    if (usable != 0) {
        if (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_DONE) {
            return M2C_FIELD(sock, s8 *, SOCK_BLOCKING) == SOCK_BLOCKING_ON ? -30 : 0;
        }
        if (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_BUSY) {
            return (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_TIMEOUT) ? M2C_FIELD(sock, s32 *, SOCK_STATUS) : gSocketDefaultRecvTimeout;
        }
        M2C_FIELD(sock, s16 *, SOCK_CONNECT_PORT) = peerPort;
        M2C_FIELD(sock, s32 *, SOCK_CONNECT_ADDR) = peerAddr;
        result = SocketSubmitConnectTask(sock);
        if (M2C_FIELD(sock, s8 *, SOCK_BLOCKING) != SOCK_BLOCKING_ON) result = -26;
        return result;
    }
    M2C_FIELD(sock, s16 *, SOCK_CONNECT_PORT) = peerPort;
    M2C_FIELD(sock, s32 *, SOCK_CONNECT_ADDR) = peerAddr;
    return 0;
}

/* Queue a connect task for the socket: its callback gets the local port bound to
 * the connection and the peer port/address the connect goes to, and the socket is
 * marked busy until the task reports. Returns SOCK_NO_MEMORY when no task record
 * could be allocated, else the result of posting the task. */
s32 SocketSubmitConnectTask(void *sock) {
    s32 SocketConnectTask(void *);
    void *SocketAllocTask(s32 (*)(void *), void *, s8);
    s32 SocketSubmitRecvTask(void *, void *);
    void *task = SocketAllocTask(SocketConnectTask, sock, M2C_FIELD(sock, s8 *, SOCK_BLOCKING));

    if (!task) return SOCK_NO_MEMORY;
    M2C_FIELD(task, u16 *, CONNECT_TASK_LOCAL_PORT) = M2C_FIELD(sock, u16 *, SOCK_RECV_PORT);
    M2C_FIELD(task, u16 *, CONNECT_TASK_PEER_PORT) = M2C_FIELD(sock, u16 *, SOCK_CONNECT_PORT);
    M2C_FIELD(task, s32 *, CONNECT_TASK_PEER_ADDR) = M2C_FIELD(sock, s32 *, SOCK_CONNECT_ADDR);
    M2C_FIELD(sock, s16 *, SOCK_FLAGS) |= SOCK_FLAG_BUSY;
    return SocketSubmitRecvTask(sock, task);
}

/* Connect task of a socket: point the raw connection at the peer from the task
 * record and run the transport's connect under the connection mutex.  On failure
 * the socket is flagged and SOCK_CONNECT_FAILED reported; otherwise the operation
 * is marked done. */
s32 SocketConnectTask(void *task) {
s32 ConnectTransport(); void *socket,*raw;s32 result;s8 socketState;
socket=M2C_FIELD(task,void **,TASK_SOCKET);result=0;raw=M2C_FIELD(socket,void **,SOCK_RAW);
LockMutex(raw+CONN_MUTEX);
SetConnectionEndpoint(M2C_FIELD(task,u16 *,CONNECT_TASK_LOCAL_PORT),M2C_FIELD(task,u16 *,CONNECT_TASK_PEER_PORT),M2C_FIELD(task,s32 *,CONNECT_TASK_PEER_ADDR));
M2C_FIELD(raw,s32 *,CONN_RECV_PENDING)=result;socketState=M2C_FIELD(task,s8 *,12);
if(socketState==0 || socketState==4)result=ConnectTransport();
UnlockMutex(raw+CONN_MUTEX);
if(result){M2C_FIELD(socket,volatile s16 *,SOCK_FLAGS)|=SOCK_FLAG_TIMEOUT;return SOCK_CONNECT_FAILED;}
M2C_FIELD(socket,volatile s16 *,SOCK_FLAGS)|=SOCK_FLAG_DONE;return 0;
}

#pragma optimization_level 2
/* Receive up to len bytes from sock into buf, taking the receive connection's
 * mutex around the call and reporting the sender through peerPort/peerAddr.
 * A non-blocking call (SOCK_RECV_NONBLOCK, or a socket whose blocking mode was
 * cleared) only try-locks the connection and fails with SOCK_WOULD_BLOCK when no
 * data can be read, and a blocking call is refused inside an IRQ handler.
 * Returns the received byte count, or SOCK_ERROR / SOCK_NOT_READY / SOCK_ABORTED
 * when the network, the socket or its state is not usable. */
s32 SocketRecvFrom(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags) {
    s32 LockMutex();
    s32 UnlockMutex();
    s32 TryLockMutex();
    s32 GetProcessorMode();
    s32 SocketRecvLocked(void *, s32, s32, s32, s32, s32, s32);
    s32 SocketIsUnregistered();
    void *raw;
    s32 wait;
    s32 ready;
    s32 usable;
    s8 state;

    if (SocketIsUnregistered(sock) != 0) {
        return SOCK_ERROR;
    }
    if ((flags & SOCK_RECV_NONBLOCK) || M2C_FIELD(sock, s8 *, SOCK_BLOCKING) == 0) {
        if (M2C_FIELD(sock, s8 *, SOCK_STATE) == SOCK_STATE_CONNECTED) {
            return SOCK_ERROR;
        }
        wait = 0;
    } else {
        if (GetProcessorMode() == CPSR_MODE_IRQ) {
            return SOCK_ERROR;
        }
        wait = 1;
    }
    ready = 0;
    if (sock != 0) {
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
    if (usable != 0 && (!(M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_DONE) || (M2C_FIELD(sock, volatile s16 *, SOCK_FLAGS) & SOCK_FLAG_ERROR))) {
        return SOCK_ABORTED;
    }
    raw = M2C_FIELD(sock, void **, SOCK_RAW);
    if (!(wait & 1)) {
        if (TryLockMutex(raw + CONN_MUTEX) == 0) {
            return SOCK_WOULD_BLOCK;
        }
    } else {
        LockMutex(raw + CONN_MUTEX);
    }
    wait = SocketRecvLocked(sock, buf, len, peerPort, peerAddr, wait, flags);
    UnlockMutex(raw + CONN_MUTEX);
    return wait;
}
#pragma optimization_level reset
/* Receive up to len bytes from sock into buf with the socket's mutex already
 * held, through the path its state selects: a receive-only socket takes the
 * next queued record, while a duplex socket reads the connection's receive
 * window and releases it once the read finished.  With the peek bit (2) set in
 * flags the raw connection is told to keep the record for the duration of the
 * call; wait is passed on as the receive flags (bit 0: wait for data). */
s32 SocketRecvLocked(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 wait, s32 flags) {
 s32 SocketRecv(void *,s32,s32,s32,s32,s32);
 s32 SocketRecvData(void *,s32,s32,s32,s32,s32);
 s32 SocketReleaseRecvWindow(void *);
 void *raw=M2C_FIELD(sock,void **,SOCK_RAW);
 s32 peek=(flags&2)!=0 && raw!=0;
 s8 old;s32 result;
 if(peek){old=M2C_FIELD(raw,s8 *,CONN_RECV_HOLD);M2C_FIELD(raw,s8 *,CONN_RECV_HOLD)=1;}
 if(M2C_FIELD(sock,s8 *,SOCK_STATE)==SOCK_STATE_RECV_ONLY)result=SocketRecv(sock,buf,len,peerPort,peerAddr,wait);
 else{result=SocketRecvData(sock,buf,len,peerPort,peerAddr,wait);if(result>=0)SocketReleaseRecvWindow(sock);}
 if(peek)M2C_FIELD(raw,s8 *,CONN_RECV_HOLD)=old;
 return result;
}

/* Receive up to len bytes from a duplex socket into buf.  A connected socket
 * always runs the receive through a task; a socket that is still handshaking
 * reads the transport's receive window first, and only when nothing is queued
 * (SOCK_WOULD_BLOCK) and the caller asked to wait does it start the receive
 * task, which sleeps until data arrives. */
s32 SocketRecvData(void *sock, s32 buf, s32 len, s32 peerPort, s32 peerAddr, s32 flags) {
    s32 SocketStartRecvTask(void *, s32, s32, s32, s32);
    s32 SocketRecvFromWindow(void *, s32, s32, u16 *, s32 *);
    s32 result;

    if (M2C_FIELD(sock, s8 *, SOCK_STATE) == SOCK_STATE_CONNECTED) return SocketStartRecvTask(sock, buf, len, peerPort, peerAddr);
    result = SocketRecvFromWindow(sock, buf, len, peerPort, peerAddr);
    if (result != SOCK_WOULD_BLOCK) return result;
    if (!(flags & 1)) return result;
    return SocketStartRecvTask(sock, buf, len, peerPort, peerAddr);
}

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

