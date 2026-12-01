/* Split from main_02040340.c; original range 0x020407FC–0x02040E1C. */
#include "common.h"
void *GetConnection(void);

#pragma opt_strength_reduction off
/* Decide how to answer an incoming join request from peer (payload b/c,
 * mode d, force e) for the current session, returning the reply code. */
s32 ConnectionHandleJoin(s32 peer, s32 b, s32 c, s32 mode, s32 force);

#pragma opt_strength_reduction off
s32 func_0204063c(s32 arg0, s32 arg1, u16 arg2);
#pragma opt_strength_reduction reset
/* Keep a received connection command for resending: copy its payload words into
 * the connection's stored-command buffer, prefixed by the word count and stamped
 * with the peer it came from. */
void StoreConnectionCommand(s32 peerId, s32 *payload) {
    void MIi_CpuCopy32(void *, void *, u32);
    void *GetConnection(void);
    u32 wordCount = *payload + 2;

    if (wordCount > 2) {
        MIi_CpuCopy32(payload + 1, (u8 *)GetConnection() + CONN_SESSION_STORED_COMMAND_DATA, (wordCount - 2) * 4);
    }
    M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_STORED_COMMAND) = wordCount - 1;
    M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_STORED_COMMAND_PEER) = peerId;
}

/* Report the result of a connection command: in join/matchmaking mode it goes
 * through the matchmaking reporter, in the serving modes through the
 * connection-status reporter. */
void ReportConnectionCommandResult(s32 result) {
    void ReportConnectionStatusResult(s32);
    void ReportMatchmakingResult(s32);
    void *GetConnection(void);

    if (M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_MODE) == 0) {
        ReportMatchmakingResult(result);
        return;
    }
    ReportConnectionStatusResult(result);
}

/* Starts a connection to peer `peerId`.  When forced (or when no opponent is
   present) it only arms the connect flag and timer; otherwise it fills the
   session's target slot - from the Wi-Fi server list in server mode, else from
   the previous session - and sends the connection request. */
s32 SendJoinRequest(s32 peerId, s32 force) {
    s32 SendConnectionCommand(M2C_UNK, M2C_UNK, s32, u16, s32, s32);
    u64 GetSystemTick(void);
    void *GetConnection(void);
    s32 SBServerListGetServer(s32, M2C_UNK);
    s32 SBServerGetIp(s32 *);
    s32 SBServerGetIntValue(s32, M2C_UNK, s32);
    u16 SBServerGetPort(void *);
    extern M2C_UNK sDwcKeyPid;
    s32 fields[3];
    void *session, *session2;
    s32 server, fieldCount, requestType;

    if (force != 0 || (M2C_FIELD(GetConnection(), s32 *, 0x1c) == 0 && M2C_FIELD(GetConnection(), u16 *, 0x1a) == 0)) {
        M2C_FIELD(GetConnection(), s32 *, 0x1bc) = 1;
        session = GetConnection();
        M2C_FIELD(session, u64 *, 0x1c0) = GetSystemTick();
        M2C_FIELD(GetConnection(), s32 *, 0xf4) = peerId;
        return 0;
    }
    if (M2C_FIELD(GetConnection(), u8 *, 0x15) == 0) {
        server = SBServerListGetServer(M2C_FIELD(GetConnection(), s32 *, 0xe4), 0);
        session = GetConnection();
        M2C_FIELD(session, s32 *, 0xf4) = SBServerGetIntValue(server, (s32) &sDwcKeyPid, 0);
        session = GetConnection();
        M2C_FIELD(session, s32 *, 0x24) = SBServerGetIp((s32 *) server);
        session = GetConnection();
        M2C_FIELD(session, u16 *, 0xa4) = SBServerGetPort((void *) server);
        session = GetConnection();
        session2 = GetConnection();
        fieldCount = 1;
        M2C_FIELD(session, s32 *, 0x204) = M2C_FIELD(session2, s32 *, 0xf4);
    } else {
        if (M2C_FIELD(GetConnection(), u8 *, 0x15) == 1) {
            M2C_FIELD(GetConnection(), s32 *, 0xf4) = peerId;
        }
        M2C_FIELD(GetConnection(), s32 *, 0x204) = peerId;
        fields[1] = M2C_FIELD(GetConnection(), s32 *, 0x1c);
        fields[2] = M2C_FIELD(GetConnection(), u16 *, 0x1a);
        fieldCount = 3;
    }
    M2C_FIELD(GetConnection(), s32 *, 0x1c8) = 0x1770;
    session = GetConnection();
    M2C_FIELD(session, u64 *, 0x1cc) = GetSystemTick();
    M2C_FIELD(GetConnection(), s32 *, 0x1bc) = 0;
    requestType = M2C_FIELD(GetConnection(), s32 *, 0x208) != 0 ? 11 : 1;
    fields[0] = M2C_FIELD(GetConnection(), u8 *, 0x15);
    session2 = GetConnection();
    session = GetConnection();
    return SendConnectionCommand(requestType, peerId, M2C_FIELD(session2, s32 *, 0x24), M2C_FIELD(session, u16 *, 0xa4), (s32) &fields[0], fieldCount);
}

