/* Split from main_02063704.c; original range 0x02063C88–0x02063FA8. */
#include "common.h"
#include "tcp_socket.h"
#include "sb_serverlist.h"
typedef struct { u8 b[2]; } Bytes2;
typedef struct { u8 b[4]; } Bytes4;
static inline void Copy2(void *d,const void *s) { *(Bytes2 *)d=*(const Bytes2 *)s; }
static inline void Copy4(void *d,const void *s) { *(Bytes4 *)d=*(const Bytes4 *)s; }

typedef struct M2C_S_02063BD0 {
    u32 field_0;
} M2C_S_02063BD0;

/* Add (or update) an entry parsed from the input buffer. */
s32 func_02063704(void *arg0, M2C_UNK arg1, s32 arg2);

#pragma scheduling reset
s32 SBServerListProcessData(void *arg0);
#pragma scheduling off
/* Read whatever the master socket has received into the list's reply buffer,
 * decrypt it, and hand it to the connect-reply or reply-message parser for the
 * list's state.  Returns 0 when there is nothing (more) to do, 3 when the
 * receive failed, or a parser's error code. */
s32 SBServerListCheckForData(void *list);
#pragma push
#pragma opt_alias_analysis off
s32 func_02063aa8(void *arg0,u32 arg1,u32 arg2,void *arg3,s32 arg4);
#pragma pop
void func_02063bd0(void *context, u32 arg1, u32 arg2, u32 code);
#pragma scheduling reset
extern s32 sSbNoServer[];
/* Server-list state 0: collect the servers that announce themselves on the query
   socket.  The sender of each announcement becomes a new list entry (flagged 0x11,
   which notifies the callback); once the 2-second collection window is over the
   socket is closed, the list goes idle and the callback is told the query finished. */
s32 SBServerListProcessAdHocServers(void *list) {
    s32 ghiSocketCanRecv(s32);
    s32 ghiRecvFrom(s32, void *, s32, s32, void *, s32 *);
    s32 SBServerListFindByAddress(void *, s32, u16);
    s32 SBServerNew(void *, s32, u16);
    s32 func_02061168(void);
    void gpiPlayerSetFlags(s32, s32);
    s32 SBServerListAddServer(void *, s32);
    u32 GetSystemTickMilliseconds(void);
    void ghiCloseSocket(s32);
    u8 packet[0x5dc];
    u16 fromAddr[4];
    s32 addrLen = 8;
    s32 server;

    while (ghiSocketCanRecv(M2C_FIELD(list, s32 *, SB_SLIST_SOCKET))) {
        if (ghiRecvFrom(M2C_FIELD(list, s32 *, SB_SLIST_SOCKET), packet, 0x5db, 0,
                          fromAddr, &addrLen) != -1 &&
            SBServerListFindByAddress(list, *(s32 *)(fromAddr + 2), fromAddr[1]) == -1) {
            server = SBServerNew(list, *(s32 *)(fromAddr + 2), fromAddr[1]);
            if (func_02061168()) return 5;
            gpiPlayerSetFlags(server, 0x11);
            SBServerListAddServer(list, server);
        }
    }
    if (GetSystemTickMilliseconds() - M2C_FIELD(list, u32 *, SB_SLIST_START_TICK) > 2000) {
        ghiCloseSocket(M2C_FIELD(list, s32 *, SB_SLIST_SOCKET));
        M2C_FIELD(list, s32 *, SB_SLIST_SOCKET) = -1;
        M2C_FIELD(list, s32 *, SB_SLIST_STATE) = SB_SLIST_STATE_IDLE;
        M2C_FIELD(list, void (**)(void *, s32, s32, s32), SB_SLIST_CALLBACK)(list, SB_LIST_EVENT_QUERY_COMPLETE, sSbNoServer[0], M2C_FIELD(list, s32 *, SB_SLIST_INSTANCE));
    }
    return 0;
}

