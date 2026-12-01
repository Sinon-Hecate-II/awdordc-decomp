/* Split from main_02038F88.c; original range 0x02039B9C–0x02039EFC. */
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

void func_02039844(s32 arg0, s32 arg1);

/* Session callback that forwards a connection's transfer error to the transfer
 * manager; its arguments arrive in the registers already. */
void ReportTransferErrorCallback(void) {
    M2C_UNK ReportTransferError();
    ReportTransferError();
}

/* GT2 socket-error callback: on a socket error, record the socket layer's last
 * error on the session block, report the failure as a fatal WFC error and close
 * the session by clearing its GT2 socket. */
void Gt2SocketErrorCallback(s32 *gt2Socket) {
    extern void *gNetSession;
    void SetNetError(s32, s32);
    s32 GT2SocketHandle(s32 *);
    s32 ghiGetLastSocketError(void);

    (void)GT2SocketHandle(gt2Socket);
    M2C_FIELD(&gNetSession, s32 *, NET_SESSION_LAST_SOCKET_ERROR) = ghiGetLastSocketError();
    SetNetError(9, 0xfffe8515);
    M2C_FIELD(M2C_FIELD(&gNetSession, s32 *, 0), s32 *, NET_SESSION_SOCKET) = 0;
}

/* Clear the NAS login work area and install the parameters for the next request. */
void InitNasLoginContext(s32 context, s32 session, s32 gpiConnection, s32 gameId, s32 keyType,
                         s32 requestName, s32 resultCallback, s32 callbackArg) {
    extern M2C_UNK gNasLogin;
    M2C_UNK MI_CpuFill8(M2C_UNK, M2C_UNK, M2C_UNK);

    M2C_FIELD(&gNasLogin, s32 *, NAS_LOGIN_CONTEXT) = context;
    MI_CpuFill8(context, 0, NAS_LOGIN_CONTEXT_BYTES);
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->gpiConnection = gpiConnection;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->state = NAS_STATE_IDLE;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->gameId = gameId;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->keyType = keyType;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->requestName = requestName;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->resultCallback = resultCallback;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->callbackArg = callbackArg;
    M2C_FIELD(&gNasLogin, NasLoginParameters **, NAS_LOGIN_CONTEXT)->session = session;
}

/* Kick off the NAS login: send the request with its completion callback and
 * request kind 0, then mark the login context as awaiting the reply and clear the
 * pending gpi-connection flag. */
void StartNasLoginRequest(void) {
    void NasLoginRequestCallback(void);
    void StartNasRequest(void *, s32);
    extern M2C_UNK gNasLogin;

    StartNasRequest(NasLoginRequestCallback, 0);
    M2C_FIELD(M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT), s32 *, NAS_LOGIN_STATE) = NAS_STATE_REQUESTING;
    M2C_FIELD(M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT), s32 *, NAS_LOGIN_GPI_PENDING) = 0;
}

/* Tick the active online session: dispatch by its state (0 idle, 1 ?, 2-4 update
   peer, 5 idle). In 2-4, notify completion via gpiThinkConnection and, when a timeout
   (60000 units) elapses, report error 6 / -61070. */
void func_02039ca0(void) {
    extern M2C_UNK gNasLogin;
    s32 HasNetError(void);
    void func_0203a2b4(void);
    void gpiThinkConnection(void *);
    u64 GetSystemTick(void);
    u64 _ll_udiv(u64, u64);
    void *p;

    if (!M2C_FIELD(&gNasLogin, void **, 4)) return;
    if (HasNetError()) return;
    p = M2C_FIELD(&gNasLogin, void **, 4);
    switch (M2C_FIELD(p, u32 *, 4)) {
    case 0: break;
    case 1: func_0203a2b4(); return;
    case 2:
    case 3:
    case 4:
        p = M2C_FIELD(p, void **, 0);
        if (p && M2C_FIELD(p, s32 *, 0)) gpiThinkConnection(p);
        p = M2C_FIELD(&gNasLogin, void **, 4);
        if (!M2C_FIELD(p, s32 *, 0x30)) return;
        if (_ll_udiv((GetSystemTick() - M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), u64 *, 0x34)) << 6, 0x82eaULL) > 60000ULL) {
            ReportNasLoginError(6, -61070);
            M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), s32 *, 0x30) = 0;
        }
        return;
    case 5: break;
    default: break;
    }
}

