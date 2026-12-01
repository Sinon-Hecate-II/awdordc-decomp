/* Split from main_02024260.c; original range 0x02024B94–0x020251B8. */
#include "common.h"
#include "tcp_socket.h"
#include "net_socket.h"

extern void *(*gAlloc)(s32);
extern void (*gFree[])(void *);

/* Builds the server's TLS handshake flight - ServerHello (random time + 32-byte
 * random, session id, cipher suite), then Certificate and ServerHelloDone for a
 * fresh session - and sends it as one handshake record, updating the transcript
 * hashes on the way. */
s32 TlsSendServerHello(void *arg0);

/* Builds and sends the client's ChangeCipherSpec + Finished flight: the CCS
 * record, then the 36-byte Finished verify data (the MD5 and SHA1 halves over the
 * transcript) under a handshake record header. The Finished message is folded
 * into the transcript and the record MAC is appended before sending. */
void TlsSendFinished(void *transport);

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
s32 TlsClientHandshake(void *transport) {
 void TlsStoreSession(void *,s32,u16); void TlsComputeMasterSecret(void *);void TlsInitRecordKeys(void *);s32 TlsReadRecord(void *);void TlsSendFinished(void *);void TlsSendHandshake(void *);s32 TlsReadPeerFinished(void *);
 void *channel=M2C_FIELD(transport,void **,12);s32 state;
 TlsSendClientHello(transport);
 do {
 state=TlsReadRecord(transport);
 if(state==TLS_STATE_ERROR)return 1;
 }while(state!=TLS_STATE_SERVER_HELLO_DONE && M2C_FIELD(channel,u8 *,TLS_SESSION_RESUMED)==0);
 if(M2C_FIELD(channel,u8 *,TLS_SESSION_RESUMED)) {
 TlsInitRecordKeys(channel);
 if(TlsReadPeerFinished(transport))return 1;
 TlsSendFinished(transport);
 } else {
 TlsSendHandshake(transport);TlsComputeMasterSecret(channel);
 if(M2C_FIELD(channel,u8 *,TLS_SESSION_CACHED))TlsStoreSession(channel,M2C_FIELD(transport,s32 *,0x1c),M2C_FIELD(transport,u16 *,0x18));
 TlsInitRecordKeys(channel);TlsSendFinished(transport);
 if(TlsReadPeerFinished(transport))return 1;
 }
 M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_DONE;
 return 0;
}

/* Start the TLS client handshake on `transport`: bring the TCP connection up
 * unless it is already established, reset the TLS channel's handshake state,
 * record-MAC key and server-side flag, restart its SHA1 and MD5 transcript
 * hashes, then run the client handshake.  Returns 1 on failure, 0 when done. */
s32 TlsClientConnect(void *transport) {
    s32 TcpConnect(void *);
    s32 TlsClientHandshake(void *);
    void SHA1_Init(void *);
    void MD5_Init(void *);
    void *channel = M2C_FIELD(transport, void **, 0xC);

    if (M2C_FIELD(transport, u8 *, SOCKET_STATE) != TCP_STATE_ESTABLISHED && TcpConnect(transport)) return 1;
    M2C_FIELD(channel, u8 *, TLS_STATE) = 0;
    M2C_FIELD(channel, s32 *, TLS_MAC_KEY_IN) = 0;
    M2C_FIELD(channel, u8 *, TLS_SERVER_SIDE) = 0;
    SHA1_Init((u8 *)channel + TLS_TRANSCRIPT_SHA1);
    MD5_Init((u8 *)channel + TLS_TRANSCRIPT_MD5);
    return TlsClientHandshake(transport);
}

/* TLS-socket counterpart of PeekReceivedData: finishes the pending TLS record by
 * reading its remaining bytes from the socket, hands the assembled record to
 * TlsProcessRecord, and, once a record is ready, returns a pointer to its unread
 * tail with the unread byte count in sizeOut. Reports sizeOut 0 and returns 0 if
 * the read fails or the transport reaches TLS_STATE_ERROR. */
