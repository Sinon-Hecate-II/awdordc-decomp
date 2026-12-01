/* 16 functions from 0x020232B8 to 0x02024260 (main), found by ds-decomp. */
#include "common.h"

/* Derive the 48-byte TLS master secret: run the three SSLv3 PRF labels ("A",
 * "BB", "CCC") through TlsComputeMasterSecretChunk, concatenating the 16-byte
 * results in `buf`, then copy them into the session's master secret. */
M2C_UNK TlsComputeMasterSecret(void *tls) {
    M2C_UNK TlsComputeMasterSecretChunk(void *, void *, void *);
    M2C_UNK MI_CpuCopy8(s32, s32, u32);
    extern u8 sTlsMasterSecretLabelA[], sTlsMasterSecretLabelBb[], sTlsMasterSecretLabelCcc[];
    u8 buf[TLS_MASTER_SECRET_SIZE];
    TlsComputeMasterSecretChunk(buf, sTlsMasterSecretLabelA, tls);
    TlsComputeMasterSecretChunk(buf + 16, sTlsMasterSecretLabelBb, tls);
    TlsComputeMasterSecretChunk(buf + 32, sTlsMasterSecretLabelCcc, tls);
    return MI_CpuCopy8((s32)buf, (s32)tls, TLS_MASTER_SECRET_SIZE);
}

/* Derives the TLS record-layer keys: for each direction it runs the master secret
 * through the key-block PRF (SHA1 or MD5 per the negotiated hash) once per block and
 * writes the per-direction MAC secrets and RC4 keys into TLS_KEY_BLOCK, then points
 * the in/out MAC key fields at them and initialises both RC4 states. */
M2C_UNK TlsInitRecordKeys(void *tls) {
    M2C_UNK SHA1_Init();
    M2C_UNK SHA1_Update();
    M2C_UNK SHA1_Final();
    M2C_UNK MD5_Init();
    M2C_UNK MD5_Update();
    M2C_UNK MD5_Final();
    M2C_UNK RC4_Init();
    u8 buf[0x18];
    s32 base;
    s32 w;
    s32 h;
    s32 t;
    s32 i;
    s32 j;
    s32 off;
    s32 bw;
    s32 bt;

    switch (M2C_FIELD(tls, u16 *, TLS_HASH_ALGORITHM)) {
    case TLS_HASH_MD5:
        w = 0x10;
        h = 0x10;
        t = 0;
        break;
    case TLS_HASH_SHA1:
        w = 0x14;
        h = 0x10;
        t = 0;
        break;
    }
    i = 0;
    if ((w + h + t) * 2 > 0) {
        base = (s32)tls + TLS_KEY_BLOCK;
        off = i;
        do {
            SHA1_Init((s32)tls + TLS_SHA1_CTX);
            buf[0] = (u8)(i + 0x41);
            for (j = 0; j < i + 1; j++) {
                SHA1_Update((s32)tls + TLS_SHA1_CTX, buf, 1);
            }
            SHA1_Update((s32)tls + TLS_SHA1_CTX, (s32)tls + TLS_MASTER_SECRET, 0x30);
            SHA1_Update((s32)tls + TLS_SHA1_CTX, (s32)tls + TLS_RANDOM_B, 0x20);
            SHA1_Update((s32)tls + TLS_SHA1_CTX, (s32)tls + TLS_RANDOM_A, 0x20);
            SHA1_Final((s32)tls + TLS_SHA1_CTX, buf + 1);
            MD5_Init((s32)tls + TLS_MD5_CTX);
            MD5_Update((s32)tls + TLS_MD5_CTX, (s32)tls + TLS_MASTER_SECRET, 0x30);
            MD5_Update((s32)tls + TLS_MD5_CTX, buf + 1, 0x14);
            MD5_Final((s32)tls + TLS_MD5_CTX, base + off);
            off += 0x10;
            i++;
        } while (off < (w + h + t) * 2);
    }
    if (M2C_FIELD(tls, u8 *, TLS_SERVER_SIDE) != 0) {
        base = (s32)tls + TLS_KEY_BLOCK;
        M2C_FIELD(tls, s32 *, TLS_MAC_KEY_IN) = base;
        M2C_FIELD(tls, s32 *, TLS_RC4_KEY_IN) = base + 2 * w;
        bw = base + w;
        M2C_FIELD(tls, s32 *, TLS_MAC_KEY_OUT) = bw;
        bt = bw + w;
        M2C_FIELD(tls, s32 *, TLS_RC4_KEY_OUT) = bt + h;
    } else {
        base = (s32)tls + TLS_KEY_BLOCK;
        M2C_FIELD(tls, s32 *, TLS_MAC_KEY_OUT) = base;
        M2C_FIELD(tls, s32 *, TLS_RC4_KEY_OUT) = base + 2 * w;
        bw = base + w;
        M2C_FIELD(tls, s32 *, TLS_MAC_KEY_IN) = bw;
        bt = bw + w;
        M2C_FIELD(tls, s32 *, TLS_RC4_KEY_IN) = bt + h;
    }
    RC4_Init((s32)tls + TLS_RC4_IN, M2C_FIELD(tls, s32 *, TLS_RC4_KEY_IN), 0x10);
    RC4_Init((s32)tls + TLS_RC4_OUT, M2C_FIELD(tls, s32 *, TLS_RC4_KEY_OUT), 0x10);
}

