/* Split from main_0204D5C0.c; original range 0x0204DA30–0x0204E408. */
#include "common.h"
#include "ghttp.h"
#include "net_socket.h"
void gpiSetErrorString(void **,void *);
static inline s32 char_space(s32 c) { extern u16 gCharClassTable[]; if(c<0 || c>=128) return 0; return gCharClassTable[c] & 256; }

void func_0204d5c0(void *arg0);

/* State-8 handler of a ghttp request: drain the response body into the read
 * buffer until it is complete, there is nothing more to read or the transfer
 * timeout runs out.  A close before Content-Length bytes arrived fails the
 * request with GHTTP_RESULT_DOWNLOAD_INCOMPLETE. */
void ghiReceiveFile(GHIConnection *conn){
s32 gpiMalloc(s32);void gpiFree(s32);s32 GetSystemTickMilliseconds();s32 ghiReceiveData(void*,s32,s32*);s32 ghiProcessIncomingFileData(void*,s32,s32);
s32 readSize,readBuf,status,contentLength,startTime;u32 elapsed;
startTime=GetSystemTickMilliseconds();elapsed=0;readBuf=gpiMalloc(0x2000);
if(!readBuf){conn->completed=1;conn->result=GHTTP_RESULT_OUT_OF_MEMORY;return;}
while(!conn->completed && elapsed<conn->timeout){
readSize=0x2000;status=ghiReceiveData(conn,readBuf,&readSize);
if(status==GHI_RECV_ERROR || status==GHI_RECV_NO_DATA)break;
if(status==GHI_RECV_CLOSED){
conn->completed=1;contentLength=conn->contentLength;
if(contentLength>0 && conn->bytesReceived<contentLength)conn->result=GHTTP_RESULT_DOWNLOAD_INCOMPLETE;
break;
}
if(!ghiProcessIncomingFileData(conn,readBuf,readSize))break;
elapsed=GetSystemTickMilliseconds()-startTime;
}
gpiFree(readBuf);
}

/* Initialize the online session's gpi connection, but only while the
 * service-availability DNS lookup is idle and an output slot was given; returns
 * GPI_ERROR_REFUSED in either of those cases, otherwise gpiInitialize's result. */
s32 gpiInitializeConnection(void **out, s32 peerCallback, s32 peerCallbackData) {
    extern s32 gDnsQueryState;
    s32 gpiInitialize(void **, s32, s32);
    if (gDnsQueryState != DNS_QUERY_IDLE) return GPI_ERROR_REFUSED;
    if (out == 0) return GPI_ERROR_REFUSED;
    return gpiInitialize(out, peerCallback, peerCallbackData);
}

/* Free the gpi connection held in `connection` unless the slot or the connection
 * itself is null, then clear the slot. */
void gpiFreeConnectionIfPresent(void **connection) {
    void gpiFreeConnection(void **);
    if (connection == NULL || *connection == NULL) return;
    gpiFreeConnection(connection);
}

/* Pump one GameSpy connection: 2 for a missing connection, 0 in simulation mode
 * (there is nothing to do), otherwise step the connection's engine once. */
s32 gpiThinkConnection(void **connection) {
 s32 gpiThink(void **,s32);
 if(connection==0 || *connection==0) return 2;
 if(M2C_FIELD(*connection,s32 *,GPI_CONN_SIMULATION)!=0) return 0;
 return gpiThink(connection,0);
}

/* Registers callback `index` of the connection: stores `handler` and the `data`
 * it is called with in the connection's six-entry callback table.  Fails with
 * "Invalid func." when the index is out of range. */
