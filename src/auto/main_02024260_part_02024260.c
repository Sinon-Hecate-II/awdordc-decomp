/* Split from main_02024260.c; original range 0x02024260–0x02024A6C. */
#include "common.h"
#include "tcp_socket.h"
#include "net_socket.h"

extern void *(*gAlloc)(s32);
extern void (*gFree[])(void *);

/* Builds the server's TLS handshake flight - ServerHello (random time + 32-byte
 * random, session id, cipher suite), then Certificate and ServerHelloDone for a
 * fresh session - and sends it as one handshake record, updating the transcript
 * hashes on the way. */
s32 TlsSendServerHello(void *arg0) {
    u32 GetUnixTime(void);
    void GenerateRandomBytes(void *, s32);
    M2C_UNK MI_CpuCopy8(s32, void *, u32);
    void TlsUpdateHandshakeHash(void *, void *, s32);
    M2C_UNK TcpSendData(s8 *, s32, s32, s32, void *);
    extern void *(*gAlloc)(s32);
    extern void (*gFree[])(void *);
    extern s32 gTlsRandomState[2];

    register void *conn, *record;
    register u8 *p;
    register void *cert;
    register s32 certLen;
    register void *owner;
    u32 unixTime;
    s32 cipherSuite;
    u32 id;
    s32 v, n;
    s32 totalLen, bodyLen;

    owner = arg0;
    conn = M2C_FIELD(owner, void **, 0xC);
    cert = M2C_FIELD(conn, void **, 0x820);
    certLen = cert ? M2C_FIELD(cert, s32 *, 0x0) : 0;

    unixTime = GetUnixTime();
    M2C_FIELD(conn, u8 *, 0x54) = (u8)(unixTime >> 24);
    M2C_FIELD(conn, u8 *, 0x55) = (u8)(unixTime >> 16);
    M2C_FIELD(conn, u8 *, 0x56) = (u8)(unixTime >> 8);
    M2C_FIELD(conn, u8 *, 0x57) = (u8)unixTime;

    GenerateRandomBytes((u8 *)conn + 0x58, 0x1C);

    record = gAlloc(certLen + 0x9D);
    if (record == 0) {
        M2C_FIELD(conn, u8 *, 0x455) = 9;
        return 1;
    }

    M2C_FIELD(record, u8 *, 5) = 2;
    M2C_FIELD(record, u8 *, 6) = 0;
    M2C_FIELD(record, u8 *, 7) = 0;
    M2C_FIELD(record, u8 *, 8) = 0x46;
    M2C_FIELD(record, u8 *, 9) = 3;
    M2C_FIELD(record, u8 *, 0xA) = 0;
    MI_CpuCopy8((s32)((u8 *)conn + 0x54), (void *)((u8 *)record + 0xB), 0x20);
    M2C_FIELD(record, u8 *, 0x2B) = 0x20;

    if (M2C_FIELD(conn, u8 *, 0x30) != 0) {
        MI_CpuCopy8((s32)((u8 *)conn + 0x74), (void *)((u8 *)record + 0x2C), 0x20);
        M2C_FIELD(conn, u8 *, 0x31) = 1;
        p = (u8 *)record + 0x4C;
    } else {
        GenerateRandomBytes((u8 *)record + 0x2C, 0x1C);
        p = (u8 *)record + 0x4C;
        id = gTlsRandomState[1];
        M2C_FIELD(record, u8 *, 0x48) = (u8)(id >> 24);
        M2C_FIELD(record, u8 *, 0x49) = (u8)(id >> 16);
        M2C_FIELD(record, u8 *, 0x4A) = (u8)(id >> 8);
        M2C_FIELD(record, u8 *, 0x4B) = (u8)id;
        MI_CpuCopy8((s32)(p - 0x20), (void *)((u8 *)conn + 0x74), 0x20);
        v = gTlsRandomState[1];
        M2C_FIELD(conn, u8 *, 0x31) = 0;
        gTlsRandomState[1] = v + 1;
    }

    cipherSuite = M2C_FIELD(conn, u16 *, 0x32);
    M2C_FIELD(p, u8 *, 0) = (u8)(cipherSuite >> 8);
    cipherSuite = M2C_FIELD(conn, u16 *, 0x32);
    M2C_FIELD(p, u8 *, 1) = (u8)cipherSuite;
    M2C_FIELD(p, u8 *, 2) = 0;

    p += 3;
    if (M2C_FIELD(conn, u8 *, 0x31) == 0) {
        if (certLen != 0) {
            v = certLen + 6;
            M2C_FIELD(p, u8 *, 0) = 0x0B;
            n = certLen + 3;
            M2C_FIELD(p, u8 *, 1) = (u8)(v >> 16);
            M2C_FIELD(p, u8 *, 2) = (u8)(v >> 8);
            M2C_FIELD(p, u8 *, 3) = (u8)v;
            M2C_FIELD(p, u8 *, 4) = (u8)(n >> 16);
            M2C_FIELD(p, u8 *, 5) = (u8)(n >> 8);
            M2C_FIELD(p, u8 *, 6) = (u8)n;
            M2C_FIELD(p, u8 *, 7) = (u8)(certLen >> 16);
            M2C_FIELD(p, u8 *, 8) = (u8)(certLen >> 8);
            M2C_FIELD(p, u8 *, 9) = (u8)certLen;
            p += 10;
            MI_CpuCopy8((s32)M2C_FIELD(cert, void **, 4), (void *)p, (u32)certLen);
            p += certLen;
        }
        M2C_FIELD(p, u8 *, 0) = 0x0E;
        M2C_FIELD(p, u8 *, 1) = 0;
        M2C_FIELD(p, u8 *, 2) = 0;
        M2C_FIELD(p, u8 *, 3) = 0;
        p += 4;
    }

    totalLen = (s32)((u8 *)p - (u8 *)record);
    bodyLen = totalLen - 5;
    M2C_FIELD(record, u8 *, 0) = 0x16;
    M2C_FIELD(record, u8 *, 1) = 3;
    M2C_FIELD(record, u8 *, 2) = 0;
    M2C_FIELD(record, u8 *, 3) = (u8)(bodyLen >> 8);
    M2C_FIELD(record, u8 *, 4) = (u8)bodyLen;
    TlsUpdateHandshakeHash(conn, (void *)((u8 *)record + 5), bodyLen);
    TcpSendData((s8 *)record, bodyLen + 5, 0, 0, arg0);
    gFree[0](record);

    return M2C_FIELD(conn, u8 *, 0x31);
}

