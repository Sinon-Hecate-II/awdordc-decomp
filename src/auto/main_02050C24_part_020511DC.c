/* Split from main_02050C24.c; original range 0x020511DC–0x02051580. */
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
s32 func_020511dc(void *a, void *b) {
    M2C_UNK GenerateRandomString(M2C_UNK, M2C_UNK);
    u32 StringLength(void *);
    M2C_UNK Md5Hex(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK StringFormat(M2C_UNK, M2C_UNK, ...);
    M2C_UNK gpiFindBuddyByNickEmail(void **, M2C_UNK, M2C_UNK, M2C_UNK *);
    M2C_UNK gpiAppendStringField(void **, void *, M2C_UNK *);
    M2C_UNK gpiAppendIntField(void **, void *, M2C_UNK);
    extern M2C_UNK gGpiConnectIdentityFormat, gGpiConnectProofFormat, gGpiConnectProofSpaces, data_020fe480, gGpiConnectChallengeKey, data_020fe494, gGsKeyUniqueNick, data_020fe4b0, data_020fe4b8, gGpiConnectUserIdKey, gGpiConnectProfileIdKey, data_020fe4d4, data_020fe4e0, data_020fe4ec, gGsKeyProductId, gGsKeyGameName, gGsKeyNamespaceId, gGsKeyId1, gGsKeyFinal, gServiceNameBuffer;
    void **pa = (void **)a;
    void *session = *pa;
    char *r5 = (char *)b;
    register char *r7;
    u32 length;
    void *sp10;
    char digest[0x21];
    char response[0x200];
    char buf1[0x52];
    char *identity;
    GenerateRandomString((M2C_UNK)(r5 + 0x80), 0x20);
    r7 = r5[0x1c2] ? r5 + 0x1c2 : (char *)session + 0x177;
    length = StringLength(r7);
    Md5Hex((M2C_UNK)r7, length, (M2C_UNK)(r5 + 0xa1));
    if (r5[0xc2]) {
        identity = r5 + 0xc2;
    } else if (((char *)session)[0x12f]) {
        identity = (char *)session + 0x2f + 0x100;
    } else {
        StringFormat((M2C_UNK)buf1, (M2C_UNK)&gGpiConnectIdentityFormat, (char *)session + 0x110, (char *)session + 0x144);
        identity = buf1;
    }
    StringFormat((M2C_UNK)response, (M2C_UNK)&gGpiConnectProofFormat, r5 + 0xa1, &gGpiConnectProofSpaces, identity, r5 + 0x80, r5, r5 + 0xa1);
    length = StringLength(response);
    Md5Hex((M2C_UNK)response, length, (M2C_UNK)digest);
    if (*((M2C_UNK *)((char *)session + 0x100)) != 0) {
        gpiFindBuddyByNickEmail(pa, (M2C_UNK)((char *)session + 0x110), (M2C_UNK)((char *)session + 0x144), (M2C_UNK *)&sp10);
        if (sp10 != 0) {
            M2C_FIELD(session, M2C_UNK *, 0x19c) = M2C_FIELD(sp10, M2C_UNK *, 0x4);
            M2C_FIELD(session, M2C_UNK *, 0x1a0) = M2C_FIELD(sp10, M2C_UNK *, 0x0);
        }
    }
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe480);
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGpiConnectChallengeKey);
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK *)(r5 + 0x80));
    if ((signed char) r5[0xc2] != 0) {
        gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe494);
        gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK *)(r5 + 0xc2));
    } else {
        if ((signed char) ((char *)session)[0x100 + 0x2f] != 0) {
            gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGsKeyUniqueNick);
            gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK *)((char *)session + 0x12f));
        } else {
            gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe4b0);
            gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK *)((char *)session + 0x110));
            gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe4b8);
            gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK *)((char *)session + 0x144));
        }
    }
    if (M2C_FIELD(session, M2C_UNK *, 0x19c) != 0) {
        gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGpiConnectUserIdKey);
        gpiAppendIntField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK)M2C_FIELD(session, M2C_UNK *, 0x19c));
    }
    if (M2C_FIELD(session, M2C_UNK *, 0x1a0) != 0) {
        gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGpiConnectProfileIdKey);
        gpiAppendIntField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK)M2C_FIELD(session, M2C_UNK *, 0x1a0));
    }
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe4d4);
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK *)digest);
    if (M2C_FIELD(session, M2C_UNK *, 0x10c) == 1) {
        gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe4e0);
        gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &data_020fe4ec);
        {
            u16 low = (u16)M2C_FIELD(session, M2C_UNK *, 0x208);
            u16 out = ((low >> 8) & 0xff) | ((low << 8) & 0xff00);
            gpiAppendIntField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK)((s16)out));
        }
    }
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGsKeyProductId);
    gpiAppendIntField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK)M2C_FIELD(session, M2C_UNK *, 0x46c));
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGsKeyGameName);
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gServiceNameBuffer);
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGsKeyNamespaceId);
    gpiAppendIntField(pa, (void *)((char *)session + 0x1f4), (M2C_UNK)M2C_FIELD(session, M2C_UNK *, 0x470));
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGsKeyId1);
    gpiAppendStringField(pa, (void *)((char *)session + 0x1f4), &gGsKeyFinal);
    return 0;
}
#pragma opt_common_subs reset
#pragma push
#pragma opt_propagation off
/* Builds the GameSpy "newuser" request: encrypts the password and (if given)
   the CD key with the gspy keystream and base64, then appends all profile
   fields (email, nick, ids, game name...) to the outgoing request buffer. */
s32 SendNewUserProfile(void **conn, void *params);
#pragma pop
