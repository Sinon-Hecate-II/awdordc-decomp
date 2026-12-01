/* Split from main_02018FF0.c; original range 0x020191E4–0x02019334. */
#include "common.h"
typedef struct { s32 left; char *current,*start; } Print195;
typedef struct { char prefix[2]; Print195 out; char digits[24]; } Format195;
typedef struct Work19334 { s32 (*first)(struct Work19334 *); void (*second)(struct Work19334 *); s32 result; s32 rest[6]; } Work19334;

void Mb_SendBootParams(void);

/* Multiboot boot-ready handler (FIFO tag MB_FIFO_TAG): the ARM7 reports that it
 * is ready for the boot parameters, so raise the sync flag Mb_SendBootParams
 * waits on; any other status halts this console. */
void Mb_BootHandshakeHandler(s32 unused, s32 message) {
    extern s16 gMbBootSync;
    if ((message & MB_STATUS_MASK) == MB_STATUS_BOOT_READY) {
        gMbBootSync = 1;
        return;
    }
    SystemHalt();
}

/* ARM7 multiboot message handler: on the boot-complete status, run the boot
 * state's optional completion callback and record that the boot finished, aborting
 * the boot when that callback fails; halt on any other status. */
void Mb_BootCompleteHandler(s32 unused,s32 message) {
void Mb_AbortBoot(void);
extern M2C_UNK gMbBootState;
if((message&63)==17){
s32 result;
if(M2C_FIELD(&gMbBootState,s32 *,0xc))return;
result=0;
if(M2C_FIELD(&gMbBootState,s32 (**)(),0x18)) result=M2C_FIELD(&gMbBootState,s32 (**)(),0x18)();
if(result)Mb_AbortBoot();
M2C_FIELD(&gMbBootState,s32 *,0xc)=1;
return;
}
SystemHalt();
}

/* Abort a multiboot boot: tell the ARM7 to abort and halt this console. */
void Mb_AbortBoot(void) {
    M2C_UNK SystemHalt();
    M2C_UNK Mb_SendControlMessage(M2C_UNK);
    Mb_SendControlMessage(MB_CMD_ABORT_BOOT);
    SystemHalt();
}

/* The ARM7 reports it is ready: clear the "remote ready" flag Mb_BootInit set. */
void Mb_RemoteReadyHandler(void) {
    extern M2C_UNK gMbBootState;
    ((MbBootState *)&gMbBootState)->remoteReady = 0;
}

/* Start the multiboot worker thread on thread object `task`, once: empty the
 * thread's own job record, hand it the network stack's memory as its 0x400-byte
 * stack at priority 20 and wake it. */
void Mb_StartTask(M2C_UNK task) {
void MbJob_Clear(M2C_UNK);
extern s32 gMbJobTask;
extern M2C_UNK data_02136e6c,gNetStack;
void MbWorker_Main();
s32 OS_DisableInterrupts(void);
void OS_RestoreInterrupts(s32);
void TaskCreate(M2C_UNK,void (*)(void),M2C_UNK,void *,s32,s32);
s32 saved=OS_DisableInterrupts();
if(!gMbJobTask){
gMbJobTask=task;
MbJob_Clear(task+MB_TASK_JOB_BLOCK);
MbJob_Clear((s32)&data_02136e6c);
M2C_FIELD(task,s32 *,MB_TASK_JOB)=0;
TaskCreate(task,MbWorker_Main,task,&gNetStack,0x400,20);
TaskWake(task);
}
OS_RestoreInterrupts(saved);
}

/* Zero a multiboot job record: its first and second callbacks, its result and
 * the six words after them (MB_JOB_SIZE bytes). */
void MbJob_Clear(M2C_UNK job) {
    M2C_UNK MI_CpuFill8(M2C_UNK, M2C_UNK, M2C_UNK);
    MI_CpuFill8(job, 0, MB_JOB_SIZE);
}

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
