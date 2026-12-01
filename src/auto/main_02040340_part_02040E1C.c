/* Split from main_02040340.c; original range 0x02040E1C–0x02041038. */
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
s32 RestartConnection(void);

#pragma opt_strength_reduction off
/* Tell every peer the session is over: send it the disconnect command (10)
   with its address and port, and fail out on the first send error.  Then clear
   the armed-connection flag and, marking the kick-out in progress, close the
   local connection. */
s32 DisconnectAllPeers(void);
