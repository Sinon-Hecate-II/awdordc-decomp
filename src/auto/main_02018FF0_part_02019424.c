/* Split from main_02018FF0.c; original range 0x02019424–0x020195E8. */
#include "common.h"
typedef struct { s32 left; char *current,*start; } Print195;
typedef struct { char prefix[2]; Print195 out; char digits[24]; } Format195;
typedef struct Work19334 { s32 (*first)(struct Work19334 *); void (*second)(struct Work19334 *); s32 result; s32 rest[6]; } Work19334;

void Mb_SendBootParams(void);

/* Multiboot boot-ready handler (FIFO tag MB_FIFO_TAG): the ARM7 reports that it
 * is ready for the boot parameters, so raise the sync flag Mb_SendBootParams
 * waits on; any other status halts this console. */
void Mb_BootHandshakeHandler(s32 unused, s32 message);

/* ARM7 multiboot message handler: on the boot-complete status, run the boot
 * state's optional completion callback and record that the boot finished, aborting
 * the boot when that callback fails; halt on any other status. */
void Mb_BootCompleteHandler(s32 unused,s32 message);

/* Abort a multiboot boot: tell the ARM7 to abort and halt this console. */
void Mb_AbortBoot(void);

/* The ARM7 reports it is ready: clear the "remote ready" flag Mb_BootInit set. */
void Mb_RemoteReadyHandler(void);

/* Start the multiboot worker thread on thread object `task`, once: empty the
 * thread's own job record, hand it the network stack's memory as its 0x400-byte
 * stack at priority 20 and wake it. */
void Mb_StartTask(M2C_UNK task);

/* Zero a multiboot job record: its first and second callbacks, its result and
 * the six words after them (MB_JOB_SIZE bytes). */
void MbJob_Clear(M2C_UNK job);

void MbWorker_Main(void *arg0);

/* Copy the NUL-terminated string `src` to `dst`, terminator included, and return
 * `dst`. */
s8 *Mb_StringCopy(s8 *dst, volatile s8 *src) {
    s8 *start = dst;
    if (*src) do { *dst++ = *src; } while (*++src);
    *dst = 0;
    return start;
}

/* Copy the NUL-terminated string `src` into `dst`, at most `size - 1` bytes,
 * always NUL-terminating, and return the length of `src` (strlcpy semantics). */
s32 Mb_StringCopyBounded(s8 *dst, s8 *src, s32 size) {
    s32 i;
    s8 *p;
    p = src;
    i = 0;
    for (; i < size - 1; i++, p++) {
        dst[i] = *p;
        if (*p == 0) break;
    }
    if (i >= size - 1 && size != 0) dst[i] = 0;
    return Mb_StringLength(src);
}

/* Return the length of the NUL-terminated string `string`. */
s32 Mb_StringLength(s8 *string) {
    s32 length;

    length = 0;
    if (*string != 0) {
        do {
            length += 1;
        } while (*(string + length) != 0);
    }
    return length;
}

#pragma opt_propagation off
/* Compare the NUL-terminated strings `a` and `b` byte by byte and return the
 * difference of the first pair that differs (0 when they are equal). */
s32 Mb_StringCompare(s8 *a, s8 *b) {
 for (; *a == *b && *a != 0; a++, b++) {}
 return *a - *b;
}
#pragma opt_propagation reset
/* Write one character into a formatter output buffer: store it and shrink the
 * remaining capacity only while there is room, but always advance the write
 * cursor so the final length counts every character the format asked for. */
void FormatPutChar(Print195 *out, s8 c) {
    if (M2C_FIELD(out, s32 *, 0) != 0) {
        *M2C_FIELD(out, s8 **, 4) = c;
        M2C_FIELD(out, s32 *, 0) = (s32) (M2C_FIELD(out, s32 *, 0) - 1);
    }
    M2C_FIELD(out, s8 **, 4) = (s8 *) (M2C_FIELD(out, s8 **, 4) + 1);
}

/* Formatter helper: write `count` copies of fill byte `c` into the output buffer,
 * but only as many as still fit; reduce the remaining capacity by the bytes
 * written and advance the write cursor by the whole count. */
void FormatWriteFill(Print195 *out, s8 c, s32 count) {
    u32 i, len;
    if (count <= 0) return;
    len = out->left; i = 0;
    if (len > (u32)count) len = count;
    for (; i < len; i++) out->current[i] = c;
    out->left -= len;
    out->current += count;
}

/* Bounded write into a formatter output buffer: copy `count` bytes from `src`
 * into the buffer, but only as many as still fit in the buffer's remaining
 * capacity (+0); reduce that remaining count by the bytes written and advance
 * the write cursor (+4) by the whole field width. */
void FormatWriteBytes(void *out, s8 *src, s32 count) {
    u32 i, len;

    if (count <= 0) return;
    len = M2C_FIELD(out, u32 *, 0);
    i = 0;
    if (len > (u32)count) len = count;
    for (; i < len; i++) M2C_FIELD(out, s8 **, 4)[i] = src[i];
    M2C_FIELD(out, u32 *, 0) -= len;
    M2C_FIELD(out, s8 **, 4) += count;
}

#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 VStringFormatCore(char *dst,s32 capacity,const char *format,char *args);
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