/* Builds and sends the client's ChangeCipherSpec + Finished flight: the CCS
 * record, then the 36-byte Finished verify data (the MD5 and SHA1 halves over the
 * transcript) under a handshake record header. The Finished message is folded
 * into the transcript and the record MAC is appended before sending. */
void TlsSendFinished(void *transport) {
    void TlsUpdateHandshakeHash(void *, void *, s32);
    void *conn;
    void *record;

    conn = M2C_FIELD(transport, void **, 0xC);
    record = gAlloc(0x83);
    if (record == NULL) {
        M2C_FIELD(conn, u8 *, TLS_STATE) = TLS_STATE_ERROR;
        return;
    }
    M2C_FIELD(record, u8 *, 0) = TLS_CONTENT_CHANGE_CIPHER_SPEC;
    M2C_FIELD(record, u8 *, 1) = 3;
    M2C_FIELD(record, u8 *, 2) = 0;
    M2C_FIELD(record, u8 *, 3) = 0;
    M2C_FIELD(record, u8 *, 4) = 1;
    M2C_FIELD(record, u8 *, 5) = 1;
    MI_CpuFill8(conn + TLS_SEQ_OUT, 0, 8);
    M2C_FIELD(record, u8 *, 6) = TLS_CONTENT_HANDSHAKE;
    M2C_FIELD(record, u8 *, 7) = 3;
    M2C_FIELD(record, u8 *, 8) = 0;
    M2C_FIELD(record, u8 *, 9) = 0;
    M2C_FIELD(record, u8 *, 0xA) = 0x28;
    M2C_FIELD(record, u8 *, 0xB) = TLS_HANDSHAKE_FINISHED;
    M2C_FIELD(record, u8 *, 0xC) = 0;
    M2C_FIELD(record, u8 *, 0xD) = 0;
    M2C_FIELD(record, u8 *, 0xE) = 0x24;
    MI_CpuCopy8(conn + TLS_TRANSCRIPT_MD5, conn + TLS_MD5_CTX, 0x58);
    TlsComputeFinishedMd5(conn, record + 0xF, 0);
    MI_CpuCopy8(conn + TLS_MD5_CTX, conn + TLS_TRANSCRIPT_MD5, 0x58);
    MI_CpuCopy8(conn + TLS_TRANSCRIPT_SHA1, conn + TLS_SHA1_CTX, 0x5C);
    TlsComputeFinishedSha1(conn, record + 0x1F, 0);
    MI_CpuCopy8(conn + TLS_SHA1_CTX, conn + TLS_TRANSCRIPT_SHA1, 0x5C);
    TlsUpdateHandshakeHash(conn, record + 0xB, 0x28);
    TcpSendData(record, TlsAppendRecordMac(conn, record + 0x6) + 6, 0, 0, transport);
    gFree[0](record);
}