s32 gpiSetPeerCallback(void **connection, s32 index, s32 handler, s32 data) {
    void gpiSetErrorString(void **, void *);
    extern s32 gpiErrorInvalidFunc;
    void *p;

    if (connection == 0 || (p = *connection) == 0) return 2;
    if (index < 0 || index >= GPI_CONN_CALLBACK_COUNT) { gpiSetErrorString(connection, &gpiErrorInvalidFunc); return 2; }
    p = (char *)p + index * GPI_CONN_CALLBACK_STRIDE;
    M2C_FIELD(p, s32 *, GPI_CONN_ERROR_CALLBACK) = handler;
    M2C_FIELD(p, s32 *, GPI_CONN_ERROR_DATA) = data;
    return 0;
}

/* Opens a GameSpy connection with a raw profile: nickname, unique nickname and a
   completion callback (no e-mail, password or CD key).  Fails with "No callback."
   when no callback is given.  A connection that already has a user id just calls
   the callback straight away. */
s32 gpiStartConnectionRaw(void **p,s8 *a,s8 *b,s32 c,s32 d,void (*cb)(void **,s32 *,s32),s32 e){
 s32 gpiStartConnection(void **,void *,void *,void *,void *,s8 *,s8 *,s32,s32,s32,s32,void (*)(void **,s32 *,s32),s32);
 void gpiSetErrorString(void **,void *);
 extern M2C_UNK gpiErrorNoCallback,data_020fda44;
 void *q;
 if(!p || !(q=*p))return 2;
 if(!a || !*a)return 2;
 if(!b || !*b)return 2;
 if(!cb){gpiSetErrorString(p,&gpiErrorNoCallback);return 2;}
 if(M2C_FIELD(q,s32 *,0x108)){
 s32 buf[8]={0};cb(p,buf,e);return 0;
 }
 return gpiStartConnection(p,&data_020fda44,&data_020fda44,&data_020fda44,&data_020fda44,a,b,0,c,0,d,cb,e);
}

/* Close a GameSpy connection: a live (non-simulation) connection is disconnected
 * and reset; a NULL handle or one in simulation mode is left alone. */
void gpiCloseConnection(void **connection) {
    M2C_UNK gpiResetConnection(void **);
    M2C_UNK gpiDisconnect(void **, M2C_UNK);
    void *session;

    if (connection != NULL) {
        session = *connection;
        if (session != NULL) {
            if (M2C_FIELD(session, s32 *, GPI_CONN_SIMULATION) != 0) {
                return;
            }
            gpiDisconnect(connection, 1);
            gpiResetConnection(connection);
        }
    }
}

/* Validate a gpi profile-search request and, in simulation mode, deliver an
   empty result list to the callback; otherwise start the real search (with a
   default country code).  Fails with "No callback." when no callback is given. */
s32 gpiProfileSearch(void **gpi, s8 *nick, s8 *uniquenick, s8 *email,
                     s8 *firstname, s8 *lastname, s32 icq, s32 flags,
                     void (*callback)(void **, s32 *, s32), s32 callbackArg) {
    s32 gpiSearchProfiles(void **, s8 *, s8 *, s8 *, s8 *, s8 *, s32, s32, s32, void (*)(void **, s32 *, s32), s32);
    void gpiSetErrorString(void **, void *);
    extern M2C_UNK gpiErrorNoCallback;
    s32 result[GPI_SEARCH_RESULT_WORDS];
    s32 *response;
    void *connection;
    if (!gpi || !(connection = *gpi)) return 2;
    if (!callback) {
        gpiSetErrorString(gpi, &gpiErrorNoCallback);
        return 2;
    }
    if (M2C_FIELD(connection, s32 *, GPI_CONN_SIMULATION)) {
        response = (s32 *)result;
        *(volatile s32 *)(response + 2) = 0;
        response[0] = 0;
        response[1] = 0;
        response[3] = 0;
        result[2] = GPI_SEARCH_MORE;
        callback(gpi, response, callbackArg);
        return 0;
    }
    return gpiSearchProfiles(gpi, nick, uniquenick, email, firstname, lastname, icq, 0, flags, callback, callbackArg);
}

