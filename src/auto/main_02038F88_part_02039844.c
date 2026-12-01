/* Split from main_02038F88.c; original range 0x02039844–0x02039B9C. */
#include "common.h"
#include "net_session.h"
#include "wfc.h"

/* Opens the GameSpy GT2 socket of the logged-in session: picks a random local
 * port, creates the socket with the session's buffer sizes and the socket-error
 * callback, then installs the connect-attempt and unrecognized-message (raw
 * GameSpy/NAT packet) callbacks.  Does nothing when the socket is already open;
 * returns the socket-open result (0 on success). */
s32 OpenGameSpySocket(void);

/* Search the game's 32 player connection slots for the one whose peer record has
 * id `peerId`, returning that connection slot, or NULL when there is no session or
 * no player matches. */
s32 FindPlayerConnection(s32 peerId);

/* The match player id of the peer behind `connection` (its user-data record's
 * peerId). */
u8 GetConnectionPlayerId(void *connection);

/* Connection slot (0..31) recorded in the current GT2 connection's user-data
 * peer record. */
u8 GetCurrentConnectionIndex(void);

/* Return the first of the session's 32 player-connection slots that is empty, or
 * -1 when every slot is taken. */
s32 FindFreePlayerSlot(void);

/* Clears the session's player table: the 32 player connection slots and the 32
 * per-slot peer records. */
void ResetPlayerSlots(void);

/* Address of the session's player-connection slot `slot`, one of the 32 slots in
 * the gPlayerConnections table; each slot holds the peer's GT2 connection handle. */
void *GetPlayerConnectionSlot(s32 slot);

/* Returns the connection slot of the player whose GT2 socket id is `socketId`,
 * searching the first `playerCount` entries of the session's player table, or
 * NULL when no player matches. */
void *FindPlayerConnectionSlot(s32 socketId, s32 playerCount);

/* The 8-byte PlayerPeer record held for match connection slot `slot` in
 * gPlayerPeers. */
void *GetPlayerPeer(s32 slot);

/* Whether any of the 32 player connection slots holds a session with peer `peerId`. */
s32 HasPlayerConnection(s32 peerId);

/* Empty hook run when Wfc_CheckStrayLink has found and torn down a stray WFC
 * link; this build does nothing here. */
void WfcStrayLinkNoOp(void);

/* Move the WFC session to state `state`, remembering the state it was in. */
void SetNetState(s32 state);

/* Remove the present peer whose slot id is slotId: find it in the connection's
 * peer slot list and drop that peer record, returning the removed peer's id
 * (0 when no present peer has that slot id). */
s32 RemovePeerBySlot(s32 slotId);

/* Fold the `count` player ids in `playerIds` (each 0..31) into one mask with the
 * bit of every listed id set. */
u32 MaskPlayerIds(u8 *playerIds, s32 count);

/* Reports a failed network operation: translates the operation result `error`
 * into a WFC error code and detail, adjusts the detail for the current session
 * state, runs that state's handler and records the error globally.  Returns the
 * operation result. */
s32 ReportNetErrorForState(s32 error);

/* Reports a GameSpy GT2 socket result: turns the result code into a network
 * error class and WFC error detail and hands them to the NAS login error path.
 * A result of 0 (success) or 2/5 (nothing to report) returns without reporting.
 * Returns the result code. */
u32 ReportGt2SocketResult(u32 result, u32 unused, u32 detail);

/* NAS login completion callback: on success record this console's profile id and
 * move the session into the lobby, otherwise mark it offline; then notify the
 * app's login callback with the result. */
void NasLoginResultCallback(s32 error, s32 profileId);

/* Hand a match-making event to the session's match callback (with its data),
 * first restoring the state the session was in before matchmaking began. */
void DispatchMatchSessionEvent(s32 event, s32 data);

/* Match event callback installed with the connection layer: keeps the session
 * state and the connected-player mask in step with the event, then reports it to
 * the app's match callback (the wide six-argument one while the session serves the
 * match).  A clean close returns to the lobby, a start moves to the match and
 * records this console's own player id; an error only refreshes the players. */
void DispatchMatchEvent(s32 status, s32 closed, s32 targetCleared, s32 serving, M2C_UNK slot);

/* GameSpy gpi error callback (callback entry 0): the block at `error` holds the
 * result at +0, the connection's error code at +4, the connection at +8 and the
 * fatal flag at +0xC.  Report a generic network error (result 3) unless the code
 * is one of the three a routine peer/session disconnect reports. */
void HandleConnectionErrorCallback(s32 unused, void *error);