/* Server side of the TLS handshake: decrypt the peer's RSA-encrypted premaster
 * secret with the context's private key, derive the master secret from it, store
 * the session and set up the record-layer keys. */
void TlsProcessClientKeyExchange(void *tls, M2C_UNK encryptedPremaster) {
    M2C_UNK TlsStoreSession(void *, M2C_UNK, M2C_UNK);
    M2C_UNK RsaCrtDecrypt(void *, M2C_UNK, s32);
    M2C_UNK TlsComputeMasterSecret(void *);
    M2C_UNK TlsInitRecordKeys(void *);
    RsaCrtDecrypt(tls, encryptedPremaster, M2C_FIELD(tls, s32 *, TLS_RSA_KEY));
    TlsComputeMasterSecret(tls);
    TlsStoreSession(tls, 0, 0);
    TlsInitRecordKeys(tls);
    M2C_FIELD(tls, s8 *, TLS_STATE) = TLS_STATE_CLIENT_KEY_EXCHANGE;
}

/* Compute the MD5 half of an SSLv3-style Finished digest: continue the handshake
 * transcript with the sender label ("CLNT"/"SRVR"), the master secret and the
 * inner pad, finish that inner digest, then hash the master secret, the outer pad
 * and the inner digest into `digest`.  `peerFinished` selects the peer's label
 * over the local one. */
M2C_UNK TlsComputeFinishedMd5(void *tls, void *digest, s32 peerFinished) {
    M2C_UNK MD5_Init();
    M2C_UNK MD5_Update();
    M2C_UNK MD5_Final();
    M2C_UNK MI_CpuFill8();
    extern u8 sTlsServerFinishedLabel[], sTlsClientFinishedLabel[];
    u8 pad[TLS_MD5_PAD_SIZE];
    if ((M2C_FIELD(tls, u8 *, TLS_SERVER_SIDE) ^ peerFinished) != 0)
        MD5_Update(tls + TLS_TRANSCRIPT_MD5, sTlsServerFinishedLabel, 4);
    else
        MD5_Update(tls + TLS_TRANSCRIPT_MD5, sTlsClientFinishedLabel, 4);
    MD5_Update(tls + TLS_TRANSCRIPT_MD5, tls, 0x30);
    MI_CpuFill8(pad, TLS_HMAC_IPAD, TLS_MD5_PAD_SIZE);
    MD5_Update(tls + TLS_TRANSCRIPT_MD5, pad, TLS_MD5_PAD_SIZE);
    MD5_Final(tls + TLS_TRANSCRIPT_MD5, digest);
    MD5_Init(tls + TLS_TRANSCRIPT_MD5);
    MD5_Update(tls + TLS_TRANSCRIPT_MD5, tls, 0x30);
    MI_CpuFill8(pad, TLS_HMAC_OPAD, TLS_MD5_PAD_SIZE);
    MD5_Update(tls + TLS_TRANSCRIPT_MD5, pad, TLS_MD5_PAD_SIZE);
    MD5_Update(tls + TLS_TRANSCRIPT_MD5, digest, 0x10);
    MD5_Final(tls + TLS_TRANSCRIPT_MD5, digest);
}