/* Validate a profile-info request, delivering an empty result in simulation mode. */
s32 gpiGetInfo(void **gpi, s32 profileId, s32 useCache, s32 blocking,
               void (*callback)(void **, s32 *, s32), s32 callbackArg) {
    s32 gpiGetInfoInternal(void **, s32, s32, s32, void (*)(void **, s32 *, s32), s32);
    extern M2C_UNK gpiErrorNoCallback;
    extern s32 gGpiMsgDisconnected;
    void *connection;
    if (!gpi || !(connection = *gpi) || !profileId) return 2;
    if (!callback) {
        gpiSetErrorString(gpi, &gpiErrorNoCallback);
        return 2;
    }
    if (M2C_FIELD(connection, s32 *, GPI_CONN_SIMULATION)) {
        s32 result[GPI_INFO_RESULT_WORDS] = {0};
        callback(gpi, result, callbackArg);
        return 0;
    }
    if (M2C_FIELD(connection, s32 *, GPI_CONN_STATE) == GPI_STATE_DISCONNECTED) {
        gpiSetErrorString(gpi, &gGpiMsgDisconnected);
        return 2;
    }
    return gpiGetInfoInternal(gpi, profileId, useCache, blocking, callback, callbackArg);
}

/* Set one profile-info field of the connection to the string `value`: validates
 * the connection, treats simulation mode as a no-op and fails with "Disconnected"
 * when the connection is down, otherwise writes the field. */
s32 gpiSetInfoString(void **connection, s32 field, s8 *value) {
    s32 gpiSetInfoField(void **, s32, s8 *);
    extern s32 gGpiMsgDisconnected;
    void *p;

    if (connection == 0 || (p = *connection) == 0) return 2;
    if (M2C_FIELD(p, s32 *, GPI_CONN_SIMULATION) != 0) return 0;
    if (M2C_FIELD(p, s32 *, GPI_CONN_STATE) == GPI_STATE_DISCONNECTED) { gpiSetErrorString(connection, &gGpiMsgDisconnected); return 2; }
    return gpiSetInfoField(connection, field, value);
}

s32 gpiAddBuddy(void **connection, s32 newProfileId, s8 *reason) {
    /* Build an add-buddy request in the connection's send buffer from the session key, new profile id and reason string. */
    void gpiAppendStringField(void **, void *, s8 *);
    void gpiAppendIntField(void **, void *, s32);
    void StringCopyN(void *, s8 *, s32);
    extern s32 gGpiMsgDisconnected, data_020fda78;
    extern s8 data_020fda88, gGsKeySessKey, data_020fdaa0, data_020fdab0, gGsKeyFinalStatus;
    s8 buf[0x401];
    s8 *c;
    void *session;
    if (!connection || !(session = *connection)) return 2;
    if (M2C_FIELD(session, s32 *, 0x108)) return 0;
    if (M2C_FIELD(session, s32 *, 0x1d8) == 4) {
        gpiSetErrorString(connection, &gGpiMsgDisconnected);
        return 2;
    }
    if (!reason) {
        gpiSetErrorString(connection, &data_020fda78);
        return 2;
    }
    StringCopyN(buf, reason, 0x401);
    if (*buf) {
        c = buf;
        do {
            if (*c == 92) *c = 47;
            c++;
        } while (*c);
    }
    gpiAppendStringField(connection, (u8 *)session + 0x1f4, &data_020fda88);
    gpiAppendStringField(connection, (u8 *)session + 0x1f4, &gGsKeySessKey);
    gpiAppendIntField(connection, (u8 *)session + 0x1f4, M2C_FIELD(session, s32 *, 0x198));
    gpiAppendStringField(connection, (u8 *)session + 0x1f4, &data_020fdaa0);
    gpiAppendIntField(connection, (u8 *)session + 0x1f4, newProfileId);
    gpiAppendStringField(connection, (u8 *)session + 0x1f4, &data_020fdab0);
    gpiAppendStringField(connection, (u8 *)session + 0x1f4, buf);
    gpiAppendStringField(connection, (u8 *)session + 0x1f4, &gGsKeyFinalStatus);
    return 0;
}