/* Read the peer's handshake tail - its ChangeCipherSpec record, then its
 * Finished record - and return 0 when both were accepted, 1 otherwise. */
s32 TlsReadPeerFinished(void *transport);

/* Drive the server side of a TLS handshake: accept the ClientHello, send the
 * server's hello flight (either resuming the cached session, or reading the
 * client's key exchange and sending Finished on a full handshake), then verify
 * the peer's Finished.  Returns 1 on failure, 0 once the handshake is done. */
s32 TlsServerHandshake(void *transport);

#pragma push
#pragma peephole on
#pragma scheduling off
void func_02024b24(void *p);
#pragma pop
/* Drives the client side of a TLS handshake: sends ClientHello, reads the
 * server's flight until ServerHelloDone (or until the server resumes the cached
 * session), then runs the resumed path (record keys + Finished) or the full path
 * (client key exchange, master secret, optional session save, record keys +
 * Finished), verifies the peer's Finished and marks the handshake done.
 * Returns 1 on failure, 0 once the handshake has completed. */
s32 TlsClientHandshake(void *transport);

/* Start the TLS client handshake on `transport`: bring the TCP connection up
 * unless it is already established, reset the TLS channel's handshake state,
 * record-MAC key and server-side flag, restart its SHA1 and MD5 transcript
 * hashes, then run the client handshake.  Returns 1 on failure, 0 when done. */
s32 TlsClientConnect(void *transport);

/* TLS-socket counterpart of PeekReceivedData: finishes the pending TLS record by
 * reading its remaining bytes from the socket, hands the assembled record to
 * TlsProcessRecord, and, once a record is ready, returns a pointer to its unread
 * tail with the unread byte count in sizeOut. Reports sizeOut 0 and returns 0 if
 * the read fails or the transport reaches TLS_STATE_ERROR. */
s32 TlsPeekReceivedData(s32 *sizeOut, void *socket);

/* TLS counterpart of ConsumeReceivedData: drop `count` bytes from the server/channel's
 * pending TLS record.  Once the whole record is consumed its buffer is freed and the
 * pointer cleared; otherwise the read offset simply advances. */
void TlsConsumeReceivedData(u32 count, void *transport);

/* Feeds the transport bytes that have arrived so far into the pending TLS
 * record, allocating its buffer from the record header once five header bytes
 * are in, and hands the record to TlsProcessRecord when the last byte lands. */
void TlsFillPendingRecord(void *transport);

/* Bytes of TLS data waiting to be read: reassemble the transport's pending record
 * first, then report its unread bytes once the record is kept for the caller.
 * Returns 0 when nothing is pending, -1 once the transport or TLS has failed. */
s32 TlsGetReceivedDataSize(void *transport);

/* Sends application data as one or more TLS records: takes up to `src1Len`
 * bytes from src1 first, then `src2Len` bytes from src2, splits them into
 * TLS_APP_CHUNK_MAX-byte records, appends each record's MAC and sends it.
 * Returns the number of payload bytes sent (0 on a short send/allocation). */
s32 TlsSendAppData(s32 src1, u32 src1Len, s32 src2, s32 src2Len, void *transport);

