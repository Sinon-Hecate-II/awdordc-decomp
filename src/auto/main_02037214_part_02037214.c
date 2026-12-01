/* Split from main_02037214.c; original range 0x02037214–0x0203739C. */
#include "common.h"
#include "wfc.h"
static inline void seed371(u64 *seed) {
extern u64 data_0213d1e0[];
data_0213d1e0[0]=*seed;
data_0213d1e0[1]=0x5d588b656c078965ULL;
data_0213d1e0[2]=0x269ec3;
}
static inline u32 next371(void) {
extern u64 data_0213d1e0[];
data_0213d1e0[0]=data_0213d1e0[1]*data_0213d1e0[0]+data_0213d1e0[2];
return data_0213d1e0[0]>>32;
}

/* Returns the current state code, exposing its param through outParam and a derived type through outType. */
#pragma opt_propagation off
s32 Base64EncodeUrl(void *arg0,u32 arg1,s8 *arg2,u32 arg3){
 extern s8 *gBase64AlphabetUrl;
 void MI_CpuFill8(void *,s32,s32);
 void MI_CpuCopy8(void *,void *,u32);
 u32 extra,total;
 s32 count;
 u8 *src=arg0,*end;
 s8 *dst;
 s32 n,bits;
 u8 buf[3];
 s32 a,b,c;
 extra=arg1%3 ? 4:0;
 total=extra+(arg1/3)*4;
 if(!arg2)return total;
 if(arg3<total)return -1;
 end=src+arg1;
 dst=arg2;
 while(src!=end){
 n=end-src;
 bits=n*8;
 count=bits/6+(bits%6!=0);
 if(n>=3)n=3;
 MI_CpuFill8(buf,0,3);
 MI_CpuCopy8(src,buf,n);
 dst[0]=gBase64AlphabetUrl[buf[0]>>2];
 if(count<2)c=42;else {b=buf[1]; a=buf[0]; c=gBase64AlphabetUrl[(b>>4)|((a<<4)&63)];}dst[1]=c;
 if(count<3)c=42;else {b=buf[2]; a=buf[1]; c=gBase64AlphabetUrl[(b>>6)|((a<<2)&63)];}dst[2]=c;
 if(count<4)c=42;else {a=buf[2];c=gBase64AlphabetUrl[a&63];}
 dst[3]=c;
 src+=n;
 dst+=4;
 }
 return dst-arg2;
}
#pragma opt_propagation reset
/* Decode the base64 text `src` (len bytes, a multiple of four) into bytes at
 * dest (at most maxDest of them).  The text uses the URL-safe alphabet, with '.'
 * as value 62 and '-' as 63, and '*' as a filler that stands for no bits; a
 * filler is skipped when sizing the output, which is the number of six-bit groups
 * divided by eight and, when dest is NULL, is all this returns.  Returns the
 * number of bytes written. */
s32 DecodeBase64Url(char *src, u32 len, char *dest, u32 maxDest);

s32 GetNetError(s32 *outParam, s32 *outType);

/* Clear the network error record.  A fatal error (NET_ERROR_FATAL) stays set:
 * it is neither overwritten nor cleared. */
void ClearNetError(void);

/* Whether the network error record holds an error (any code but NET_ERROR_NONE). */
s32 HasNetError(void);

/* Record network error `code` with its parameter `detail`; a fatal error already
 * recorded is never overwritten. */
void SetNetError(s32 code, s32 detail);

/* Header of the heap block whose user data starts at `block`. */
s32 GetHeapBlockHeader(s32 block);

/* Stamp a fresh allocator block's header (magic tag and user-data size) and
 * return the pointer to its user data, just past the header. */
void *InitHeapBlock(void *block, s32 size);

/* The user-data size recorded in heap block `block`'s header. */
s32 GetHeapBlockSize(s32 block);

/* Install the block allocator's callbacks: `allocate` hands out a block and
 * `freeBlock` takes one back (HeapAllocAligned / HeapFree call them). */
void SetHeapCallbacks(void *(*allocate)(s32 heap, s32 size, s32 align),
                      void (*freeBlock)(s32 heap, void *blockHeader, s32 size));

/* Allocate `size` bytes from heap `heap` with the default 0x20-byte alignment;
 * the new block is left in the return register. */
void HeapAlloc(M2C_UNK heap, M2C_UNK size);

/* Allocate `size` bytes aligned to `align` from heap `heap` through the heap's
 * allocator callback, asking for the block header's space as well, then stamp the
 * new block's header.  NULL when the allocator has nothing to give. */
M2C_UNK HeapAllocAligned(M2C_UNK heap, s32 size, M2C_UNK align);

/* Free an allocator block: a null block is a no-op, otherwise the block's header
 * (the user data minus HEAP_BLOCK_HEADER bytes) goes to the heap's free callback. */
void HeapFree(M2C_UNK heap, M2C_UNK block, M2C_UNK size);

/* Grow or shrink the heap block `block` to `size` bytes, keeping the default
 * HEAP_ALIGN_DEFAULT alignment: forwards to HeapReallocAligned. */
M2C_UNK HeapRealloc(M2C_UNK heap, M2C_UNK block, M2C_UNK oldSize, M2C_UNK size);

/* Reallocate a heap block: allocate a new aligned block of size bytes, copy the old
 * block's contents up to the smaller of the two sizes, free the old block and
 * return the new one, or 0 when the allocation failed. */