/* Add profile `profileId` to the connection's buddy list: validates the
 * connection, treats simulation mode as a no-op and fails with "Disconnected"
 * when the connection is down, otherwise sends the add. */
s32 gpiAddProfile(void **connection, s32 profileId) {
    s32 gpiAuthAddProfile(void **, s32);
    extern s32 gGpiMsgDisconnected;
    void *p;

    if (connection == 0 || (p = *connection) == 0) return 2;
    if (M2C_FIELD(p, s32 *, GPI_CONN_SIMULATION) != 0) return 0;
    if (M2C_FIELD(p, s32 *, GPI_CONN_STATE) == GPI_STATE_DISCONNECTED) { gpiSetErrorString(connection, &gGpiMsgDisconnected); return 2; }
    return gpiAuthAddProfile(connection, profileId);
}

/* Release a profile record: drop one reference to it and, once the session no
 * longer keeps buddy details and the last reference is gone, free its signature
 * string and the record itself. Returns 2 when no connection is available. */
s32 gpiReleaseProfile(void **connection, s32 profileId) {
    void gpiFree(s32);
    s32 gpiFindBuddyStatus(void **, s32, void **);
    void gpiFreeBuddyList(void **, void *);
    s32 gpiPeerConnectionDone(void *);
    extern s32 gGpiMsgDisconnected;
    void *profile;
    void *gpi;
    if (connection == 0 || (gpi = *connection) == 0) return 2;
    if (M2C_FIELD(gpi, s32 *, GPI_CONN_SIMULATION) != 0) return 0;
    if (M2C_FIELD(gpi, s32 *, GPI_CONN_STATE) == GPI_STATE_DISCONNECTED) {
        gpiSetErrorString(connection, &gGpiMsgDisconnected);
        return 2;
    }
    if (gpiFindBuddyStatus(connection, profileId, &profile) == 0) return 0;
    M2C_FIELD(profile, s32 *, GPI_BUDDY_USE_COUNT)--;
    if (M2C_FIELD(gpi, s32 *, 0x100) == 0 && M2C_FIELD(profile, s32 *, GPI_BUDDY_USE_COUNT) <= 0) {
        gpiFree(M2C_FIELD(profile, s32 *, GPI_BUDDY_SIGNATURE));
        M2C_FIELD(profile, s32 *, GPI_BUDDY_SIGNATURE) = 0;
        if (gpiPeerConnectionDone(profile) != 0) gpiFreeBuddyList(connection, profile);
    }
    return 0;
}

/* Write the number of buddies on the gpi connection's list to `count`: 0 in
 * simulation mode.  Returns 2 when there is no connection, 0 otherwise. */
s32 gpiGetBuddyCount(void **connection, volatile s32 *count) {
    void *gpi;

    if (connection == 0 || (gpi = *connection) == 0) return GPI_ERROR_REFUSED;
    if (M2C_FIELD(gpi, s32 *, GPI_CONN_SIMULATION) != 0) {
        *count = 0;
        return 0;
    }
    *count = M2C_FIELD(gpi, s32 *, GPI_CONN_BUDDY_COUNT);
    return 0;
}

/* Copies the GameSpy buddy at `index` into `status`: the buddy's profile id,
 * presence status, its status and location strings and advertised address.
 * Returns 0 on success, 2 on a bad argument or a disconnected connection. */
