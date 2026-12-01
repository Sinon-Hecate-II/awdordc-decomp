/* 11 functions from 0x0204C7FC to 0x0204D5C0 (main), found by ds-decomp. */
#include "common.h"
#include "ghttp.h"
static inline void clear_socket_address(void *p) { s32 *v = p; v[0] = 0; v[1] = 0; }
static inline s32 char_outside(s32 c) { s32 bad=1; if(c>=0) { if(c<128)bad=0; } return bad; }
static inline s32 char_space(s32 c) { extern u16 gCharClassTable[]; return char_outside(c) ? 0 : (gCharClassTable[c] & 256); }

/* Open the request's socket, make it non-blocking, connect to the resolved
   server address and poll until the connection completes (or fails). */
void ghiDoConnect(GHIConnection *connection) {
    s32 ghiSetNonBlocking(s32, s32);
    M2C_UNK ghiSetRecvBufferSize(s32, s32);
    s32 ghiSocket(s32, s32, s32);
    s32 ghiConnect(s32, void *, s32);
    s32 ghiGetLastSocketError(s32);
    s32 PollOneFd(s32, s32 *, s32, s32);
    M2C_UNK ghiCallProgressCallback(void *, s32, s32);
    extern s32 gGhiRecvChunkSize;
    extern s32 gHttpServerOverride;
    extern u16 gHttpPortOverride;
    GhiSocketAddress addr;
    s32 ready;
    s32 error;
    s32 temp_r0;
    s32 connected;
    u16 t2, t3;

    if (connection->socket == -1) {
        temp_r0 = ghiSocket(2, 1, 0);
        connection->socket = temp_r0;
        if (temp_r0 == -1) {
            connection->completed = 1;
            connection->result = 5;
            connection->lastSocketError = ghiGetLastSocketError(connection->socket);
            return;
        }
        if (ghiSetNonBlocking(temp_r0, 0) == 0) {
            connection->completed = 1;
            connection->result = 5;
            connection->lastSocketError = ghiGetLastSocketError(connection->socket);
            return;
        }
        if (connection->throttle != 0) {
            ghiSetRecvBufferSize(connection->socket, gGhiRecvChunkSize);
        }
        clear_socket_address(&addr);
        addr.family = 2;
        if (connection->serverOverride != 0) {
            t2 = connection->portOverride;
            addr.port = (u8)((s32)t2 >> 8) | ((t2 << 8) & 0xFF00);
        } else if (gHttpServerOverride != 0) {
            addr.port = (u8)((s32)gHttpPortOverride >> 8) | ((gHttpPortOverride << 8) & 0xFF00);
        } else {
            t3 = connection->port;
            addr.port = (u8)((s32)t3 >> 8) | ((t3 << 8) & 0xFF00);
        }
        addr.addr = connection->addr;
        if (ghiConnect(connection->socket, &addr, 8) == -1) {
            temp_r0 = ghiGetLastSocketError(connection->socket);
            if (temp_r0 != -6 && temp_r0 != -26 && temp_r0 != -76) {
                connection->completed = 1;
                connection->result = 6;
                connection->lastSocketError = temp_r0;
                return;
            }
        }
    }
    connected = (PollOneFd(connection->socket, (s32 *)0, &ready, &error) > 0) ? 1 : 0;
    if (connected == -1 || error != 0) {
        connection->completed = 1;
        connection->result = 6;
        if (connected != 0) {
            return;
        }
        connection->lastSocketError = ghiGetLastSocketError(connection->socket);
        return;
    }
    if (ready == 0) {
        return;
    }
    connection->state = 2;
    ghiCallProgressCallback(connection, 0, 0);
}

/* Runs the connected step (state 2) of a ghttp request: rejects an https URL when
   no encryptor is configured with result 17, starts the installed encryptor,
   flushes whatever is still buffered, then reads the reply into a 1 KiB buffer. */
