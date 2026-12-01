/* Split from main_02034164.c; original range 0x020348C8–0x02034C58. */
#include "common.h"
typedef struct Callbacks3506c { void *(*alloc)(void *,int); int b,c; } Callbacks3506c;
extern M2C_UNK gWfcNet, data_020fb7dc, data_020fb7f0;
extern M2C_UNK sHttpHeaderLineFormat, gHttpHeaderEnd, data_020fb680, data_020fb684;
extern M2C_UNK sHttpHeaderNameFreeTag, sHttpHeaderValueFreeTag;
typedef struct Pair02034164 {s32 first, second;} Pair02034164;
typedef struct Buffer02034164 { s32 start, current, end, size; } Buffer02034164;
typedef struct Unk02034164 {
u8 pad[0x1000];
s32 unk1000, unk1004, unk1008, unk100c;
s32 (*alloc)(M2C_UNK *, s32);
M2C_UNK (*free)(M2C_UNK *, s32, s32);
u8 pad1018[12];
char url[256];
s32 host, path;       /* parsed from url */
s32 unk112c, useTls;  /* useTls: 0 = http, 1 = https */
u16 port;             /* default 80 (http) or 443 (https) */
u8 pad1136[0x896];
s32 lowRecvBuf, lowSendBuf;   /* +0x19CC/+0x19D0: low-level receive/send buffers */
u8 pad19d4[0x24];
s32 buffer[4];                /* +0x19F8: request (send) buffer descriptor */
Buffer02034164 recvBuffer;    /* +0x1A08: raw response header text */
u8 pad1a18[0x20];
Pair02034164 headers[32];     /* +0x1A38: parsed response header name/value pairs */
} Unk02034164;

void HttpClientTask(Unk02034164 *client);

/* Releases everything HttpClientInit allocated for the client - the parsed
 * response header pairs, the response and request buffers and the low-level
 * receive/send buffers - then clears the whole context. */
void HttpClientCleanup(Unk02034164 *client);

/* Formats the request line and Host header into the request buffer: chooses the
 * POST or GET format (client->unk1008 is 0 for POST), reserves room for it plus
 * the host and path (with 0x400 bytes of header slack), and writes the formatted
 * text, advancing the buffer's write position.  Returns 1 when the buffer cannot
 * be reserved, else 0. */
s32 HttpBuildRequest(Unk02034164 *client);

/* Insert a "name: value\r\n" header line at the end of the request's header
 * block, just before its terminating blank line, growing the buffer when it
 * does not fit.  Returns 0, or 1 when the buffer cannot be grown. */
s32 HttpAppendHeader(Unk02034164 *client, char *name, char *value);

s32 func_020346d0(Unk02034164 *obj, char *name, s32 a, s32 b);

/* Append a raw string (e.g. "&wtype=") to the request buffer, growing the
 * buffer when the string does not fit.  Returns 0, or 1 when the buffer cannot
 * be grown or the string is not written in full. */
s32 HttpBufferAppendString(Unk02034164 *client, char *text);

/* TLS certificate-verify callback: clears the certificate-date check bit from the
 * verify result, so a certificate whose only problem is that the console's date is
 * outside its validity range is accepted. */
s32 TlsIgnoreCertificateDate(s32 result);

s32 HttpBufferReserve(void *arg0,void *arg1,s32 arg2);

/* Release the storage of the buffer descriptor `buffer` through the client's
 * allocator, then clear the descriptor. */
void HttpBufferFree(void *client,s32 *buffer) {
M2C_UNK MI_CpuFill8(void *,s32,s32); extern M2C_UNK sHttpFreeBufBufferName;
s32 data=*buffer;
M2C_UNK (*freeFn)(M2C_UNK *,s32,s32)=M2C_FIELD(client,M2C_UNK (**)(M2C_UNK *,s32,s32),0x1014);
if(data)freeFn(&sHttpFreeBufBufferName,data,0);
MI_CpuFill8(buffer,0,16);
}

s32 HttpBufferGrow(s32 client, void *arg, s32 extra) {
    /* Grow the HTTP request buffer by `extra` bytes: allocate a larger buffer
     * through the client's alloc callback, copy the old contents over, free the
     * old buffer, and adjust the descriptor's pointers.  Returns 1 on success,
     * 0 when the request is empty or the allocation fails. */
    extern M2C_UNK sHttpAllocNewptrName; extern M2C_UNK sHttpFreeBufBufferName;
    void MI_CpuCopy8(s32, s32, s32);
    s32 *buf = arg;
    void (*freeBuf)(void *, s32, s32) = M2C_FIELD(client, void (**)(void *, s32, s32), 0x1014);
    s32 (*allocBuf)(void *, s32) = M2C_FIELD(client, s32 (**)(void *, s32), 0x1010);
    s32 p;
    if (extra <= 0) return 0;
    p = allocBuf(&sHttpAllocNewptrName, buf[3] + extra);
    if (!p) return 0;
    MI_CpuCopy8(buf[0], p, buf[3]);
    freeBuf(&sHttpFreeBufBufferName, buf[0], 0);
    if (!p) return 0;
    buf[1] += p - buf[0];
    buf[3] += extra;
    buf[0] = p;
    buf[2] = p + buf[3];
    return 1;
}