s32 TlsPeekReceivedData(s32 *sizeOut, void *socket) {
    s32 ReceiveExactBytes(s32, u32, M2C_UNK);
          void TlsProcessRecord(void *, void *);
    s32 TlsReadRecord(void *);
    extern void (*gFree[])(void *);
    void *channel;
    void *record;
    s32 readOffset;

    channel = M2C_FIELD(socket, void **, 0xC);
    record = M2C_FIELD(channel, void **, TLS_PENDING_RECORD);
    if (record != 0 && M2C_FIELD(channel, u8 *, TLS_PENDING_KEEP) == 0) {
        readOffset = M2C_FIELD(channel, s32 *, TLS_PENDING_READ);
        if (ReceiveExactBytes((s32)record + readOffset, (u32)(M2C_FIELD(channel, s32 *, TLS_PENDING_SIZE) - readOffset), socket) != 0) {
            gFree[0](M2C_FIELD(channel, void **, TLS_PENDING_RECORD));
            M2C_FIELD(channel, void **, TLS_PENDING_RECORD) = 0;
            *sizeOut = 0;
            return 0;
        }
        TlsProcessRecord(channel, M2C_FIELD(channel, void **, TLS_PENDING_RECORD));
        if (M2C_FIELD(channel, u8 *, TLS_PENDING_KEEP) == 0) {
            M2C_FIELD(channel, void **, TLS_PENDING_RECORD) = 0;
        }
    }
    if (M2C_FIELD(channel, void **, TLS_PENDING_RECORD) == 0) {
        for (;;) {
            if (TlsReadRecord(socket) == TLS_STATE_ERROR) {
                *sizeOut = 0;
                return 0;
            }
            if (M2C_FIELD(channel, void **, TLS_PENDING_RECORD) != 0) {
                break;
            }
        }
    }
    *sizeOut = M2C_FIELD(channel, s32 *, TLS_PENDING_SIZE) - M2C_FIELD(channel, s32 *, TLS_PENDING_READ);
    return (s32)M2C_FIELD(channel, void **, TLS_PENDING_RECORD) + M2C_FIELD(channel, s32 *, TLS_PENDING_READ);
}

/* TLS counterpart of ConsumeReceivedData: drop `count` bytes from the server/channel's
 * pending TLS record.  Once the whole record is consumed its buffer is freed and the
 * pointer cleared; otherwise the read offset simply advances. */
void TlsConsumeReceivedData(u32 count, void *transport) {
    extern void (*gFree[])(void *);
    u8 *channel = M2C_FIELD(transport, u8 **, 12);
    u32 remaining = M2C_FIELD(channel, u32 *, TLS_PENDING_SIZE) - M2C_FIELD(channel, u32 *, TLS_PENDING_READ);
    if (count >= remaining) {
        void *record = M2C_FIELD(channel, void **, TLS_PENDING_RECORD);
        if (record) gFree[0](record);
        M2C_FIELD(channel, void **, TLS_PENDING_RECORD) = 0;
        return;
    }
    M2C_FIELD(channel, u32 *, TLS_PENDING_READ) += count;
}

/* Feeds the transport bytes that have arrived so far into the pending TLS
 * record, allocating its buffer from the record header once five header bytes
 * are in, and hands the record to TlsProcessRecord when the last byte lands. */
void TlsFillPendingRecord(void *transport) {
    s32 PeekReceivedData(u32 *, M2C_UNK);
    M2C_UNK ConsumeReceivedData(u32, M2C_UNK);
    M2C_UNK MI_CpuCopy8(s32, void *, u32);
    void TlsProcessRecord(void *, void *);
    extern void *(*gAlloc)(s32);
    void *channel;
    u32 size;
    u8 *chunk;
    s32 complete;

    channel = M2C_FIELD(transport, void **, 0xC);
    if (M2C_FIELD(channel, void **, TLS_PENDING_RECORD) == 0) {
        if (M2C_FIELD(transport, u32 *, 0x44) < TLS_RECORD_HEADER) {
            return;
        }
        chunk = (u8 *)PeekReceivedData(&size, (M2C_UNK)transport);
        size = (u32)((u32)chunk[3] << 8) + chunk[4] + TLS_RECORD_HEADER;
        if (size > TLS_MAX_RECORD + TLS_RECORD_HEADER) {
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            return;
        }
        M2C_FIELD(channel, void **, TLS_PENDING_RECORD) = (void *)gAlloc((s32)size);
        if (M2C_FIELD(channel, void **, TLS_PENDING_RECORD) == 0) {
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            return;
        }
        M2C_FIELD(channel, s32 *, TLS_PENDING_SIZE) = (s32)size;
        M2C_FIELD(channel, s32 *, TLS_PENDING_READ) = 0;
        M2C_FIELD(channel, u8 *, TLS_PENDING_KEEP) = 0;
    } else {
        if (M2C_FIELD(transport, s32 *, 0x44) == 0) {
            return;
        }
    }
    chunk = (u8 *)PeekReceivedData(&size, (M2C_UNK)transport);
    {
        u32 remaining = (u32)(M2C_FIELD(channel, s32 *, TLS_PENDING_SIZE) - M2C_FIELD(channel, s32 *, TLS_PENDING_READ));
        if (size >= remaining) {
            size = remaining;
            complete = 1;
        } else {
            complete = 0;
        }
    }
    MI_CpuCopy8((s32)chunk,
                   (void *)((u8 *)M2C_FIELD(channel, void **, TLS_PENDING_RECORD) + M2C_FIELD(channel, s32 *, TLS_PENDING_READ)),
                   (u32)size);
    ConsumeReceivedData(size, (M2C_UNK)transport);
    if (complete != 0) {
        TlsProcessRecord(channel, M2C_FIELD(channel, void **, TLS_PENDING_RECORD));
        if (M2C_FIELD(channel, u8 *, TLS_PENDING_KEEP) == 0) {
            M2C_FIELD(channel, void **, TLS_PENDING_RECORD) = 0;
        }
    } else {
        M2C_FIELD(channel, s32 *, TLS_PENDING_READ) += (s32)size;
    }
}