/* Per-frame server-browser step: drop the servers the application removed, then
 * do the work the list's state asks for (collect the ad-hoc announcements, or
 * take in and parse what the master sent); an idle list has nothing to do. */
s32 SBServerListProcessState(void *list) {
    void SBServerListFreeRemovedServers(void *);
    s32 SBServerListCheckForData(void *);
    s32 SBServerListProcessAdHocServers(void *);
    s32 state;

    SBServerListFreeRemovedServers(list);
    state = M2C_FIELD(list, s32 *, SB_SLIST_STATE);
    switch (state) {
    case SB_SLIST_STATE_CONNECTED:
    case SB_SLIST_STATE_QUERYING:
        return SBServerListCheckForData(list);
    case SB_SLIST_STATE_AD_HOC:
        return SBServerListProcessAdHocServers(list);
    case SB_SLIST_STATE_IDLE:
    default:
        return 0;
    }
}

/* Force the deferred socket work through: run the pending id-1 socket callback,
 * mark the network link armed (so the flush skips the exit handlers), then flush
 * the queued callbacks. */
M2C_UNK ForceFlushSocketEvents(void) {
    M2C_UNK InvokeSocketCallback(M2C_UNK);
    void FlushSocketEvents(M2C_UNK);
    extern M2C_UNK gSocketEventState;

    InvokeSocketCallback(1);
    M2C_FIELD(&gSocketEventState, s32 *, SOCK_EVENT_ARMED) = 1;
    FlushSocketEvents(1);
}

/* Flush the deferred socket callbacks (`arg0` selects the flush queue); when the
 * network link is not armed yet, run the exit handlers and the one-shot idle
 * callback first. */
void FlushSocketEvents(M2C_UNK arg0) {
    M2C_UNK FlushSocketCallbacks(M2C_UNK);
    void RunExitFunctions();
    extern M2C_UNK gSocketEventState;

    if (M2C_FIELD(&gSocketEventState, s32 *, SOCK_EVENT_ARMED) == 0) {
        RunExitFunctions();
        if (M2C_FIELD(&gSocketEventState, M2C_UNK (**)(), SOCK_EVENT_IDLE_CB) != NULL) {
            M2C_FIELD(&gSocketEventState, M2C_UNK (**)(), SOCK_EVENT_IDLE_CB)();
            M2C_FIELD(&gSocketEventState, M2C_UNK (**)(), SOCK_EVENT_IDLE_CB) = NULL;
        }
    }
    FlushSocketCallbacks(arg0);
}

#pragma opt_common_subs off
/* Run the deferred socket callbacks (last queued first) and then finish network-stack teardown. */
M2C_UNK FlushSocketCallbacks(M2C_UNK arg0) {
    s32 TryLockMutex(void *);
    M2C_UNK LockMutex();
    M2C_UNK UnlockMutex();
    M2C_UNK FlushFileStream(s32);
    M2C_UNK func_020746f0(void);
    extern u8 gStreamMutexes[];
    extern M2C_UNK gSocketManager, gSocketEventState, gSocketEventCallbacks;
    extern s32 gStreamLockOwner[], gStreamLockDepth[];
    s32 n;
    M2C_UNK (*cb)(void);
    void *thread;
    s32 owner;

    if (!TryLockMutex(gStreamMutexes)) {
        gStreamLockOwner[0] = M2C_FIELD(M2C_FIELD(&gSocketManager, void **, 4), s32 *, 0x6C);
        gStreamLockDepth[0] = 1;
    } else if ((thread = M2C_FIELD(&gSocketManager, void **, 4),
                owner = gStreamLockOwner[0],
                owner == M2C_FIELD(thread, s32 *, 0x6C))) {
        gStreamLockDepth[0]++;
    } else {
        LockMutex(gStreamMutexes);
        gStreamLockOwner[0] = M2C_FIELD(M2C_FIELD(&gSocketManager, void **, 4), s32 *, 0x6C);
        gStreamLockDepth[0] = 1;
    }
    while (M2C_FIELD(&gSocketEventState, s32 *, SOCK_EVENT_COUNT) > 0) {
        n = M2C_FIELD(&gSocketEventState, s32 *, SOCK_EVENT_COUNT) - 1;
        cb = ((M2C_UNK (**)(void)) &gSocketEventCallbacks)[n];
        M2C_FIELD(&gSocketEventState, s32 *, SOCK_EVENT_COUNT) = n;
        cb();
    }
    if (--gStreamLockDepth[0] == 0) {
        UnlockMutex(gStreamMutexes);
    }
    if (M2C_FIELD(&gSocketEventState, M2C_UNK (**)(void), SOCK_EVENT_FLUSH_CB)) {
        M2C_FIELD(&gSocketEventState, M2C_UNK (**)(void), SOCK_EVENT_FLUSH_CB)();
        M2C_FIELD(&gSocketEventState, M2C_UNK (**)(void), SOCK_EVENT_FLUSH_CB) = 0;
    }
    FlushFileStream(0);
    func_020746f0();
}
#pragma opt_common_subs reset
/* Return the canonical IEEE NaN as a double: the "nan(...)" special value of the
 * scan-float parser (the payload argument is not used). */
