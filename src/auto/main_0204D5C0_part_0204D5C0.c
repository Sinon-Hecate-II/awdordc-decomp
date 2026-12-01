/* Split from main_0204D5C0.c; original range 0x0204D5C0–0x0204DA30. */
#include "common.h"
#include "ghttp.h"
#include "net_socket.h"
void gpiSetErrorString(void **,void *);
static inline s32 char_space(s32 c) { extern u16 gCharClassTable[]; if(c<0 || c>=128) return 0; return gCharClassTable[c] & 256; }

void func_0204d5c0(void *arg0) {
    s32 gpiMalloc(s32);
    void gpiFree(s32);
    s32 ghiAppendDataToBuffer(void *, void *, s32);
    s8 *StringFind(s32, void *);
    void StringFormat(void *, void *, ...);
    s32 StringLength(s32);
    void MemMove(void *, void *, s32);
    void ghiResetBuffer(void *);
    void ghiCallProgressCallback(void *, s32, s32);
    s32 gpiStringDup(s8 *);
    s32 StringCompareN(void *, void *, s32);
    s32 ParseInt(s8 *);
    s32 ghiGetLastSocketError(s32);
    extern M2C_UNK data_020fd9bc, data_020fd9c4, data_020fd9c8, data_020fd9e4, data_020fd9f4, data_020ea988, data_020fd9d4;
    s32 size;
    s32 rcode;
    s8 *data;
    s32 pos;
    s8 *headerEnd;
    s8 *body;
    s32 bodyLen;
    s32 headerLen;
    s32 statusClass;
    s8 *contentLengthHeader;
    s8 *value;
    s8 *end;
    s32 n;
    s32 length;
    s32 buffer;

    buffer = gpiMalloc(0x1000);
    if (buffer == 0) {
        M2C_FIELD(arg0, s32 *, 0xfc) = 1;
        M2C_FIELD(arg0, s32 *, 0x38) = 1;
        return;
    }
    size = 0x1000;
    rcode = ghiReceiveData(arg0, (void *)buffer, &size);
    if (rcode == 3) goto cleanup;
    if (rcode == 1 && M2C_FIELD(arg0, s32 *, 0x84) == M2C_FIELD(arg0, s32 *, 0x80)) goto cleanup;
    if (rcode == 0) {
        if (!ghiAppendDataToBuffer((u8 *)arg0 + 0x74, (void *)buffer, size)) goto cleanup;
    }
    pos = M2C_FIELD(arg0, s32 *, 0x84);
    data = M2C_FIELD(arg0, s8 **, 0x78);
    M2C_FIELD(arg0, s32 *, 0xf4) = pos;
    headerEnd = StringFind((s32)(data + pos), &data_020fd9bc);
    if (!headerEnd) {
        headerEnd = StringFind((s32)(data + pos), &data_020fd9c4);
    }
    if (headerEnd) {
        headerEnd[2] = 0;
        body = headerEnd + 4;
        bodyLen = M2C_FIELD(arg0, s32 *, 0x80) - (s32)(body - M2C_FIELD(arg0, s8 **, 0x78));
        M2C_FIELD(arg0, s32 *, 0x80) = (s32)(headerEnd + 2) - (s32)M2C_FIELD(arg0, s8 **, 0x78);
        headerLen = (s32)(headerEnd + 2) - (s32)M2C_FIELD(arg0, s8 **, 0x78);
        M2C_FIELD(arg0, s32 *, 0xf8) = headerLen;
        M2C_FIELD(arg0, s32 *, 0x84) = headerLen;
        statusClass = M2C_FIELD(arg0, s32 *, 0xec) / 100;
        if (statusClass == 1) {
            if (bodyLen != 0) {
                MemMove(M2C_FIELD(arg0, s8 **, 0x78), body, bodyLen + 1);
                M2C_FIELD(arg0, s32 *, 0x80) = bodyLen;
                M2C_FIELD(arg0, s32 *, 0x84) = 0;
            } else {
                ghiResetBuffer((u8 *)arg0 + 0x74);
            }
            M2C_FIELD(arg0, s32 *, 0x10) = 6;
            ghiCallProgressCallback(arg0, 0, 0);
            goto cleanup;
        }
        if (statusClass == 3) {
            if (M2C_FIELD(arg0, s32 *, 0x10c) > 10) {
                M2C_FIELD(arg0, s32 *, 0xfc) = 1;
                M2C_FIELD(arg0, s32 *, 0x38) = 0xb;
                goto cleanup;
            }
            value = StringFind((s32)(data + pos), &data_020fd9c8);
            if (value) {
                value += 9;
                while (char_space(*value)) value++;
                end = value;
                while (*end && !char_space(*end)) end++;
                *end = 0;
                if (*value == '/') {
                    n = StringLength((s32)M2C_FIELD(arg0, s8 **, 0x18));
                    length = StringLength((s32)value);
                    M2C_FIELD(arg0, s32 *, 0x108) = gpiMalloc(n + 0xe + length);
                    if (!M2C_FIELD(arg0, s32 *, 0x108)) {
                        M2C_FIELD(arg0, s32 *, 0xfc) = 1;
                        M2C_FIELD(arg0, s32 *, 0x38) = 1;
                    }
                    StringFormat((void *)M2C_FIELD(arg0, s32 *, 0x108), &data_020fd9d4,
                        M2C_FIELD(arg0, s32 *, 0x18), M2C_FIELD(arg0, u16 *, 0x20), value);
                } else {
                    M2C_FIELD(arg0, s32 *, 0x108) = gpiStringDup(value);
                    if (!M2C_FIELD(arg0, s32 *, 0x108)) {
                        M2C_FIELD(arg0, s32 *, 0xfc) = 1;
                        M2C_FIELD(arg0, s32 *, 0x38) = 1;
                    }
                }
                goto cleanup;
            }
        }
        contentLengthHeader = StringFind((s32)(data + pos), &data_020fd9e4);
        if (contentLengthHeader) {
            char maxLength[11] = "2147483647";
            value = contentLengthHeader + 0x10;
            end = value;
            n = StringLength((s32)maxLength);
            while (end && *end && *end != '\n' && *end != '\r' && *end != ' ') end++;
            length = (s32)(end - value);
            if (length > n) {
                M2C_FIELD(arg0, s32 *, 0xfc) = 1;
                M2C_FIELD(arg0, s32 *, 0x38) = 0x10;
                goto cleanup;
            }
            if (n == length && StringCompareN(value, maxLength, length) >= 0) {
                M2C_FIELD(arg0, s32 *, 0xfc) = 1;
                M2C_FIELD(arg0, s32 *, 0x38) = 0x10;
                goto cleanup;
            }
            M2C_FIELD(arg0, s32 *, 0x104) = ParseInt(value);
        }
        M2C_FIELD(arg0, s32 *, 0x110) = StringFind((s32)(data + pos), &data_020fd9f4) != 0;
        if (M2C_FIELD(arg0, s32 *, 0x110)) {
            M2C_FIELD(arg0, u8 *, 0x114) = 0;
            M2C_FIELD(arg0, s32 *, 0x120) = 0;
            M2C_FIELD(arg0, s32 *, 0x124) = 0;
            M2C_FIELD(arg0, s32 *, 0x128) = 0;
        }
        n = M2C_FIELD(arg0, s32 *, 0xc) - 3;
        if ((u32)n <= 1) {
            M2C_FIELD(arg0, s32 *, 0xfc) = 1;
            goto cleanup;
        }
        M2C_FIELD(arg0, s32 *, 0x10) = 8;
        if (contentLengthHeader) {
            if (M2C_FIELD(arg0, s32 *, 0x104) == 0) {
                M2C_FIELD(arg0, s32 *, 0xfc) = 1;
                goto cleanup;
            }
        }
        if (bodyLen > 0) ghiProcessIncomingFileData(arg0, body, bodyLen);
    } else {
        if (rcode == 2) {
            M2C_FIELD(arg0, s32 *, 0xfc) = 1;
            M2C_FIELD(arg0, s32 *, 0x38) = 7;
            M2C_FIELD(arg0, s32 *, 0x4c) = ghiGetLastSocketError(M2C_FIELD(arg0, s32 *, 0x48));
        }
    }
cleanup:
    gpiFree(buffer);
}