/* Bytes of TLS data waiting to be read: reassemble the transport's pending record
 * first, then report its unread bytes once the record is kept for the caller.
 * Returns 0 when nothing is pending, -1 once the transport or TLS has failed. */
s32 TlsGetReceivedDataSize(void *transport) {
    void TlsFillPendingRecord(void *);
    void *pendingRecord;
    void *channel;

    channel = M2C_FIELD(transport, void **, 0xC);
    if ((M2C_FIELD(channel, void **, TLS_PENDING_RECORD) != 0) && (M2C_FIELD(channel, u8 *, TLS_PENDING_KEEP) != 0)) {

    } else {
        TlsFillPendingRecord(transport);
    }
    pendingRecord = M2C_FIELD(channel, void **, TLS_PENDING_RECORD);
    if ((pendingRecord != 0) && (M2C_FIELD(channel, u8 *, TLS_PENDING_KEEP) != 0)) {
        return M2C_FIELD(channel, s32 *, TLS_PENDING_SIZE) - M2C_FIELD(channel, s32 *, TLS_PENDING_READ);
    }
    if ((pendingRecord == 0) && ((M2C_FIELD(transport, u8 *, SOCKET_STATE) != TCP_STATE_ESTABLISHED) || (M2C_FIELD(channel, u8 *, TLS_STATE) == TLS_STATE_ERROR))) {
        return -1;
    }
    return 0;
}

/* Sends application data as one or more TLS records: takes up to `src1Len`
 * bytes from src1 first, then `src2Len` bytes from src2, splits them into
 * TLS_APP_CHUNK_MAX-byte records, appends each record's MAC and sends it.
 * Returns the number of payload bytes sent (0 on a short send/allocation). */
