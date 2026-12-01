/* Split from main_0205E95C.c; original range 0x0205E95C–0x0205EC0C. */
#include "common.h"
#include "qr2.h"

typedef struct { u8 v[4]; } ByteQuad;
typedef struct { u8 v[2]; } BytePair;
typedef struct { u8 bytes[256]; s32 count; } NetworkFieldList;
extern s32 gLocalIpCount;
extern u8 gLocalIps[5][4];
extern u8 gBroadcastAddressText[16];
extern u8 sQr2ConnectTargetMagic[8];

void Qr2_CheckTimeouts(void *arg0) {
    /* Check connection timeouts and retry/reset state as needed. */
    M2C_UNK Qr2_SendKeepAlive(void *);
    extern M2C_UNK data_020ffa08;
    s32 retryCount;
    u32 lastActivity;
    u32 now;

    now = GetSystemTickMilliseconds();
    if (M2C_FIELD(arg0, s32 *, 0) == -1) {
        return;
    }
    retryCount = M2C_FIELD(arg0, s32 *, 0xB8);
    if ((retryCount > 0) && ((u32) (now - M2C_FIELD(arg0, u32 *, 0xAC)) > 0x2710U)) {
        if (retryCount >= 4) {
            M2C_FIELD(arg0, s32 *, 0xB8) = 0;
            M2C_FIELD(arg0, M2C_UNK (**)(M2C_UNK, M2C_UNK *, s32), 0x9C)(5, &data_020ffa08, M2C_FIELD(arg0, s32 *, 0x10C));
            return;
        }
        Qr2_SendState(arg0, 3);
        M2C_FIELD(arg0, s32 *, 0xB8) = (s32) (M2C_FIELD(arg0, s32 *, 0xB8) + 1);
        goto block_14;
    }
    if ((M2C_FIELD(arg0, s32 *, 0xB4) != 0) && ((u32) (now - M2C_FIELD(arg0, u32 *, 0xAC)) > 0x2710U)) {
        Qr2_SendState(arg0, 1);
    } else {
        lastActivity = M2C_FIELD(arg0, u32 *, 0xAC);
        if (((u32) (now - lastActivity) > 0xEA60U) || (lastActivity == 0) || (now < lastActivity)) {
            Qr2_SendState(arg0, 0);
        }
    }
block_14:
    if ((u32) (now - M2C_FIELD(arg0, s32 *, 0xB0)) <= 0x4E20U) {
        return;
    }
    Qr2_SendKeepAlive(arg0);
}

/* Report to the master that a QR2 connection's state changed: when a state query
 * went out less than ten seconds ago, only mark the state dirty so the next poll
 * sends it, otherwise send the state change now and clear the dirty flag.  A NULL
 * argument means the current global connection. */
void Qr2_StateChanged(void *qr2) {
    s32 GetSystemTickMilliseconds();
    M2C_UNK Qr2_SendState(void *, M2C_UNK);
    extern void *gQr2Connection;

    if (qr2 == NULL) {
        qr2 = gQr2Connection;
    }
    if (M2C_FIELD(qr2, s32 *, QR2_REPORT_TO_MASTER) == 0) {
        return;
    }
    if ((u32) (GetSystemTickMilliseconds() - M2C_FIELD(qr2, s32 *, QR2_LAST_SENT)) < QR2_STATE_MIN_INTERVAL_MS) {
        M2C_FIELD(qr2, s32 *, QR2_STATE_DIRTY) = 1;
        return;
    }
    Qr2_SendState(qr2, QR2_STATE_CHANGED);
    M2C_FIELD(qr2, s32 *, QR2_STATE_DIRTY) = 0;
}

/* Tear down a QR2 connection: report the final state to the master, close its
 * socket and release its receive buffer, then free the record itself - unless
 * it is the static default record, which is never freed.  A NULL record means
 * the current global connection. */
void Qr2_DestroyConnection(void *qr2) {
    extern void *gQr2Connection;
    extern M2C_UNK gQr2DefaultConnection;
    void ghiCloseSocket(s32, s32);
    void GpiCleanupNoop(s32);
    void gpiFree(void *);
    if (!qr2) qr2 = gQr2Connection;
    if (M2C_FIELD(qr2, s32 *, QR2_REPORT_TO_MASTER)) Qr2_SendState(qr2, QR2_STATE_FINAL);
    if (M2C_FIELD(qr2, s32 *, QR2_SOCKET) != -1 && M2C_FIELD(qr2, s32 *, QR2_RECV_BUFFER)) {
        ghiCloseSocket(M2C_FIELD(qr2, s32 *, QR2_SOCKET), M2C_FIELD(qr2, s32 *, QR2_RECV_BUFFER));
    }
    M2C_FIELD(qr2, s32 *, QR2_SOCKET) = -1;
    M2C_FIELD(qr2, s32 *, QR2_LAST_SENT) = 0;
    if (M2C_FIELD(qr2, s32 *, QR2_RECV_BUFFER)) GpiCleanupNoop(M2C_FIELD(qr2, s32 *, QR2_RECV_BUFFER));
    if (qr2 == &gQr2DefaultConnection) return;
    gpiFree(qr2);
}

