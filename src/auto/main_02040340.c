/* 11 functions from 0x02040340 to 0x020411DC (main), found by ds-decomp. */
#include "common.h"
void *GetConnection(void);

#pragma opt_strength_reduction off
/* Decide how to answer an incoming join request from peer (payload b/c,
 * mode d, force e) for the current session, returning the reply code. */
s32 ConnectionHandleJoin(s32 peer, s32 b, s32 c, s32 mode, s32 force) {
s32 HasBuddyProfile(s32,s32); s32 IsConnectionMember(s32); void Qr2_StateChanged(s32); s32 CancelJoinRequest(s32); void ReportConnectionCommandResult(s32);
extern u8 gConnectionMgr[];
s32 result; void *session;
switch(M2C_FIELD(GetConnection(),u8*,0x15)) {
case 1:
 if(!HasBuddyProfile(M2C_FIELD(GetConnection(),s32*,0),peer)){result=255;break;}
 if(!IsConnectionMember(peer)){result=3;break;}
case 0:
 if(mode!=M2C_FIELD(GetConnection(),u8*,0x15) || M2C_FIELD(GetConnection(),u8*,0x1a9)!=0 || (session=GetConnection(), M2C_FIELD(session,u8*,0x14)==M2C_FIELD(GetConnection(),u8*,0x16)) || (M2C_FIELD(GetConnection(),u8*,0x17)!=0 && (session=GetConnection(), M2C_FIELD(session,s32*,0x20)==M2C_FIELD(GetConnection(),s32*,0x200)))) {
 result=3;
 if(M2C_FIELD(GetConnection(),u8*,0x15)==0 && M2C_FIELD(M2C_FIELD(GetConnection(),void**,0x10),s32*,0xb4)==0 && M2C_FIELD(GetConnection(),u8*,0x17)!=0 && (session=GetConnection(),M2C_FIELD(session,s32*,0x20)==M2C_FIELD(GetConnection(),s32*,0x200))) Qr2_StateChanged(M2C_FIELD(GetConnection(),s32*,0x10));
 break;
 }
 if(!((M2C_FIELD(GetConnection(),s32*,0x1a0)==3 || M2C_FIELD(GetConnection(),s32*,0x1a0)==4) && (M2C_FIELD(GetConnection(),s32*,0x1c)!=0 || M2C_FIELD(GetConnection(),u16*,0x1a)!=0)) || (b==0 && c==0)){result=4;break;}
 if(M2C_FIELD(GetConnection(),s32*,0x204)!=0) {
 if(peer==M2C_FIELD(GetConnection(),s32*,0x204)){
 if(force!=0 || (M2C_FIELD(GetConnection(),s32*,0x200)<peer && peer!=M2C_FIELD(GetConnection(),s32*,0x208)))result=2;else result=255;
 }else{
 if(force!=0 || (M2C_FIELD(GetConnection(),s32*,0x200)<peer && M2C_FIELD(GetConnection(),s32*,0x208)==0)) {
 CancelJoinRequest(M2C_FIELD(GetConnection(),s32*,0x204));
 if(((s32 (*)())ReportConnectionCommandResult)())return 255;
 result=2;
 }else result=3;
 }
 }else result=2;
 break;
case 2:
 if(!HasBuddyProfile(M2C_FIELD(GetConnection(),s32*,0),peer)){result=255;break;}
 if(mode!=3 || (session=GetConnection(), M2C_FIELD(session,u8*,0x14)==M2C_FIELD(GetConnection(),u8*,0x16))){result=3;break;}
 if(gConnectionMgr[0x1c]==1 && gConnectionMgr[0x1d]==1){result=19;break;}
 if(!(M2C_FIELD(GetConnection(),s32*,0x1a0)==10 && (M2C_FIELD(GetConnection(),s32*,0x1c)!=0 || M2C_FIELD(GetConnection(),u16*,0x1a)!=0)) || (b==0 && c==0)){result=4;break;}
 result=2;
}
return result;
}