s32 TlsSendAppData(s32 src1, u32 src1Len, s32 src2, s32 src2Len, void *transport) {
    M2C_UNK MI_CpuCopy8(s32, void *, u32);
    M2C_UNK TcpSendData(s8 *, s32, M2C_UNK, M2C_UNK, void *);
    s32 TlsAppendRecordMac(void *, s8 *);
    extern void *(*gAlloc)(s32);
    extern void (*gFree[])(void *);
    void *record;
    s32 remaining;
    s32 chunk;
    s32 fromSrc1;
    s32 src2Pos;
    u32 src1Left;
    s32 src1Pos;
    u32 fromSrc2;
    s32 recordLen;
    void *channel;
    s32 sent;

    src1Left = src1Len;
    src1Pos = src1;
    channel = M2C_FIELD(transport, void **, 0xC);
    src2Pos = src2;
    remaining = src1Left + src2Len;
    sent = 0;
loop_1:
    if (remaining > TLS_APP_CHUNK_MAX) {
        chunk = TLS_APP_CHUNK_MAX;
    } else {
        chunk = remaining;
    }
    record = gAlloc(chunk + TLS_APP_RECORD_OVERHEAD);
    if (record != 0) {
        if (src1Left >= (u32) chunk) {
            fromSrc1 = chunk;
        } else {
            fromSrc1 = (s32) src1Left;
        }
        fromSrc2 = chunk - fromSrc1;
        MI_CpuCopy8(src1Pos, (s8 *)record + 5, (u32) fromSrc1);
        src1Pos += fromSrc1;
        src1Left -= fromSrc1;
        MI_CpuCopy8(src2Pos, (s8 *)record + 5 + fromSrc1, fromSrc2);
        M2C_FIELD(record, s8 *, 0) = TLS_CONTENT_APPLICATION_DATA;
        M2C_FIELD(record, s8 *, 1) = 3;
        M2C_FIELD(record, s8 *, 2) = 0;
        M2C_FIELD(record, s8 *, 3) = (s8) (chunk >> 8);
        src2Pos += fromSrc2;
        M2C_FIELD(record, s8 *, 4) = (s8) chunk;
        recordLen = TlsAppendRecordMac(channel, (s8 *)record);
        if ((u32)TcpSendData((s8 *)record, recordLen, 0, 0, transport) < (u32)recordLen) {
            chunk = 0;
        }
        gFree[0](record);
        remaining -= chunk;
        sent += chunk;
        if ((remaining != 0) && (chunk != 0)) {
            goto loop_1;
        }
    }
    return sent;
}

/* Sends the TLS close alert (a warning-level close_notify) with its record MAC
   when the handshake completed, then resets the channel's TLS state. */
void TlsSendCloseNotify(void *transport) {
    M2C_UNK TcpSendData(s8 *, s32, s32, s32, void *);
    s32 TlsAppendRecordMac(void *, s8 *);
    s8 record[28];
    void *channel = M2C_FIELD(transport, void **, 12);

    if (M2C_FIELD(channel, u8 *, TLS_STATE) == TLS_STATE_DONE) {
        record[0] = TLS_CONTENT_ALERT;
        record[1] = 3;
        record[2] = 0;
        record[3] = 0;
        record[4] = TLS_ALERT_LENGTH;
        record[5] = TLS_ALERT_LEVEL_WARNING;
        record[6] = TLS_ALERT_DESC_CLOSE_NOTIFY;
        TcpSendData(record, TlsAppendRecordMac(channel, record), 0, 0, transport);
    }
    M2C_FIELD(channel, u8 *, TLS_STATE) = 0;
}

/* Reset a TLS channel (the object at transport+0xC) before its TCP transport is
 * closed: clear its record/handshake state and free the record buffer it was
 * still reassembling. */
void TlsResetChannel(void *transport) {
    extern void (*gFree[])(void *);
    void *channel = M2C_FIELD(transport, void **, 0xC);
    void *pending;
    M2C_FIELD(channel, u8 *, TLS_STATE) = 0;
    pending = M2C_FIELD(channel, void **, TLS_PENDING_RECORD);
    if (pending) gFree[0](pending);
    M2C_FIELD(channel, void **, TLS_PENDING_RECORD) = 0;
}

/* Mark the socket the scheduler is running as TLS-wrapped (or plain) by storing
 * `active` in its transport object's SOCK_TLS_ACTIVE byte; nothing happens while
 * no socket is running.  The marker call before it is a release-build no-op. */
void SetSocketTlsActive(s8 active) {
    M2C_UNK Main_Noop(s32);
    extern M2C_UNK gSocketManager;
    void *transport;

    Main_Noop(0x02000C1C);
    transport = M2C_FIELD(M2C_FIELD(&gSocketManager, void **, SOCKMGR_RUNNING_THREAD), void **, SOCK_OBJECT_RAW);
    if (transport != NULL) {
        M2C_FIELD(transport, s8 *, SOCK_TLS_ACTIVE) = active;
    }
}
#include "common.h"
#pragma opt_common_subs off
/* Build and send the client's TLS ClientHello: a fresh random (time + 28 random
 * bytes), an optional cached session id, the supported cipher suites and the
 * handshake record header; the transcript hash is updated on the way. */
s32 TlsSendClientHello(void *p);

#pragma push
#pragma opt_strength_reduction off
/* Builds and sends a TLS handshake record: a fresh random challenge plus the
 * connection's key material run through the big-number transform, framed with the
 * 0x16 handshake header. Frees its temporary buffers. */
void TlsSendHandshake(void *arg0);
#pragma pop
