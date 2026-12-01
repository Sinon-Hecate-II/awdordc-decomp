/* Split from main_02058CA4.c; original range 0x02059640–0x02059A04. */
#include "common.h"
#include "net_session.h"
typedef struct ByteBlock16 { u8 bytes[16]; } ByteBlock16;
/* XOR key is owned by the original data section; unused here. */

#pragma opt_common_subs off
/* Reads whatever the gpi info socket has pending into the module's receive
 * buffer (growing it as needed), then splits the buffer on \final\ and
 * dispatches each complete message; the unprocessed remainder is moved to the
 * front. Returns 0 when the connection is unusable, 1 otherwise. */
s32 gpiInfoReadSocket(void);
#pragma opt_common_subs reset
/* XOR `length` bytes at `buffer` in place with the gpi info message key, taking
 * the key bytes from the connection's cursor; when the cursor reaches the NUL
 * that ends the key it starts over at the key's first byte. */
void gpiXorInfoMessage(s8 *buffer, s32 length);

/* GameSpy gpi info string helper: find the field `key` in the server's
 * \key\value\ response, copy the value up to the next delimiter into one of the
 * two scratch banks (alternating so two results stay valid at once) and return
 * it, or NULL when the response has no such field. */
M2C_UNK *gpiGetInfoField(void *info, s8 *key);

/* Look up field `key` in the gpi info reply `info`, falling back to the shared
 * empty value gGpiEmptyValue when the reply has no such field. */
M2C_UNK *gpiGetInfoFieldOrEmpty(void *info, M2C_UNK *key);

/* Whether the given socket has data waiting to be received. */
s32 SocketHasPendingData(s32 socket);

/* Find the "\final\" terminator of a GameSpy gpi info message in a buffer of
   `size` bytes: return a pointer to its first backslash, or NULL when the
   buffer holds no terminator. */
s8 *gpiFindInfoMessageTerminator(s8 *buffer, s32 size);

/* Index of the first GPI profile record whose type, id and pid all match the
 * given values, or -1 when there is no profile list or no such record. */
s32 gpiFindProfileRecord(s32 profileType, s32 profileId, s32 pid);

/* Handle the server's reply to a \pauthr\ auth request: look the player's status
 * record up by pid, remember the reply's auth result on it and report it (with the
 * reply's optional \errmsg\ text) to the record's callback. */
void gpiHandleAuthReply(void *reply);

/* Handle the server's reply to a \getpidr\ request: find the buddy profile
 * record named by the reply's \lid\, store the reply's profile number on it and
 * report whether that number is positive to the record's callback. */
void gpiHandleGetPidReply(void *reply);

/* Handle the server's reply to a \getpdr\ profile-data request: find the
   player's auth-profile record, and report back its result and modified flag,
   with the optional \data\ payload and its length (0 when the reply has none). */
void gpiHandleGetProfileReply(void *arg0);

/* Handle the server's reply to a \setpdr\ profile-data update: find the info
 * profile record the reply names with its \lid\ and \pid\ fields, then report
 * the request's result and modified flag to the record's callback. */
void gpiHandleSetProfileReply(void *reply);

/* Handle one complete \final\-terminated gpi info message: terminate its text and
 * hand it to the parser for its command (\pauthr\, \getpidr\, \getpdr\, \setpdr\). */
void func_020592d8(s8 *arg0, s32 arg1);

/* Decrypt and dispatch complete \final\-terminated GameSpy info messages, preserving any incomplete tail. */
s32 gpiInfoProcessRecvData(s8 *buffer, s32 bytesAvailable);

/* Report a server update for profile record `profileIndex` (type and status
 * from the reply, plus the command's own arguments) to its registered
 * callback, then drop the record from the profile list. */
s32 gpiReportProfileUpdate(s32 profileIndex, s32 status, s32 secret, s32 text, s32 flags);

#pragma opt_common_subs on
void gpiInfoFreeProfiles(void);
#pragma opt_common_subs off
/* Return the team id stored for game `slot` in `session`, or in the logged-in
 * session when `session` is NULL; with no session at all, `slot` itself is the
 * fallback (a solo game's slot is its own team). */
s32 gpiGetTeamId(void *session, s32 slot) {
    s32 *Vector_GetItem(s32, s32);
    extern M2C_UNK gGpiInfoState;
    void *lookup;

    lookup = session;
    if (lookup == NULL) {
        lookup = M2C_FIELD(&gGpiInfoState, void **, GPI_INFO_SESSION);
    }
    if (lookup == NULL) {
        return slot;
    }
    return *Vector_GetItem(M2C_FIELD(lookup, s32 *, GPI_SESSION_TEAM_IDS), slot);
}