/* Sends the TLS close alert (a warning-level close_notify) with its record MAC
   when the handshake completed, then resets the channel's TLS state. */
void TlsSendCloseNotify(void *transport);

/* Reset a TLS channel (the object at transport+0xC) before its TCP transport is
 * closed: clear its record/handshake state and free the record buffer it was
 * still reassembling. */
void TlsResetChannel(void *transport);

/* Mark the socket the scheduler is running as TLS-wrapped (or plain) by storing
 * `active` in its transport object's SOCK_TLS_ACTIVE byte; nothing happens while
 * no socket is running.  The marker call before it is a release-build no-op. */
void SetSocketTlsActive(s8 active);
#include "common.h"
#pragma opt_common_subs off
/* Build and send the client's TLS ClientHello: a fresh random (time + 28 random
 * bytes), an optional cached session id, the supported cipher suites and the
 * handshake record header; the transcript hash is updated on the way. */
s32 TlsSendClientHello(void *p){
u32 GetUnixTime(void);
void GenerateRandomBytes(void *,s32);
M2C_UNK MI_CpuCopy8(s32,void *,u32);
void TlsRestoreSession(void *,s32,u16);
M2C_UNK TcpSendData(s8 *,s32,s32,s32,void *);
void TlsUpdateHandshakeHash(void *,void *,s32);
extern u16 gTlsCipherSuites[];

u8 *q=M2C_FIELD(p,u8 **,12),*buf,*cursor;
u32 rnd,i;
s32 len,n;

buf=gAlloc(152);
if(!buf){q[TLS_STATE]=TLS_STATE_ERROR;
return 9;
}
buf[9]=3;
buf[10]=0;
rnd=GetUnixTime();
q[TLS_RANDOM_A]=rnd>>24;
q[TLS_RANDOM_A+1]=rnd>>16;
q[TLS_RANDOM_A+2]=rnd>>8;
q[TLS_RANDOM_A+3]=rnd;

GenerateRandomBytes(q+0x38,28);
MI_CpuCopy8((s32)(q+TLS_RANDOM_A),buf+11,32);
TlsRestoreSession(q,M2C_FIELD(p,s32 *,0x1c),M2C_FIELD(p,u16 *,0x18));

if(q[TLS_SESSION_CACHED]){buf[0x2b]=32;MI_CpuCopy8((s32)(q+TLS_SESSION_ID),buf+0x2c,32);cursor=buf+0x4c;}
else{buf[0x2b]=0;cursor=buf+0x2c;}
cursor[0]=0;
cursor[1]=4;
cursor+=2;

for(i=0;
i<2;
i++){cursor[0]=gTlsCipherSuites[i]>>8;
cursor[1]=gTlsCipherSuites[i];
cursor+=2;
}
cursor[0]=1;
cursor[1]=0;
cursor+=2;
len=cursor-buf-5;
n=len-4;

buf[0]=22;
buf[1]=3;
buf[2]=0;
buf[3]=len>>8;
buf[4]=len;
buf[5]=1;
buf[6]=n>>16;
buf[7]=n>>8;
buf[8]=n;

TcpSendData(buf,len+5,0,0,p);
TlsUpdateHandshakeHash(q,buf+5,len);
gFree[0](buf);

}

#pragma push
#pragma opt_strength_reduction off
/* Builds and sends a TLS handshake record: a fresh random challenge plus the
 * connection's key material run through the big-number transform, framed with the
 * 0x16 handshake header. Frees its temporary buffers. */
