/* Split from main_02066BA8.c; original range 0x020673CC–0x02067610. */
#include "common.h"
typedef struct { u8 a,b,c,d,e,f,g,h; s32 width,precision; } HexFormat;
typedef struct { char *q; u32 lo,hi; char space,pad; } FormatterScratch;
static inline void heapSwap(s8 *a,s8 *b,u32 n) { s8 t; if(n) do { t=*a; *a++=*b; *b++=t; } while(--n); }

char *FormatIntegerNarrow(s32,char *,HexFormat);
char *func_02065b48(u64,char *,HexFormat);
char *func_02066444(double,char *,HexFormat);
char *func_02065e44(double,char *,HexFormat);
extern u8 data_0210054c[],data_02100550[];
#pragma opt_strength_reduction off
u32 FormatString(s32 (*writer)(void *,const char *,s32), void *state, char *p, char *args);
#pragma opt_strength_reduction reset
/* FormatString writer for StdoutPrintf: write `count` bytes of `data` to the
 * stdout stream and return the stream, or 0 when the stream took fewer bytes. */
s32 StdoutWrite(void *stream, char *data, s32 count) {
    s32 StreamWrite(s32, s32, s32, void *);
    s32 result;

    result = (s32)stream;
    if (count != StreamWrite((s32)data, 1, count, (void *)result)) {
        result = 0;
    }
    return result;
}

/* Writer callback for the bounded string formatter: appends `count` bytes from
 * `data` to the FormatBuffer, clamped to the space left after the bytes already
 * written, and returns 1. */
s32 WriteFormatBuffer(FormatBuffer *state, M2C_UNK data, u32 count) {
    M2C_UNK MemCopy(s32, M2C_UNK, s32);
    u32 position;
    u32 writeCount;
    u32 size;

    position = state->position;
    writeCount = count;
    size = state->size;
    if (position + writeCount > size) {
        writeCount = size - position;
    }
    MemCopy((s32)(state->buffer + position), data, (s32)writeCount);
    state->position = state->position + writeCount;
    return 1;
}

/* printf to the game's stdout stream: take the stdout lock (a recursive GsiMutex
 * keyed by the running thread's id), format the arguments into the stream and
 * release the lock once the write is done.  Returns the write result, or -1 when
 * stdout is in an error state. */
s32 StdoutPrintf(char *format, ...) {
    extern u8 gStdoutStream[], gSocketManager[], gStreamMutexStdout[];
    extern s32 gStreamLockOwner[], gStreamLockDepth[];
    s32 fwide(void *, s32);
    s32 TryLockMutex(void *);
    u32 FormatString();
    s32 result;
    char *args;
    if (fwide(gStdoutStream, -1) >= 0) return -1;
    if (!TryLockMutex(gStreamMutexStdout)) {
        gStreamLockOwner[STREAM_LOCK_STDOUT] = M2C_FIELD(M2C_FIELD(gSocketManager, void **, 4), s32 *, STREAM_THREAD_ID);
        gStreamLockDepth[STREAM_LOCK_STDOUT] = 1;
    } else if (gStreamLockOwner[STREAM_LOCK_STDOUT] == M2C_FIELD(M2C_FIELD(gSocketManager, void **, 4), s32 *, STREAM_THREAD_ID)) {
        gStreamLockDepth[STREAM_LOCK_STDOUT]++;
    } else {
        LockMutex(gStreamMutexStdout);
        gStreamLockOwner[STREAM_LOCK_STDOUT] = M2C_FIELD(M2C_FIELD(gSocketManager, void **, 4), s32 *, STREAM_THREAD_ID);
        gStreamLockDepth[STREAM_LOCK_STDOUT] = 1;
    }
    args = (char *)(((u32)&format & ~3U) + 4);
    result = FormatString(StdoutWrite, gStdoutStream, format, args);
    if (--gStreamLockDepth[STREAM_LOCK_STDOUT] == 0) UnlockMutex(gStreamMutexStdout);
    return result;
}

/* Formats `format` with the argument list `args` into `buffer`, writing at most
 * `size` bytes: the output is truncated at `size`, a nonzero `size` keeps a NUL
 * terminator in the last byte when it overflows, and a null buffer is not
 * written.  Returns the length the whole formatted string would need. */
u32 StringFormatBounded(char *buffer, u32 size, s32 format, void *args) {
    u32 FormatString();
    FormatBuffer state;
    u32 result;
    state.buffer = buffer;
    state.size = size;
    state.position = 0;
    result = FormatString(WriteFormatBuffer, &state, format, args);
    if (buffer == 0) return result;
    if (result < size) {
        buffer[result] = 0;
        return result;
    }
    if (size != 0) (buffer + size)[-1] = 0;
    return result;
}

/* Format the printf-style `format` and its arguments into `buffer`, which holds
 * at most `size` bytes including the terminator (the bounded string formatter
 * does the work). */
void StringFormatBuffer(char *buffer, u32 size, s32 format, ...) {
    char *args;
    args = (char *)(((u32)&format & ~3U) + 4);
    StringFormatBounded(buffer, size, format, args);
}

/* Format `format` with the variable argument list into the string `buffer`,
 * which the caller has sized large enough for the result plus its NUL. */
void StringFormat(char *buffer, s32 format, ...) {
    char *args;

    args = (char *)(((u32)&format & ~3U) + 4);
    StringFormatBounded(buffer, -1, format, args);
}

void Vector_SortHelper(s8 *base,u32 count,u32 size,s32 (*compare)(const void*,const void*));

/* Advance the game's global 32-bit LCG and return the top 15 bits of the new state. */
s32 Rand(void);

/* Seed the game's global pseudo-random generator (the LCG advanced by Rand). */
void SetRandSeed(s32 seed);
