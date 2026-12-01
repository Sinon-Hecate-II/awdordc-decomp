/* Split from main_02049AB8.c; original range 0x0204A740–0x0204A954. */
#include "common.h"
#include "ghttp.h"

/* Encode len bytes of src as base64 into dst (NUL-terminated), using the alphabet
   selected by mode: 1 = "[]_", 2 = URL-safe "-_", anything else = standard "+/". */
void Base64Encode(u8 *src,s8 *dst,s32 len,s32 mode);

/* Grow a GHIBuffer's storage by sizeIncrement bytes: reallocate its data block to
 * the new total size and record it.  Returns 0 when the buffer or the increment is
 * invalid or the allocation fails. */
s32 ghiResizeBuffer(s32 *bufferWords, s32 sizeIncrement);

/* Initialise a GHIBuffer: record the owning connection and grow step, clear
   the remaining fields, allocate the initial storage and start it empty. */
s32 ghiInitBuffer(void *connection,GHIBuffer *buffer,s32 initialSize,s32 sizeIncrement);

/* Initialize a fixed-size buffer wrapper with a connection, user storage and capacity. */
s32 ghiInitFixedBuffer(void *connection, s32 *buffer, void *userBuffer, s32 size);

/* Free a GHIBuffer: release its storage unless it is caller-owned (dontFree) and
 * clear the whole structure. */
void ghiFreeBuffer(GHIBuffer *buffer);

/* Append data to a GHIBuffer, growing it if needed; when the buffer is encrypted
   the data is passed through the connection's encryptor first. */
s32 ghiAppendDataToBuffer(s32 arg0, s32 *arg1, s32 dataLen, ...);

/* Append one HTTP header line, "name: value\r\n", to a ghttp send buffer.
 * Returns 1 when the whole line was written, 0 as soon as any part fails. */
s32 AppendHttpHeader(M2C_UNK buffer, M2C_UNK *name, M2C_UNK *value);

/* Append one character to a ghttp send buffer; asserts the buffer is non-null first. */
s32 ghiAppendCharToBuffer(s32 buffer, s32 c);

/* Append the decimal text of `value` to a GHI buffer: format it with "%d", then
 * append the text (length 0 tells ghiAppendDataToBuffer to stop at the NUL). */
void ghiAppendInt(s32 buffer, s32 value);

/* ghttp ghiResetBuffer: empty a GHIBuffer -- clear its used length and read
 * position and NUL-terminate its storage. */
void ghiResetBuffer(GHIBuffer *buffer);

/* Send the rest of a connection's request buffer: poll the socket until it is
 * writable, write the bytes from the buffer's read position to its end and
 * advance that position; a poll or send failure is saved as a socket error. */
s32 SendBufferedData(void *connection);

/* ghttp ghiReadBuffer: copy up to *bufferLen unread bytes out of a GHIBuffer
 * (as a NUL-terminated string), store the count actually copied back in
 * *bufferLen and advance the buffer's read position. Returns 1 when bytes were
 * copied, 0 when nothing was requested or nothing is left. */
s32 ghiReadBuffer(s32 *bufferIn, u8 *bufferOut, s32 *bufferLen);

/* Runs the connection's completed callback once its request has finished.  A
   buffered transfer hands it the body buffer and the bytes received, the modes
   that deliver the body as it arrives pass no body.  A callback that refuses the
   buffer keeps ownership of it, so the connection no longer frees it. */
void ghiCallCompletedCallback(GHIConnection *connection);

/* ghttp ghiCallProgressCallback: run the connection's progress callback with the
 * current state, the bytes just received and the running byte counts. */
void ghiCallProgressCallback(GHIConnection *connection, s32 buffer, s32 bufferLen);

/* ghttp ghiCallPostCallback: run the connection's post callback with the body
 * prepared so far: the request, its upload offset and length, the part index,
 * the number of parts and the connection's callback data. */
void ghiCallPostCallback(GHIConnection *connection);

/* Platform hook of the GameSpy ghttp library, run once when its first user
 * initialises it (ghttpInit): a bare `bx lr` in the shipped build. */
void ghiInitialize(void);

/* Platform cleanup hook of the GameSpy ghttp library, run once when its last
 * user shuts it down (ghttpCleanup): a bare `bx lr` in the shipped build. */
void ghiCleanup(void);

