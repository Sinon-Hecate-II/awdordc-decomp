/* Split from main_02067CB0.c; original range 0x02068A04–0x02068C50. */
#include "common.h"
#include "scan_spec.h"
extern const u16 gCharClassTable[];
extern u32 gFloatNanBits;
static inline s32 ScanOutside67cb0(s32 c) { s32 outside=1; if(c>=0 && c<128)outside=0; return outside; }
static inline s32 ScanSpace67cb0(s32 c) {return ScanOutside67cb0(c)?0:gCharClassTable[c]&0x100;}


char *ParseScanConversion(char *,ScanSpec677b8 *);
u32 ScanUint(int,int,s32 (*)(void *,s32,s32),void *,s32 *,s32 *,s32 *);
u64 func_0206a76c(int,int,s32 (*)(void *,s32,s32),void *,s32 *,s32 *,s32 *);
f64 ScanFloatStrtod(int,s32 (*)(void *,s32,s32),void *,s32 *,s32 *);
f64 _f2d(f32);
f32 _d2f(f64);
int MultibyteCharToWideChar(void *,const char *,int);
#pragma opt_peephole off
s32 ScanFormatted(s32 (*get)(void *,s32,s32),void *ctx,s32 arg2,s32 arg3,s32 safe);
#pragma optimize_for_size off
/* C-string reader for the scanf-family parsers: operation 0 returns and consumes
 * the next character (-1, and sets the end flag, at the terminating NUL), 1 puts
 * a character back (or clears the end flag), 2 reports whether the end was
 * reached. */
s32 ScanFloatStreamRead(void *stream, s32 pushback, s32 op) {
    s8 *next;
    s8 ch;

    switch (op) {
    case SCAN_STREAM_READ:
        next = ((ScanStream *)stream)->ptr;
        ch = *next;
        if (ch == 0) {
            ((ScanStream *)stream)->eof = 1;
            return -1;
        }
        ((ScanStream *)stream)->ptr = next + 1;
        return (s32)(u8)ch;
    case SCAN_STREAM_PUSH_BACK:
        if (((ScanStream *)stream)->eof == 0) {
            --((ScanStream *)stream)->ptr;
        } else ((ScanStream *)stream)->eof = 0;
        return pushback;
    case SCAN_STREAM_IS_END:
        return ((ScanStream *)stream)->eof;
    default:
        return 0;
    }
}
#pragma optimize_for_size reset
/* Scan a formatted C string: run the scanf parser over `text` with argument list
 * `argList`, returning the number of fields assigned, or -1 when the text is NULL
 * or empty. */
s32 VStringScanf(s8 *text, s32 format, s32 argList) {
    s32 ScanFloatStreamRead(void *, s32, s32);
    s32 ScanFormatted(s32 (*)(void *, s32, s32), void *, s32, s32, s32);
    ScanStream stream;

    stream.ptr = text;
    if (text == NULL || *text == 0) return -1;
    stream.eof = 0;
    return ScanFormatted(ScanFloatStreamRead, &stream, format, argList, 0);
}

/* Read values out of `text` according to the C `format` string, passing the
 * variable arguments on to the stream scanner.  Returns the number of fields
 * assigned, or -1 when `text` is NULL or empty (VStringScanf's result). */
s32 StringScanf(char *text, char *format, ...) {
    char *args;
    args = (char *)(((u32)&format & ~3U) + 4);
    return VStringScanf(text, (s32)format, (s32)args);
}

/* Takes (and clears) the one-shot socket-event handler registered for id (1..7)
 * under the callback table's lock slot (slot 7 of the socket lock arrays, whose
 * recursion is tracked so the lock is only released at the outermost call) and
 * runs it with the id.  Id 1 with no handler is a no-op; another id with no
 * handler flushes the pending callback queue instead. */
s32 InvokeSocketCallback(s32 id) {
M2C_UNK LockMutex(M2C_UNK *);
M2C_UNK UnlockMutex(M2C_UNK *);
s32 TryLockMutex(M2C_UNK *);
M2C_UNK FlushSocketEvents(M2C_UNK);
extern M2C_UNK gSocketManager;
extern M2C_UNK gStreamLockOwner;
extern s32 gStreamLockDepth[9];
extern M2C_UNK gSocketCallbackLock;
extern M2C_UNK gSocketCallbacks;
M2C_UNK (*cb)(s32);
s32 n;
if(id<1 || id>7) return -1;
if(TryLockMutex(&gSocketCallbackLock)==0) {
M2C_FIELD(&gStreamLockOwner,s32 *,0x1c)=M2C_FIELD(M2C_FIELD(&gSocketManager,void **,4),s32 *,0x6c);
gStreamLockDepth[7]=1;
} else if(M2C_FIELD(&gStreamLockOwner,s32 *,0x1c)==M2C_FIELD(M2C_FIELD(&gSocketManager,void **,4),s32 *,0x6c)) {
n=gStreamLockDepth[7]+1;
gStreamLockDepth[7]=n;
} else {
LockMutex(&gSocketCallbackLock);
M2C_FIELD(&gStreamLockOwner,s32 *,0x1c)=M2C_FIELD(M2C_FIELD(&gSocketManager,void **,4),s32 *,0x6c);
gStreamLockDepth[7]=1;
}
n=id-1;
cb=((M2C_UNK (**)(s32))&gSocketCallbacks)[n];
if(cb!=(M2C_UNK (*)(s32))1) ((M2C_UNK (**)(s32))&gSocketCallbacks)[n]=0;
n=gStreamLockDepth[7]-1;
gStreamLockDepth[7]=n;
if(n==0) UnlockMutex(&gSocketCallbackLock);
if(cb==(M2C_UNK (*)(s32))1 || (cb==0 && id==1)) return 0;
if(cb==0) FlushSocketEvents(0);
cb(id);
return 0;
}

/* Return the number of bytes before the NUL terminator of the string at `str`. */
s32 StringLength(s8 *str) {
    s32 length;
    s8 *p;
    s8 c;

    p = str;
    length = -1;
    do {
        c = *p;
        p += 1;
        length += 1;
    } while (c != 0);
    return length;
}
