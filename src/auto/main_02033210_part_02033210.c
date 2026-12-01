/* Split from main_02033210.c; original range 0x02033210–0x0203367C. */
#include "common.h"
#include "wfc.h"
/* The 7-word options block HttpClientInit copies into the client: word 0 is the
 * URL, word 3 the allocator (void *(*)(const char *name, u32 size)), word 4 the
 * matching deallocator and word 6 a timeout in milliseconds. */
typedef struct HttpClientOptions { s32 words[7]; } HttpClientOptions;
/* Partial view of the HTTP client object: the state byte at +0x1000 (0xFF once
 * the request has been queued) and the request status at +0x1020. */
typedef struct HttpClientState { u8 pad[0x1000]; u8 flag; u8 pad2[31]; s32 status; } HttpClientState;
extern u8 gHttpLowRecvBufName[], gHttpLowSendBufName[];
/* The response header block HttpClientInit receives at +0x1A08: its pointer at
 * +0 and its end (start of the body) at +4; the parsed body offset and
 * Content-Length are kept at +0x1A34 and +0x1A30 under the +0x1A18 mutex. */
#define HTTP_HDR_BLOCK 0x1a08
#define HTTP_HDR_START 0x1a08 /* char *response headers */
#define HTTP_HDR_BODY  0x1a0c /* char *first byte after the headers */
#define HTTP_BODY_OFF  0x1a34 /* s32 POST body offset in the header block */
#define HTTP_BODY_LEN  0x1a30 /* s32 body length from Content-Length */
#define HTTP_LOCK      0x1a18 /* OS mutex guarding the two fields above */
#define HTTP_STATE       0x1000 /* u8: request state, HTTP_STATE_QUEUED once the request is queued */
#define HTTP_STATE_QUEUED 0xff /* the request was built and queued, the task may drive it */
#define HTTP_OPTION_FLAG 0x1018 /* s32 the client-task option word 5, copied to data_0213d134 */
#define HTTP_TASK_STACK     0x1000 /* the driving task's stack region */
#define HTTP_TASK_STACK_SIZE 0x1000 /* bytes of that stack */
#define HTTP_TASK       0x1b38 /* the task that drives the request */
#define HTTP_TASK_READY 0x1ba4 /* s32 nonzero once the task has been created */
#define HTTP_TASK_MUTEX 0x1bf8 /* OS mutex guarding the abort flag */
#define HTTP_TASK_ABORT 0x1c10 /* s32 set to 1 to ask the task to stop */
#define HTTP_SEND_BUFFER 0x19f8 /* s32[4] request send buffer: start, current write, end, size; its start holds the request line and headers */
#define HTTP_SEND_BUFFER_START HTTP_SEND_BUFFER /* char *first byte of the send buffer */
#define HTTP_USE_TLS   0x1130 /* s32 1 when the URL's scheme is https */
#define HTTP_HOST_NAME 0x1124 /* char[] host name parsed from the URL, looked up in DNS */
#define HTTP_ENTROPY   0x19d4 /* u8[0x20] console entropy added to the RNG for the TLS handshake */
#define HTTP_ENTROPY_SIZE 0x20

/* The client's low-level socket control block, registered as the current raw
 * connection at the start of the request task: the receive and transmit buffers
 * are the two blocks the options' allocator handed out in HttpClientInit. */
#define HTTP_RAW_CONNECTION      0x1138 /* socket control block */
#define HTTP_RAW_CONNECTION_SIZE 0x64   /* bytes of the block cleared on setup */
#define HTTP_LOW_RECV_BUF   0x19cc /* void *: low-level receive buffer */
#define HTTP_LOW_SEND_BUF   0x19d0 /* void *: low-level transmit buffer */
#define HTTP_RECV_BUF_SIZE  0xb68  /* bytes the receive buffer was allocated with */
#define HTTP_SEND_BUF_SIZE  0x5ea  /* bytes the transmit buffer was allocated with */

