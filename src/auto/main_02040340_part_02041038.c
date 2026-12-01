/* Split from main_02040340.c; original range 0x02041038–0x020411DC. */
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
void StoreConnectionCommand(s32 peerId, s32 *payload);

/* Report the result of a connection command: in join/matchmaking mode it goes
 * through the matchmaking reporter, in the serving modes through the
 * connection-status reporter. */
void ReportConnectionCommandResult(s32 result);

/* Starts a connection to peer `peerId`.  When forced (or when no opponent is
   present) it only arms the connect flag and timer; otherwise it fills the
   session's target slot - from the Wi-Fi server list in server mode, else from
   the previous session - and sends the connection request. */
s32 SendJoinRequest(s32 peerId, s32 force);

/* Scans the connection's peer records from the current cursor for the next
 * usable one: its payload must parse as a type-4 record whose VER field is 3
 * and whose FME field equals my own id; then starts a connection to it.
 * Stops and resets the timeout once it has wrapped around the record list. */
s32 TryConnectToPeer(s32 force, s32 fromCurrent, s32 preferredPeer);

/* Start the session's connection in the mode it was opened with: forget the
   peer and own player ids, stamp the attempt time, then announce the
   matchmaking parameter (mode 0, joining through the master), connect straight
   to the preferred peer (mode 1), or report that the serving session has none
   (mode 3).  Returns 0 when the step failed, 1 otherwise. */
s32 StartConnection(M2C_UNK preferredPeer);

/* Withdraws the join request outstanding to peerId: tells the peer's stored
 * slot address that we cancel (connection command 5), then clears the pending
 * join id and returns the send result. */
s32 CancelJoinRequest(s32 peerId);

#pragma opt_strength_reduction off
s32 AdvancePeerConnection(M2C_UNK arg0);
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