/* Scans the connection's peer records from the current cursor for the next
 * usable one: its payload must parse as a type-4 record whose VER field is 3
 * and whose FME field equals my own id; then starts a connection to it.
 * Stops and resets the timeout once it has wrapped around the record list. */
s32 TryConnectToPeer(s32 force, s32 fromCurrent, s32 preferredPeer) {
    s32 GetPlayerRecordId(void *, void *);
    s32 gpiGetBuddyIndex(void **, s32, s32 *);
    s32 gpGetBuddyStatus(void **, s32, void *);
    s32 ExtractKeyValue(s8 *, s8 *, s8 *, s32);
    s32 strtoul(void *, s32, s32);
    s32 GetLocalPlayerInfo(void);
    s32 IsPlayerRecordPresentThunk(void *);
    u64 GetSystemTick(void);
    s32 SendJoinRequest(s32, s32);
    extern M2C_UNK gKeyFME;
    extern M2C_UNK gKeyMDF;
    extern M2C_UNK gKeyVER;

    s32 info[4];
    s32 fields[4];
    u8 payload[0x208];
    s32 peerId;
    s32 found;
    s32 nextIndex;
    s32 scanFirst;
    s32 playerIndex;
    s32 resA;
    s32 resB;
    s32 verLen;
    s32 fmeLen;
    s32 mdfLen;

    if (fromCurrent != 0) {
        nextIndex = M2C_FIELD(GetConnection(), u8 *, 0x1a5);
    } else {
        if (M2C_FIELD(GetConnection(), u8 *, 0x1a5) >= M2C_FIELD(GetConnection(), s32 *, 0x344) - 1) {
            nextIndex = 0;
        } else {
            nextIndex = M2C_FIELD(GetConnection(), u8 *, 0x1a5) + 1;
        }
    }
    found = 0;
    scanFirst = fromCurrent == 0;
    for (;;) {
        if (scanFirst || found) {
            M2C_FIELD(GetConnection(), u8 *, 0x1a5)++;
            if (M2C_FIELD(GetConnection(), u8 *, 0x1a5) >= M2C_FIELD(GetConnection(), s32 *, 0x344)) {
                M2C_FIELD(GetConnection(), u8 *, 0x1a5) = 0;
            }
        }
        if (found && nextIndex == M2C_FIELD(GetConnection(), u8 *, 0x1a5)) {
            M2C_FIELD(GetConnection(), s32 *, 0x1c8) = 3000;
            M2C_FIELD(GetConnection(), u64 *, 0x1cc) = GetSystemTick();
            M2C_FIELD(GetConnection(), s32 *, 0x1bc) = 0;
            return 0;
        }
        found = 1;
        peerId = GetPlayerRecordId(GetLocalPlayerInfo(),
            M2C_FIELD(GetConnection(), s32 *, 0x2fc) +
            12 * M2C_FIELD((u8 *)GetConnection() + M2C_FIELD(GetConnection(), u8 *, 0x1a5), u8 *, 0x304));
        if (peerId == 0 || peerId == -1) {
            continue;
        }
        if (((s32 (*)(void *))IsPlayerRecordPresentThunk)(
                M2C_FIELD(GetConnection(), s32 *, 0x2fc) +
                12 * M2C_FIELD((u8 *)GetConnection() + M2C_FIELD(GetConnection(), u8 *, 0x1a5), u8 *, 0x304)) == 0) {
            continue;
        }
        for (playerIndex = 1; playerIndex <= (s32)M2C_FIELD(GetConnection(), u8 *, 0xd); playerIndex++) {
            if (peerId == M2C_FIELD((u8 *)GetConnection() + (playerIndex << 2), s32 *, 0xf4)) {
                break;
            }
        }
        if (playerIndex <= (s32)M2C_FIELD(GetConnection(), u8 *, 0xd)) {
            continue;
        }
        resA = gpiGetBuddyIndex((void **)M2C_FIELD(GetConnection(), void **, 0), peerId, &fields[1]);
        resB = gpGetBuddyStatus((void **)M2C_FIELD(GetConnection(), void **, 0), fields[1], &info[2]);
        if ((resA | resB) != 0 || info[3] != 4) {
            continue;
        }
        verLen = ExtractKeyValue((s8 *)&gKeyVER, (s8 *)&fields[3], (s8 *)payload, 0x2f);
        fmeLen = ExtractKeyValue((s8 *)&gKeyFME, (s8 *)&fields[2], (s8 *)payload, 0x2f);
        mdfLen = ExtractKeyValue((s8 *)&gKeyMDF, (s8 *)&fields[0], (s8 *)payload, 0x2f);
        if (!(verLen > 0 && fmeLen > 0 && mdfLen > 0)) {
            continue;
        }
        if (strtoul(&fields[3], 0, 10) != 3) {
            continue;
        }
        if (strtoul(&fields[2], 0, 10) != M2C_FIELD(GetConnection(), u8 *, 0x16)) {
            continue;
        }
        if (peerId == preferredPeer) {
            force = 1;
        }
        return SendJoinRequest(peerId, force);
    }
}

