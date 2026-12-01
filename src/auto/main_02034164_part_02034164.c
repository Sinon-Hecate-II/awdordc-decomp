/* Split from main_02034164.c; original range 0x02034164–0x02034534. */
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

void HttpClientTask(Unk02034164 *client) {
    void HttpClientInitRawConnection(Unk02034164 *);
    s32 HttpClientResolveHost(Unk02034164 *);
    void ResetCurrentConnection(void);
    M2C_UNK MI_CpuFill8(void *, s32, s32);
    void SetTlsKeyList(void *, s32);
    void SetSocketTlsActive(s32);
    void SetConnectionEndpoint(s32, s32, s32);
    s32 ConnectTransport(void);
    void CloseRawConnection(void);
    void ClearCurrentRawConnection(void);
    s32 SendNetPacket(s32, s32);
    void FlushPendingSendData(void);
    s32 HttpClientTaskWait(Unk02034164 *);
    u64 GetSystemTick(void);
    s32 GetSocketReceivedDataSize(void);
    void *PeekSocketReceivedData(s32 *);
    void MI_CpuCopy8(s32, s32, s32);
    void LockMutex(void *);
    void UnlockMutex(void *);
    s32 HttpParseContentLength(Unk02034164 *);
    void ConsumeConnectionReceivedData(u32);
    u64 _ll_udiv(u64, u64);
    void CloseTransport(void);
    void WaitForTlsCloseNotify(void);
    s32 TlsIgnoreCertificateDate(s32);
    extern u8 data_020fb528[];
    extern s32 gLocalIpAddress[];

    u8 *work;
    void *mutex;
    s32 *bodySize;
    u8 *tlsConfig;
    u8 *tls;
    s32 host;
    Buffer02034164 *recv;
    s32 copied;
    s32 timeout;
    s32 received;
    s32 request;
    s32 remaining, destination;
    void *packet;
    u64 progress, now;
    s32 parsed;

    timeout = M2C_FIELD(client, s32 *, 0x101c);
    tlsConfig = (u8 *)client + 0x1138;
    tls = (u8 *)client + 0x119c;
    recv = &client->recvBuffer;
    parsed = 0;

    if (timeout <= 0) timeout = 60000;
    HttpClientInitRawConnection(client);
    host = HttpClientResolveHost(client);
    if (host == 0) {
        M2C_FIELD(client, s32 *, 0x1020) = 2;
        return;
    }
    client->unk112c = host;
    ResetCurrentConnection();
    if (client->useTls == 1) {
        MI_CpuFill8(tls, 0, 0x830);
        M2C_FIELD(tls, s32 (**)(s32), 0x810) = TlsIgnoreCertificateDate;
        M2C_FIELD(tls, s32 *, 0x800) = M2C_FIELD(client, s32 *, 0x1124);
        M2C_FIELD(tlsConfig, void **, 0xc) = tls;
        SetTlsKeyList(data_020fb528, 0xc);
        SetSocketTlsActive(1);
    }
    SetConnectionEndpoint(0, client->port, host);
    if (ConnectTransport() != 0) {
        M2C_FIELD(client, s32 *, 0x1020) = 3;
        CloseRawConnection();
        ClearCurrentRawConnection();
        return;
    }
    request = client->buffer[0];
    received = SendNetPacket(request, StringLength(request));
    if (received <= 0) {
        M2C_FIELD(client, s32 *, 0x1020) = 5;
        goto cleanup;
    }
    FlushPendingSendData();
    if (HttpClientTaskWait(client) == 0) {
        M2C_FIELD(client, s32 *, 0x1020) = 7;
        goto cleanup;
    }
    recv->current = recv->start;
    recv->end = recv->start + recv->size;
    progress = GetSystemTick();
    bodySize = (s32 *)((u8 *)client + 0x1a34);
    mutex = (u8 *)client + 0x1a18;

    work = (u8 *)client + 0x1000;
    do {
        if (!gLocalIpAddress[0]) {
            M2C_FIELD(client, s32 *, 0x1020) = 5;
            goto cleanup;
        }
        received = GetSocketReceivedDataSize();
        if (received < 0) break;
        if (received > 0) {
            progress = GetSystemTick();
            packet = PeekSocketReceivedData(&received);
            if (!packet) break;
            destination = recv->current;
            remaining = recv->end - 1 - destination;
            copied = received;
            if (copied >= remaining) copied = remaining;
            MI_CpuCopy8((s32)packet, destination, copied);
            recv->current += copied;
            *(char *)recv->current = 0;
            if (parsed == 1) {
                LockMutex(mutex);
                *bodySize += copied;
                UnlockMutex(mutex);
            } else {
                parsed = HttpParseContentLength(client);
            }
            if ((u32)received > (u32)copied) {
                ConsumeConnectionReceivedData(received);
                break;
            }
            ConsumeConnectionReceivedData(copied);
        }
        if (M2C_FIELD(work, s32 *, 0xa30) >= 0 &&
            M2C_FIELD(work, s32 *, 0xa34) >= M2C_FIELD(work, s32 *, 0xa30)) break;
        now = GetSystemTick();
        if (_ll_udiv((now - progress) << 6, 0x82eaULL) > (u64)timeout) {
            M2C_FIELD(client, s32 *, 0x1020) = 6;
            goto cleanup;
        }
        if (HttpClientTaskWait(client) == 0) {
            M2C_FIELD(client, s32 *, 0x1020) = 7;
            goto cleanup;
        }
    } while (1);

    CloseTransport();
    WaitForTlsCloseNotify();
    CloseRawConnection();
    ClearCurrentRawConnection();
    M2C_FIELD(client, s32 *, 0x1020) = 8;
    return;

cleanup:
    CloseTransport();
    WaitForTlsCloseNotify();
    CloseRawConnection();
    ClearCurrentRawConnection();
}

/* Releases everything HttpClientInit allocated for the client - the parsed
 * response header pairs, the response and request buffers and the low-level
 * receive/send buffers - then clears the whole context. */
void HttpClientCleanup(Unk02034164 *client) {
M2C_UNK MI_CpuFill8(void *,s32,s32);
void HttpBufferFree(void *,s32 *);
void HttpHeaders_Free(void *,void *,s32);
extern u8 gHttpLowRecvBufName[], gHttpLowSendBufName[];
M2C_UNK (*free)(M2C_UNK *,s32,s32)=client->free;
s32 buf;
if(!client)return;
HttpHeaders_Free(client,client->headers,32);
HttpBufferFree(client,(s32*)&client->recvBuffer);
HttpBufferFree(client,client->buffer);
buf=client->lowRecvBuf;
if(buf){free(gHttpLowRecvBufName,buf,0);client->lowRecvBuf=0;}
buf=client->lowSendBuf;
if(buf){free(gHttpLowSendBufName,buf,0);client->lowSendBuf=0;}
MI_CpuFill8(client,0,0x1c14);
}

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

