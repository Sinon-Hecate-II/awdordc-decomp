/* Split from main_02063704.c; original range 0x02064034–0x020641A8. */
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
s32 SBServerListProcessAdHocServers(void *list);

/* Per-frame server-browser step: drop the servers the application removed, then
 * do the work the list's state asks for (collect the ad-hoc announcements, or
 * take in and parse what the master sent); an idle list has nothing to do. */
s32 SBServerListProcessState(void *list);

/* Force the deferred socket work through: run the pending id-1 socket callback,
 * mark the network link armed (so the flush skips the exit handlers), then flush
 * the queued callbacks. */
M2C_UNK ForceFlushSocketEvents(void);

/* Flush the deferred socket callbacks (`arg0` selects the flush queue); when the
 * network link is not armed yet, run the exit handlers and the one-shot idle
 * callback first. */
void FlushSocketEvents(M2C_UNK arg0);

#pragma opt_common_subs off
/* Run the deferred socket callbacks (last queued first) and then finish network-stack teardown. */
M2C_UNK FlushSocketCallbacks(M2C_UNK arg0);
#pragma opt_common_subs reset
/* Return the canonical IEEE NaN as a double: the "nan(...)" special value of the
 * scan-float parser (the payload argument is not used). */
double ScanFloatNaN(char *payload);

#pragma opt_strength_reduction off
s32 func_02063fa8(void);
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
#pragma peephole off
/* Flush each open standard stream (stdin, stdout and stderr, STD_STREAM_STRIDE
 * bytes apart at gStdinStream) and return -1 when any of the flushes fails. */
s32 CloseStandardStreams(void) {
    s32 FlushFileStream(s32);
    extern u8 gStdinStream[];
    void *stream;
    s32 result;
    s32 index;
    s32 offset;

    stream = gStdinStream;
    result = 0;
    index = 1;
    do {
        if (FILE_STREAM_KIND(M2C_FIELD(stream, u32 *, FILE_STREAM_MODE)) != 0 && FlushFileStream((s32)stream)) {
            result = -1;
        }
        if (index < STD_STREAM_COUNT) {
            offset = index * STD_STREAM_STRIDE;
            index++;
            stream = gStdinStream + offset;
        } else {
            stream = NULL;
        }
    } while (stream);
    return result;
}
#pragma peephole reset
#pragma opt_strength_reduction reset

/* Absolute value of `value`. */
s32 Abs(s32 value) {
    s32 result;

    result = value;
    if (result < 0) {
        result = 0 - result;
    }
    return result;
}

/* Report a failed assertion - its expression text, source file, function name and
 * line - on stdout, then flush the buffered output. */
void AssertFailed(M2C_UNK expression, M2C_UNK file, M2C_UNK function, s32 line) {
    M2C_UNK ForceFlushSocketEvents();
    M2C_UNK StdoutPrintf(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK, s32);
    extern M2C_UNK sAssertFailedFormat;
    StdoutPrintf(&sAssertFailedFormat, expression, file, function, line);
    ForceFlushSocketEvents();
}

/* Empty stream write-path hook: StreamFlush calls it on the outgoing buffer
 * before its write callback for a buffered stream (mode bit 12 clear). The
 * shipped body leaves the buffer and its length untouched (no transform). */
void StreamWriteTransformNoop(M2C_UNK buffer, M2C_UNK *length) {

}

/* No-op read-path stream hook: runs after a stream's read callback has filled
 * its buffer (the buffer and its byte count are handed in so a build could
 * translate or decrypt the bytes in place).  The shipped hook leaves them
 * untouched; StreamFlush's write path has the matching StreamWriteTransformNoop. */
void StreamReadHookNoop(u8 *buffer, s32 *length) {

}

/* Rewind the stream's buffer to its start: put the cursor back at the buffer
 * start, drop the bytes of the buffer that lie before the current file position
 * (the position modulo the buffer block) and make the buffer start there. */
void StreamResetBuffer(void *stream) {
    s32 pending;

    M2C_FIELD(stream, s32 *, STREAM_CURSOR) = (s32) M2C_FIELD(stream, s32 *, STREAM_BUFFER);
    pending = M2C_FIELD(stream, s32 *, STREAM_BUFFER_SIZE);
    M2C_FIELD(stream, s32 *, STREAM_PENDING) = pending;
    M2C_FIELD(stream, s32 *, STREAM_PENDING) = (s32) (pending - (M2C_FIELD(stream, s32 *, STREAM_POSITION) & M2C_FIELD(stream, s32 *, STREAM_BUFFER_MASK)));
    M2C_FIELD(stream, s32 *, STREAM_BUFFER_POS) = (s32) M2C_FIELD(stream, s32 *, STREAM_POSITION);
}

/* Fills the stream's read buffer through its read callback (the function at
 * +0x3C): resets the buffer cursor, runs the callback with the buffer and its
 * byte count, advances the stream's total byte count and returns the callback's
 * result (0 = success). `wholeBuffer` 1 asks for the whole buffer, which the
 * unbuffered read path uses to read straight into the caller's own buffer. */
s32 StreamFillBuffer(void *stream, M2C_UNK *filled, M2C_UNK wholeBuffer) {
    M2C_UNK result;

    StreamResetBuffer(stream);
    if (wholeBuffer == 1) {
        M2C_FIELD(stream, s32 *, 0x28) = M2C_FIELD(stream, s32 *, 0x20);
    }
    result = M2C_FIELD(stream, M2C_UNK (**)(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK), 0x3C)(M2C_FIELD(stream, s32 *, 0), M2C_FIELD(stream, s32 *, 0x1C), &M2C_FIELD(stream, s32 *, 0x28), M2C_FIELD(stream, s32 *, 0x48));
    if (result == 2) {
        M2C_FIELD(stream, s32 *, 0x28) = 0;
    }
    if (filled != NULL) {
        *filled = M2C_FIELD(stream, s32 *, 0x28);
    }
    if (result != 0) {
        return result;
    }
    M2C_FIELD(stream, s32 *, 0x18) += M2C_FIELD(stream, s32 *, 0x28);
    if (((u32) M2C_FIELD(stream, s32 *, 4) << 0x13) >> 0x1F == 0) {
        StreamReadHookNoop(M2C_FIELD(stream, s32 *, 0x1C), &M2C_FIELD(stream, s32 *, 0x28));
    }
    return 0;
}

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