#pragma opt_common_subs off
/* Parse "http[s]://host[:port][/path]" from urlText into the client: copy the
 * URL into client->url, then split out the host, the optional port (default 80
 * for http, 443 for https), the TLS flag and the path. Returns 1 on success. */
s32 HttpParseUrl(Unk02034164 *client,s32 urlText) {
void StringCopyPad(s32,s32,s32);char *StringFind(int,void *);s32 ParseInt(char *);
extern M2C_UNK sHttpSchemePrefix,sHttpsSchemePrefix,sPortSeparator,sPathSeparator;
char *portStr=0,*match,*path;u32 len;
if((u32)StringLength(urlText)>=256)return 0;
StringCopyPad((s32)client->url,urlText,256);
len=StringLength(urlText);
if(len!=StringLength((s32)client->url))return 0;
match=StringFind((s32)client->url,&sHttpSchemePrefix);
if(match){
client->host=(s32)(client->url+7);
client->useTls=0;client->port=80;
}else{
match=StringFind((s32)client->url,&sHttpsSchemePrefix);
if(!match)return 0;
client->host=(s32)(match+8);
client->useTls=1;client->port=443;
}
match=StringFind(client->host,&sPortSeparator);
if(match){*match=0;portStr=match+1;}
match=StringFind(client->host,&sPathSeparator);
if(!match)client->path=0;else{*match=0;client->path=(s32)(match+1);}
if(portStr)client->port=ParseInt(portStr);
return 1;
}
#pragma opt_common_subs reset
/* Appends one name/value string pair to the HTTP header table: allocates and
 * copies both strings into the next free slot, freeing whatever was allocated if
 * either fails. Returns 1 when the pair was stored, 0 when the table is full or
 * an allocation failed. */
s32 HttpHeaders_Add(Unk02034164 *net,Buffer02034164 *table,s32 name,s32 value) {
void StringCopy(void *,s32);
extern M2C_UNK data_020fb6e4,data_020fb704,data_020fb724,data_020fb740;
s32 (*alloc)(M2C_UNK *,s32)=net->alloc;
M2C_UNK (*free)(M2C_UNK *,s32,s32)=net->free;
if(table->end>table->current)return 0;
((Pair02034164 *)table->start)[table->end].first=alloc(&data_020fb6e4,StringLength(name)+1);
if(((Pair02034164 *)table->start)[table->end].first){
((Pair02034164 *)table->start)[table->end].second=alloc(&data_020fb704,StringLength(value)+1);
if(((Pair02034164 *)table->start)[table->end].second){
StringCopy((void *)((Pair02034164 *)table->start)[table->end].first,name);
StringCopy((void *)((Pair02034164 *)table->start)[table->end].second,value);
table->end++;return 1;}}
if(((Pair02034164 *)table->start)[table->end].first){free(&data_020fb724,((Pair02034164 *)table->start)[table->end].first,0);((Pair02034164 *)table->start)[table->end].first=0;}
if(((Pair02034164 *)table->start)[table->end].second){free(&data_020fb740,((Pair02034164 *)table->start)[table->end].second,0);((Pair02034164 *)table->start)[table->end].second=0;}
return 0;
}

s32 ParseHttpResponse(Unk02034164 *arg0,s32 arg1);

#pragma opt_propagation on
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Finds the value of the response header named by `name` in the client's parsed
 * header table (32 name/value pairs); returns 0 when the header is absent. */
s32 FindHttpHeader(void *a,s32 name);
#pragma optimize_ifs off
#pragma scheduling off
s32 ReadHttpHeader(void *a,s32 b,u8 *c,u32 d);
#pragma scheduling reset
#pragma optimize_ifs reset
/* Copy the value of the response header named `name` into `dest`, which holds at
 * most `size` bytes.  Returns 0 when the header is absent or its value does not
 * fit. */
s32 CopyHttpHeaderValue(void *client,s32 name,void *dest,s32 size);

/* Frees every name and value string held in an HTTP header pair table and
 * clears each pair. */
void HttpHeaders_Free(void *arg0, void *arg1, s32 arg2);

/* Initialise the WFC networking library: allocate the net-check context (0x11F4
 * bytes) and the HTTP client context (0x1C14 bytes) from the caller's allocator,
 * clear them, store the client handlers at context+0x1108, set the client's
 * socket timeout and create the mutex the client state is locked with. Returns
 * 4 if any of that fails or the library is already initialised, 0 on success. */
s32 Dwc_HttpStartup(Callbacks3506c *cb);