void ghiProcessConnected(GHIConnection *connection){
s32 StringCompareN(void *,void *,s32);M2C_UNK ghiCallProgressCallback(void *,s32,s32);s32 SendBufferedData(void *);void ghiResetBuffer(void *);M2C_UNK ghiReceiveData(void *,void *,s32 *);
M2C_UNK AssertFailed(M2C_UNK *,M2C_UNK *,M2C_UNK *,s32);
extern M2C_UNK sUrlSchemeHttps,gGhttpAssertZero,gGhttpProcessFileName,gGhiDoSecuringSessionName;
u8 buf[1024];s32 size;
if(!M2C_FIELD(connection,s32 *,0x168)){
if(!StringCompareN(connection->url,&sUrlSchemeHttps,8)){
connection->completed=1;connection->result=17;return;
}
connection->state=3;ghiCallProgressCallback(connection,0,0);return;
}
if(connection->encryptorFlag){connection->state=3;ghiCallProgressCallback(connection,0,0);return;}
if(!connection->encryptor&& connection->encryptorProcess(connection,(u8 *)connection+0x164)==3){
AssertFailed(&gGhttpAssertZero,&gGhttpProcessFileName,&gGhiDoSecuringSessionName,0x146);return;
}
if(connection->buffer.pos>=connection->buffer.len)goto done;
if(!SendBufferedData(connection))return;
if(connection->buffer.pos<connection->buffer.len)return;
ghiResetBuffer((u8 *)connection+0x50);
done:size=1024;ghiReceiveData(connection,buf,&size);
}

#pragma push
#pragma opt_common_subs off
/* Build the HTTP request line and headers (Host, User-Agent, Connection, Content-Length/
   Content-Type for POST) into the request's send buffer, then flush it to the socket and
   advance the request to its "sent" state. */