/* Platform hook of the GameSpy ghttp library guarding its library state; a bare
 * `bx lr` in the shipped build (no locking). */
void ghiLockMutex(void);

/* Platform hook of the GameSpy ghttp library releasing the lock ghiLockMutex
 * takes; a bare `bx lr` in the shipped build (no locking). */
void ghiUnlockMutex(void);

/* Run the connection's decryptor over the ciphertext left unread in the decrypt
 * buffer, appending the plaintext to the read buffer.  When the decryptor fills
 * the read buffer it is grown and the decrypt is retried; once most of the
 * decrypt buffer has been consumed it is compacted.  Returns 0 on failure. */
s32 ghiDecryptBuffer(GHIConnection *conn);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
s32 ghiReceiveData(void *p,u8 *dst,s32 *len) {
u32 GetSystemTickMilliseconds(void);
s32 ghiAppendDataToBuffer(s32,s32 *,s32,...);
s32 ghiRecv(s32,u8 *,s32,s32);

extern s32 gGhiRecvTimeoutMs[];
s32 r; s32 err; s32 n; u32 now; register s32 got; register s32 out;
n=*len-1;
if(M2C_FIELD(p,s32 *,0x134)){
now=GetSystemTickMilliseconds();
if(now<M2C_FIELD(p,u32 *,0x138)+gGhiRecvTimeoutMs[0])return 1;
M2C_FIELD(p,u32 *,0x138)=now;
if(n>=gGhiRecvTimeoutMs[1])n=gGhiRecvTimeoutMs[1];
}
if(M2C_FIELD(p,s32 *,0x84)<M2C_FIELD(p,s32 *,0x80)){
ghiReadBuffer(p+0x74,dst,len);
if(M2C_FIELD(p,s32 *,0x84)==M2C_FIELD(p,s32 *,0x80)){
M2C_FIELD(p,s32 *,0x80)=M2C_FIELD(p,s32 *,0xf8);
M2C_FIELD(p,s32 *,0x84)=M2C_FIELD(p,s32 *,0xf8);
}return 0;
}
got=ghiRecv(M2C_FIELD(p,s32 *,0x48),dst,n,0);
r=got;
if((u32)got==0xffffffffU){
err=ghiGetLastSocketError(M2C_FIELD(p,s32 *,0x48));
if(err==-6||err==-26||err==-76)return 1;
M2C_FIELD(p,s32 *,0xfc)=1;M2C_FIELD(p,s32 *,0x38)=5;
M2C_FIELD(p,s32 *,0x4c)=err;M2C_FIELD(p,s32 *,0x130)=1;return 3;
}
if(got==0){M2C_FIELD(p,s32 *,0x130)=1;return 2;}
if(M2C_FIELD(p,s32 *,0x168)){
if(!((s32 (*)(void *,u8 *))ghiAppendDataToBuffer)(p+0x98,dst))return 3;
if(!ghiDecryptBuffer(p)){M2C_FIELD(p,s32 *,0xfc)=1;M2C_FIELD(p,s32 *,0x38)=17;return 3;}
if(M2C_FIELD(p,s32 *,0x80)-M2C_FIELD(p,s32 *,0x84)<=0){*dst=0;*len=0;return 1;}
r=*len-1;
if(!ghiReadBuffer(p+0x74,dst,&r))return 3;
if(M2C_FIELD(p,s32 *,0x84)==M2C_FIELD(p,s32 *,0x80)){
M2C_FIELD(p,s32 *,0x80)=M2C_FIELD(p,s32 *,0xf8);
M2C_FIELD(p,s32 *,0x84)=M2C_FIELD(p,s32 *,0xf8);
}
got=r;if(got<=0)return 1;
}
out=0;dst[got]=0;*len=r;if(r<=0)out=1;return out;
}
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
#pragma opt_propagation reset
/* Send up to len bytes on the connection's socket.  A would-block style socket
 * result is not an error; any other failure marks the request finished with the
 * socket failure result and saves the socket error. */
s32 ghiSocketSend(GHIConnection *connection, const void *data, s32 len);

/* Send len bytes of data on a connection: when its request buffer is empty, try
   the socket directly (returning 1 if all the bytes went out); whatever is left
   is appended to the request buffer, and the call reports 2 when only part of the
   data was sent.  Returns 0 when the send failed and the request should stop. */
s32 ghiSendData(GHIConnection *connection,const void *data,s32 len);