/* Compute the SHA1 half of an SSLv3-style Finished digest: continue the handshake
 * transcript with the sender label ("CLNT"/"SRVR"), the master secret and the
 * inner pad, finish that inner digest, then hash the master secret, the outer pad
 * and the inner digest into `digest`.  `peerFinished` selects the peer's label
 * over the local one. */
M2C_UNK TlsComputeFinishedSha1(void *tls, void *digest, s32 peerFinished) {
    M2C_UNK SHA1_Update();
    M2C_UNK MI_CpuFill8(void *, s32, s32);
    M2C_UNK SHA1_Final(void *, void *);
    M2C_UNK SHA1_Init(void *);
    extern u8 sTlsServerFinishedLabel[], sTlsClientFinishedLabel[];
    u8 pad[TLS_SHA1_PAD_SIZE];

    if ((M2C_FIELD(tls, u8 *, TLS_SERVER_SIDE) ^ peerFinished) != 0)
        SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, sTlsServerFinishedLabel, 4);
    else
        SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, sTlsClientFinishedLabel, 4);
    SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, tls, 0x30);
    MI_CpuFill8(pad, TLS_HMAC_IPAD, TLS_SHA1_PAD_SIZE);
    SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, pad, TLS_SHA1_PAD_SIZE);
    SHA1_Final(tls + TLS_TRANSCRIPT_SHA1, digest);
    SHA1_Init(tls + TLS_TRANSCRIPT_SHA1);
    SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, tls, 0x30);
    MI_CpuFill8(pad, TLS_HMAC_OPAD, TLS_SHA1_PAD_SIZE);
    SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, pad, TLS_SHA1_PAD_SIZE);
    SHA1_Update(tls + TLS_TRANSCRIPT_SHA1, digest, 0x14);
    SHA1_Final(tls + TLS_TRANSCRIPT_SHA1, digest);
}

/* Verifies the peer's Finished handshake message: hash a saved copy of the MD5
 * transcript (swapped into the live context, hashed, swapped back) and compare
 * its 16-byte digest with `verifyData`, then do the same for the SHA1 transcript
 * and its 20-byte digest; sets the handshake state to TLS_STATE_ERROR on a
 * mismatch, TLS_STATE_FINISHED when both match. */
void TlsProcessFinished(void *tls, void *verifyData) {
    M2C_UNK MI_CpuCopy8(s32,s32,u32);
    M2C_UNK TlsComputeFinishedMd5(void *,void *,s32);
    M2C_UNK TlsComputeFinishedSha1(void *,void *,s32);
    s32 ByteCompareN(void *,void *,s32);
    u8 digest[TLS_SHA1_FINISHED_SIZE];

    MI_CpuCopy8((s32)tls+TLS_TRANSCRIPT_MD5,(s32)tls+TLS_MD5_CTX,TLS_MD5_CTX_SIZE);
    TlsComputeFinishedMd5(tls,digest,1);
    MI_CpuCopy8((s32)tls+TLS_MD5_CTX,(s32)tls+TLS_TRANSCRIPT_MD5,TLS_MD5_CTX_SIZE);
    if(ByteCompareN(verifyData,digest,TLS_MD5_FINISHED_SIZE)) { M2C_FIELD(tls,s8 *,TLS_STATE)=TLS_STATE_ERROR;return;}
    MI_CpuCopy8((s32)tls+TLS_TRANSCRIPT_SHA1,(s32)tls+TLS_SHA1_CTX,TLS_SHA1_CTX_SIZE);
    TlsComputeFinishedSha1(tls,digest,1);
    MI_CpuCopy8((s32)tls+TLS_SHA1_CTX,(s32)tls+TLS_TRANSCRIPT_SHA1,TLS_SHA1_CTX_SIZE);
    if(ByteCompareN((u8 *)verifyData+16,digest,TLS_SHA1_FINISHED_SIZE)) M2C_FIELD(tls,s8 *,TLS_STATE)=TLS_STATE_ERROR;
    else M2C_FIELD(tls,s8 *,TLS_STATE)=TLS_STATE_FINISHED;
}

