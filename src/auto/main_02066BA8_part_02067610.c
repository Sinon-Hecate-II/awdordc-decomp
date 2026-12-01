/* Split from main_02066BA8.c; original range 0x02067610–0x02067774. */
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
s32 StdoutWrite(void *stream, char *data, s32 count);

/* Writer callback for the bounded string formatter: appends `count` bytes from
 * `data` to the FormatBuffer, clamped to the space left after the bytes already
 * written, and returns 1. */
s32 WriteFormatBuffer(FormatBuffer *state, M2C_UNK data, u32 count);

/* printf to the game's stdout stream: take the stdout lock (a recursive GsiMutex
 * keyed by the running thread's id), format the arguments into the stream and
 * release the lock once the write is done.  Returns the write result, or -1 when
 * stdout is in an error state. */
s32 StdoutPrintf(char *format, ...);

/* Formats `format` with the argument list `args` into `buffer`, writing at most
 * `size` bytes: the output is truncated at `size`, a nonzero `size` keeps a NUL
 * terminator in the last byte when it overflows, and a null buffer is not
 * written.  Returns the length the whole formatted string would need. */
u32 StringFormatBounded(char *buffer, u32 size, s32 format, void *args);

/* Format the printf-style `format` and its arguments into `buffer`, which holds
 * at most `size` bytes including the terminator (the bounded string formatter
 * does the work). */
void StringFormatBuffer(char *buffer, u32 size, s32 format, ...);

/* Format `format` with the variable argument list into the string `buffer`,
 * which the caller has sized large enough for the result plus its NUL. */
void StringFormat(char *buffer, s32 format, ...);

void Vector_SortHelper(s8 *base,u32 count,u32 size,s32 (*compare)(const void*,const void*)) {
u32 root,child,k; s8 *start,*end,*parent,*q,*p; s8 byte; u32 offset,neg;
if(count<2)return;
root=(count>>1)+1;
start=base+size*(root-1);end=base+size*(count-1);offset=root*size;neg=size*-1;
for(;;){
if(root>1){--root;offset-=size;start-=size;}
else {
heapSwap(start,end,size);
if(--count==1)return;
end-=size;
}
child=root;p=base+(offset+neg);
while(count>=child*2){
child*=2;parent=p;p=base+size*(child-1);
if(count>child && compare(p,p+size)<0){child++;p+=size;}
if(compare(parent,p)>=0)break;
heapSwap(parent,p,size);
}
}
}

/* Advance the game's global 32-bit LCG and return the top 15 bits of the new state. */
s32 Rand(void);

/* Seed the game's global pseudo-random generator (the LCG advanced by Rand). */
void SetRandSeed(s32 seed);