void ghiSendRequest(void *request) {
  s32 ghiAppendDataToBuffer(void *, void *, s32);
  s32 AppendHttpHeader(M2C_UNK, M2C_UNK *, M2C_UNK *);
  M2C_UNK ghiAppendCharToBuffer(s32, s32);
  void ghiAppendInt(s32, s32);
  s32 SendBufferedData(void *);
  void ghiResetBuffer(void *);
  M2C_UNK *GetContentType(void *);
  M2C_UNK ghiCallProgressCallback(void *, s32, s32);
  u8 *StringFind(s32, M2C_UNK *);
  M2C_UNK StringFormat(void *, void *, s32);
  extern M2C_UNK sHttpMethodPost, sHttpMethodHead, sHttpMethodGet, sHttpVersion;
  extern M2C_UNK sHeaderHost, sHeaderHostColon, sHeaderUserAgent, sHttpCrlf;
  extern M2C_UNK sGameSpyUserAgent, sHeaderConnection, sConnectionKeepAlive, sConnectionClose;
  extern M2C_UNK sFormatInt, sHeaderContentLength, sHeaderContentType;
  extern s32 gHttpServerOverride;
  u8 *sendBuf;
  u8 lenText[16];
  if (M2C_FIELD(request, s32 *, 0x5c) == 0) {
    sendBuf = (u8 *)request + 0x50;
    ghiAppendDataToBuffer(sendBuf,
      M2C_FIELD(request, s32 *, 0x13c) ? (void *)&sHttpMethodPost :
        (M2C_FIELD(request, s32 *, 0xc) == 3 ? (void *)&sHttpMethodHead : (void *)&sHttpMethodGet), 0);
    if (M2C_FIELD(request, s32 *, 0x15c) || gHttpServerOverride)
      ghiAppendDataToBuffer(sendBuf, (void *)M2C_FIELD(request, s32 *, 0x14), 0);
    else
      ghiAppendDataToBuffer(sendBuf, (void *)M2C_FIELD(request, s32 *, 0x24), 0);
    ghiAppendDataToBuffer(sendBuf, &sHttpVersion, 0);
    if (M2C_FIELD(request, u16 *, 0x20) == 0x50)
      AppendHttpHeader((M2C_UNK)sendBuf, &sHeaderHost, (M2C_UNK *)M2C_FIELD(request, s32 *, 0x18));
    else {
      ghiAppendDataToBuffer(sendBuf, &sHeaderHostColon, 0);
      ghiAppendDataToBuffer(sendBuf, (void *)M2C_FIELD(request, s32 *, 0x18), 0);
    ghiAppendCharToBuffer((s32)sendBuf, 0x3a);
    ghiAppendInt((s32)sendBuf, M2C_FIELD(request, u16 *, 0x20));
    ghiAppendDataToBuffer(sendBuf, &sHttpCrlf, 2);
    }
    if (!M2C_FIELD(request, s32 *, 0x28) ||
        !StringFind(M2C_FIELD(request, s32 *, 0x28), &sHeaderUserAgent))
      AppendHttpHeader((M2C_UNK)sendBuf, &sHeaderUserAgent, &sGameSpyUserAgent);
    if (M2C_FIELD(request, s32 *, 0x34))
      AppendHttpHeader((M2C_UNK)sendBuf, &sHeaderConnection, &sConnectionKeepAlive);
    else
      AppendHttpHeader((M2C_UNK)sendBuf, &sHeaderConnection, &sConnectionClose);
    if (M2C_FIELD(request, s32 *, 0x13c)) {
      StringFormat(lenText, &sFormatInt, M2C_FIELD(request, s32 *, 0x14c));
      AppendHttpHeader((M2C_UNK)sendBuf, &sHeaderContentLength, (M2C_UNK *)lenText);
    AppendHttpHeader((M2C_UNK)sendBuf, &sHeaderContentType, (M2C_UNK *)GetContentType(request));
    }
    if (M2C_FIELD(request, s32 *, 0x28))
      ghiAppendDataToBuffer(sendBuf, (void *)M2C_FIELD(request, s32 *, 0x28), 0);
    ghiAppendDataToBuffer(sendBuf, &sHttpCrlf, 2);
    if (sendBuf != (u8 *)request + 0x50)
      ghiAppendDataToBuffer((u8 *)request + 0x50, (void *)M2C_FIELD(sendBuf, s32 *, 4), M2C_FIELD(sendBuf, s32 *, 0xc));
  }
  if (SendBufferedData(request) == 0) return;
  if (M2C_FIELD(request, s32 *, 0x60) < M2C_FIELD(request, s32 *, 0x5c)) return;
  ghiResetBuffer((u8 *)request + 0x50);
  if(M2C_FIELD(request, s32 *, 0x13c)) M2C_FIELD(request, s32 *, 0x10)=4; else M2C_FIELD(request, s32 *, 0x10)=5;
  ghiCallProgressCallback(request, 0, 0);
}
#pragma pop
/* GHI_STATE_POSTING step: push the connection's POST body through its item list.
 * A failed upload must already have failed the request, a write that moved the
 * offset reports progress, and a finished upload moves on to waiting for the
 * response. */
void ghiDoPosting(void *arg0) {
    s32 ghiPostDoPosting(void *);
    void ghiPostCleanup(void *);
    void ghiCallPostCallback(void *);
    M2C_UNK AssertFailed(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32);
    extern M2C_UNK gGhttpProcessFileName;
    extern M2C_UNK gGhttpAssertPostCompleted;
    extern M2C_UNK gGhiDoPostingName;
    GHIConnection *connection = arg0;
    s32 result;
    s32 postOffset;

    postOffset = connection->postOffset;
    result = ghiPostDoPosting(connection);
    if (result == 0) {
        if (!(connection->completed && connection->result)) {
            AssertFailed(&gGhttpAssertPostCompleted, &gGhttpProcessFileName, &gGhiDoPostingName, 0x200);
        }
        ghiPostCleanup(connection);
        return;
    }
    if (postOffset != connection->postOffset) {
        ghiCallPostCallback(connection);
    }
    if (result != 1) {
        return;
    }
    ghiPostCleanup(connection);
    connection->state = GHI_STATE_WAITING;
    ghiCallProgressCallback(connection, 0, 0);
}

/* GHI_STATE_WAITING step: wait until the socket has data from the server (or
 * the poll fails), then move the request on to reading its status line. */