s32 gpGetBuddyStatus(void **connection,s32 index,MatchPlayerInfo *status){
 void *gpiGetBuddyStatusByIndex(void **,s32);
 void StringCopyN(void *,s8 *,s32);
 void gpiSetErrorString(void **,void *);
 void AssertFailed(void *,void *,void *,s32);
 void MemSet(void *,s32,s32);
 extern M2C_UNK gGpiGetBuddyStatusName,gGpiMsgInvalidStatus,gGpiMsgInvalidIndex,gGpiAssertBuddyStatus,gGpiGpFileName;
 void *session; GpiBuddyStatus *buddy; GpiBuddyStatusDetails *details; s8 *string; s32 count;
 if(!connection || !(session=*connection))return 2;
 if(M2C_FIELD(session,s32 *,0x108)){MemSet(status,0,0x210);return 0;}
 if(!status){gpiSetErrorString(connection,&gGpiMsgInvalidStatus);return 2;}
 count=M2C_FIELD(session,s32 *,0x430);
 if(index<0 || index>=count){gpiSetErrorString(connection,&gGpiMsgInvalidIndex);return 2;}
 buddy=gpiGetBuddyStatusByIndex(connection,index);
 if(!buddy){gpiSetErrorString(connection,&gGpiMsgInvalidIndex);return 2;}
 details=buddy->details;
 if(!details)AssertFailed(&gGpiAssertBuddyStatus,&gGpiGpFileName,&gGpiGetBuddyStatusName,0x5cf);
 status->profileId=buddy->profileId;
 status->status=details->status;
 string=details->statusString;
 if(!string)*string=0;else StringCopyN(status->fields,string,256);
 string=details->locationString;
 if(!string)*string=0;else StringCopyN(status->name,string,256);
 status->ipAddr=details->ipAddr;
 status->port=details->port;
 return 0;
}

/* Writes to `index` the buddy-list index of the buddy with `profileId` on the
 * gpi `connection` (-1 when it has no presence details), or 0 in simulation mode;
 * returns 2 when there is no connection. */
s32 gpiGetBuddyIndex(void **connection,s32 profileId,s32 *index) {
 s32 gpiFindBuddyStatus(void **,s32,void **);
 void *buddy; GpiBuddyStatusDetails *details;
 if(connection==0 || *connection==0) return 2;
 if(M2C_FIELD(*connection,s32 *,GPI_CONN_SIMULATION)!=0) {*index=0; return 0;}
 if(gpiFindBuddyStatus(connection,profileId,&buddy)!=0 && (details=M2C_FIELD(buddy,GpiBuddyStatusDetails **,GPI_BUDDY_DETAILS))!=0) *index=details->index;
 else *index=-1;
 return 0;
}

/* Whether the connection has a live buddy-status record for `profileId` that has
 * its presence details filled in: false when there is no connection, when the
 * connection is in simulation mode, or when the buddy has no details. */
s32 HasBuddyProfile(void **connection, s32 profileId) {
    s32 gpiFindBuddyStatus(void **, s32, void **);
    void *buddy;
    if (connection == 0 || *connection == 0) return 0;
    if (M2C_FIELD(*connection, s32 *, GPI_CONN_SIMULATION) != 0) return 0;
    if (gpiFindBuddyStatus(connection, profileId, &buddy) != 0 && M2C_FIELD(buddy, s32 *, GPI_BUDDY_DETAILS) != 0) return 1;
    return 0;
}

/* Delete a buddy profile from the GameSpy connection by profile id: a null or
 * disconnected connection reports the disconnected message and fails with 2,
 * simulation mode does nothing; the deletion itself is the session's profile
 * delete request. */
s32 DeleteBuddyProfile(void **connection, s32 profileId) {
    s32 gpiAuthDeleteProfile(void **, s32);
    extern s32 gGpiMsgDisconnected;
    void *gpi;
    s32 result;

    if (connection == 0 || (gpi = *connection) == 0) return 2;
    if (M2C_FIELD(gpi, s32 *, GPI_CONN_SIMULATION) != 0) return 0;
    if (M2C_FIELD(gpi, s32 *, GPI_CONN_STATE) == GPI_STATE_DISCONNECTED) {
        gpiSetErrorString(connection, &gGpiMsgDisconnected);
        return 2;
    }
    result = gpiAuthDeleteProfile(connection, profileId);
    if (result == 0) return 0;
    return result;
}

