/* Split from main_02063704.c; original range 0x02063AA8–0x02063C88. */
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
s32 func_02063aa8(void *arg0,u32 arg1,u32 arg2,void *arg3,s32 arg4) {
s32 ghiSend(s32,void *,s32,s32);s32 SBServerListSendToMaster(void *,void *,s32);s32 SBServerListConnectAndQuery(void *,s32,s32,s32,s32);
u8 packet[16]; u16 size; u16 temp; s32 result; u8 *d; u8 *s;
if(M2C_FIELD(arg0,s32 *,0)==1) {
SBServerListConnectAndQuery(arg0,0,0,2,0);
}
if(M2C_FIELD(arg0,s32 *,0)==1)return 3;
temp=arg4+9;size=(u8)(temp>>8)|((temp<<8)&0xff00);
d=packet;s=(u8 *)&size;Copy2(d,s);
d=packet+3;s=(u8 *)&arg1;Copy4(d,s);
d=packet+7;s=(u8 *)&arg2;Copy2(d,s);
packet[2]=2;
result=SBServerListSendToMaster(arg0,packet,9);if(result)return result;
return ghiSend(M2C_FIELD(arg0,s32 *,0x4b0),arg3,arg4,0)<0?3:0;
}
#pragma pop
void func_02063bd0(void *context, u32 arg1, u32 arg2, u32 code) {
    s32 func_02063aa8(void *, u32, u32, void *, s32);
    u8 packet[10];
    u8 *bytes;
    packet[0] = 0xfd;
    code = ((code << 24) & 0xff000000) | (((code << 8) & 0xff0000) | ((u8)(code >> 24) | ((code >> 8) & 0xff00)));
    packet[1] = 0xfc;
    packet[2] = 0x1e;
    packet[3] = 0x66;
    packet[4] = 0x6a;
    packet[5] = 0xb2;
    bytes = (u8 *)&code;
    {
        u8 *out = packet + 6;
        u8 b0 = bytes[0], b1 = bytes[1], b2 = bytes[2], b3 = bytes[3];
        out[0] = b0;
        out[1] = b1;
        out[2] = b2;
        out[3] = b3;
    }
    func_02063aa8(context, arg1, arg2, packet, sizeof(packet));
}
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
