/* Split from main_0203AEB4.c; original range 0x0203AEB4–0x0203B63C. */
#include "common.h"
#include "net_session.h"

/* Return the player slot whose profile id is `profileId`, or -1 when there is no
 * match session or no player with that id. */
s32 GetSessionPlayerSlot(s32 profileId) {
 extern M2C_UNK gMatchSessionMgr; s32 GetSessionPlayerId(s32);
 s32 slot;
 if(!M2C_FIELD(&gMatchSessionMgr,void **,MATCH_SESSION_MGR_SESSION)||!profileId)return -1;
 for(slot=0;slot<M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,MATCH_SESSION_MGR_SESSION),s32 *,MATCH_SESSION_PLAYER_COUNT);slot++) {
 if(profileId==GetSessionPlayerId(slot))return slot;
 }return -1;
}

/* Restart the match session's paced think clock: clear the pass counter and
 * record the current tick, so the next connection pump waits a full interval. */
void MatchSession_ResetThinkTimer(void) {
    extern M2C_UNK gMatchSessionMgr;
    u64 GetSystemTick(void);
    u64 tick;
    void *session = M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION);

    if (!session) return;
    M2C_FIELD(session, s32 *, MATCH_SESSION_THINK_COUNT) = 0;
    tick = GetSystemTick();
    M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), u64 *, MATCH_SESSION_THINK_TICK) = tick;
}

/* Sends the match session's GameSpy status and location strings to the lobby;
   a status of -1 and null strings fall back to the values cached on the
   connection.  Does nothing until the NAS login has completed. */
s32 SetGpiStatus(s32 status, void *statusString, void *locationString) {
    extern M2C_UNK gMatchSessionMgr;
    s32 IsNasLoginDone(void);
    s32 gpiSetStatusInfo(void *, s32, void *, void *);
    if (!M2C_FIELD(&gMatchSessionMgr, void **, 8) || !IsNasLoginDone()) return 0;
    if (status == -1) status = M2C_FIELD(*M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), void ***, MATCH_SESSION_CONNECTION), s32 *, GPI_CONN_CACHED_STATUS);
    if (!statusString) statusString = (u8 *)*M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), void ***, MATCH_SESSION_CONNECTION) + GPI_CONN_STATUS_STRING;
    if (!locationString) locationString = (u8 *)*M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), void ***, MATCH_SESSION_CONNECTION) + GPI_CONN_LOCATION_STRING;
    return gpiSetStatusInfo(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), void **, MATCH_SESSION_CONNECTION), status, statusString, locationString);
}

/* Tell the match session that player slot `slot` changed: run its slot-changed
 * callback unless the match is running, then, when it has an info callback, read
 * the slot's player info from the session's player record and hand it over. */
void NotifyPlayerSlotChanged(s32 slot) {
 extern M2C_UNK gMatchSessionMgr; s32 GetMatchPlayerRecordInfo(void *,void *);
 u32 infoOut[132]; void *p=M2C_FIELD(&gMatchSessionMgr,void **,8); s32 status;
 if(M2C_FIELD(p,void **,MATCH_SESSION_SLOT_CB)&&M2C_FIELD(p,s32 *,MATCH_SESSION_STATUS)!=MATCH_SESSION_STATUS_RUNNING)
 M2C_FIELD(p,void (**)(s32,s32),MATCH_SESSION_SLOT_CB)(slot,M2C_FIELD(p,s32 *,MATCH_SESSION_SLOT_DATA));
 p=M2C_FIELD(&gMatchSessionMgr,void **,8);
 if(!M2C_FIELD(p,void **,MATCH_SESSION_INFO_CB))return;
 status=GetMatchPlayerRecordInfo((u8 *)M2C_FIELD(p,void **,MATCH_SESSION_PLAYERS)+slot*MATCH_SESSION_PLAYER_SIZE,infoOut+66);
 p=M2C_FIELD(&gMatchSessionMgr,void **,8);
 M2C_FIELD(p,void (**)(s32,s32,void *,s32),MATCH_SESSION_INFO_CB)(slot,status,infoOut+66,M2C_FIELD(p,s32 *,MATCH_SESSION_INFO_DATA));
}

