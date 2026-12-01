/* Split from main_02050C24.c; original range 0x02051580–0x0205180C. */
#include "common.h"

#pragma opt_propagation off
/* gpiStartConnect (gpiConnect.c): open the sockets of a new gpi connection.
 * Without a firewall, a local socket is created, made non-blocking, bound to an
 * ephemeral port and its port kept for NAT negotiation.  Then the server socket
 * is created and made non-blocking, the connection manager host name
 * (gpcm.gs.nintendowifi.net) resolved, and the socket connected to the
 * master's GameSpy port.  A failed socket call stores the connection's network
 * error and reports it as fatal.  On success the connection enters the
 * connecting state and the operation is marked as running. */
s32 gpiStartConnect(void **connectionPtr, void *operation);
/* Prepare a GPI connection: store the login profile strings (nick, unique nick,
   email, lowercased, password) and an optional peer name/token/CD key in a new
   connection object, then create its operation and open the sockets. */
s32 gpiStartConnection(void **conn, s8 *nick, s8 *uniqnick, s8 *email, s8 *password, s8 *peerNick, s8 *peerUniqNick, s8 *cdKey, s32 firewall, s32 newUser, s32 completionFlag, s32 callback, s32 callbackParam);

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_020511dc(void *a, void *b);
#pragma opt_common_subs reset
#pragma push
#pragma opt_propagation off
/* Builds the GameSpy "newuser" request: encrypts the password and (if given)
   the CD key with the gspy keystream and base64, then appends all profile
   fields (email, nick, ids, game name...) to the outgoing request buffer. */
s32 SendNewUserProfile(void **conn, void *params) {
    M2C_UNK SeedRandom(s32);
    s8 RandomRange(M2C_UNK, M2C_UNK);
    M2C_UNK gpiAppendStringField(void **, void *, M2C_UNK *);
    M2C_UNK Base64Encode(s8 *, M2C_UNK *, u32, M2C_UNK);
    M2C_UNK gpiAppendIntField(void **, void *, s32);
    u32 StringLength(void *);

    extern M2C_UNK gGsKeyUniqueNick;
    extern M2C_UNK gGsKeyProductId;
    extern M2C_UNK gGsKeyGameName;
    extern M2C_UNK gGsKeyNamespaceId;
    extern M2C_UNK gGsKeyId1;
    extern M2C_UNK gGsKeyFinal;
    extern M2C_UNK gGsKeyNewUser;
    extern M2C_UNK gGsKeyEmail;
    extern M2C_UNK gGsKeyNick;
    extern M2C_UNK gGsKeyPasswordEnc;
    extern M2C_UNK gGsKeyCdKeyEnc;
    extern M2C_UNK gServiceNameBuffer;

    s8 passwordBytes[0x1F];
    s8 passwordEnc[0x2D];
    s8 cdkeyBytes[0x42];
    s8 cdkeyEnc[0x5A];

    void *session;
    register void *src2;
    u32 i;
    u32 cdkeyLen;
    s8 *q;
    u32 passwordLen;
    s8 *p;
    u32 j;
    s8 *src;
    s8 randByte;

    session = *conn;
    passwordLen = StringLength(session + 0x177);
    SeedRandom(0x79707367);
    i = 0;
    if (passwordLen > i) {
        p = passwordBytes;
        do {
            randByte = (s8)((s32 (*)(s32,s32))RandomRange)(0,0xFF);
            src = (s8 *)(session + i + 0x100);
            i += 1;
            *p = (s8)((s8)M2C_FIELD(src, s8 *, 0x77) ^ randByte);
            p += 1;
        } while (i < passwordLen);
    }
    passwordBytes[i] = 0;
    Base64Encode(passwordBytes, passwordEnc, passwordLen, 1);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyNewUser);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyEmail);
    gpiAppendStringField(conn, session + 0x1F4, session + 0x144);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyNick);
    gpiAppendStringField(conn, session + 0x1F4, session + 0x110);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyPasswordEnc);
    gpiAppendStringField(conn, session + 0x1F4, (M2C_UNK *)passwordEnc);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyProductId);
    gpiAppendIntField(conn, session + 0x1F4, M2C_FIELD(session, s32 *, 0x46C));
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyGameName);
    gpiAppendStringField(conn, session + 0x1F4, &gServiceNameBuffer);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyNamespaceId);
    gpiAppendIntField(conn, session + 0x1F4, M2C_FIELD(session, s32 *, 0x470));
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyUniqueNick);
    gpiAppendStringField(conn, session + 0x1F4, session + 0x12F);
    if (M2C_FIELD(params, s8 *, 0x2C2) != 0) {
        cdkeyLen = StringLength(params + 0x2C2);
        SeedRandom(0x79707367);
        j = 0;
        if (cdkeyLen > j) {
            q = cdkeyBytes;
            do {
                randByte = (s8)((s32 (*)(s32,s32))RandomRange)(0,0xFF);
                src2 = params + j + 0x200;
                j += 1;
                *q = (s8)((s8)M2C_FIELD(src2, s8 *, 0xC2) ^ randByte);
                q += 1;
            } while (j < cdkeyLen);
        }
        cdkeyBytes[j] = 0;
        Base64Encode(cdkeyBytes, (s8 *)cdkeyEnc, cdkeyLen, 1);
        gpiAppendStringField(conn, session + 0x1F4, &gGsKeyCdKeyEnc);
        gpiAppendStringField(conn, session + 0x1F4, (M2C_UNK *)cdkeyEnc);
    }
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyId1);
    gpiAppendStringField(conn, session + 0x1F4, &gGsKeyFinal);
    return 0;
}
#pragma pop
