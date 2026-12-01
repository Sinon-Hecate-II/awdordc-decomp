/* Split from main_02063704.c; original range 0x0206433C–0x02064684. */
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
s32 StreamRead(u16 *arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 func_02063fa8();
    s32 StreamFillBuffer(void *, M2C_UNK *, M2C_UNK);
    M2C_UNK MemCopy(void *, s32, u32);
    s32 fwide(void *, M2C_UNK);
    s32 _u32_div_f(s32, s32);
    u32 sp0;
    s32 temp_r0_2;
    s32 temp_r0_3;
    s32 temp_r0_5;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 temp_r1_3;
    u32 var_r4;
    s32 var_r5;
    s32 var_r6;
    u16 *temp_r6;
    u8 *var_r9;
    s32 temp_r0_4;
    u32 temp_r10;

    u32 size = arg1;
    
    var_r9 = (u8 *)arg0;
    if (fwide(arg3, 0) == 0) {
        fwide(arg3, -1);
    }
    var_r4 = size * arg2;
    if ((var_r4 == 0) || (M2C_FIELD(arg3, u8 *, 0xD) != 0) || (temp_r1 = M2C_FIELD(arg3, s32 *, 4), (((u32) (temp_r1 << 0x16) >> 0x1D) == 0))) {
        return 0;
    }
    var_r6 = 1;
    if (((u32)(temp_r1 << 19) >> 31) != 0 &&
        ((u32)(temp_r1 << 25) >> 30) != 2) var_r6 = 0;
    temp_r1_2 = M2C_FIELD(arg3, s32 *, 8);
    if ((((u32) (temp_r1_2 << 0x1D) >> 0x1D) == 0) && (((u32) (M2C_FIELD(arg3, s32 *, 4) << 0x1B) >> 0x1D) & 1)) {
        M2C_FIELD(arg3, s32 *, 8) = (s32) ((temp_r1_2 & ~7) | 2);
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
    }
    if ((u32) ((u32) (M2C_FIELD(arg3, s32 *, 8) << 0x1D) >> 0x1D) < 2U) {
        M2C_FIELD(arg3, u8 *, 0xD) = 1U;
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
        return 0;
    }
    if ((((u32) (M2C_FIELD(arg3, s32 *, 4) << 0x19) >> 0x1E) & 1) && (func_02063fa8() != 0)) {
        M2C_FIELD(arg3, u8 *, 0xD) = 1U;
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
        return 0;
    }
    var_r5 = 0;
    if ((var_r4 != 0) && ((u32) ((u32) (M2C_FIELD(arg3, s32 *, 8) << 0x1D) >> 0x1D) >= 3U)) {
loop_21:
        temp_r0_2 = fwide(arg3, 0);
        if (temp_r0_2 == 1) {
            u16 value = M2C_FIELD((arg3 + ((M2C_FIELD(arg3, u32 *, 8) << 29) >> 28)), u16 *, 0xE);
            var_r5 += 2;
            var_r4 -= 2;
            *(u16 *) var_r9 = value;
            var_r9 += 2;
        } else {
            u32 slot = M2C_FIELD(arg3, u32 *, 8);
            u32 slotOffset = (slot << 29) >> 28;
            u8 value = ((u8 *)arg3 + (slotOffset >> 1))[0xF];
            var_r5 += 1;
            var_r4 -= 1;
            *var_r9 = value;
            var_r9 += 1;
        }
        temp_r1_3 = M2C_FIELD(arg3, s32 *, 8);
        M2C_FIELD(arg3, s32 *, 8) = (s32) ((temp_r1_3 & ~7) | ((((u32) (temp_r1_3 << 0x1D) >> 0x1D) - 1) & 7));
        if ((var_r4 != 0) && ((u32) ((u32) (M2C_FIELD(arg3, s32 *, 8) << 0x1D) >> 0x1D) >= 3U)) {
            goto loop_21;
        }
        if (((u32) (M2C_FIELD(arg3, s32 *, 8) << 0x1D) >> 0x1D) == 2) {
            M2C_FIELD(arg3, u32 *, 0x28) = (u32) M2C_FIELD(arg3, u32 *, 0x30);
        }
    }
    if (var_r4 != 0) {
        if ((M2C_FIELD(arg3, u32 *, 0x28) == 0) && (var_r6 == 0)) {

        } else {
loop_33:
            if ((M2C_FIELD(arg3, u32 *, 0x28) == 0) && (temp_r0_3 = StreamFillBuffer(arg3, NULL, 0), (temp_r0_3 != 0))) {
                if (temp_r0_3 == 1) {
                    M2C_FIELD(arg3, u8 *, 0xD) = 1U;
                } else {
                    M2C_FIELD(arg3, s32 *, 8) = (s32) (M2C_FIELD(arg3, s32 *, 8) & ~7);
                    M2C_FIELD(arg3, s8 *, 0xC) = 1;
                }
                temp_r0_3 = 0;
                M2C_FIELD(arg3, u32 *, 0x28) = temp_r0_3;
                var_r4 = 0;
                goto buffer_done;
            } else {
                temp_r0_4 = M2C_FIELD(arg3, u32 *, 0x28);
                sp0 = temp_r0_4;
                if (temp_r0_4 > var_r4) {
                    sp0 = var_r4;
                }
                MemCopy(var_r9, M2C_FIELD(arg3, s32 *, 0x24), sp0);
                temp_r0_4 = sp0;
                var_r4 -= temp_r0_4;
                M2C_FIELD(arg3, s32 *, 0x24) += temp_r0_4;
                var_r9 += temp_r0_4;
                {
                    u32 pending = M2C_FIELD(arg3, u32 *, 0x28);
                    pending -= sp0;
                    M2C_FIELD(arg3, u32 *, 0x28) = pending;
                    var_r5 += temp_r0_4;
                }
                if ((var_r4 != 0) && (var_r6 != 0)) {
                    goto loop_33;
                }
            }
        }
    }
buffer_done:
    if ((var_r4 != 0) && (var_r6 == 0)) {
        temp_r6 = M2C_FIELD(arg3, u16 **, 0x1C);
        temp_r10 = M2C_FIELD(arg3, u32 *, 0x20);
        M2C_FIELD(arg3, u16 **, 0x1C) = (u16 *) var_r9;
        M2C_FIELD(arg3, u32 *, 0x20) = var_r4;
        temp_r0_5 = StreamFillBuffer(arg3, &sp0, 1);
        if (temp_r0_5 != 0) {
            if (temp_r0_5 == 1) {
                M2C_FIELD(arg3, u8 *, 0xD) = 1U;
                M2C_FIELD(arg3, u32 *, 0x28) = 0U;
            } else {
                M2C_FIELD(arg3, s32 *, 8) = (s32) (M2C_FIELD(arg3, s32 *, 8) & ~7);
                M2C_FIELD(arg3, s8 *, 0xC) = 1;
                M2C_FIELD(arg3, u32 *, 0x28) = 0U;
            }
        }
        temp_r0_4 = sp0;
        M2C_FIELD(arg3, u16 **, 0x1C) = temp_r6;
        M2C_FIELD(arg3, u32 *, 0x20) = temp_r10;
        var_r5 += temp_r0_4;
        StreamResetBuffer(arg3);
        M2C_FIELD(arg3, u32 *, 0x28) = 0U;
    }
    return _u32_div_f(var_r5, size);
}
#pragma opt_common_subs reset