/* Start the session's connection in the mode it was opened with: forget the
   peer and own player ids, stamp the attempt time, then announce the
   matchmaking parameter (mode 0, joining through the master), connect straight
   to the preferred peer (mode 1), or report that the serving session has none
   (mode 3).  Returns 0 when the step failed, 1 otherwise. */
s32 StartConnection(M2C_UNK preferredPeer) {
 void *GetConnection(); unsigned long long GetSystemTick(); s32 SendMatchmakingParameter(); s32 TryConnectToPeer(); M2C_UNK SetConnectionState(M2C_UNK); M2C_UNK ReportConnectionError(M2C_UNK,s32);
 void ReportMatchmakingResult(s32); void *p;
 M2C_FIELD(GetConnection(),s32*,CONN_SESSION_SELF_ID)=0;
 M2C_FIELD(GetConnection(),s32*,CONN_SESSION_JOIN_PEER)=0;
 M2C_FIELD(GetConnection(),u8*,0x1a7)=0;
 p=GetConnection();
 M2C_FIELD(p,unsigned long long*,CONN_SESSION_ATTEMPT_TICK)=GetSystemTick();
 if(M2C_FIELD(GetConnection(),u8*,CONN_SESSION_MODE)==0) {
 SetConnectionState(3); SendMatchmakingParameter(0); if(((s32 (*)())ReportMatchmakingResult)())return 0;
 } else if(M2C_FIELD(GetConnection(),u8*,CONN_SESSION_MODE)==1) {
 TryConnectToPeer(0,0,preferredPeer); if(((s32 (*)())ReportConnectionCommandResult)())return 0;
 } else if(M2C_FIELD(GetConnection(),u8*,CONN_SESSION_MODE)==3) {
 ReportConnectionError(6,0xfffec5e6);return 0;
 }
 return 1;
}

/* Withdraws the join request outstanding to peerId: tells the peer's stored
 * slot address that we cancel (connection command 5), then clears the pending
 * join id and returns the send result. */
s32 CancelJoinRequest(s32 peerId) {
    s32 SendConnectionCommand(M2C_UNK, M2C_UNK, s32, u16, s32, s32);
    void *GetConnection();
    s32 result;
    void *conn;

    conn = GetConnection();
    result = SendConnectionCommand(5, peerId, M2C_FIELD(conn, s32 *, CONN_SESSION_PEER_DATA), M2C_FIELD(GetConnection(), u16 *, CONN_SESSION_PEER_DATA_PORT), 0, 0);
    M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_JOIN_PEER) = 0;
    return result;
}

#pragma opt_strength_reduction off
s32 AdvancePeerConnection(M2C_UNK arg0);
#pragma opt_strength_reduction reset
/* Restarts a stalled connection attempt: in serving mode (3) there is nobody to
 * join, so it tells the peers the connection closed and reports error 6;
 * otherwise it resets the peer slot counter and own id, frees any NAT
 * negotiation session and either reconnects to the existing peers or starts a
 * fresh connection.  Returns 0 once the error was reported. */
s32 RestartConnection(void);

#pragma opt_strength_reduction off
/* Tell every peer the session is over: send it the disconnect command (10)
   with its address and port, and fail out on the first send error.  Then clear
   the armed-connection flag and, marking the kick-out in progress, close the
   local connection. */
s32 DisconnectAllPeers(void);
