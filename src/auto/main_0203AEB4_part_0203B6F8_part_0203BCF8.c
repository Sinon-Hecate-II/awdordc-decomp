/* Split from main_0203AEB4.c; original range 0x0203B6F8–0x0203BE54. */
#include "common.h"
#include "net_session.h"

/* Return the player slot whose profile id is `profileId`, or -1 when there is no
 * match session or no player with that id. */
s32 GetSessionPlayerSlot(s32 profileId);

/* Restart the match session's paced think clock: clear the pass counter and
 * record the current tick, so the next connection pump waits a full interval. */
void MatchSession_ResetThinkTimer(void);

/* Sends the match session's GameSpy status and location strings to the lobby;
   a status of -1 and null strings fall back to the values cached on the
   connection.  Does nothing until the NAS login has completed. */
s32 SetGpiStatus(s32 status, void *statusString, void *locationString);

/* Tell the match session that player slot `slot` changed: run its slot-changed
 * callback unless the match is running, then, when it has an info callback, read
 * the slot's player info from the session's player record and hand it over. */
void NotifyPlayerSlotChanged(s32 slot);

/* Drop the registered online-match session: clear the session pointer kept by
 * gMatchSessionMgr, so no match session is running after this. */
void ClearMatchSession(void);

/* Paced think of the online match session: once every 300 tick units it bumps the
 * session's think counter, pumps its GameSpy connection and records the new tick;
 * returns the pump's result (nonzero tells the caller to stop this update pass). */
s32 MatchSession_Think(void);

/* Abandon the match session's setup: mark the session idle and rewind its
 * match-setup step and pass counter. Does nothing when there is no session. */
void MatchSession_Teardown(void);

#pragma opt_strength_reduction off
/* Match the session's local player table against the GameSpy buddy list:
 * confirm entries that are already buddies, drop stale buddies, and request
 * a buddy connection for each player whose address is still unknown. Runs as
 * one step of the session update and stops early when a request is pending. */
void SyncSessionPlayerConnections(M2C_UNK *arg0,s32 playerCount);
#pragma opt_strength_reduction reset
/* The match session's setup has completed: tell the app through its event
 * callback (no error, with the player-list dirty flag) and mark the session
 * finished. */
void MatchSession_Finish(void);

#pragma opt_propagation off
/* Clear the record of player slot `slot` and fold that player's battle stats
 * into the record of slot `targetSlot` through the session's stats callback.
 * Does nothing while no match session is running. */
void MatchSession_ClearPlayerRecord(u8 *playerRecords, u32 slot, u32 targetSlot);
#pragma opt_propagation reset
/* Look for the player `profileId` among the session's player records before
   `slot` and merge the duplicate: the record that is already joined survives and
   the other one (with its battle stats) is folded into it, then the player list
   is marked dirty. Returns 1 when the player was found, 0 otherwise. */
s32 MatchSession_MergeDuplicatePlayer(u8 *playerRecords, s32 slot, s32 profileId);

s32 ResolvePlayerSlot(u8 *records, s32 count, s32 profileId);

/* Send the GameSpy addbuddy request that asks to add session player `profileId`
 * as a buddy (no reason string), reporting any gpi error it returns. */
s32 AddSessionPlayerBuddy(s32 profileId);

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
s32 MatchSession_HasPendingInfo(void) {
    extern M2C_UNK gMatchSessionMgr;
    return M2C_FIELD(M2C_FIELD(&gMatchSessionMgr, void **, MATCH_SESSION_MGR_SESSION), s32 *, MATCH_SESSION_PENDING_INFO);
}

/* Shut the NAT negotiation session down, or, while NatNeg_Think is running,
 * ask it to shut the session down once it returns. */
void NatNeg_RequestShutdown(void) {
    void NatNeg_Shutdown(void);
    extern M2C_UNK gConnectionMgr;
    if (M2C_FIELD(&gConnectionMgr, s32 *, CONN_MGR_NATNEG_THINKING) != 0) {
        M2C_FIELD(&gConnectionMgr, s32 *, CONN_MGR_NATNEG_SHUTDOWN) = 1;
        return;
    }
    NatNeg_Shutdown();
}

/* Leave the online match session when it can be left cleanly: disconnect from
 * the match and return 1, or leave the session open and return 0. */
s32 LeaveOnlineSession(void) {
    s32 CanLeaveOnlineSession(void);
    void DisconnectConnection(void);
    if (CanLeaveOnlineSession() == 0) {
        return 0;
    }
    DisconnectConnection();
    return 1;
}

/* Nonzero when the online match session can be left cleanly: no network error,
 * a connection is open, the network session is online (NET_STATE_SESSION) and no
 * connection change is in progress (CONN_SESSION_BUSY). */
s32 CanLeaveOnlineSession(void) {
    s32 HasNetError();
    s32 GetNetSessionState();
    void *GetConnection();
    if (HasNetError() != 0) {
        return 0;
    }
    if ((GetConnection() == NULL) || (GetNetSessionState() != NET_STATE_SESSION) || (M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_BUSY) != 0)) {
        return 0;
    }
    return 1;
}

/* Ask for the hosted match to start once its online session is up: if the
 * connection is already in the match state, fix the session capacity at the
 * current player count, publish the session status and run the callback;
 * otherwise remember the callback and let the connection update start the
 * match when it reaches CONN_STATE_MATCH. */
s32 RequestMatchStart(void (*callback)(s32), s32 data) {
    s32 HasNetError(void);
    void *GetConnection(void);
    s32 GetNetSessionState(void);
    void ReportGpiSessionStatus(void);
    void *connection;

    if (HasNetError() != 0 || !GetConnection() ||
        M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_MODE) != 2 ||
        (GetNetSessionState() != NET_STATE_STARTING && GetNetSessionState() != NET_STATE_MATCH)) {
        return 0;
    }
    if (M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_STATE) == CONN_STATE_MATCH) {
        connection = GetConnection();
        M2C_FIELD(connection, u8 *, CONN_SESSION_CAPACITY) = M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_PLAYER_COUNT);
        ReportGpiSessionStatus();
        if (callback) callback(data);
    } else {
        M2C_FIELD(GetConnection(), void (**)(s32), CONN_SESSION_MATCH_START_CALLBACK) = callback;
        M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_MATCH_START_DATA) = data;
        M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_MATCH_START_PENDING) = 1;
    }
    return 1;
}