/* State-8 handler of a ghttp request: drain the response body into the read
 * buffer until it is complete, there is nothing more to read or the transfer
 * timeout runs out.  A close before Content-Length bytes arrived fails the
 * request with GHTTP_RESULT_DOWNLOAD_INCOMPLETE. */
void ghiReceiveFile(GHIConnection *conn);

/* Initialize the online session's gpi connection, but only while the
 * service-availability DNS lookup is idle and an output slot was given; returns
 * GPI_ERROR_REFUSED in either of those cases, otherwise gpiInitialize's result. */
s32 gpiInitializeConnection(void **out, s32 peerCallback, s32 peerCallbackData);

/* Free the gpi connection held in `connection` unless the slot or the connection
 * itself is null, then clear the slot. */
void gpiFreeConnectionIfPresent(void **connection);

/* Pump one GameSpy connection: 2 for a missing connection, 0 in simulation mode
 * (there is nothing to do), otherwise step the connection's engine once. */
s32 gpiThinkConnection(void **connection);

/* Registers callback `index` of the connection: stores `handler` and the `data`
 * it is called with in the connection's six-entry callback table.  Fails with
 * "Invalid func." when the index is out of range. */
s32 gpiSetPeerCallback(void **connection, s32 index, s32 handler, s32 data);