/* Increment by one the big-endian 64-bit integer that ends where end points,
 * adding to its last (least significant) byte first and carrying toward the
 * front; the counter wraps silently after eight bytes. */
void IncrementBe64(u8 *end) {
    s32 remaining;
    u8 *p;
    u8 byte;

    p = end;
    remaining = 8;
loop_1:
    p -= 1;
    byte = *p + 1;
    *p = byte;
    if (byte != 0) {
        return;
    }
    remaining -= 1;
    if (remaining == 0) {
        return;
    }
    goto loop_1;
}

/* RC4-decrypt a record's payload with the channel's incoming cipher state
 * (TLS_RC4_IN) and return the payload length. */
s32 TlsDecryptRecord(u8 *channel, u8 *data, s32 length) {
    M2C_UNK RC4_Crypt(u8 *, u8 *, s32);
    RC4_Crypt(channel + TLS_RC4_IN, data, length);
    return length;
}

/* Verifies the digest of a message received on a comm channel: the payload is already RC4-decrypted by TlsDecryptRecord, then the channel's MD5 (type 4, ctx +0x3FC) or SHA1 (type 5, ctx +0x348) is run twice - key+pad, then key+pad+counter+message - and the result compared with the digest stored at the end of the payload. On mismatch the channel state (+0x455) becomes 9; the channel counter (+0x2EC) is bumped and the message length without the digest is returned. */
s32 TlsVerifyRecordMac(void *channel, u8 *msg) {
    M2C_UNK MI_CpuFill8();
    M2C_UNK MD5_Init();
    M2C_UNK MD5_Update();
    M2C_UNK MD5_Final();
    M2C_UNK SHA1_Init();
    M2C_UNK SHA1_Update();
    M2C_UNK SHA1_Final();
    M2C_UNK RC4_Crypt();
    u8 digest[20];
    u8 pad[0x30];
    s32 dataLen;
    s32 digestSize;
    u16 temp_r0;

    dataLen = TlsDecryptRecord((s32)channel,(s32)(msg+5),(msg[3] << 8) + msg[4]);
    switch (M2C_FIELD(channel, u16 *, TLS_HASH_ALGORITHM)) {
    case TLS_HASH_MD5:
        dataLen -= 16;
        msg[3]=dataLen>>8;msg[4]=dataLen;
        MD5_Init((u8 *)channel + TLS_MD5_CTX);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, M2C_FIELD(channel, void **, TLS_MAC_KEY_IN), 0x10);
        MI_CpuFill8(pad, TLS_HMAC_IPAD, TLS_MD5_PAD_SIZE);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, pad, TLS_MD5_PAD_SIZE);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, (u8 *)channel + TLS_SEQ_IN, 8);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, msg, 1);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, msg + 3, dataLen + 2);
        MD5_Final((u8 *)channel + TLS_MD5_CTX, digest);
        MD5_Init((u8 *)channel + TLS_MD5_CTX);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, M2C_FIELD(channel, void **, TLS_MAC_KEY_IN), 0x10);
        MI_CpuFill8(pad, TLS_HMAC_OPAD, TLS_MD5_PAD_SIZE);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, pad, TLS_MD5_PAD_SIZE);
        MD5_Update((u8 *)channel + TLS_MD5_CTX, digest, 0x10);
        MD5_Final((u8 *)channel + TLS_MD5_CTX, digest);
        digestSize=16;
        break;
    case TLS_HASH_SHA1:
        dataLen -= 20;
        msg[3]=dataLen>>8;msg[4]=dataLen;
        SHA1_Init((u8 *)channel + TLS_SHA1_CTX);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, M2C_FIELD(channel, void **, TLS_MAC_KEY_IN), 0x14);
        MI_CpuFill8(pad, TLS_HMAC_IPAD, TLS_SHA1_PAD_SIZE);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, pad, TLS_SHA1_PAD_SIZE);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, (u8 *)channel + TLS_SEQ_IN, 8);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, msg, 1);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, msg + 3, dataLen + 2);
        SHA1_Final((u8 *)channel + TLS_SHA1_CTX, digest);
        SHA1_Init((u8 *)channel + TLS_SHA1_CTX);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, M2C_FIELD(channel, void **, TLS_MAC_KEY_IN), 0x14);
        MI_CpuFill8(pad, TLS_HMAC_OPAD, TLS_SHA1_PAD_SIZE);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, pad, TLS_SHA1_PAD_SIZE);
        SHA1_Update((u8 *)channel + TLS_SHA1_CTX, digest, 0x14);
        SHA1_Final((u8 *)channel + TLS_SHA1_CTX, digest);
        digestSize=20;
        break;
    }
    if(ByteCompareN(msg+5+dataLen,digest,digestSize))M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_ERROR;
    IncrementBe64((u8 *)channel + TLS_SEQ_IN + 8);
    return dataLen+5;
}