/* Drop the registered online-match session: clear the session pointer kept by
 * gMatchSessionMgr, so no match session is running after this. */
void ClearMatchSession(void) {
    extern M2C_UNK gMatchSessionMgr;

    M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION) = 0;
}

/* Paced think of the online match session: once every 300 tick units it bumps the
 * session's think counter, pumps its GameSpy connection and records the new tick;
 * returns the pump's result (nonzero tells the caller to stop this update pass). */
s32 MatchSession_Think(void) {
    extern M2C_UNK gMatchSessionMgr;
    u64 GetSystemTick(void);
    u64 _ll_udiv(u64, u64);
    s32 gpiThinkConnection(void *);
    s32 result = 0;
    void *session = M2C_FIELD(&gMatchSessionMgr, void **, 8);

    if (_ll_udiv((GetSystemTick() - M2C_FIELD(session, u64 *, MATCH_SESSION_THINK_TICK)) << 6, 0x82EA) >= 300) {
        M2C_FIELD(session, s32 *, MATCH_SESSION_THINK_COUNT)++;
        result = gpiThinkConnection(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), void **, MATCH_SESSION_CONNECTION));
        M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), u64 *, MATCH_SESSION_THINK_TICK) = GetSystemTick();
    }
    return result;
}

/* Abandon the match session's setup: mark the session idle and rewind its
 * match-setup step and pass counter. Does nothing when there is no session. */
void MatchSession_Teardown(void) {
    extern M2C_UNK gMatchSessionMgr;
    if (!M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION)) return;
    M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), s32 *, MATCH_SESSION_STATUS) = 0;
    M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), u8 *, MATCH_SESSION_STATE) = 0;
    M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), u8 *, MATCH_SESSION_STEP) = 0;
}

#pragma opt_strength_reduction off
/* Match the session's local player table against the GameSpy buddy list:
 * confirm entries that are already buddies, drop stale buddies, and request
 * a buddy connection for each player whose address is still unknown. Runs as
 * one step of the session update and stops early when a request is pending. */
void SyncSessionPlayerConnections(M2C_UNK *arg0,s32 playerCount){
extern M2C_UNK gMatchSessionMgr;
s32 gpiGetBuddyCount(void *,s32 *);s32 gpGetBuddyStatus(void *,s32,s32);s32 DeleteBuddyProfile(void *,s32);
u32 ReportNetError();s32 GetSessionPlayerId(s32);s32 IsPlayerRecordJoined(void *);void AssignPlayerRecordId(void *,s32);void MarkPlayerRecordJoined(void *);
s32 MatchSession_MergeDuplicatePlayer(u8 *,s32,s32);s32 gpiGetBuddyIndex(void *,s32,s32 *);s32 AddSessionPlayerBuddy(s32);
s32 GetLocalPlayerInfo(void);s32 GetPlayerRecordId(s32,s32);void FormatPlayerNasId(s32,void *,void *);
void HandlePeerConnectResult(s32,void *,s32);s32 gpiProfileSearch(void *,s32,s32,s32,s32,void *,s32,s32,void (*)(s32,void *,s32),s32);
s32 i,remoteCount,remoteIndex;u32 buddyInfo[132];u32 peerAddress[6];s32 slot,profileId;u8 *a=(u8 *)arg0;
if(!M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1e)){
ReportNetError(gpiGetBuddyCount(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),void **,4),&remoteCount));
#pragma opt_loop_invariants off
for(remoteIndex=0;remoteIndex<remoteCount;remoteIndex++){
ReportNetError(gpGetBuddyStatus(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),void **,4),remoteIndex,(s32)buddyInfo));
for(slot=0;slot<playerCount;slot++){
if((s32)buddyInfo[0]==GetSessionPlayerId(slot)){
if(!IsPlayerRecordJoined(a+slot*12)){
AssignPlayerRecordId(a+slot*12,buddyInfo[0]);MarkPlayerRecordJoined(a+slot*12);
M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1d)=1;
}break;
}}
if(slot==playerCount){
ReportNetError(DeleteBuddyProfile(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),void **,4),buddyInfo[0]));
remoteCount--;remoteIndex--;
}}
M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1e)=1;
}
while(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c)<playerCount){
profileId=GetSessionPlayerId(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c));
if(profileId){
if(!MatchSession_MergeDuplicatePlayer(a,M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c),profileId)){
ReportNetError(gpiGetBuddyIndex(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),void **,4),profileId,&remoteIndex));
if(remoteIndex==-1)AddSessionPlayerBuddy(profileId);
}
}else{
if(GetPlayerRecordId(GetLocalPlayerInfo(),(s32)(a+M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c)*12))==-1){
FormatPlayerNasId(GetLocalPlayerInfo(),a+M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c)*12,peerAddress);
gpiProfileSearch(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),void **,4),0,0,0,0,peerAddress,0,0,HandlePeerConnectResult,M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c));
M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1e)=2;return;
}}
M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,0x1c)++;
}
}
#pragma opt_strength_reduction reset
/* The match session's setup has completed: tell the app through its event
 * callback (no error, with the player-list dirty flag) and mark the session
 * finished. */