/* Opens a GameSpy connection with a raw profile: nickname, unique nickname and a
   completion callback (no e-mail, password or CD key).  Fails with "No callback."
   when no callback is given.  A connection that already has a user id just calls
   the callback straight away. */
s32 gpiStartConnectionRaw(void **p,s8 *a,s8 *b,s32 c,s32 d,void (*cb)(void **,s32 *,s32),s32 e);

/* Close a GameSpy connection: a live (non-simulation) connection is disconnected
 * and reset; a NULL handle or one in simulation mode is left alone. */
void gpiCloseConnection(void **connection);

/* Validate a gpi profile-search request and, in simulation mode, deliver an
   empty result list to the callback; otherwise start the real search (with a
   default country code).  Fails with "No callback." when no callback is given. */
s32 gpiProfileSearch(void **gpi, s8 *nick, s8 *uniquenick, s8 *email,
                     s8 *firstname, s8 *lastname, s32 icq, s32 flags,
                     void (*callback)(void **, s32 *, s32), s32 callbackArg);

/* Validate a profile-info request, delivering an empty result in simulation mode. */
s32 gpiGetInfo(void **gpi, s32 profileId, s32 useCache, s32 blocking,
               void (*callback)(void **, s32 *, s32), s32 callbackArg);

/* Set one profile-info field of the connection to the string `value`: validates
 * the connection, treats simulation mode as a no-op and fails with "Disconnected"
 * when the connection is down, otherwise writes the field. */
s32 gpiSetInfoString(void **connection, s32 field, s8 *value);

s32 gpiAddBuddy(void **connection, s32 newProfileId, s8 *reason);

/* Add profile `profileId` to the connection's buddy list: validates the
 * connection, treats simulation mode as a no-op and fails with "Disconnected"
 * when the connection is down, otherwise sends the add. */
s32 gpiAddProfile(void **connection, s32 profileId);

/* Release a profile record: drop one reference to it and, once the session no
 * longer keeps buddy details and the last reference is gone, free its signature
 * string and the record itself. Returns 2 when no connection is available. */
s32 gpiReleaseProfile(void **connection, s32 profileId);

/* Write the number of buddies on the gpi connection's list to `count`: 0 in
 * simulation mode.  Returns 2 when there is no connection, 0 otherwise. */
s32 gpiGetBuddyCount(void **connection, volatile s32 *count);

/* Copies the GameSpy buddy at `index` into `status`: the buddy's profile id,
 * presence status, its status and location strings and advertised address.
 * Returns 0 on success, 2 on a bad argument or a disconnected connection. */
s32 gpGetBuddyStatus(void **connection,s32 index,MatchPlayerInfo *status);

/* Writes to `index` the buddy-list index of the buddy with `profileId` on the
 * gpi `connection` (-1 when it has no presence details), or 0 in simulation mode;
 * returns 2 when there is no connection. */
s32 gpiGetBuddyIndex(void **connection,s32 profileId,s32 *index);

/* Whether the connection has a live buddy-status record for `profileId` that has
 * its presence details filled in: false when there is no connection, when the
 * connection is in simulation mode, or when the buddy has no details. */
s32 HasBuddyProfile(void **connection, s32 profileId);

/* Delete a buddy profile from the GameSpy connection by profile id: a null or
 * disconnected connection reports the disconnected message and fails with 2,
 * simulation mode does nothing; the deletion itself is the session's profile
 * delete request. */
s32 DeleteBuddyProfile(void **connection, s32 profileId);

