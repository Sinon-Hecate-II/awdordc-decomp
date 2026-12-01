/* Split from main_02018FF0.c; original range 0x02018FF0–0x020191E4. */
#include "common.h"
typedef struct { s32 left; char *current,*start; } Print195;
typedef struct { char prefix[2]; Print195 out; char digits[24]; } Format195;
typedef struct Work19334 { s32 (*first)(struct Work19334 *); void (*second)(struct Work19334 *); s32 result; s32 rest[6]; } Work19334;

void Mb_SendBootParams(void) {
    extern M2C_UNK gMbBootState;
    extern s16 gMbBootSync;
    extern M2C_UNK data_02136cc0;
    extern M2C_UNK data_02136cc4;
    extern s32 Mb_CheckCartridgeHeader(void);
    void Mb_LockCartridgeAccess(M2C_UNK, void *);
    void Mb_SaveCartridgeBusConfig(void *);
    void Mb_RestoreCartridgeBusConfig(void *);
    void Mb_UnlockCartridgeAccess(M2C_UNK, void *);
    M2C_UNK Mb_SendControlMessage(M2C_UNK);
    s32 OS_SetIrqEnableMask(s32);
    void DC_InvalidateRange(M2C_UNK, M2C_UNK);
    M2C_UNK DmaCopy16(s32, M2C_UNK, M2C_UNK, u32);
    void MIi_CpuCopy32(void *, void *, s32);
    void DC_FlushAll(void);
    void WaitByLoop(s32);

    u8 buf[16];
    s32 old;
    u16 saved_ie;
    s32 carry;
    s32 i;
    s32 delay;
    u16 hw;
    u8 *p;
    u8 *dst;

    if (gMbBootState != 0) {
        return;
    }
    gMbBootState = 1;
    hw = *(volatile u16 *)0x4000300;
    if (!(hw & 1)) {
        return;
    }

    old = OS_SetIrqEnableMask(0x40000);
    saved_ie = *(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = 1;
    Mb_LockCartridgeAccess(*(u16 *)((u8 *)&gMbBootSync + 2), buf + 8);

    carry = (*(volatile u16 *)0x4000204 & 0x8000) >> 15;
    Mb_SaveCartridgeBusConfig(buf);

    hw = *(volatile u16 *)0x4000204;
    *(volatile u16 *)0x4000204 = hw & ~0x8000;
    DC_InvalidateRange((M2C_UNK)((s32)&data_02136cc0 + 0x80), 0x40);
    DmaCopy16(1, (M2C_UNK)0x8000080, (M2C_UNK)((s32)&data_02136cc0 + 0x80), 0x40);

    hw = *(volatile u16 *)0x4000204;
    *(volatile u16 *)0x4000204 = (hw & ~0x8000) | (carry << 15);
    Mb_RestoreCartridgeBusConfig(buf);

    Mb_UnlockCartridgeAccess(*(u16 *)((u8 *)&gMbBootSync + 2), buf + 8);

    p = (u8 *)0x027FFF9A;
    if (p[1] != 0 || p[0] == 0) {
        dst = (u8 *)0x027FFC30;
        *(u16 *)dst = *(u16 *)((u8 *)&data_02136cc0 + 0xBE);
        for (i = 0; i < 3; i++) {
            dst[i + 2] = ((u8 *)&data_02136cc0)[i + 0xB5];
        }
        *(u16 *)(dst + 6) = *(u16 *)((u8 *)&data_02136cc0 + 0xB0);
        *(u32 *)(dst + 8) = *(u32 *)((u8 *)&data_02136cc0 + 0xAC);
        p[1] = (Mb_CheckCartridgeHeader() != 0) ? 1 : 0;
        p[0] = 1;
    }

    MIi_CpuCopy32((void *)0xFFFF0020, (void *)&data_02136cc4, 0x9C);
    DC_FlushAll();
    Mb_SendControlMessage((((u32)&data_02136cc0 + 0xFE000000) >> 5) << 6 | 1);

    delay = 1;
    while (*(u16 *)((u8 *)&gMbBootSync + 0) != 1) {
        WaitByLoop(delay);
    }

    (void)*(volatile u16 *)0x4000208;
    *(volatile u16 *)0x4000208 = saved_ie;
    OS_SetIrqEnableMask(old);
}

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
s8 *Mb_StringCopy(s8 *dst, volatile s8 *src);

/* Copy the NUL-terminated string `src` into `dst`, at most `size - 1` bytes,
 * always NUL-terminating, and return the length of `src` (strlcpy semantics). */
s32 Mb_StringCopyBounded(s8 *dst, s8 *src, s32 size);

/* Return the length of the NUL-terminated string `string`. */
s32 Mb_StringLength(s8 *string);

#pragma opt_propagation off
/* Compare the NUL-terminated strings `a` and `b` byte by byte and return the
 * difference of the first pair that differs (0 when they are equal). */
s32 Mb_StringCompare(s8 *a, s8 *b);
#pragma opt_propagation reset
/* Write one character into a formatter output buffer: store it and shrink the
 * remaining capacity only while there is room, but always advance the write
 * cursor so the final length counts every character the format asked for. */
void FormatPutChar(Print195 *out, s8 c);

/* Formatter helper: write `count` copies of fill byte `c` into the output buffer,
 * but only as many as still fit; reduce the remaining capacity by the bytes
 * written and advance the write cursor by the whole count. */
void FormatWriteFill(Print195 *out, s8 c, s32 count);

/* Bounded write into a formatter output buffer: copy `count` bytes from `src`
 * into the buffer, but only as many as still fit in the buffer's remaining
 * capacity (+0); reduce that remaining count by the bytes written and advance
 * the write cursor (+4) by the whole field width. */
void FormatWriteBytes(void *out, s8 *src, s32 count);

#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 VStringFormatCore(char *dst,s32 capacity,const char *format,char *args);
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
