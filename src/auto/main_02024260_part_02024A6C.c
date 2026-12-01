/* Split from main_02024260.c; original range 0x02024A6C–0x02024B24. */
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
s32 TlsReadPeerFinished(void *transport) {
    s32 TlsReadRecord(void *);

    if (TlsReadRecord(transport) != TLS_STATE_CHANGE_CIPHER_SPEC) return 1;
    return TlsReadRecord(transport) != TLS_STATE_FINISHED;
}

/* Drive the server side of a TLS handshake: accept the ClientHello, send the
 * server's hello flight (either resuming the cached session, or reading the
 * client's key exchange and sending Finished on a full handshake), then verify
 * the peer's Finished.  Returns 1 on failure, 0 once the handshake is done. */
s32 TlsServerHandshake(void *transport) {
s32 TlsReadRecord(void *);s32 TlsSendServerHello(void *);void TlsInitRecordKeys(void *);void TlsSendFinished(void *);s32 TlsReadPeerFinished(void *);
if(TlsReadRecord(transport)!=TLS_STATE_CLIENT_HELLO)return 1;
if(TlsSendServerHello(transport)){
TlsInitRecordKeys(M2C_FIELD(transport,void **,12));
TlsSendFinished(transport);
if(TlsReadPeerFinished(transport))return 1;
}else{
if(TlsReadRecord(transport)!=TLS_STATE_CLIENT_KEY_EXCHANGE)return 1;
if(TlsReadPeerFinished(transport))return 1;
TlsSendFinished(transport);
}return 0;}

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
s32 TlsSendClientHello(void *p);

#pragma push
#pragma opt_strength_reduction off
/* Builds and sends a TLS handshake record: a fresh random challenge plus the
 * connection's key material run through the big-number transform, framed with the
 * 0x16 handshake header. Frees its temporary buffers. */
void TlsSendHandshake(void *arg0);
#pragma pop
