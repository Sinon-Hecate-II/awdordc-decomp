/* Split from main_02057D80.c; original range 0x02058ACC–0x02058CA4. */
#include "common.h"
#include "net_session.h"
typedef struct { s32 unk_0; s32 unk_4; } Unk02050838Pair;

/* Fields a GPI server's error reply leaves on its connection. */
#define GPI_ERROR_CODE    0x418 /* s32: code the last error reply carried */
#define GPI_ERROR_MESSAGE 0x000 /* char[256]: text of the last error reply */

extern M2C_UNK sGpiBucketFindName, gGpiInfoState;
extern s32 gGpiInfoSocket;
extern M2C_UNK gGpiBucketScratchState, sGpiAssertSet, sGpiBucketSourceFile, sGpiBucketNewName;

/* Processes the pending searches queued on the connection: allocates a temporary list of matching search entries, runs each through gpiProcessSingleSearch, and removes finished ones. */
s32 gpiProcessSearches(void **connection);

/* Send the reply to a game-data transfer request: the \m\<type>\xfer\ header
 * carrying the request's three values, then the \version\1\result\<code> body
 * and the message framing around message (an empty one by default).  Returns 0
 * on success or the first send error. */
s32 gpiSendTransferReply(void **gpi, s32 *values, void *peer, s32 result, void *message);

/* Answer a game-data message (types 200..208): parse the \xfer\ location it
 * carries and reply with the same location and GPI_XFER_RESULT_UNSUPPORTED,
 * because the game's peers relay game data rather than transferring it. */
void gpiRefuseGameDataTransfer(void **gpi, void *peer, s32 messageType, char *command, char *message, s32 length);

/* Handles a server message of type 4 (a player's "login" reply): any "rn" request
   from the server is answered by the caller of gpiProcessErrorReply, anything else must
   be the player's own "\rn\" reply.  A reply naming a player queues the login
   callback (the player's id is read into the connection at 0x418), otherwise the
   request is simply finished.  Returns 0 or an error code. */
s32 gpiProcessLoginReply(void **a,void *b,s32 c);

/* Copy up to `n` bytes of `src` into `dst`, NUL-terminating at dst[n-1], and
 * return dst + n.  Both pointers are asserted non-null (the GameSpy strzcpy). */
M2C_UNK StringCopyN(s32 dst,s32 src,s32 n);

/* GameSpy gpi logging hook: a no-op that accepts the connection context, a
 * message descriptor and optional arguments and discards them all. */
void gpiLogMessage(s32 context, ...);

/* Handle a server error reply ("\error\<code>\errmsg\<text>"): store the code
   and the message on the connection and, when asked to, report the error to the
   application (an application-level error when the reply says it is fatal).
   Returns 1 for an error reply, 0 for any other message. */
s32 gpiProcessErrorReply(void **connection, s32 text, s32 report);

/* Copies the value of key from a GameSpy command string ("\key\value") into
 * value, NUL-terminated and at most len bytes; returns 0 when the key is absent. */
s32 gpiValueForKey(s32 command,void *key,void *value,s32 len);

/* Checks the connection's socket for activity: a poll error reports error 5 and
 * returns 3; a rejected connection sets *state to 4 and an accepted connection to
 * 3 (both succeed); no activity sets *state to 0. */
s32 gpiCheckConnectionSocket(s32 conn, s32 socket, s32 *state);

#pragma opt_propagation off
s32 func_02058450(void **arg0, s8 *arg1, s32 *arg2, void *arg3, void *arg4);
#pragma opt_propagation reset
/* Record a GPI error on the connection: copy the error message into the
 * connection's error text and store the code, so the error callback can report
 * both. */
void gpiSetError(void **connection, s32 code, M2C_UNK message);

/* Copy the GPI error text `message` (a gpi error message string) into the
 * error-message buffer at the start of the connection *connection (its 256-byte
 * GPI_ERROR_MESSAGE slot), replacing the text of the previous error. */
void gpiSetErrorString(s32 *connection, M2C_UNK message);

/* gbucket.c BucketNew: add a key/value entry to a bucket store (the module's
 * default store when store is null): duplicate the key, start the entry with one
 * sample and no value yet, set the value, insert the entry into the store's hash
 * table and return the value it now holds. */
void *BucketNew(void *store,s32 key,s32 type,void *value);

/* gbucket.c BucketSet: replace the value of the entry for `key` in bucket
 * `store`, resetting its sample count first so a later average starts from this
 * value.  Returns the entry's new value, or 0 when the key is absent. */
s32 BucketSet(void *store, s32 key, void *value);

/* gbucket.c BucketAdd: add `value` to the entry for `key` in bucket `store` and
 * store the sum, integer or double by the entry's type; a string entry gets the
 * text appended instead.  Returns the entry's new value, or 0 when the key is
 * absent. */
s32 BucketAdd(void *store, s32 key, void *value);

/* gbucket.c BucketSubtract: subtract `value` from the entry for `key` in bucket
 * `store`, integer or double by the entry's type; other types are left alone.
 * Returns the entry's new value, or 0 when the key is absent. */
s32 BucketSubtract(void *store,s32 key,void *value);

/* gbucket.c BucketMultiply: multiply the entry for `key` in bucket `store` by
 * `value`, integer or double by the entry's type; other types are left alone.
 * Returns the entry's new value, or 0 when the key is absent. */
s32 BucketMultiply(void *store,s32 key,void *value);

/* gbucket.c BucketDivide: divide the entry for `key` in bucket `store` by
 * `value`, integer or double by the entry's type; other types are left alone.
 * Returns the entry's new value, or 0 when the key is absent. */
s32 BucketDivide(void *store, s32 key, void *value);