/* Appends the HMAC of a TLS record to its payload: runs the keyed MD5 (hash
 * algorithm 4) or SHA1 (5) over the record and writes the digest after the
 * current payload, then updates the record length, RC4-encrypts the record and
 * bumps the outgoing sequence number. Returns the record length. */
s32 TlsAppendRecordMac(void *channel, u8 *msg) {
    M2C_UNK MI_CpuFill8();
    M2C_UNK MD5_Init();
    M2C_UNK MD5_Update();
    M2C_UNK MD5_Final();
    M2C_UNK SHA1_Init();
    M2C_UNK SHA1_Update();
    M2C_UNK SHA1_Final();
    M2C_UNK RC4_Crypt();
    u8 pad[0x30];
    void *payload;
    s32 length;
    u16 hashAlgorithm;

    hashAlgorithm = *(u16 *)((u8 *)channel + TLS_HASH_ALGORITHM);
    payload = msg + 5;
    length = (msg[3] << 8) + msg[4];
    switch (hashAlgorithm) {
    case TLS_HASH_MD5:
        MD5_Init(channel + TLS_MD5_CTX);
        MD5_Update(channel + TLS_MD5_CTX, *(void **)((u8 *)channel + TLS_MAC_KEY_OUT), 0x10);
        MI_CpuFill8(pad, TLS_HMAC_IPAD, 0x30);
        MD5_Update(channel + TLS_MD5_CTX, pad, 0x30);
        MD5_Update(channel + TLS_MD5_CTX, channel + TLS_SEQ_OUT, 8);
        MD5_Update(channel + TLS_MD5_CTX, msg, 1);
        MD5_Update(channel + TLS_MD5_CTX, msg + 3, length + 2);
        MD5_Final(channel + TLS_MD5_CTX, (u8 *)payload + length);
        MD5_Init(channel + TLS_MD5_CTX);
        MD5_Update(channel + TLS_MD5_CTX, *(void **)((u8 *)channel + TLS_MAC_KEY_OUT), 0x10);
        MI_CpuFill8(pad, TLS_HMAC_OPAD, 0x30);
        MD5_Update(channel + TLS_MD5_CTX, pad, 0x30);
        MD5_Update(channel + TLS_MD5_CTX, (u8 *)payload + length, 0x10);
        MD5_Final(channel + TLS_MD5_CTX, (u8 *)payload + length);
        length += 0x10;
        break;
    case TLS_HASH_SHA1:
        SHA1_Init(channel + TLS_SHA1_CTX);
        SHA1_Update(channel + TLS_SHA1_CTX, *(void **)((u8 *)channel + TLS_MAC_KEY_OUT), 0x14);
        MI_CpuFill8(pad, TLS_HMAC_IPAD, 0x28);
        SHA1_Update(channel + TLS_SHA1_CTX, pad, 0x28);
        SHA1_Update(channel + TLS_SHA1_CTX, channel + TLS_SEQ_OUT, 8);
        SHA1_Update(channel + TLS_SHA1_CTX, msg, 1);
        SHA1_Update(channel + TLS_SHA1_CTX, msg + 3, length + 2);
        SHA1_Final(channel + TLS_SHA1_CTX, (u8 *)payload + length);
        SHA1_Init(channel + TLS_SHA1_CTX);
        SHA1_Update(channel + TLS_SHA1_CTX, *(void **)((u8 *)channel + TLS_MAC_KEY_OUT), 0x14);
        MI_CpuFill8(pad, TLS_HMAC_OPAD, 0x28);
        SHA1_Update(channel + TLS_SHA1_CTX, pad, 0x28);
        SHA1_Update(channel + TLS_SHA1_CTX, (u8 *)payload + length, 0x14);
        SHA1_Final(channel + TLS_SHA1_CTX, (u8 *)payload + length);
        length += 0x14;
        break;
    }
    msg[3] = (u8)(length >> 8);
    msg[4] = (u8)length;
    RC4_Crypt(channel + TLS_RC4_OUT, msg + 5, length);
    IncrementBe64(channel + TLS_SEQ_OUT + 8);
    return length + 5;
}

