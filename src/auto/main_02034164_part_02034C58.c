/* Split from main_02034164.c; original range 0x02034C58–0x02034EF8. */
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
void HttpBufferFree(void *client,s32 *buffer);

s32 HttpBufferGrow(s32 client, void *arg, s32 extra);

#pragma opt_common_subs off
/* Parse "http[s]://host[:port][/path]" from urlText into the client: copy the
 * URL into client->url, then split out the host, the optional port (default 80
 * for http, 443 for https), the TLS flag and the path. Returns 1 on success. */
s32 HttpParseUrl(Unk02034164 *client,s32 urlText);
#pragma opt_common_subs reset
/* Appends one name/value string pair to the HTTP header table: allocates and
 * copies both strings into the next free slot, freeing whatever was allocated if
 * either fails. Returns 1 when the pair was stored, 0 when the table is full or
 * an allocation failed. */
s32 HttpHeaders_Add(Unk02034164 *net,Buffer02034164 *table,s32 name,s32 value);

s32 ParseHttpResponse(Unk02034164 *arg0,s32 arg1) {
char *StringFind(s32,void*); s32 StringCompareN(s32,void*,s32); s32 StringLength(s32); M2C_UNK MI_CpuFill8(void*,s32,s32);
extern M2C_UNK data_020fb75c,data_020fb760,data_020fb76c,gHttpHeaderLineEnd,data_020fb770,data_020fb774,data_020fb778;
s32 buf[3]; char *base,*end,*p,*colon,*value,*term; s8 save,save2; s32 result; s32 input;
buf[0]=(s32)((u8*)arg0+0x1a38);buf[1]=32;buf[2]=0;
MI_CpuFill8((void*)buf[0],0,256);
input=M2C_FIELD(arg0,s32*,0x1a08);
base=StringFind(input,&gHttpHeaderEnd);
if(!base)return 0;
end=base+4+StringLength((s32)(base+4));
colon=StringFind(input,&data_020fb75c);
if(!colon)return 0;
save=colon[4];colon[4]='\0';
result=HttpHeaders_Add(arg0,(Buffer02034164*)buf,(s32)&data_020fb760,(s32)(colon+1));
colon[4]=save;
if(result!=1)return 0;
if(arg1==1 || StringCompareN((s32)(colon+1),&data_020fb76c,3)!=0)return 1;
p=StringFind((s32)(colon+5),&gHttpHeaderLineEnd);
if(!p)return 0;
p+=2;
while(!(p[0]==13 || p[1]==10)){
colon=StringFind((s32)p,&data_020fb770);if(!colon)break;
save=*colon;*colon=0;value=colon+2;
term=StringFind((s32)value,&gHttpHeaderLineEnd);
if(!term){*colon=save;break;}
save2=*term;*term=0;
if(HttpHeaders_Add(arg0,(Buffer02034164*)buf,(s32)p,(s32)value)!=1){*colon=save;*term=save2;return 0;}
result=StringLength((s32)value);
*colon=save;*term=save2;p=value+result+2;
}
p=base+4;
while(p<end){
colon=StringFind((s32)p,&data_020fb774);if(!colon)break;
save=*colon;*colon=0;value=colon+1;
term=StringFind((s32)value,&data_020fb778);
if(!term)term=StringFind((s32)value,&gHttpHeaderLineEnd);
if(term){save2=*term;*term=0;}
if(HttpHeaders_Add(arg0,(Buffer02034164*)buf,(s32)p,(s32)value)!=1){*colon=save;if(term)*term=save2;return 0;}
result=StringLength((s32)value);*colon=save;p=value+result+1;if(term)*term=save2;
}
return 1;
}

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