/* Return the player id the session stores for game `slot`, or the one of the
 * logged-in session when `session` is NULL; with no session at all, `slot` itself
 * is the fallback. */
s32 gpiGetPlayerId(void *session, s32 slot) {
    s32 *Vector_GetItem(s32, s32);
    extern M2C_UNK gGpiInfoState;
    void *lookup;

    lookup = session;
    if (lookup == NULL) lookup = M2C_FIELD(&gGpiInfoState, void **, GPI_INFO_SESSION);
    if (lookup == NULL) return slot;
    return *Vector_GetItem(M2C_FIELD(lookup, s32 *, GPI_SESSION_PLAYER_IDS), slot);
}

/* Read the integer value the gpi key/value store holds under `key`, creating the
 * entry as an int with `value` when no such key exists yet, and return it.
 * `gpi` overrides the logged-in session's store; `lookup` finds an existing
 * entry and returns NULL when the key is absent. */
s32 gpiGetOrCreateInt(void *gpi, void *key, M2C_UNK lookup, M2C_UNK value, s32 unused) {
 s32 *BucketNew(s32, void *, s32, M2C_UNK *);
 extern M2C_UNK gGpiInfoState;
 s32 *result;
 void *object = gpi;
 if (object == NULL) object = M2C_FIELD(&gGpiInfoState, void **, GPI_INFO_SESSION);
 if (object == NULL) result = (s32 *)&value;
 else {
 result = ((s32 *(*)(s32, void *, M2C_UNK *))lookup)(M2C_FIELD(object, s32 *, GPI_SESSION_STORE), key, (s32 *)&value);
 if (result == NULL) result = BucketNew(M2C_FIELD(object, s32 *, GPI_SESSION_STORE), key, GPI_BUCKET_INT, (s32 *)&value);
 }
 return *result;
}

/* Read the double value the gpi key/value store holds under `key`, creating the
 * entry as a double with `value` when no such key exists yet, and return it.
 * `gpi` overrides the logged-in session's store; `lookup` finds an existing
 * entry and returns NULL when the key is absent. */
s64 gpiGetOrCreateDouble(void *gpi, void *key, M2C_UNK lookup, s64 value, s32 unused) {
 s32 *BucketNew(s32, void *, s32, M2C_UNK *);
 extern M2C_UNK gGpiInfoState;
 s32 *result;
 void *object = gpi;
 if (object == NULL) object = M2C_FIELD(&gGpiInfoState, void **, GPI_INFO_SESSION);
 if (object == NULL) result = (s32 *)&value;
 else {
 result = ((s32 *(*)(s32, void *, M2C_UNK *))lookup)(M2C_FIELD(object, s32 *, GPI_SESSION_STORE), key, (s32 *)&value);
 if (result == NULL) result = BucketNew(M2C_FIELD(object, s32 *, GPI_SESSION_STORE), key, GPI_BUCKET_DOUBLE, (s32 *)&value);
 }
 return *(s64 *)result;
}

/* Read the string value the gpi key/value store holds under `key`, creating the
 * entry as a string with `value` when no such key exists yet, and return it.
 * `gpi` overrides the logged-in session's store; `lookup` finds an existing
 * entry and returns NULL when the key is absent. */
s32 gpiGetOrCreateString(void *gpi, void *key, M2C_UNK lookup, M2C_UNK value, s32 unused) {
    s32 *BucketNew(s32, void *, s32, M2C_UNK *);
    extern M2C_UNK gGpiInfoState;
    s32 result;
    void *object = gpi;
    if (object == NULL) object = M2C_FIELD(&gGpiInfoState, void **, GPI_INFO_SESSION);
    if (object == NULL) return value;
    result = ((s32 (*)(s32, void *, M2C_UNK))lookup)(M2C_FIELD(object, s32 *, GPI_SESSION_STORE), key, value);
    if (result != 0) return result;
    return (s32)BucketNew(M2C_FIELD(object, s32 *, GPI_SESSION_STORE), key, GPI_BUCKET_STRING, (M2C_UNK *)value);
}

/* Store the int `value` in the key/value store under the team key
 * "<name>_t<teamId>": format the key from `name` and the session's team id for
 * `slot` (gpiGetTeamId), then get or create the int entry. */