void TlsSendHandshake(void *arg0) {
    s32 MI_CpuCopy8(s32, void *, u32);
    M2C_UNK TcpSendData(s8 *, s32, s32, s32, void *);
    s32 BoostThreadPriority();
    M2C_UNK RestoreThreadPriority(s32);
    void TlsUpdateHandshakeHash(void *, void *, s32);
    void GenerateRandomBytes(void *, s32);
    M2C_UNK func_020269dc(M2C_UNK *, void *, void *, s32, void *);
    M2C_UNK BigNumFromBytes(void *, M2C_UNK *, s32, s32);
    extern M2C_UNK data_020ea750;
    extern void *(*gAlloc)(s32);
    void *conn;
    u8 *work;
    void *chunkC;
    s32 wordCount;
    u8 *buf;
    s32 byteLen;
    void *chunkB;
    void *savedChunkA;
    u8 *out;
    s32 resource;
    s32 wordIndex;
    s32 wordOffset;
    u16 word;
    u32 doubleLen;
    void *chunkA;
    void *p;

    conn = M2C_FIELD(arg0, void **, 0xC);
    if (M2C_FIELD(conn, u8 *, 0x5AC) != 0) {
        TcpSendData((s8 *)&data_020ea750, 7, 0, 0, arg0);
    }
    M2C_FIELD(conn, s8 *, 0) = 3;
    M2C_FIELD(conn, s8 *, 1) = 0;
    GenerateRandomBytes(conn + 2, 0x2E);
    byteLen = M2C_FIELD(conn, s32 *, 0x594);
    doubleLen = byteLen * 2;
    wordCount = ((s32)doubleLen)/2;
    buf = gAlloc(byteLen);
    if (buf == NULL) {
        M2C_FIELD(conn, s8 *, 0x455) = 9;
        return;
    }
    M2C_FIELD(buf, s8 *, 0) = 0;
    M2C_FIELD(buf, s8 *, 1) = 2;
    GenerateRandomBytes(buf + 2, byteLen - 0x33);
    *(buf + (byteLen - 0x31)) = 0;
    MI_CpuCopy8(conn, (buf + byteLen) - 0x30, 0x30);
    work = gAlloc(wordCount * 8);
    if (work == NULL) {
        gFree[0](buf);
        M2C_FIELD(conn, s8 *, 0x455) = 9;
        return;
    }
    chunkA = work + (wordCount * 2);
    chunkB = chunkA + (wordCount * 2);
    savedChunkA = chunkA;
    chunkC = chunkB + (wordCount * 2);
    BigNumFromBytes(chunkA, buf, byteLen, wordCount);
    BigNumFromBytes(chunkB, conn + 0x598, M2C_FIELD(conn, s32 *, 0x5A0), wordCount);
    BigNumFromBytes(chunkC, conn + 0x494, byteLen, wordCount);
    resource = BoostThreadPriority();
    func_020269dc(work, savedChunkA, chunkB, wordCount, chunkC);
    RestoreThreadPriority(resource);
    out = gAlloc(byteLen + 0x49);
    if (out == NULL) {
        gFree[0](buf);
        gFree[0](work);
        M2C_FIELD(conn, s8 *, 0x455) = 9;
        return;
    }
    M2C_FIELD(out, s8 *, 0) = 0x16;
    M2C_FIELD(out, s8 *, 1) = 3;
    M2C_FIELD(out, s8 *, 2) = 0;
    M2C_FIELD(out, s8 *, 3) = (s8) ((byteLen+4) >> 8);
    M2C_FIELD(out, s8 *, 4) = byteLen+4;
    M2C_FIELD(out, s8 *, 5) = 0x10;
    M2C_FIELD(out, s8 *, 6) = (s8) (byteLen >> 0x10);
    M2C_FIELD(out, s8 *, 7) = (s8) (byteLen >> 8);
    M2C_FIELD(out, s8 *, 8) = (s8) byteLen;
    p = out + 9;
    if (byteLen & 1) {
        p = out + 0xA;
        M2C_FIELD(out, s8 *, 9) = (s8)((u16*)work)[byteLen/2];
    }
    wordIndex = ((s32) (byteLen + ((u32) byteLen >> 0x1F)) >> 1) - 1;
    if (wordIndex >= 0) {
        do {
            wordOffset = wordIndex * 2;
            word = M2C_FIELD(work,u16 *,wordOffset);
            wordIndex -= 1;
            M2C_FIELD(p, s8 *, 0) = (s8) ((s32) word >> 8);
            M2C_FIELD(p, s8 *, 1) = (s8) M2C_FIELD(work,u16 *,wordOffset);
            p += 2;
        } while (wordIndex >= 0);
    }
    TcpSendData((s8 *)out, byteLen + 9, 0, 0, arg0);
    TlsUpdateHandshakeHash(conn, out + 5, byteLen + 4);
    gFree[0](out);
    gFree[0](work);
    gFree[0](buf);
}
#pragma pop