void ghiDoWaiting(GHIConnection *connection) {
    s32 PollOneFd(s32, s32 *, M2C_UNK, M2C_UNK);
    s32 ghiGetLastSocketError(s32);
    M2C_UNK ghiCallProgressCallback(void *, M2C_UNK, M2C_UNK);
    s32 readable;

    if (PollOneFd(connection->socket, &readable, 0, 0) == -1) {
        connection->completed = 1;
        connection->result = GHTTP_RESULT_SOCKET_FAILED;
        connection->lastSocketError = ghiGetLastSocketError(connection->socket);
        return;
    }
    if (readable == 0) {
        return;
    }
    connection->state = GHI_STATE_RECEIVING_STATUS;
    ghiCallProgressCallback(connection, 0, 0);
}

/* Parse the "HTTP/x.y NNN" status line at the start of the request's read
 * buffer: scan the version and status code, note where the reason phrase
 * begins, and store them on the connection; a line that will not parse fails
 * the request. */
s32 ghiParseStatus(void *a){
GHIConnection *connection=a;
extern M2C_UNK gGhttpAssertConnection,gGhttpProcessFileName,gGhiParseStatusName,gGhttpAssertRecvBufferLen,sStatusLineFormat;
extern u16 gCharClassTable[];
M2C_UNK AssertFailed(M2C_UNK *,M2C_UNK *,M2C_UNK *,s32);
s32 StringScanf(void *,M2C_UNK *,...);
s32 majorVersion,minorVersion,statusCode,pos,scanned,ch;
if(!connection)AssertFailed(&gGhttpAssertConnection,&gGhttpProcessFileName,&gGhiParseStatusName,590);
if(connection->readBuffer.len<=0)AssertFailed(&gGhttpAssertRecvBufferLen,&gGhttpProcessFileName,&gGhiParseStatusName,591);
scanned=StringScanf(connection->readBuffer.data,&sStatusLineFormat,&majorVersion,&minorVersion,&statusCode,&pos);
while((ch=((s8 *)connection->readBuffer.data)[pos])!=0 && char_space(ch))pos++;
if(scanned!=3 || majorVersion<1 || statusCode<100 || statusCode>=600){
connection->completed=1;connection->result=7;return 0;
}
connection->httpMajor=majorVersion;connection->httpMinor=minorVersion;connection->statusCode=statusCode;connection->statusLinePos=pos;return 1;
}

/* Read and parse the HTTP response status line: receive the available bytes,
 * find the end of the line, and hand the parsed status to the header step. */
void ghiReceiveStatusLine(GHIConnection *connection){
 s32 ghiReceiveData(void *,void *,s32 *);s32 ghiAppendDataToBuffer(void *,void *,s32);
 s32 ghiParseStatus(void *);s32 ghiGetLastSocketError(s32);u8 *StringFind(s32,M2C_UNK *);
 extern M2C_UNK sHttpCrlf;
 u8 buf[1024];s32 len=1024; s32 recvResult,offset;u8 *crlf;
 recvResult=ghiReceiveData(connection,buf,&len);
 if(recvResult==GHI_RECV_ERROR)return;
 if(recvResult==GHI_RECV_NO_DATA && connection->readBuffer.pos==connection->readBuffer.len)return;
 if(recvResult==GHI_RECV_DATA && !ghiAppendDataToBuffer(&connection->readBuffer,buf,len))return;
 crlf=StringFind((s32)connection->readBuffer.data,&sHttpCrlf);
 if(crlf){
 *crlf=0;offset=crlf-connection->readBuffer.data;
 connection->statusLineLength=offset+1;
 if(!ghiParseStatus(connection))return;
 connection->readBuffer.pos=offset+2;
 connection->state=GHI_STATE_RECEIVING_HEADERS;
 ghiCallProgressCallback(connection,0,0);return;
 }
 if(recvResult!=GHI_RECV_CLOSED)return;
 connection->completed=1;
 connection->result=7;
 connection->lastSocketError=ghiGetLastSocketError(connection->socket);
}

