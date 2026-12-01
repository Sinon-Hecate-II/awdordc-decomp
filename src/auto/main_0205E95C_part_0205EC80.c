/* Split from main_0205E95C.c; original range 0x0205EC80–0x0205F10C. */
#include "common.h"
#include "qr2.h"

typedef struct { u8 v[4]; } ByteQuad;
typedef struct { u8 v[2]; } BytePair;
typedef struct { u8 bytes[256]; s32 count; } NetworkFieldList;
extern s32 gLocalIpCount;
extern u8 gLocalIps[5][4];
extern u8 gBroadcastAddressText[16];
extern u8 sQr2ConnectTargetMagic[8];

void Qr2_CheckTimeouts(void *arg0);

/* Report to the master that a QR2 connection's state changed: when a state query
 * went out less than ten seconds ago, only mark the state dirty so the next poll
 * sends it, otherwise send the state change now and clear the dirty flag.  A NULL
 * argument means the current global connection. */
void Qr2_StateChanged(void *qr2);

/* Tear down a QR2 connection: report the final state to the master, close its
 * socket and release its receive buffer, then free the record itself - unless
 * it is the static default record, which is never freed.  A NULL record means
 * the current global connection. */
void Qr2_DestroyConnection(void *qr2);

#pragma optimization_level 2
#pragma opt_cond_exec off
/* Append the key id `keyId` to a collected key-id list: a list takes at most
 * QR2_KEY_LIST_MAX_IDS ids and only ids 1..QR2_KEY_LIST_MAX_IDS are kept, so a
 * list that is full or an id out of range leaves the list unchanged. */
void Qr2AppendKeyId(u8 *keyList, s32 keyId);
#pragma opt_cond_exec reset
#pragma optimization_level reset
/* Format `value` as decimal text and append it to the QR2 query string `query`. */
void Qr2AppendInt(void *query, M2C_UNK value);

/* Appends the NUL-terminated `text` to a QR2 query string (its used length kept
   at QR2_QUERY_COUNT): the string is truncated so the query never exceeds
   QR2_QUERY_SIZE bytes, and the buffer stays NUL-terminated. */
void Qr2AppendString(void *query, M2C_UNK *text);

#pragma opt_common_subs off
void RefreshLocalIps(void);
#pragma opt_common_subs reset
/* Fills a socket address (family AF_INET, `port` byte-swapped to network order,
 * IPv4 address) for `hostname`: a NULL name means address 0 (INADDR_ANY), dotted
 * numeric text is parsed by ghiInetAddr, anything else goes through the blocking
 * resolver ghiResolveHostname - except the broadcast address "255.255.255.255",
 * which is kept as-is instead of being resolved.  Optionally hands back the
 * resolver's host record.  Returns 0 when the name does not resolve. */
s32 ResolveHostAddress(s32 hostname,s32 port,void *addr,void **hostEntryOut){s32 ghiInetAddr(s32);s32 StringCompare(s32,void *);void *ghiResolveHostname(s32);u16 hostPort=port;void *hostEntry=0;M2C_FIELD(addr,u8 *,1)=2;M2C_FIELD(addr,u16 *,2)=((u8)(hostPort>>8))|((hostPort<<8)&0xff00);if(!hostname)M2C_FIELD(addr,s32 *,4)=0;else M2C_FIELD(addr,s32 *,4)=ghiInetAddr(hostname);if(M2C_FIELD(addr,s32 *,4)==-1&&StringCompare(hostname,gBroadcastAddressText)){hostEntry=ghiResolveHostname(hostname);if(!hostEntry)return 0;M2C_FIELD(addr,s32 *,4)=**M2C_FIELD(hostEntry,s32 ***,12);}if(hostEntryOut)*hostEntryOut=hostEntry;return 1;}

/* Swap the two bytes that `first` and `second` point to. */
void SwapBytes(u8 *first, u8 *second) {
    u8 saved;

    saved = *first;
    *first = *second;
    *second = saved;
}

/* The standard base64 character for the six-bit value `value`: A-Z for 0..25,
 * a-z for 26..51, 0-9 for 52..61, then '+' and '/'; anything else maps to 0. */
u8 Base64EncodeChar(u32 value) {
    if (value < 26) return value + 65;
    if (value < 52) return value + 71;
    if (value < 62) return value - 4;
    if (value == 62) return 43;
    if (value == 63) return 47;
    return 0;
}