void MatchSession_Finish(void) {
    extern M2C_UNK gMatchSessionMgr;
    void *session = M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION);

    M2C_FIELD(session, void (**)(s32, u8, s32), MATCH_SESSION_EVENT_CB)(0, M2C_FIELD(session, u8 *, MATCH_SESSION_DIRTY), M2C_FIELD(session, s32 *, MATCH_SESSION_EVENT_DATA));
    M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), s32 *, MATCH_SESSION_STATUS) = MATCH_SESSION_STATUS_FINISHED;
}

#pragma opt_propagation off
/* Clear the record of player slot `slot` and fold that player's battle stats
 * into the record of slot `targetSlot` through the session's stats callback.
 * Does nothing while no match session is running. */
void MatchSession_ClearPlayerRecord(u8 *playerRecords, u32 slot, u32 targetSlot) {
    extern M2C_UNK gMatchSessionMgr;
    void MI_CpuFill8(void *, s32, u32);
    void *p = M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION);

    if (!p) return;
    MI_CpuFill8(playerRecords + slot * 12, 0, 12);
    p = M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION);
    if (M2C_FIELD(p, void (**)(u32, u32, u32), MATCH_SESSION_STATS_CB))
        M2C_FIELD(p, void (**)(u32, u32, u32), MATCH_SESSION_STATS_CB)(slot, targetSlot, M2C_FIELD(p, u32 *, MATCH_SESSION_STATS_DATA));
}
#pragma opt_propagation reset
/* Look for the player `profileId` among the session's player records before
   `slot` and merge the duplicate: the record that is already joined survives and
   the other one (with its battle stats) is folded into it, then the player list
   is marked dirty. Returns 1 when the player was found, 0 otherwise. */
s32 MatchSession_MergeDuplicatePlayer(u8 *playerRecords, s32 slot, s32 profileId) {
 extern M2C_UNK gMatchSessionMgr; s32 GetSessionPlayerId(s32); s32 IsPlayerRecordJoined(void *);
 s32 i,id;
 for(i=0;i<slot;i++) {
 id=GetSessionPlayerId(i);
 if(id&&id==profileId) {
 if(IsPlayerRecordJoined(playerRecords+slot*12)&&!IsPlayerRecordJoined(playerRecords+i*12))MatchSession_ClearPlayerRecord(playerRecords,i,slot);
 else MatchSession_ClearPlayerRecord(playerRecords,slot,i);
 M2C_FIELD(M2C_FIELD(&gMatchSessionMgr,void **,8),u8 *,MATCH_SESSION_DIRTY)=1;return 1;
 }
 }return 0;
}