#pragma opt_strength_reduction off
s32 func_0204063c(s32 arg0, s32 arg1, u16 arg2) {
    s32 SendConnectionCommand(M2C_UNK, M2C_UNK, s32, u16, s32, s32);
    void *GetConnection(void);
    void Qr2_StateChanged(s32);
    u8 FindUnusedPlayerSlot(void);
    void ResetConnectionSync(s32);
    s32 loc[2];
    s32 i, r;
    void *p, *q;

    if (M2C_FIELD(GetConnection(), u8 *, 0x17) != 0 && arg0 == M2C_FIELD(GetConnection(), s32 *, 0x20)) return 0;
    M2C_FIELD(GetConnection(), u8 *, 0x17) = 1;
    M2C_FIELD(GetConnection(), s32 *, 0x20) = arg0;
    M2C_FIELD(GetConnection(), s32 *, 0x1bc) = 0;
    M2C_FIELD(GetConnection(), s32 *, 0x1c8) = 0;
    Qr2_StateChanged(M2C_FIELD(GetConnection(), s32 *, 0x10));
    M2C_FIELD(GetConnection(), s32 *, 0x204) = 0;
    p = GetConnection();
    M2C_FIELD((u8 *)p + ((M2C_FIELD(GetConnection(), u8 *, 0x14) + 1) << 2), s32 *, 0xf4) = arg0;
    p = GetConnection();
    M2C_FIELD((u8 *)p + ((M2C_FIELD(GetConnection(), u8 *, 0x14) + 1) << 2), s32 *, 0x24) = arg1;
    p = GetConnection();
    M2C_FIELD((u8 *)p + ((M2C_FIELD(GetConnection(), u8 *, 0x14) + 1) << 1), u16 *, 0xa4) = arg2;
    M2C_FIELD(GetConnection(), s32 *, 0x1b8) = arg1;
    M2C_FIELD((u8 *)GetConnection() + 0x100, u16 *, 0xb4) = arg2;
    p = GetConnection();
    q = GetConnection();
    M2C_FIELD((u8 *)p + (M2C_FIELD(q, u8 *, 0x14) + 1), u8 *, 0x2d0) = FindUnusedPlayerSlot();
    loc[0] = arg0;
    p = GetConnection();
    q = GetConnection();
    i = 1;
    loc[1] = M2C_FIELD((u8 *)p + (M2C_FIELD(q, u8 *, 0x14) + i), u8 *, 0x2d0);
    for (i = 1; i <= (s32)M2C_FIELD(GetConnection(), u8 *, 0x14); i++) {
        p = GetConnection();
        q = GetConnection();
        r = SendConnectionCommand(7, M2C_FIELD((u8 *)p + (i << 2), s32 *, 0xf4), M2C_FIELD((u8 *)q + (i << 2), s32 *, 0x24), M2C_FIELD((u8 *)GetConnection() + (i << 1), u16 *, 0xa4), (s32)loc, 2);
        if (r) return r;
    }
    ResetConnectionSync(1);
    return 0;
}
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
s32 AdvancePeerConnection(M2C_UNK arg0) {
    u64 GetSystemTick(void);
    M2C_UNK TryConnectToPeer(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK RefreshConnection(M2C_UNK);
    M2C_UNK ReconnectUnlessServing(void);
    M2C_UNK ClosePeerConnection(M2C_UNK);
    s32 SendPeerSyncNotice(s32, M2C_UNK);
    void Qr2_StateChanged(s32);
    M2C_UNK NatNeg_ReleasePeer(s32);
    M2C_UNK SetConnectionState(M2C_UNK);
    void *GetConnection(void);
    s32 var_r4;
    s32 var_r5;
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r6;

    if ((M2C_FIELD(GetConnection(), u8 *, 0x17) != 0) && (temp_r4 = GetConnection(), (M2C_FIELD(temp_r4, s32 *, 0x20) == M2C_FIELD(GetConnection(), s32 *, 0x200)))) {
        var_r4 = 0;
    } else {
        var_r4 = 1;
    }
    if (var_r4 != 0) {
        M2C_FIELD(GetConnection(), u8 *, 0x17) = 0;
        M2C_FIELD(GetConnection(), s32 *, 0x20) = 0;
        Qr2_StateChanged(M2C_FIELD(GetConnection(), s32 *, 0x10));
        if ((u32) M2C_FIELD(GetConnection(), u8 *, 0xD) < 0x1FU) {
            temp_r6 = GetConnection();
            M2C_FIELD((temp_r6 + ((M2C_FIELD(GetConnection(), u8 *, 0xD) + 1) << 2)), s32 *, 0xF4) = 0;
        }
        M2C_FIELD(GetConnection(), u8 *, 0x3CC) = 0xFF;
        if (M2C_FIELD(GetConnection(), s32 *, 0x19C) != 0) {
            NatNeg_ReleasePeer(M2C_FIELD(GetConnection(), s32 *, 0x19C));
            M2C_FIELD(GetConnection(), s32 *, 0x19C) = 0;
        }
        temp_r6 = GetConnection();
        M2C_FIELD(temp_r6, u8 *, 0x14) = (u8) M2C_FIELD(GetConnection(), u8 *, 0xD);
        M2C_FIELD(GetConnection(), s32 *, 0x204) = 0;
    }
    if (var_r4 == 0) {
        if (M2C_FIELD(GetConnection(), u8 *, 0x15) != 3) {
            ReconnectUnlessServing();
        }
        goto done;
    }
    if (M2C_FIELD(GetConnection(), u8 *, 0x15) == 0) {
        SetConnectionState(3);
        M2C_FIELD(GetConnection(), s32 *, 0xE8) = 2;
        temp_r4_2 = GetConnection();
        M2C_FIELD(temp_r4_2, u64 *, 0xEC) = GetSystemTick();
        goto done;
    }
    if (M2C_FIELD(GetConnection(), u8 *, 0x15) == 1) {
        SetConnectionState(4);
        TryConnectToPeer(1, 0, 0);
        goto done;
    }
    if (M2C_FIELD(GetConnection(), u8 *, 0x15) == 2) {
        SetConnectionState(0xE);
        M2C_FIELD(GetConnection(), s32 *, 0x1D8) = 0;
        M2C_FIELD(GetConnection(), s16 *, 0x1B2) = 0;
        ClosePeerConnection(arg0);
        var_r5 = 1;
        var_r4 = 0xD;
        if ((s32) M2C_FIELD(GetConnection(), u8 *, 0xD) >= 1) {
            for (;;) {
                if (SendPeerSyncNotice(M2C_FIELD((GetConnection() + (var_r5 << 2)), s32 *, 0xF4), var_r4) == 0) {
                    return 0;
                }
                var_r5 += 1;
                if (var_r5 > (s32) M2C_FIELD(GetConnection(), u8 *, 0xD)) {
                    break;
                }
            }
        }
        if (M2C_FIELD(GetConnection(), u8 *, 0xD) == 0) {
            RefreshConnection(2);
        }
        goto done;
    }
done:
    return 1;
}
#pragma opt_strength_reduction reset
/* Restarts a stalled connection attempt: in serving mode (3) there is nobody to
 * join, so it tells the peers the connection closed and reports error 6;
 * otherwise it resets the peer slot counter and own id, frees any NAT
 * negotiation session and either reconnects to the existing peers or starts a
 * fresh connection.  Returns 0 once the error was reported. */
s32 RestartConnection(void) {
    M2C_UNK ReportConnectionError(M2C_UNK, s32);
    s32 StartConnection(M2C_UNK);
    M2C_UNK ReconnectUnlessServing();
    M2C_UNK CloseGt2Connection();
    M2C_UNK SetConnectionState(M2C_UNK);
    M2C_UNK NatNeg_ReleasePeer(s32);
    s32 result;
    void *conn;

    result = 1;
    if (M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_MODE) == 3) {
        if (M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_PLAYER_COUNT) != 0) {
            CloseGt2Connection();
        }
        ReportConnectionError(6, 0xFFFEC5D2);
        return 0;
    }
    conn = GetConnection();
    M2C_FIELD(conn, u8 *, CONN_SESSION_SLOT) = (u8) M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_PLAYER_COUNT);
    M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_SELF_ID) = 0;
    if (M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_NATNEG) != 0) {
        NatNeg_ReleasePeer(M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_NATNEG));
        M2C_FIELD(GetConnection(), s32 *, CONN_SESSION_NATNEG) = 0;
    }
    if (M2C_FIELD(GetConnection(), u8 *, CONN_SESSION_PLAYER_COUNT) != 0) {
        ReconnectUnlessServing();
    } else {
        SetConnectionState(4);
        result = StartConnection(0);
    }
    return result;
}