void gpiSetInt(void *gpi, M2C_UNK name, M2C_UNK lookup, M2C_UNK value, s32 slot) {
    M2C_UNK gpiGetOrCreateInt(void *, void *, M2C_UNK, M2C_UNK, s32);
    M2C_UNK StringFormat(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK gGpiTeamKeyFormat;
    char key[64];
    StringFormat(key, &gGpiTeamKeyFormat, name, gpiGetTeamId(gpi, slot));
    gpiGetOrCreateInt(gpi, key, lookup, value, slot);
}

/* Store the double `value` in the key/value store under the team key
 * "<name>_t<teamId>": format the key from `name` and the session's team id for
 * `slot` (gpiGetTeamId), then get or create the double entry. */
void gpiSetDouble(void *gpi, M2C_UNK name, M2C_UNK lookup, s64 value, s32 slot) {
    s64 gpiGetOrCreateDouble(void *, void *, M2C_UNK, s64, s32);
    M2C_UNK StringFormat(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK gGpiTeamKeyFormat;
    char key[64];
    StringFormat(key, &gGpiTeamKeyFormat, name, gpiGetTeamId(gpi, slot));
    gpiGetOrCreateDouble(gpi, key, lookup, value, slot);
}

/* Store the string `value` in the key/value store under the team key
 * "<name>_t<teamId>": format the key from `name` and the session's team id for
 * `slot` (gpiGetTeamId), then get or create the string entry. */
void gpiSetValue(void *gpi, M2C_UNK name, M2C_UNK lookup, M2C_UNK value, s32 slot) {
    M2C_UNK gpiGetOrCreateString(void *, void *, M2C_UNK, M2C_UNK, s32);
    M2C_UNK StringFormat(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK gGpiTeamKeyFormat;
    char key[64];
    StringFormat(key, &gGpiTeamKeyFormat, name, gpiGetTeamId(gpi, slot));
    gpiGetOrCreateString(gpi, key, lookup, value, slot);
}

/* Store the int `value` in the key/value store under the per-player key
 * "<name>_<playerId>": format the key from `name` and the session's player id for
 * `slot` (gpiGetPlayerId), then get or create the int entry. */
void gpiSetPlayerInt(void *gpi, M2C_UNK name, M2C_UNK lookup, M2C_UNK value, s32 slot) {
    M2C_UNK gpiGetOrCreateInt(void *, void *, M2C_UNK, M2C_UNK, s32);
    M2C_UNK StringFormat(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK gGpiPlayerKeyFormat;
    char key[64];
    StringFormat(key, &gGpiPlayerKeyFormat, name, gpiGetPlayerId(gpi, slot));
    gpiGetOrCreateInt(gpi, key, lookup, value, slot);
}

/* Stores the double `value` in the key/value store under the per-player key
   "<name>_<playerId>": formats the key from `name` and the session's player id
   for `slot` (gpiGetPlayerId), then gets or creates the double entry. */
void gpiSetPlayerDouble(void *gpi, M2C_UNK name, M2C_UNK lookup, s64 value, s32 slot) {
    s64 gpiGetOrCreateDouble(void *, void *, M2C_UNK, s64, s32);
    M2C_UNK StringFormat(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK gGpiPlayerKeyFormat;
    char key[64];
    StringFormat(key, &gGpiPlayerKeyFormat, name, gpiGetPlayerId(gpi, slot));
    gpiGetOrCreateDouble(gpi, key, lookup, value, slot);
}

/* Store the string `value` in the key/value store under the per-player key
 * "<name>_<playerId>": format the key from `name` and the session's player id
 * for `slot` (gpiGetPlayerId), then get or create the string entry. */
void gpiSetPlayerString(void *gpi, M2C_UNK name, M2C_UNK lookup, M2C_UNK value, s32 slot) {
    M2C_UNK gpiGetOrCreateString(void *, void *, M2C_UNK, M2C_UNK, s32);
    M2C_UNK StringFormat(void *, M2C_UNK *, M2C_UNK, s32);
    extern M2C_UNK gGpiPlayerKeyFormat;
    char key[64];
    StringFormat(key, &gGpiPlayerKeyFormat, name, gpiGetPlayerId(gpi, slot));
    gpiGetOrCreateString(gpi, key, lookup, value, slot);
}

s32 gti2CheckChallenge(u8 *arg0);

/* Fills `buffer` with a 32-character GameSpy GT2 auth challenge: printable
 * random characters whose least-significant bit satisfies a running parity, so
 * that the matching challenge check accepts the string. */
u8 *gti2GetChallenge(u8 *buffer);