/* Read exactly `length` bytes from `connection` into `dest`: copy each received
 * chunk (no more than is still missing), consume it and repeat; returns -1 when
 * the connection stops delivering data. */
s32 ReceiveExactBytes(s32 dest, u32 length, M2C_UNK connection) {
    M2C_UNK MI_CpuCopy8(s32, s32, u32);
    s32 PeekReceivedData(u32 *, M2C_UNK);
    M2C_UNK ConsumeReceivedData(u32, M2C_UNK);
    u32 available;
    s32 chunk;
    s32 writePtr;
    u32 remaining;

    writePtr = dest;
    remaining = length;
loop_1:
    chunk = PeekReceivedData(&available, connection);
    if (available == 0) {
        return -1;
    }
    if (available > remaining) {
        available = remaining;
    }
    MI_CpuCopy8(chunk, writePtr, available);
    ConsumeReceivedData(available, connection);
    remaining -= available;
    writePtr += available;
    if ((s32) remaining <= 0) {
        return 0;
    }
    goto loop_1;
}

/* Feed a handshake message into both transcript hashes, SHA1 and MD5. */
void TlsUpdateHandshakeHash(u8 *channel, void *data, u32 length) {
    M2C_UNK SHA1_Update();
    M2C_UNK MD5_Update();

    SHA1_Update(channel + TLS_TRANSCRIPT_SHA1, data, length);
    MD5_Update(channel + TLS_TRANSCRIPT_MD5, data, length);
}

/* Dispatches one record buffer received on a TLS connection: decrypts it if the
 * handshake already switched ciphers, then handles change-cipher-spec, alert,
 * handshake and application-data records.  The buffer is freed unless it is an
 * application-data record kept for the caller. */