#pragma push
#pragma opt_common_subs on
s32 func_02033210(void){
extern M2C_UNK gNasConnection;extern s32 gErrno;
extern u8 data_020fb398[],data_020fb3a0[],data_020fb3ac[],data_020fb3b8[],data_020fb3c0[],data_020fb3c8[],data_020fb3d4[],data_020fb3e0[];
void *FindHttpHeader(void*,void*);s32 ParseHttpDate(void*);s32 ParseInt(s8*);s32 ReadHttpHeader(void*,void*,void*,s32);s32 CopyHttpHeaderValue(void*,void*,void*,s32);s32 strtol(void*,void**,s32);s32 StringLength(s32);
void *end; s32 status; void *response;void *p;
p=M2C_FIELD(&gNasConnection,void **,8);status=0;end=(void*)status;
response=M2C_FIELD(p,void **,0x1314);end=FindHttpHeader(response,data_020fb398);if(end)ParseHttpDate(end);
p=M2C_FIELD(&gNasConnection,void **,8);end=0;gErrno=0;status=ParseInt(FindHttpHeader(M2C_FIELD(p,void **,0x1314),data_020fb3a0));
if(gErrno==34){M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),s32*,0x1008)=0x4e85;return 12;}
if(status!=200){M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),s32*,0x1008)=status+23000;return 18;}
if(ReadHttpHeader(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),data_020fb3ac,M2C_FIELD(&gNasConnection,void **,8)+0x100c,4)<=0){M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),s32*,0x1008)=0x4e85;return 14;}
status=strtol(M2C_FIELD(&gNasConnection,void **,8)+0x100c,&end,10);p=M2C_FIELD(&gNasConnection,void **,8);
if(end!=p+0x100c+StringLength((s32)(p+0x100c))){M2C_FIELD(p,s32*,0x1008)=0x4e85;return 12;}
M2C_FIELD(p,s32*,0x1008)=status+20000;
if(status<100){
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),u8*,0x1052)=0;
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),u8*,0x101f)=0;
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),u8*,0x117f)=0;
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),u8*,0x1010)=0;
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),u8*,0x1188)=0;
ReadHttpHeader(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),data_020fb3b8,M2C_FIELD(&gNasConnection,void **,8)+0x1052,0x12d);
ReadHttpHeader(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),data_020fb3c0,M2C_FIELD(&gNasConnection,void **,8)+0x101f,0x33);
ReadHttpHeader(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),data_020fb3c8,M2C_FIELD(&gNasConnection,void **,8)+0x117f,9);
ReadHttpHeader(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),data_020fb3d4,M2C_FIELD(&gNasConnection,void **,8)+0x1010,15);
CopyHttpHeaderValue(M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),void **,0x1314),data_020fb3e0,M2C_FIELD(&gNasConnection,void **,8)+0x1188,65);
M2C_FIELD(M2C_FIELD(&gNasConnection,void **,8),u8*,0x11b3)=0;if(status!=40)M2C_FIELD(&gNasConnection,s32*,0)=1;else M2C_FIELD(&gNasConnection,s32*,0)=2;
}return 0;}
#pragma pop
s32 func_020334d8(void *p,void *a,void *b){
extern M2C_UNK gNasConnection,data_0213d120;extern s32 data_0213d13c;
extern u8 data_020fb3ec[],data_020fb3f8[],data_020fb400[],data_020fb408[],data_020fb410[],data_020fb414[],data_020fb41c[];
s32 StringLength(s32);s32 func_020346d0(void *,void *,void *,s32);s32 BuildFriendProfile(s32,void *);s32 func_02033988(void *,void *,s32);s32 StringLengthWide(void *);
u8 buffer[0x94];
s32 v0=M2C_FIELD(&gNasConnection,s32 *,0x10),v1=M2C_FIELD(&gNasConnection,s32 *,0xc);
if(v0==0 && v1==0){
if(func_020346d0(p,data_020fb3f8,data_020fb3ec,StringLength((s32)data_020fb3ec)))return 8;
}else{
if(func_020346d0(p,data_020fb3f8,data_020fb400,StringLength((s32)data_020fb400)))return 8;
}
if(func_020346d0(p,data_020fb408,a,StringLength((s32)a)))return 8;
if(!BuildFriendProfile((s32)buffer,&data_0213d120))return 5;
if(!func_02033988(p,buffer,data_0213d13c))return 8;
if(M2C_FIELD(&gNasConnection,s32 *,4)==1){
if(func_020346d0(p,data_020fb414,data_020fb410,StringLength((s32)data_020fb410)))return 8;
}
{
void *bb=b;
if(StringLengthWide(bb)){
if(func_020346d0(p,data_020fb41c,bb,StringLengthWide(bb)*2))return 8;
}
}
return 0;
}
#pragma opt_common_subs off
/* Publish the NAS connection task's outcome `result` in the connection block,
 * under the mutex that guards it. */
void Nas_SetConnectionResult(s32 result);

/* Build a friend-profile record into `record` from the console's own WFC
 * profile (the caller keeps the returned status in r0). */
void BuildLocalFriendProfile(s32 record);

#pragma push
#pragma opt_strength_reduction off
/* Builds the ~0x94-byte Wi-Fi friend/profile record: friend code, DS MAC and
 * firmware ids, region, date and session code, then the connection-data block. */
s32 BuildFriendProfile(s32 arg0, void *arg1);
#pragma pop
s32 func_02033988(void *arg0, void *arg1, s32 arg2);

/* Initialises the HTTP client object `client`: zeroes it, copies the options
 * block, allocates the low-level receive/send buffers through the options'
 * allocator, parses the request URL and starts the request state machine.
 * Returns the request status (1 on an allocation or setup failure). */
s32 HttpClientInit(void *client, HttpClientOptions *options);

/* Append the headers that finish the request: "Connection: close" and, when the
 * send buffer already has a body behind its headers, "Content-Length" with that
 * body's byte count.  Returns 1 when a header could not be appended. */
s32 HttpAppendConnectionHeaders(void *client);

/* Initialises the HTTP client object `client` and starts the task that drives
 * the request: clears the task's abort flag, initialises its mutexes, mirrors
 * option word 5 into data_0213d134 and, unless a previous task is still
 * running, creates the task with priority `priority` and wakes it. */
void HttpClientStartTask(void *client, s32 priority);

/* Stop the HTTP client's worker task: once the request has been queued (state
 * HTTP_STATE_QUEUED), flag the task to abort under its mutex and, when the task
 * is running, wait for it to finish. */
void HttpClientAbort(void *client);

/* One wait step of the HTTP client task: while the connection uses TLS, add
 * console entropy to the RNG; then sleep 10 ms unless the task was asked to
 * abort.  Returns 1 to keep the task running, 0 when it must stop. */
s32 HttpClientTaskWait(void *client);

/* Initialises the client's low-level socket control block: clears it and points
   its receive and transmit buffers at the buffers HttpClientInit allocated from
   the options' allocator, then registers the block as the current raw
   connection. */
void HttpClientInitRawConnection(void *client);

/* Resolve the client's host name (parsed from its URL) to an IPv4 address. */
s32 HttpClientResolveHost(void *client);

/* Find where the HTTP response body starts (just past the blank line that ends
 * the header block) and, when the response has a Content-Length header, parse
 * its value, temporarily terminating the header line. */
s32 HttpParseContentLength(void *client);