/* Base64-encode `count` bytes from `src_void` into `dst_void`, QR2 style:
   every 3-byte group (zero padded when the input runs out) becomes 4 six-bit
   values, each mapped through the standard alphabet by Base64EncodeChar.
   No '=' padding is emitted; the result is NUL-terminated. */
void Base64EncodeRaw(void *src_void, s32 count, void *dst_void) {
    u8 *src = (u8 *) src_void;
    u8 *dst = (u8 *) dst_void;
    u8 buf[3];
    u8 out[4];
    s32 i;
    s32 j;
    i = 0;
    if (count <= 0) goto end;
    for (;;) {
        j = 0;
        /* Fill one 3-byte group, zero-padding past the end of the input. */
        for (;;) {
            if (i < count) {
                buf[j] = *src++;
            } else {
                buf[j] = 0;
            }
            i++;
            j++;
            if (j > 2) break;
        }
        out[0] = (u8) (buf[0] >> 2);
        out[1] = (u8) (((buf[0] & 3) << 4) + (buf[1] >> 4));
        out[2] = (u8) (((buf[1] & 0x0f) << 2) + (buf[2] >> 6));
        out[3] = (u8) (buf[2] & 0x3f);
        j = 0;
        for (;;) {
            *dst++ = Base64EncodeChar(out[j]);
            j++;
            if (j > 3) break;
        }
        if (i >= count) break;
    }
end:
    *dst = 0;
}

/* The GameSpy QR2 stream cipher: build a 256-byte permutation from `keySeed`,
 * then XOR `dataBuffer` with the keystream it generates (the same step encrypts
 * and decrypts).  Used on the state string of a state reply, keyed by the
 * connection's secret key. */
void Qr2CryptStateString(void *keySeed, s32 keyLength, void *dataBuffer, s32 dataLength) {
    unsigned long long _s32_div_f(s32, s32);
    u8 sbox[256];
    u8 *key;
    u8 *data;
    s32 keyLen;
    s32 dataLen;
    s16 i;
    u8 keyIndex;
    u8 j;
    s16 dataIndex;
    u8 dataJ, dataK;
    u8 streamIndex;
    u8 *sboxPtr;

    key = (u8 *)keySeed;
    data = (u8 *)dataBuffer;
    keyLen = keyLength;
    dataLen = dataLength;

    for (i = 0; i < 256; i++) {
        sbox[i] = (u8)i;
    }

    keyIndex = 0;
    j = 0;
    sboxPtr = sbox;
    for (i = 0; i < 256; i++) {
        j = (u8)((*sboxPtr + key[keyIndex] + j) % 256);
        keyIndex = (u8)(_s32_div_f(keyIndex + 1, keyLen) >> 32);
        SwapBytes(sboxPtr, sbox + j);
        sboxPtr++;
    }

    dataJ = 0;
    dataK = 0;
    dataIndex = 0;
    if (dataIndex < dataLen) do {
        dataJ = (u8)((dataJ + data[dataIndex] + 1) % 256);
        dataK = (u8)((sbox[dataJ] + dataK) % 256);
        SwapBytes(sbox + dataJ, sbox + dataK);
        streamIndex = (u8)((sbox[dataJ] + sbox[dataK]) % 256);
        data[dataIndex] ^= sbox[streamIndex];
        dataIndex++;
    } while (dataIndex < dataLen);
}

/* Start a QR2 query in `query`: its packet type, then the 4-byte request id it
 * answers, with the query length left at those five bytes. */
void Qr2InitQuery(u8 *query, s8 type, ByteQuad *requestId) {
    query[0] = type;
    *(ByteQuad *)(query + 1) = *requestId;
    M2C_FIELD(query, s32 *, QR2_QUERY_COUNT) = QR2_QUERY_INIT_SIZE;
}

/* Appends another player's state string to a state reply: the string must be 1 to
   65 bytes with a terminating NUL, so it is copied out and ciphered with the QR2
   state-string cipher keyed by the connection's secret key, then base64-encoded
   into the reply buffer and the reply length moved past it. */
void Qr2_AppendStateString(void *qr2, void *reply, s8 *state, s32 length) {
    void StringCopy(void *, void *);
    s32 StringLength(void *);
    void Qr2CryptStateString(void *, s32, void *, s32);
    void Base64EncodeRaw(void *, s32, void *);
    s8 buf[QR2_STATE_STRING_MAX];

    if (length < 1) return;
    if (length > QR2_STATE_STRING_MAX) return;
    if (state[length - 1]) return;
    StringCopy(buf, state);
    Qr2CryptStateString((u8 *)qr2 + QR2_SECRET_KEY, StringLength((u8 *)qr2 + QR2_SECRET_KEY), buf, length - 1);
    Base64EncodeRaw(buf, length - 1, (u8 *)reply + M2C_FIELD(reply, s32 *, QR2_QUERY_COUNT));
    M2C_FIELD(reply, s32 *, QR2_QUERY_COUNT) += StringLength((u8 *)reply + M2C_FIELD(reply, s32 *, QR2_QUERY_COUNT)) + 1;
}