/* BucketConcat (gbucket.c): append the string `text` to the string value of key
 * `key` in bucket `store`, replacing the entry's value with the concatenation.
 * Asserts that the entry is a string entry; returns the entry's new value, or 0
 * when the key is absent. */
s32 BucketConcat(void *store,s32 key,void *text);

/* Fold a new sample into a gpi key/value entry and store the entry's running
 * average, then return the value.  The entry keeps its value type at +0x04 (0
 * int, 1 double, 2 string), its sample count at +0x08 and the value at +0x0C;
 * both numeric types average (count * old + new) / count, a string entry is
 * left alone. */
s32 gpiValueAverage(void *store, s32 key, void *value);

M2C_UNK *BucketIntValue(s32 a);

/* Store the two 32-bit halves (low word first) of a double in the gbucket.c
 * scratch double and return a pointer to it for BucketSetValue. */
M2C_UNK *BucketDoubleValue(s32 lowWord, s32 highWord) {
    extern M2C_UNK gGpiBucketScratchState;
    extern M2C_UNK gGpiBucketTmpDouble;
    M2C_FIELD(&gGpiBucketScratchState, s32 *, GPI_BUCKET_SCRATCH_DOUBLE) = lowWord;
    M2C_FIELD(&gGpiBucketScratchState, s32 *, GPI_BUCKET_SCRATCH_DOUBLE + 4) = highWord;
    return &gGpiBucketTmpDouble;
}

/* Replace every backslash in the string at `p` with a forward slash, in place;
 * returns the string. */
s8 *ConvertBackslashesToSlashes(s8 *p) {
    s8 *start = p;
    s32 c = *p;
    if (c) {
        do {
            if (c == '\\') *p = '/';
            c = *++p;
        } while (c);
    }
    return start;
}

/* gbucket.c BucketSetValue: store `value` in bucket entry `entry`, by the
 * entry's value type (integer, double, or owned string copy that has its
 * backslashes turned into slashes); returns the entry's value. */
s32 BucketSetValue(void *entry, void *value) {
    void gpiFree(void *);
    s32 gpiStringDup(s32);
    s8 *ConvertBackslashesToSlashes(s8 *);
    void *BucketValue(void *);
    s32 type = M2C_FIELD(entry, s32 *, GPI_BUCKET_TYPE);
    void *stored;

    if (type == GPI_BUCKET_INT) {
        M2C_FIELD(entry, s32 *, GPI_BUCKET_VALUE) = M2C_FIELD(value, s32 *, 0);
    } else if (type == GPI_BUCKET_DOUBLE) {
        M2C_FIELD(entry, double *, GPI_BUCKET_VALUE) = M2C_FIELD(value, double *, 0);
    } else if (type == GPI_BUCKET_STRING) {
        stored = M2C_FIELD(entry, void **, GPI_BUCKET_VALUE);
        if (stored) gpiFree(stored);
        if (!value) stored = 0;
        else stored = ConvertBackslashesToSlashes((s8 *)gpiStringDup((s32)value));
        M2C_FIELD(entry, void **, GPI_BUCKET_VALUE) = stored;
    }
    return (s32)BucketValue(entry);
}

/* gbucket.c BucketValue: return the entry's value.  A string entry (type
 * GPI_BUCKET_STRING) owns the string at GPI_BUCKET_VALUE and returns that
 * pointer; a numeric entry keeps its value inline there, so its address is
 * returned instead. */
void *BucketValue(void *entry) {
    if (entry == NULL) {
        return NULL;
    }
    if (M2C_FIELD(entry, s32 *, GPI_BUCKET_TYPE) == GPI_BUCKET_STRING) {
        return M2C_FIELD(entry, void **, GPI_BUCKET_VALUE);
    }
    return entry + GPI_BUCKET_VALUE;
}

/* gbucket.c BucketFind: look up the entry for `key` in bucket `store` (or the
   module's default store, kept at gGpiBucketScratchState+4, when store is null) and
   return its value, or 0 when there is no such entry. */
void *BucketFind(void *store, s32 key) {
    void AssertFailed(void *, void *, void *, s32);
    void *TableLookup(s32, void *);
    s32 keyBuf[5];
    if (!store) store = M2C_FIELD(&gGpiBucketScratchState, void **, 4);
    if (!store) AssertFailed(&sGpiAssertSet, &sGpiBucketSourceFile, &sGpiBucketFindName, 0x153);
    keyBuf[0] = key;
    return TableLookup(M2C_FIELD(store, s32 *, 0), keyBuf);
}

/* Closes the GPI info module's connection: shuts the socket down and closes it,
 * then frees the module's profile list and receive buffer. */
void gpiInfoCloseSocket(void){
void ghiSocketShutdown(s32,s32);void ghiCloseSocket(s32);void gpiInfoFreeProfiles(void);void gpiFree(void *);
if(gGpiInfoSocket!=-1){ghiSocketShutdown(gGpiInfoSocket,2);ghiCloseSocket(gGpiInfoSocket);}
gGpiInfoSocket=-1;
gpiInfoFreeProfiles();
if(M2C_FIELD(&gGpiInfoState,void **,GPI_INFO_RECV_BUFFER)){gpiFree(M2C_FIELD(&gGpiInfoState,void **,GPI_INFO_RECV_BUFFER));M2C_FIELD(&gGpiInfoState,s32 *,GPI_INFO_RECV_BUFFER)=0;M2C_FIELD(&gGpiInfoState,s32 *,GPI_INFO_RECV_CAPACITY)=0;M2C_FIELD(&gGpiInfoState,s32 *,GPI_INFO_USED)=0;}
}

/* Nonzero while the GPI info module has an open socket (its socket id is not -1). */
s32 IsGpiInfoSocketOpen(void) {
    if (gGpiInfoSocket != -1) {
        return 1;
    }
    return 0;
}