void TlsProcessRecord(void *channel, void *msg) {
 M2C_UNK MI_CpuFill8(void *,s32,s32);
 M2C_UNK TlsProcessCertificate(void *,void *);
 M2C_UNK TlsProcessServerHello(void *,void *);
 M2C_UNK TlsProcessClientHello(void *,void *);
 
 extern void (*gFree[])(void *);
 u8 *payload; u32 remaining; s32 length; u8 state,contentType;
 state=M2C_FIELD(channel,u8 *,TLS_STATE);
 if(state==TLS_STATE_ERROR){gFree[0](msg);return;}
 remaining=(M2C_FIELD(msg,u8 *,3)<<8)+M2C_FIELD(msg,u8 *,4)+TLS_RECORD_HEADER;
 contentType=M2C_FIELD(msg,u8 *,0);
 if(((u8)(state+249)<=1 && contentType!=21)||(contentType==21 && remaining>7)){
 remaining=TlsVerifyRecordMac(channel,msg); state=M2C_FIELD(channel,u8 *,TLS_STATE);
 if(state==TLS_STATE_ERROR){gFree[0](msg);return;}
 }
 payload=(u8 *)msg+TLS_RECORD_HEADER;remaining-=TLS_RECORD_HEADER;
 switch(contentType){
  case TLS_CONTENT_CHANGE_CIPHER_SPEC:
  if(M2C_FIELD(channel,s32 *,TLS_MAC_KEY_IN)==0) M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_ERROR;
  else {MI_CpuFill8(channel+TLS_SEQ_IN,0,8);M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_CHANGE_CIPHER_SPEC;}
  break;
  case TLS_CONTENT_ALERT: if(payload[0]==2)M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_ERROR;break;
  case TLS_CONTENT_HANDSHAKE:
  do{
  s32 handshakeType=payload[0];
  length=((payload[1]<<16)+(payload[2]<<8))+payload[3];payload+=4;
  switch(handshakeType){
  case TLS_HANDSHAKE_CLIENT_HELLO: if(M2C_FIELD(channel,u8 *,TLS_SERVER_SIDE)!=0 && state==0)TlsProcessClientHello(channel,payload);break;
  case TLS_HANDSHAKE_CLIENT_KEY_EXCHANGE:TlsProcessClientKeyExchange(channel,(M2C_UNK)payload);break;
  case TLS_HANDSHAKE_SERVER_HELLO:TlsProcessServerHello(channel,payload);break;
  case TLS_HANDSHAKE_CERTIFICATE:TlsProcessCertificate(channel,payload);M2C_FIELD(channel,u8 *,TLS_CLIENT_CERT_REQUESTED)=0;break;
  case TLS_HANDSHAKE_CERTIFICATE_REQUEST:M2C_FIELD(channel,u8 *,TLS_CLIENT_CERT_REQUESTED)=1;break;
  case TLS_HANDSHAKE_SERVER_HELLO_DONE:M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_SERVER_HELLO_DONE;break;
  case TLS_HANDSHAKE_FINISHED:TlsProcessFinished(channel,(M2C_UNK)payload);break;
  default:M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_ERROR;break;
  }
  TlsUpdateHandshakeHash(channel,payload-4,length+4);payload+=length;remaining-=length+4;
  if(remaining==0)break;
  state=M2C_FIELD(channel,u8 *,TLS_STATE);
  }while(state!=TLS_STATE_ERROR);
  break;
  case TLS_CONTENT_APPLICATION_DATA:
  M2C_FIELD(channel,void **,TLS_PENDING_RECORD)=msg;
  M2C_FIELD(channel,s32 *,TLS_PENDING_READ)=TLS_RECORD_HEADER;
  M2C_FIELD(channel,u32 *,TLS_PENDING_SIZE)=remaining+TLS_RECORD_HEADER;
  M2C_FIELD(channel,u8 *,TLS_PENDING_KEEP)=1;return;
  default:M2C_FIELD(channel,u8 *,TLS_STATE)=TLS_STATE_ERROR;break;
  }
 gFree[0](msg);
}

/* Reads one record from a connection's transport and processes it: an
 * SSLv2-format client hello at handshake start fills the client random, any
 * other record is read in full and dispatched by content type.  Returns the
 * resulting TLS state. */
s32 TlsReadRecord(void *transport) {
    M2C_UNK PeekReceivedData(u32 *, M2C_UNK);
    M2C_UNK ConsumeReceivedData(u32, M2C_UNK);
    void TlsProcessClientHelloSslV2(u8 *, u8 *);
    void TlsProcessRecord(void *, void *);
    extern void *(*gAlloc)(s32);
    extern void (*gFree[])(void *);
    void *channel;
    u8 *chunk;
    u8 *record;
    u32 size;

    channel = M2C_FIELD(transport, void **, 0xC);
    for (;;) {
        chunk = (u8 *)PeekReceivedData(&size, transport);
        if (size == 0) {
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            return TLS_STATE_ERROR;
        }
        if (size >= TLS_RECORD_HEADER) {
            break;
        }
    }
    if (chunk[0] == 0x80) {
        if (M2C_FIELD(channel, u8 *, TLS_SERVER_SIDE) != 0 && M2C_FIELD(channel, u8 *, TLS_STATE) == 0) {
            size = chunk[1];
            ConsumeReceivedData(2, transport);
            record = (u8 *)gAlloc(size);
            if (record == 0) {
                M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
                return TLS_STATE_ERROR;
            }
            if (ReceiveExactBytes((s32)record, size, transport) != 0 || record[0] != 1) {
                M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            } else {
                TlsProcessClientHelloSslV2(channel, record + 1);
            }
            TlsUpdateHandshakeHash(channel, record, size);
            gFree[0](record);
        } else {
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
        }
    } else {
        size = (chunk[3] << 8) + chunk[4] + TLS_RECORD_HEADER;
        if (size > TLS_MAX_RECORD + TLS_RECORD_HEADER) {
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            return TLS_STATE_ERROR;
        }
        record = (u8 *)gAlloc(size);
        if (record == 0) {
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            return TLS_STATE_ERROR;
        }
        if (ReceiveExactBytes((s32)record, size, transport) != 0) {
            gFree[0](record);
            M2C_FIELD(channel, u8 *, TLS_STATE) = TLS_STATE_ERROR;
            return TLS_STATE_ERROR;
        }
        TlsProcessRecord(channel, record);
    }
    return M2C_FIELD(channel, u8 *, TLS_STATE);
}