/* Handles the "GPCM<version>vMAT<...>" session info message: gives up on any
   other message, checks the version number is 3 and the MAT prefix, then hands
   the MAT payload to the command parser. */
void HandleGpcmMatMessage(s32 conn,void *info,s32 arg);

/* Callback the network session installs at gNetSession+8: hand an arriving
 * transfer packet on to the transfer manager. */
void ReceiveTransferCallback(void);

void func_02039844(s32 arg0, s32 arg1) {
    extern void *gNetSession;
    extern M2C_UNK gPlayerConnections;
    extern u32 gEmptyString;

    s32 IsConnectionMissing(void);
    void *gt2GetConnectionData();
    void ResetTransferSlot();
    s32 RemovePeerBySlot(s32);
    M2C_UNK func_0203dee8();
    void SetNetError(s32, s32);
    M2C_UNK ReportGpiSessionStatus();
    M2C_UNK ContinueConnectionSession();
    s32 RemoveConnectionPeer();
    M2C_UNK SetGpiStatus();
    M2C_UNK Qr2_StateChanged();
    M2C_UNK GetSessionPlayerSlot();
    M2C_UNK NatNeg_RequestShutdown();
    M2C_UNK ResetClientSession();
    void SetNetState(s32);

    s32 r8;
    s32 r10 = 0;
    s32 r5 = 0;
    s32 r6;
    u8 r4;
    s32 r7;
    s32 arg0v = arg0;
    s32 arg1v = arg1;

    if (IsConnectionMissing() != 0) return;

    switch (arg1v) {
        case 0:
        case 1:
            r8 = r5;
            break;
        case 2:
        case 3:
            r8 = 6;
            r6 = (s32)0xffffe250;
            break;
        case 4:
            r6 = (s32)0xffffe24f;
            r8 = 9;
            break;
    }

    if (r8 == 0) {
        u8 *peer = gt2GetConnectionData(arg0v);
        if (peer == NULL) return;
        r4 = peer[1];
        {
            void *base = gNetSession;
            r7 = 1;
            if ((M2C_FIELD(base, u32 *, 0x664) & (1u << r4)) == 0) r7 = 0;
        }
        ResetTransferSlot(r4);
        {
            void *base = gNetSession;
            if ((M2C_FIELD(base, u8 *, 0x389) == (u8)2 && arg1v == 0) ||
                (M2C_FIELD(base, u8 *, 0x389) == (u8)3 && r4 == 0)) {
                r10 = 1;
            }
        }
        {
            s32 funcres = RemovePeerBySlot(r4);
            u8 idx = peer[0];
            (&gPlayerConnections)[idx] = 0;
            {
                void *base = gNetSession;
                u8 t = M2C_FIELD(base, u8 *, 0x381);
                M2C_FIELD(base, u8 *, 0x381) = (u8)(t - 1);
            }
            {
                void *base = gNetSession;
                u8 t = M2C_FIELD(base, u8 *, 0x388);
                M2C_FIELD(base, u8 *, 0x388) = (u8)(t - 1);
            }
            r5 = funcres;
            arg0v = 0;
        }
    }

    {
        void *base = gNetSession;
        if (M2C_FIELD(base, u8 *, 0x2d) == 0 &&
            M2C_FIELD(base, u32 *, 0x24) == 6 && r7 == 0) {
            u8 d389 = M2C_FIELD(base, u8 *, 0x389);
            if (d389 != 2 || r8 != 0) return;
            ReportGpiSessionStatus();
            ContinueConnectionSession(r5);
            return;
        }
    }

    if (func_0203dee8(r8, r6, r5) != 0) return;
    if (r8 != 0) {
        SetNetError(r8, (s32)(r6 + 0xfffec780));
        return;
    }

    {
        void *base = gNetSession;
        if (M2C_FIELD(base, u8 *, 0x2d) == 0) {
            if (M2C_FIELD(base, volatile u8 *, 0x389) == 2 || M2C_FIELD(base, volatile u8 *, 0x389) == 3) {
                void *b = *(void *volatile *)&gNetSession;
                u8 t = M2C_FIELD(b, u8 *, 0x381);
                s32 idx = (s32)t + 2;
                u32 val = *(u32 *)((u8 *)b + 0x468 + (s32)idx * 4);
                if (val != 0) {
                    u8 bb = *(u8 *)((u8 *)b + 0x644 + (s32)idx);
                    s32 next = t + 1;
                    M2C_FIELD((u8 *)b + next, u8 *, 0x644) = bb;
                    {
                        void *b2 = *(void *volatile *)&gNetSession;
                        u8 t3 = M2C_FIELD(b2, u8 *, 0x381);
                        RemoveConnectionPeer((s32)t3 + 1, (s32)t3 + 3);
                    }
                }
            }
        }
    }

    {
        void *base = gNetSession;
        u8 d389 = M2C_FIELD(base, u8 *, 0x389);
        if (d389 == 2) {
            if (M2C_FIELD(base, u8 *, 0x2d) == 0) {
                ReportGpiSessionStatus();
            } else {
                if (M2C_FIELD(base, u8 *, 0x381) == 0) {
                    SetGpiStatus(1, (s32)&gEmptyString, 0);
                }
            }
        } else {
            if (M2C_FIELD(base, u8 *, 0x381) == 0) {
                SetGpiStatus(1, (s32)&gEmptyString, 0);
            }
        }
    }

    {
        void *base = gNetSession;
        if (M2C_FIELD(base, volatile u8 *, 0x389) == 0 || M2C_FIELD(base, volatile u8 *, 0x389) == 1) {
            base = *(void *volatile *)&gNetSession;
            M2C_FIELD(base, u8 *, 0x38a) = M2C_FIELD(base, u8 *, 0x388);
            {
                void *base2 = gNetSession;
                Qr2_StateChanged(M2C_FIELD(base2, s32 *, 0x384));
            }
        }
    }

    {
        void *base = gNetSession;
        s32 ae;
        void (*cb)(s32, s32, s32, s32, s32, s32);
        if (M2C_FIELD(base, s32 *, 0x90) != 0 && r7 != 0) {
            if (arg1v == 0) r7 = 1; else r7 = 0;
            ae = GetSessionPlayerSlot(r5);
            cb = (void (*)(s32, s32, s32, s32, s32, s32))M2C_FIELD(gNetSession, void **, 0x90);
            cb(r8, r7, r10, r4, ae, M2C_FIELD(base, s32 *, 0x94));
        }
    }

    {
        void *base = gNetSession;
        if (M2C_FIELD(base, u8 *, 0x2d) == 0 && M2C_FIELD(base, u8 *, 0x389) == 2) {
            return;
        }
        if (M2C_FIELD(base, u8 *, 0x381) != 0) return;
        NatNeg_RequestShutdown();
        ResetClientSession();
        SetNetState(3);
        return;
    }
}