double ScanFloatNaN(char *payload) {
    double _f2d(float);
    extern float gFloatNanBits;
    return _f2d(gFloatNanBits);
}

#pragma opt_strength_reduction off
s32 func_02063fa8(void);
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma peephole off
/* Flush each open standard stream (stdin, stdout and stderr, STD_STREAM_STRIDE
 * bytes apart at gStdinStream) and return -1 when any of the flushes fails. */
s32 CloseStandardStreams(void);
#pragma peephole reset
#pragma opt_strength_reduction reset

/* Absolute value of `value`. */
s32 Abs(s32 value);

/* Report a failed assertion - its expression text, source file, function name and
 * line - on stdout, then flush the buffered output. */
void AssertFailed(M2C_UNK expression, M2C_UNK file, M2C_UNK function, s32 line);

/* Empty stream write-path hook: StreamFlush calls it on the outgoing buffer
 * before its write callback for a buffered stream (mode bit 12 clear). The
 * shipped body leaves the buffer and its length untouched (no transform). */
void StreamWriteTransformNoop(M2C_UNK buffer, M2C_UNK *length);

/* No-op read-path stream hook: runs after a stream's read callback has filled
 * its buffer (the buffer and its byte count are handed in so a build could
 * translate or decrypt the bytes in place).  The shipped hook leaves them
 * untouched; StreamFlush's write path has the matching StreamWriteTransformNoop. */
void StreamReadHookNoop(u8 *buffer, s32 *length);

/* Rewind the stream's buffer to its start: put the cursor back at the buffer
 * start, drop the bytes of the buffer that lie before the current file position
 * (the position modulo the buffer block) and make the buffer start there. */
void StreamResetBuffer(void *stream);

/* Fills the stream's read buffer through its read callback (the function at
 * +0x3C): resets the buffer cursor, runs the callback with the buffer and its
 * byte count, advances the stream's total byte count and returns the callback's
 * result (0 = success). `wholeBuffer` 1 asks for the whole buffer, which the
 * unbuffered read path uses to read straight into the caller's own buffer. */
s32 StreamFillBuffer(void *stream, M2C_UNK *filled, M2C_UNK wholeBuffer);

#pragma scheduling off
s32 StreamFlush(void *arg0,M2C_UNK *arg1);
#pragma scheduling reset
/* Reads count elements of elemSize bytes from stream into buffer, under the
 * stream's reentrant lock: the running thread's id is kept in gStreamLockOwner,
 * its nesting in gStreamLockDepth, and the mutex is released when the outermost
 * read returns.  Streams other than stdin share the last lock. */
s32 ReadFileData(void *buffer, s32 elemSize, s32 count, void *stream);

#pragma opt_common_subs off
s32 StreamRead(u16 *arg0, s32 arg1, s32 arg2, void *arg3);
#pragma opt_common_subs reset
