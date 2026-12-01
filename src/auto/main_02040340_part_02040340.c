/* Split from main_02040340.c; original range 0x02040340–0x0204063C. */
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
s32 RestartConnection(void);

#pragma opt_strength_reduction off
/* Tell every peer the session is over: send it the disconnect command (10)
   with its address and port, and fail out on the first send error.  Then clear
   the armed-connection flag and, marking the kick-out in progress, close the
   local connection. */
s32 DisconnectAllPeers(void);