/* Session callback that forwards a connection's transfer error to the transfer
 * manager; its arguments arrive in the registers already. */
void ReportTransferErrorCallback(void);

/* GT2 socket-error callback: on a socket error, record the socket layer's last
 * error on the session block, report the failure as a fatal WFC error and close
 * the session by clearing its GT2 socket. */
void Gt2SocketErrorCallback(s32 *gt2Socket);

/* Clear the NAS login work area and install the parameters for the next request. */
void InitNasLoginContext(s32 context, s32 session, s32 gpiConnection, s32 gameId, s32 keyType,
                         s32 requestName, s32 resultCallback, s32 callbackArg);

/* Kick off the NAS login: send the request with its completion callback and
 * request kind 0, then mark the login context as awaiting the reply and clear the
 * pending gpi-connection flag. */
void StartNasLoginRequest(void);

/* Tick the active online session: dispatch by its state (0 idle, 1 ?, 2-4 update
   peer, 5 idle). In 2-4, notify completion via gpiThinkConnection and, when a timeout
   (60000 units) elapses, report error 6 / -61070. */
void func_02039ca0(void);

/* This console's own server profile record, carried in the NAS login context, or
 * 0 while there is no login context. */
s32 GetLocalPlayerInfo(void);

/* Report a failed NAS login: record the network error, hand it to the login's
 * result callback when one is installed, and reset the login state to idle.  Does
 * nothing when no login context exists or the error code is 0. */
s32 ReportNasLoginError(u32 errorCode, s32 detail);

#pragma push
#pragma opt_common_subs off
/* Tear down the NAS login: if its context still holds a connection block, abort the
 * NAS connection, release the HTTP client, free the block and clear it; then drop the
 * gNasLogin context pointer. */
void FreeNasLoginContext(void);
#pragma pop
/* Put the NAS login back to idle: clear the login context's state and its
 * "gpi connection attempt pending" flag.  Does nothing when no login context
 * exists. */
void ResetNasLoginState(void);

/* Reports a GameSpy Presence failure during NAS login and returns the original result. */
u32 ReportNasError(u32 result, u32 unused, u32 detailOffset);