M2C_UNK HeapReallocAligned(M2C_UNK heap, M2C_UNK block, M2C_UNK oldSize, M2C_UNK size, s32 align);

/* Allocate `size` bytes from the GPI library's heap; HeapAlloc's result (the new
 * block) is left in r0 as this function's return value. */
void gpiMalloc(s32 size);

/* Grow or shrink the GPI allocation `block` to `size` bytes; the GPI library
 * allocates from heap 5.  The new block's address is left in the return register
 * for the callers that use gpiRealloc's result. */
void gpiRealloc(M2C_UNK block, M2C_UNK size);

/* Free a block previously obtained from gpiMalloc/gpiRealloc; the GPI library
 * allocates from heap 5. */
void gpiFree(M2C_UNK block);

/* Create the WFC connection object: zero its 12 bytes, set its mode and sub-mode,
 * park it in the created state, select the test NAS server and register it with
 * the library. Does nothing when a connection already exists. */
M2C_UNK Wfc_CreateConnection(M2C_UNK conn,M2C_UNK mode,M2C_UNK unused,M2C_UNK threadPriority);

/* Create the WFC connection object for an online session at mode 3 (the highest
 * mode WFC_Init accepts) on the online thread priority, 20. */
void Wfc_CreateOnlineConnection(M2C_UNK conn);

/* Point the NAS library at the server for the chosen environment: the test, dev
 * or production NAS host (see NAS_SERVER_*). */
void SetNasServerEnvironment(s32 environment);

/* Start the WFC library on the connection created by Wfc_CreateConnection: build the
 * WFC_Init parameters from the connection's mode and sub-mode, hand the library
 * the game's work-block allocators and move the connection to RUNNING. A
 * failed WFC_Init is reported as network error -6; starting without a
 * connection object reports -4. */
void Wfc_StartConnection(void);

/* Put the WFC connection into its connecting state and poll it once; returns 0
 * when there is no connection object or the library step has not been created. */
s32 Wfc_PollConnecting(void);

/* Drive the library while connecting and mark the connection ready once linking ends. */
void Wfc_UpdateConnection(void);

/* Poll the WFC connection and advance its state: leave an idle connection
 * alone, then record the link as connecting, connected or ready, or record a
 * failed/fatal WFC error in the global network error record and stop. */
s32 GetNetConnectionStatus(void);

/* Close the WFC session and wait for it to end: a connection the library never
 * started is dropped at once, otherwise Wfc_EndSession is retried 10 ms apart
 * until it succeeds, then the connection object is released. */
void Wfc_EndConnection(void);

/* Poll the shutdown of the WFC session: a connection that never started is
 * dropped at once, a fatally failed one keeps its object for the error report,
 * and any other is marked as closing while its session is ended.  Returns 1 once
 * the connection object has been dropped. */
s32 Wfc_PollSessionEnd(void);

/* Whether a WFC connection exists and its link has settled ready. */
s32 Wfc_IsLinkReady(void);

/* Tail-call thunk: the current link's signal grade, forwarded to
 * WFC_GetLinkSignalLevel. */
s32 WFC_GetLinkSignalLevelThunk(void);

/* Poll the WFC connection and, when it reports a link that came up ready although
 * the net session does not use it, report network error 8 (its detail derived from
 * the connecting friend slot), end the connection and return 1. */
s32 Wfc_CheckStrayLink(void);

/* Thunk forwarding to OpenWfcHttpConnection: open the WFC matchmaking HTTP
 * connection with the given timeout (0 picks the default) and return whether it
 * opened. */
s32 OpenWfcHttpConnectionThunk(s32 timeout);

/* Poll the WFC matchmaking HTTP connection: report RUNNING while it is still
 * opening or reading, DONE once the server has answered, NONE when there is no
 * connection, and FAILED (recording network error 8 as 0xffff2cac minus the
 * connecting friend slot) when it fails. */
s32 PollWfcMatchmakingHttp(void);

/* The last NAS error code the online request recorded (gNasConnection+0); 0 when
 * none.  The session's error callback is called with this code. */
s32 GetLastNasError(void);

/* Fills `date` (year, month, day, ...) and `time` (hour, minute, second) with the
 * server clock, corrected for the local clock's offset.  Returns 0 when the server
 * time is unknown or is more than one RTC century away from the local clock. */
s32 GetServerTime(s32 *date, s32 *time);

/* Append a `separator key separator value` field at `text` (a pointer to the end
 * of the accumulated status text) and return the text's new length. */
s32 FormatKeyValue(s32 key, s32 value, s32 text, s32 separator);

/* Append a "separator key separator value" field to the end of the accumulated
 * status text in `text` and refresh its length. */
void AppendKeyValue(M2C_UNK key, M2C_UNK value, M2C_UNK text, M2C_UNK separator);

/* Extract the value of "key=value" from a string made of separator-delimited
 * tokens: find the token that starts with key and equals it (up to the
 * separator), copy the text between the next two separators into out
 * (NUL-terminated) and return its length, or -1 when the key is not there. */
s32 ExtractKeyValue(s8 *key, s8 *out, s8 *text, s32 separator);

u32 RandomBelow(u32 max);

/* Length of the UTF-16 string `text` without its terminator: the number of u16
 * units before the first NUL. */
s32 Utf16StringLength(u16 *text);