s32 ResolvePlayerSlot(u8 *records, s32 count, s32 profileId) {
    extern M2C_UNK gMatchSessionMgr;
    s32 GetSessionPlayerId(s32);
    s32 GetPlayerRecordType(void *);
    s32 IsPlayerRecordJoined(void *);
    void AssignPlayerRecordId(void *, s32);
    void MarkPlayerRecordJoined(void *);
    void MatchSession_ClearPlayerRecord(u8 *, u32, u32);

    s32 id, i, j;
    u32 *typeRecord;
    u8 *current;
    u8 *duplicate;
    s32 result = -1;

    i = 0;
    if (count > 0) {
        typeRecord = (u32 *)records;
        current = records;
        do {
            id = GetSessionPlayerId(i);
            if (id != 0) {
                if (id == profileId) {
                    result = i;
                }
                j = i + 1;
                if (j < count) {
                    duplicate = records + j * 12;
                    do {
                        if (id == GetSessionPlayerId(j)) {
                            if (GetPlayerRecordType(typeRecord) == 2 &&
                                GetPlayerRecordType(duplicate) == 3) {
                                AssignPlayerRecordId(current, id);
                            }
                            if (IsPlayerRecordJoined(duplicate)) {
                                MarkPlayerRecordJoined(current);
                            }
                            MatchSession_ClearPlayerRecord(records, j, i);
                            M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, 8), u8 *, 0x1D) = 1;
                        }
                        duplicate += 12;
                    } while (++j < count);
                }
            }
            typeRecord += 3;
            current += 12;
        } while (++i < count);
    }

    return result;
}

/* Send the GameSpy addbuddy request that asks to add session player `profileId`
 * as a buddy (no reason string), reporting any gpi error it returns. */
s32 AddSessionPlayerBuddy(s32 profileId) {
    extern M2C_UNK gMatchSessionMgr;
    extern M2C_UNK sEmptyBuddyReason;
    s32 gpiAddBuddy(void *, s32, void *);
    u32 ReportNetError();
    s32 result = gpiAddBuddy(M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), void **, MATCH_SESSION_CONNECTION), profileId, &sEmptyBuddyReason);
    ReportNetError(result);
    return result;
}

s32 FetchMatchPlayerInfo(s32 arg0,s32 arg1);

/* Converts a GameSpy Presence failure to a matchmaking error and returns the original result. */
u32 ReportNetError(u32 result, u32 unused, u32 detailOffset);

/* Callback for a pending GPI peer connection: matches the returned profile ids
 * to slots in the online-match session's player table, drops peers that are no
 * longer known, and marks the session ready for the next setup step. */
void HandlePeerConnectResult(s32 connection, void *result, s32 index);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
/* Callback for an incoming session-player message (buf): walk the online-session
   player records and, for a record whose peer name or key matches the message's
   name (+0x8e) or key (+0x97), register the peer on the connection and mark it
   joined; then remove the message's player from the session if it matched, or
   reject it otherwise. Ignores messages that are not type 0. */
void AddBuddyProfileCallback(void **conn, void *buf, s32 unused);
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
#pragma opt_propagation reset

/* gpiGetInfo callback for one player's info: walks the match session's player
 * records and fills in the id of each record that is still unassigned, matching
 * it by formatted NAS id (type-1 records) or by player id (type-2/3 records).
 * When a record was filled, resolves the player's slot and marks the session
 * dirty. Messages with a nonzero status are ignored. */
void HandleGpiPlayerInfo(s32 unused, void *message);

/* Whether the match session has a GPI player-info request outstanding (the
 * session pump reads the info socket while this or the socket itself is up). */
s32 MatchSession_HasPendingInfo(void);

/* Shut the NAT negotiation session down, or, while NatNeg_Think is running,
 * ask it to shut the session down once it returns. */
void NatNeg_RequestShutdown(void);

/* Leave the online match session when it can be left cleanly: disconnect from
 * the match and return 1, or leave the session open and return 0. */
s32 LeaveOnlineSession(void);

/* Nonzero when the online match session can be left cleanly: no network error,
 * a connection is open, the network session is online (NET_STATE_SESSION) and no
 * connection change is in progress (CONN_SESSION_BUSY). */
s32 CanLeaveOnlineSession(void);

/* Ask for the hosted match to start once its online session is up: if the
 * connection is already in the match state, fix the session capacity at the
 * current player count, publish the session status and run the callback;
 * otherwise remember the callback and let the connection update start the
 * match when it reaches CONN_STATE_MATCH. */
s32 RequestMatchStart(void (*callback)(s32), s32 data);