#pragma optimization_level 2
#pragma opt_cond_exec off
/* Append the key id `keyId` to a collected key-id list: a list takes at most
 * QR2_KEY_LIST_MAX_IDS ids and only ids 1..QR2_KEY_LIST_MAX_IDS are kept, so a
 * list that is full or an id out of range leaves the list unchanged. */
void Qr2AppendKeyId(u8 *keyList, s32 keyId) {
    s32 count = M2C_FIELD(keyList, s32 *, QR2_KEY_LIST_COUNT);
    if (count >= QR2_KEY_LIST_MAX_IDS) return;
    if (keyId < 1 || keyId > QR2_KEY_LIST_MAX_IDS) return;
    M2C_FIELD(keyList, s32 *, QR2_KEY_LIST_COUNT) = count + 1;
    keyList[count] = (u8)keyId;
}
#pragma opt_cond_exec reset
#pragma optimization_level reset
/* Format `value` as decimal text and append it to the QR2 query string `query`. */
void Qr2AppendInt(void *query, M2C_UNK value) {
    void Qr2AppendString(void *, M2C_UNK *);
    void StringFormat(void *, void *, M2C_UNK, ...);
    extern M2C_UNK gQr2IntFormat;
    u8 buf[20];

    StringFormat(buf, &gQr2IntFormat, value);
    Qr2AppendString(query, (M2C_UNK *)buf);
}

/* Appends the NUL-terminated `text` to a QR2 query string (its used length kept
   at QR2_QUERY_COUNT): the string is truncated so the query never exceeds
   QR2_QUERY_SIZE bytes, and the buffer stays NUL-terminated. */
void Qr2AppendString(void *query, M2C_UNK *text) {
    s32 StringLength(void *); void MemCopy(void *, void *, s32);
    s32 n = StringLength(text) + 1;
    s32 used = M2C_FIELD(query, s32 *, QR2_QUERY_COUNT);
    if (n > QR2_QUERY_SIZE - used) n = QR2_QUERY_SIZE - used;
    if (!n) return;
    MemCopy((u8 *)query + used, text, n);
    M2C_FIELD(query, s32 *, QR2_QUERY_COUNT) += n;
    ((u8 *)query)[M2C_FIELD(query, s32 *, QR2_QUERY_COUNT) - 1] = 0;
}

#pragma opt_common_subs off
void RefreshLocalIps(void);
#pragma opt_common_subs reset
/* Fills a socket address (family AF_INET, `port` byte-swapped to network order,
 * IPv4 address) for `hostname`: a NULL name means address 0 (INADDR_ANY), dotted
 * numeric text is parsed by ghiInetAddr, anything else goes through the blocking
 * resolver ghiResolveHostname - except the broadcast address "255.255.255.255",
 * which is kept as-is instead of being resolved.  Optionally hands back the
 * resolver's host record.  Returns 0 when the name does not resolve. */
s32 ResolveHostAddress(s32 hostname,s32 port,void *addr,void **hostEntryOut);

/* Swap the two bytes that `first` and `second` point to. */
void SwapBytes(u8 *first, u8 *second);

/* The standard base64 character for the six-bit value `value`: A-Z for 0..25,
 * a-z for 26..51, 0-9 for 52..61, then '+' and '/'; anything else maps to 0. */
u8 Base64EncodeChar(u32 value);

/* Base64-encode `count` bytes from `src_void` into `dst_void`, QR2 style:
   every 3-byte group (zero padded when the input runs out) becomes 4 six-bit
   values, each mapped through the standard alphabet by Base64EncodeChar.
   No '=' padding is emitted; the result is NUL-terminated. */
void Base64EncodeRaw(void *src_void, s32 count, void *dst_void);

/* The GameSpy QR2 stream cipher: build a 256-byte permutation from `keySeed`,
 * then XOR `dataBuffer` with the keystream it generates (the same step encrypts
 * and decrypts).  Used on the state string of a state reply, keyed by the
 * connection's secret key. */
void Qr2CryptStateString(void *keySeed, s32 keyLength, void *dataBuffer, s32 dataLength);

/* Start a QR2 query in `query`: its packet type, then the 4-byte request id it
 * answers, with the query length left at those five bytes. */
void Qr2InitQuery(u8 *query, s8 type, ByteQuad *requestId);

/* Appends another player's state string to a state reply: the string must be 1 to
   65 bytes with a terminating NUL, so it is copied out and ciphered with the QR2
   state-string cipher keyed by the connection's secret key, then base64-encoded
   into the reply buffer and the reply length moved past it. */
void Qr2_AppendStateString(void *qr2, void *reply, s8 *state, s32 length);

/* GameSpy QR2: parse the master's public-address reply, which packs the address
   in network byte order and the port as hex ("%08X%04X"), convert the address
   to host order and, when it differs from the cached one, store it and tell the
   application through its public-address callback. */
void Qr2_ParsePublicAddress(void *qr2, M2C_UNK text);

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