/* This console's own server profile record, carried in the NAS login context, or
 * 0 while there is no login context. */
s32 GetLocalPlayerInfo(void) {
    extern M2C_UNK gNasLogin;
    if (M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT) != NULL) {
        return M2C_FIELD(M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT), s32 *, NAS_LOGIN_SESSION);
    }
    return 0;
}

/* Report a failed NAS login: record the network error, hand it to the login's
 * result callback when one is installed, and reset the login state to idle.  Does
 * nothing when no login context exists or the error code is 0. */
s32 ReportNasLoginError(u32 errorCode, s32 detail) {
    extern M2C_UNK gNasLogin;
    void SetNetError(s32, s32);
    void ResetNasLoginState(void);
    void *context;
    context = (void *)M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT);
    if (context == NULL || errorCode == 0) return;
    SetNetError(errorCode, detail);
    context = (void *)M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT);
    if (M2C_FIELD(context, void (**)(s32, u8, s32), NAS_LOGIN_RESULT_CB) != NULL) {
        M2C_FIELD(context, void (**)(s32, u8, s32), NAS_LOGIN_RESULT_CB)(errorCode, 0, M2C_FIELD(context, s32 *, NAS_LOGIN_RESULT_ARG));
    }
    ResetNasLoginState();
}

#pragma push
#pragma opt_common_subs off
/* Tear down the NAS login: if its context still holds a connection block, abort the
 * NAS connection, release the HTTP client, free the block and clear it; then drop the
 * gNasLogin context pointer. */
void FreeNasLoginContext(void) {
    extern M2C_UNK gNasLogin;
    M2C_UNK HeapFree(s32, s32, s32);
    void NasAbort(void);
    void FreeNasConnection(void);

    if (M2C_FIELD(M2C_FIELD(&gNasLogin, s32 *, NAS_LOGIN_CONTEXT), s32 *, NAS_LOGIN_CONNECTION)) {
        NasAbort();
        FreeNasConnection();
        HeapFree(0, M2C_FIELD(M2C_FIELD(&gNasLogin, s32 *, NAS_LOGIN_CONTEXT), s32 *, NAS_LOGIN_CONNECTION), 0);
        M2C_FIELD(M2C_FIELD(&gNasLogin, s32 *, NAS_LOGIN_CONTEXT), s32 *, NAS_LOGIN_CONNECTION) = 0;
    }
    M2C_FIELD(&gNasLogin, s32 *, NAS_LOGIN_CONTEXT) = 0;
}
#pragma pop
/* Put the NAS login back to idle: clear the login context's state and its
 * "gpi connection attempt pending" flag.  Does nothing when no login context
 * exists. */
void ResetNasLoginState(void) {
    extern M2C_UNK gNasLogin;
    NasLoginParameters *context;

    context = (NasLoginParameters *) M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT);
    if (context == NULL) return;
    M2C_FIELD(context, s32 *, NAS_LOGIN_STATE) = NAS_STATE_IDLE;
    context = (NasLoginParameters *) M2C_FIELD(&gNasLogin, void **, NAS_LOGIN_CONTEXT);
    M2C_FIELD(context, s32 *, NAS_LOGIN_GPI_PENDING) = 0;
}

/* Reports a GameSpy Presence failure during NAS login and returns the original result. */
u32 ReportNasError(u32 result, u32 unused, u32 detailOffset) {
    u32 status = result;
    u32 errorCode;

    if (status == GP_NO_ERROR) return GP_NO_ERROR;

    switch (status) {
    case GP_MEMORY_ERROR:
        errorCode = 9;
        detailOffset = errorCode - 10;
        break;
    case GP_PARAMETER_ERROR:
        errorCode = 9;
        detailOffset = errorCode - 11;
        break;
    case GP_NETWORK_ERROR:
        errorCode = 6;
        detailOffset = errorCode - 16;
        break;
    case GP_SERVER_ERROR:
        errorCode = 6;
        detailOffset = errorCode - 26;
        break;
    }

    ReportNasLoginError(errorCode, detailOffset + NET_LOGIN_STATUS_DETAIL_BASE);
    return status;
}