/* GameSpy QR2: parse the master's public-address reply, which packs the address
   in network byte order and the port as hex ("%08X%04X"), convert the address
   to host order and, when it differs from the cached one, store it and tell the
   application through its public-address callback. */
void Qr2_ParsePublicAddress(void *qr2, M2C_UNK text) {
    M2C_UNK StringScanf(M2C_UNK, M2C_UNK *, u32 *, s32 *);
    extern M2C_UNK sQr2PublicAddressFormat;
    u32 wireAddress; s32 portValue; u16 port; u32 address;
    StringScanf(text, &sQr2PublicAddressFormat, &wireAddress, &portValue);
    port = portValue;
    address = ((wireAddress << 24) & 0xff000000) | (((wireAddress << 8) & 0xff0000) | ((u8)(wireAddress >> 24) | ((wireAddress >> 8) & 0xff00)));
    wireAddress = address;
    if (address && port) {
        if (M2C_FIELD(qr2, u32 *, QR2_PUBLIC_IP) == address && M2C_FIELD(qr2, u16 *, QR2_PUBLIC_PORT) == port) return;
        M2C_FIELD(qr2, u32 *, QR2_PUBLIC_IP) = address;
        M2C_FIELD(qr2, u16 *, QR2_PUBLIC_PORT) = port;
        M2C_FIELD(qr2, M2C_UNK (**)(u32, u16, s32), QR2_CB_PUBLIC_ADDRESS)(wireAddress, port, M2C_FIELD(qr2, s32 *, QR2_CTX));
    }
}

#pragma push
#pragma opt_common_subs off
void Qr2AppendPlayerFieldGroup(M2C_UNK a0,M2C_UNK a1,M2C_UNK a2,s32 count,s32 listPtr);
#pragma pop
/* Append a player record's three field groups to a QR2 query string: the plain
 * "key\value" pairs, then the two indexed key groups (see Qr2AppendPlayerRecord). */
void Qr2AppendPlayerFields(M2C_UNK qr2Record, M2C_UNK query, s32 plainLength, s32 plainFields, s32 indexedLength, s32 indexedFields, s32 indexed2Length, s32 indexed2Fields);

/* Appends one player record to a QR2 query string.  A record is three
 * length-prefixed field lists: the plain "key\value" fields, then the two
 * indexed field groups.  A length of 0 means the group is empty and
 * QR2_FIELDS_ALL means "every key of the group", in which case no list
 * follows in the record. */
void Qr2AppendPlayerRecord(M2C_UNK qr2Record, void *query, u8 *record, s32 length);

/* Appends every key of one mode to a QR2 query string. mode 0 writes plain
 * "key\value" pairs, modes 1 and 2 write each indexed key "name%d" repeated by
 * the record's repeat count; the record's callbacks do the actual formatting. */
void Qr2AppendKeys(M2C_UNK qr2Record, void *query, M2C_UNK mode);

/* Build the final query for the master: start the buffer at a bare '\', append the
 * three key groups, then the sQr2FinalQueryTrailer marker.  The stored length at
 * QR2_QUERY_COUNT is left excluding the terminating NUL. */
void Qr2_AppendFinalQuery(M2C_UNK qr2, void *query);

#pragma opt_strength_reduction off
/* Handle the body of a peer-relayed QR2 message (a QR2_TYPE_PEER packet after
 * its 4-byte id): when it starts with the 6-byte connect-target magic followed by
 * a network-order IPv4 address, deliver that address (converted to host order)
 * to the state-changed callback; any other body goes to the receive-state
 * callback. */
void Qr2_HandlePeerPacket(void *qr2, void *packet, s32 bytes);
#pragma opt_strength_reduction reset
/* Remembers the request id of a just-received QR2 message: 1 when one of the
 * last QR2_RECENT_ID_COUNT ids is already `id` (a duplicate the caller drops),
 * 0 when the id was added to the ring at the next slot instead. */
s32 Qr2_RememberRequest(void *qr2,s32 id);