/* Generates len bytes of cryptographically mixed random data: the 20-byte SHA1
 * entropy pool is re-hashed (with interrupts disabled) whenever the current
 * digest runs out, the new digest is folded back into the pool with a
 * big-endian carry add, and zero bytes are skipped so the stream never stalls.
 * On first use the pool is seeded from a 64-bit multiply-add state. */
void GenerateRandomBytes(u8 *dst,s32 len){
M2C_UNK SHA1_Init(void*);s32 OS_DisableInterrupts(void);M2C_UNK OS_RestoreInterrupts(s32);M2C_UNK SHA1_Update();void SHA1_FinalZeroPadded(void*,void*);void Random_AddEntropy(M2C_UNK*,s32);
extern s8 gTlsRandomState;extern u64 gRandomSeedState[3];extern M2C_UNK gRandomEntropyPool;extern u8 gRandomEntropyPoolEnd;
u8 sha1Ctx[92],digest[20];u32 seed; s32 written,index,irq,j;u32 carry,total;u8 *poolPtr,*digestPtr;
if(!*(u8*)&gTlsRandomState){gRandomSeedState[0]=gRandomSeedState[1]*gRandomSeedState[0]+gRandomSeedState[2];seed=gRandomSeedState[0]>>32;Random_AddEntropy((M2C_UNK*)&seed,4);}
written=0;index=20;
while(written<len){
if(index==20){
SHA1_Init(sha1Ctx);irq=OS_DisableInterrupts();SHA1_Update(sha1Ctx,&gRandomEntropyPool,20);SHA1_FinalZeroPadded(sha1Ctx,digest);
carry=1;j=19;poolPtr=&gRandomEntropyPoolEnd;digestPtr=digest+19;
for(;j>=0;j--){total=carry+(*poolPtr+*digestPtr--);*poolPtr--=total;carry=total>>8;}
seed=total;OS_RestoreInterrupts(irq);index=0;
}
{u8 c=digest[index++];if(c)dst[written++]=c;}
}
}

/* Fold `length` bytes of fresh entropy into the 20-byte SHA1 random pool: hash
 * the old pool together with the new bytes, store the digest back into the pool
 * (with interrupts off so the pool cannot be read mid-update), then mark the
 * generator as seeded. */
void Random_AddEntropy(M2C_UNK *entropy, s32 length) {
    s32 OS_DisableInterrupts(void);
    M2C_UNK OS_RestoreInterrupts(s32);
    M2C_UNK SHA1_Init(void *);
    M2C_UNK SHA1_Update();
    M2C_UNK SHA1_Final(void *, void *);
    extern s8 gTlsRandomState;
    extern M2C_UNK gRandomEntropyPool;
    u8 hashContext[0x5C];
    s32 irqState;

    SHA1_Init(hashContext);
    irqState = OS_DisableInterrupts();
    SHA1_Update(hashContext, &gRandomEntropyPool, 20);
    SHA1_Update(hashContext, entropy, length);
    SHA1_Final(hashContext, &gRandomEntropyPool);
    OS_RestoreInterrupts(irqState);
    gTlsRandomState = 1;
}