#pragma opt_strength_reduction off
/* Tell every peer the session is over: send it the disconnect command (10)
   with its address and port, and fail out on the first send error.  Then clear
   the armed-connection flag and, marking the kick-out in progress, close the
   local connection. */
s32 DisconnectAllPeers(void) {
 s32 i,r; void *a,*b,*c,*d;
 s32 SendConnectionCommand(M2C_UNK,M2C_UNK,s32,u16,s32,s32); void GT2NotifyConnectionClosed(s32);
 for(i=1;i<=M2C_FIELD(GetConnection(),u8*,0xd);i++){
 a=GetConnection();b=GetConnection();c=GetConnection();d=GetConnection();
 r=SendConnectionCommand(10,M2C_FIELD((u8*)a+(i<<2),s32*,0xf4),M2C_FIELD((u8*)b+(int)i*4,s32*,0x24),M2C_FIELD((u8*)c+(i<<1),u16*,0xa4),(s32)((u8*)d+0x348),M2C_FIELD(GetConnection(),s32*,0x348)+1);
 if(r)return r;
 }
 M2C_FIELD(GetConnection(),u8*,0x17)=0;
 M2C_FIELD(GetConnection(),s32*,0x20)=0;
 M2C_FIELD(GetConnection(),u8*,0x1a8)=1;
 GT2NotifyConnectionClosed(*M2C_FIELD(GetConnection(),s32**,4));
 M2C_FIELD(GetConnection(),u8*,0x1a8)=0;
 return 0;
}