/* Hand one piece of a response body to the request's callback according to the
 * connection's transfer mode: buffered mode appends the piece to the body buffer
 * and passes on everything collected so far, stream mode passes the piece
 * straight through, and file mode (unsupported in this port) fails the request
 * if there is any body to save.  Returns 0 once the request has failed. */
s32 ghiDeliverFileData(void *p,s32 data,s32 length) {
 s32 ghiAppendDataToBuffer();
 M2C_UNK ghiCallProgressCallback(void *,s32,s32);
 GHIConnection *connection=(GHIConnection *)p;
 s32 deliveredData=0,deliveredLen=0;
 s32 received=connection->bytesReceived+length;
 connection->bytesReceived=received;
 if(received==connection->contentLength||connection->skipTransfer) connection->completed=1;
 if(connection->transferMode==GHI_TRANSFER_BUFFERED) {
  if(!ghiAppendDataToBuffer(&connection->bodyBuffer)) return 0;
  deliveredData=(s32)connection->bodyBuffer.data; deliveredLen=connection->bodyBuffer.len;
 } else if(connection->transferMode==GHI_TRANSFER_FILE) {
  if(length) { connection->completed=1; connection->result=GHTTP_RESULT_FILE_WRITE_FAILED; return 0; }
  deliveredData=data;deliveredLen=length;
 } else if(connection->transferMode==GHI_TRANSFER_STREAM) {deliveredData=data;deliveredLen=length;}
 ghiCallProgressCallback(connection,deliveredData,deliveredLen); return 1;
}

/* Parse the hexadecimal chunk size held in the connection's chunk-size line and
   return it, or -1 when the line will not parse. */
s32 ghiParseChunkSize(void *p) {
    M2C_UNK AssertFailed(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32);
    s32 StringScanf(void *, M2C_UNK *, ...);
    extern M2C_UNK gGhiParseChunkSizeName;
    extern M2C_UNK gGhttpProcessFileName;
    extern M2C_UNK gGhttpAssertLen;
    extern M2C_UNK gGhttpFormatHex;
    GHIConnection *connection = p;
    s32 size;

    if (connection->chunkHeaderLen == 0) {
        AssertFailed(&gGhttpAssertLen, &gGhttpProcessFileName, &gGhiParseChunkSizeName, 0x321);
    }
    if (StringScanf(connection->chunkHeader, &gGhttpFormatHex, &size) != 1) {
        return -1;
    }
    return size;
}

/* Append n bytes of a chunk-size line to the request's chunk-header text, keeping
 * at most GHI_CHUNK_HEADER_MAX bytes and a trailing NUL byte. */
void ghiAppendToChunkHeaderBuffer(void *p, void *src, s32 n) {
    extern M2C_UNK gGhttpAssertConnection, gGhttpProcessFileName, gGhiAppendToChunkHeaderBufferName,
        gGhttpAssertData, gGhttpAssertLenNonNegative;
    GHIConnection *connection = (GHIConnection *)p;
    s32 left;

    if (!connection) AssertFailed(&gGhttpAssertConnection, &gGhttpProcessFileName, &gGhiAppendToChunkHeaderBufferName, 0x333);
    if (!src) AssertFailed(&gGhttpAssertData, &gGhttpProcessFileName, &gGhiAppendToChunkHeaderBufferName, 0x334);
    if (n < 0) AssertFailed(&gGhttpAssertLenNonNegative, &gGhttpProcessFileName, &gGhiAppendToChunkHeaderBufferName, 0x335);
    if (!n) return;
    if (connection->chunkHeaderLen >= GHI_CHUNK_HEADER_MAX) return;
    left = GHI_CHUNK_HEADER_MAX - connection->chunkHeaderLen;
    if (left >= n) left = n;
    MemCopy(connection->chunkHeader + connection->chunkHeaderLen, src, left);
    connection->chunkHeaderLen += left;
    connection->chunkHeader[connection->chunkHeaderLen] = 0;
}

/* Decode the body of a chunked HTTP response: accumulate each chunk-size line,
   deliver that many body bytes through the request's data callback, skip the
   line after each chunk, and complete the request on the zero-size chunk.  A
   request without chunked encoding passes its bytes straight through. */
s32 ghiProcessIncomingFileData(void *p, void *src, s32 n) {
    s8 *StringFindChar(s8 *, s32);
    void ghiAppendToChunkHeaderBuffer(void *, void *, s32);
    s32 ghiParseChunkSize(void *);
    s32 ghiDeliverFileData(void *, s32, s32);
    M2C_UNK AssertFailed(M2C_UNK *, M2C_UNK *, M2C_UNK *, s32);
    extern M2C_UNK gGhttpAssertConnection, gGhttpProcessFileName, gGhiProcessIncomingFileDataName,
        gGhttpAssertData, gGhttpAssertLenPositive, gGhttpAssertZero;

    u8 *q;
    s32 left;
    s32 state;

    if (!p) AssertFailed(&gGhttpAssertConnection, &gGhttpProcessFileName, &gGhiProcessIncomingFileDataName, 0x35d);
    if (!src) AssertFailed(&gGhttpAssertData, &gGhttpProcessFileName, &gGhiProcessIncomingFileDataName, 0x35e);
    if (n <= 0) AssertFailed(&gGhttpAssertLenPositive, &gGhttpProcessFileName, &gGhiProcessIncomingFileDataName, 0x35f);
    if (!((GHIConnection *)p)->chunked) goto tail;

    q = (u8 *)src;
    left = n;

    while (left > 0) {
        state = ((GHIConnection *)p)->chunkState;
        if (state == GHI_CHUNK_SIZE) {
            s8 *found = StringFindChar((s8 *)q, 10);
            if (found) {
                ghiAppendToChunkHeaderBuffer(p, q, (s32)(found - (s8 *)q));
                left -= (s32)((u8 *)(found + 1) - q);
                q = (u8 *)(found + 1);
                {
                    s32 val = ghiParseChunkSize(p);
                    ((GHIConnection *)p)->chunkBytesLeft = val;
                    if (val == -1) {
                        ((GHIConnection *)p)->completed = 1;
                        ((GHIConnection *)p)->result = 7;
                        return 0;
                    }
                    if (val == 0) ((GHIConnection *)p)->chunkState = GHI_CHUNK_DONE;
                    else ((GHIConnection *)p)->chunkState = GHI_CHUNK_DATA;
                }
            } else {
                ghiAppendToChunkHeaderBuffer(p, q, left);
                return 1;
            }
        } else if (state == GHI_CHUNK_DATA) {
            s32 t = ((GHIConnection *)p)->chunkBytesLeft;
            if (t >= left) t = left;
            if (!ghiDeliverFileData(p, (s32)q, t)) return 0;
            q += t;
            ((GHIConnection *)p)->chunkBytesLeft = ((GHIConnection *)p)->chunkBytesLeft - t;
            left -= t;
            if (((GHIConnection *)p)->chunkBytesLeft == 0) ((GHIConnection *)p)->chunkState = GHI_CHUNK_TRAILER;
        } else if (state == GHI_CHUNK_TRAILER) {
            s8 *found = StringFindChar((s8 *)q, 10);
            if (!found) return 1;
            ((GHIConnection *)p)->chunkHeader[0] = 0;
            ((GHIConnection *)p)->chunkHeaderLen = 0;
            {
                s32 seg = (s32)((u8 *)(found + 1) - q);
                ((GHIConnection *)p)->chunkBytesLeft = 0;
                q = (u8 *)(found + 1);
                ((GHIConnection *)p)->chunkState = GHI_CHUNK_SIZE;
                left -= seg;
            }
        } else if (state == GHI_CHUNK_DONE) {
            ((GHIConnection *)p)->completed = 1;
            return 1;
        } else {
            AssertFailed(&gGhttpAssertZero, &gGhttpProcessFileName, &gGhiProcessIncomingFileDataName, 0x3e3);
            return 0;
        }
    }
    return 1;

tail:
    return ghiDeliverFileData(p, (s32)src, n);
}

