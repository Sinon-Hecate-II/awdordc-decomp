/* Split from main_02039EFC.c; original range 0x0203A2B4–0x0203A4BC. */
#include "common.h"
#include "wfc.h"
typedef struct { u32 words[3]; } Record3A;
typedef struct { u32 words[8]; } Record39;

#pragma push
#pragma scheduling off
void NasConnectionResultCallback(M2C_UNK a,Record39 *b);
#pragma pop
/* The NAS request's done callback (NAS_LOGIN_DONE_CB): the account name and
 * password it returned start the gpi connection that carries the login, in the
 * NAS_STATE_CONNECTED state; its completion runs NasConnectionResultCallback. */
void NasLoginRequestCallback(M2C_UNK name, M2C_UNK password);

/* Start the gpi connection that carries the NAS login: keep the account name and
 * password in the login context, stamp the attempt's tick and arm its 60-second
 * timeout, then open the raw gpi connection on the context's handle with the given
 * completion callback.  When that succeeds the login moves to nextState. */
void StartNasGpiConnection(M2C_UNK name,M2C_UNK password,M2C_UNK *callback,M2C_UNK nextState);

/* Starts an online/NAS request for source `b`, remembering the completion callback `a`.
 * Builds the 72-byte request descriptor (the request name, the payload name at +0x34 and
 * the alloc/free callbacks at +0x40/+0x44), allocates the NAS connection block and hands
 * the descriptor to CreateNasConnection. */
void StartNasRequest(void *a,s32 b);

#pragma opt_strength_reduction off
void func_0203a2b4(void) {
    extern M2C_UNK gNasLogin;
    s32 Nas_GetConnectionResult(void);
    void Nas_GetResult(void *);
    void FreeNasConnection(void);
    u64 GetSystemTick(void);
    u64 _ll_udiv(u64, u64);
    void StringCopy(void *, M2C_UNK);
    void HeapFree(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 HasNasKeyRecord(void *);
    void StartNasGpiConnection(M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK);
    void MI_CpuFill8(void *, s32, s32);
    s32 Utf16StringLength(s32);
    void MI_CpuCopy8(s32, void *, s32);
    void CreateNasConnection(void *, M2C_UNK);
    void ReportNasLoginError(s32, s32);
    void HeapAlloc(void);
    void NasConnectionResultCallback(M2C_UNK, Record39 *);

    u8 buf[0x3D0];
    s32 n, r;
    void *context;
    u64 now, stored, diff, q;

    r = Nas_GetConnectionResult();
    if (r == 0x15) {
        Nas_GetResult(buf + 0x20C);
        StringCopy((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x48, (M2C_UNK)(buf + 0x200 + 0x56));
        StringCopy((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x148, (M2C_UNK)(buf + 0x300 + 0x83));
        FreeNasConnection();
        HeapFree(0, M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), M2C_UNK *, 0x24), 0);
        M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), M2C_UNK *, 0x24) = 0;
        if (HasNasKeyRecord(M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), void **, 0x1C))) {
            M2C_FIELD(&gNasLogin, void (**)(void *, void *, s32), 8)(
                (void *)((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x48),
                (void *)((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x148),
                M2C_FIELD(&gNasLogin,s32 *,0));
        } else {
            StartNasGpiConnection(
                (M2C_UNK)((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x48),
                (M2C_UNK)((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x148),
                (M2C_UNK *)NasConnectionResultCallback,
                3);
        }
    } else {
        r = Nas_GetConnectionResult();
        if (r == 0) {
            return;
        }
        now = GetSystemTick();
        stored = M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), u64 *, 0x28);
        diff = now - stored;
        q = _ll_udiv(diff << 6, 0x82EAULL);
        if (q > 0x2710ULL) {
            Nas_GetResult(buf + 0x48);
            FreeNasConnection();
            HeapFree(0, M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), M2C_UNK *, 0x24), 0);
            M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), M2C_UNK *, 0x24) = 0;
            ReportNasLoginError(2, *(s32 *)(buf + 0x48));
        } else {
            FreeNasConnection();
            MI_CpuFill8(buf, 0, 0x48);
            n = Utf16StringLength(M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), s32 *, 0x10));
            MI_CpuCopy8(M2C_FIELD(M2C_FIELD(&gNasLogin, void **, 4), s32 *, 0x10), buf, n * 2 + 2);
            StringCopy(buf + 0x34, (M2C_UNK)((u8 *)M2C_FIELD(&gNasLogin, void **, 4) + 0x251));
            *(M2C_UNK *)(buf + 0x40) = (M2C_UNK)HeapAlloc;
            context = M2C_FIELD(&gNasLogin,void **,4);
            *(M2C_UNK *)(buf + 0x44) = (M2C_UNK)HeapFree;
            CreateNasConnection(buf, M2C_FIELD(context, M2C_UNK *, 0x24));
        }
    }
}
#pragma opt_strength_reduction reset
/* Completion callback for the gpi profile fetch of the NAS login.  In state 3
 * it stores the login id in the profile's last-name field and fetches the
 * profile again; in state 4 it verifies the fetched id, records the login key
 * in the session profile and continues the login (state 2).  An id that is
 * already set belongs to an earlier login, so the connection is dropped and
 * the NAS request restarted. */
void NasLoginInfoCallback(s32 conn,void *info);

/* Whether the NAS login has finished: a login context exists and its state has
 * reached NAS_STATE_DONE. */
s32 IsNasLoginDone(void);

/* Read only the display name out of the match player record `playerRecord`,
 * skipping the SCM/SCN key outputs that GetMatchPlayerInfo can also fill. */
void GetMatchPlayerRecordInfo(M2C_UNK playerRecord, M2C_UNK nameOut);

/* Fetches the local player's match record (by `matchId`) and, when the record
 * is valid, extracts the buddy's SCM and SCN key values into `scmOut`/`scnOut`
 * and copies the player's display name into `nameOut`.  Returns the record's
 * status (0 when there is no record). */
s32 GetMatchPlayerInfo(M2C_UNK matchId,M2C_UNK scmOut,M2C_UNK scnOut,M2C_UNK nameOut);

/* Reads the match player record of `matchId` and decodes its base64-encoded name
 * into `name` through the base64 decoder DecodeBase64Url, reporting the decoded
 * byte count in `nameLength` (-1 when there is no record).  The record's player
 * and connected counts are reported through `playerCount`/`connectedCount`.
 * Returns the record's status, 6 when the player was found. */
s32 GetMatchPlayerName(s32 matchId, u8 *playerCount, u8 *connectedCount, char *name, s32 *nameLength);

/* Publishes the length-byte player status block data as the match session's
 * GameSpy location string: base64-encodes it and sets the cached GPI status with
 * the encoded text. Does nothing without a match session or a finished NAS login.
 * Returns 1 when the status was accepted, 0 otherwise. */
s32 PublishPlayerStatusLocation(s32 data,s32 length);

/* Whether the match session has nothing outstanding: true when there is no
 * session, or when its setup step is neither 1 nor 2 (a peer's connect or
 * profile-search reply is awaited in those two steps). */
s32 MatchSession_IsSettled(void);

/* Empties the 12-byte player record `record` of the online match: while the match
 * session is up and the record resolves to a player (which needs the local
 * profile), that player's GameSpy buddy profile is deleted first so the match
 * connection does not keep the profile of a player who is leaving.  The record
 * ends up empty either way. */
void ReleasePlayerRecord(void *record);

/* Set the match session's player-slot change callback and its data: the session
 * runs the callback with the changed slot and this data (MATCH_SESSION_SLOT_CB).
 * Returns 0 when no match session is up, 1 once they are recorded. */
s32 SetMatchSessionSlotCallback(s32 slotCallback, s32 slotData);

/* Thunk forwarding to DecodeBase64Url: decode the NAS base64 text `src` of
 * `len` characters into `dest` (at most `maxDest` bytes). */
s32 DecodeNasBase64(char *src, s32 len, void *dest, s32 maxDest);

/* Start a match session: register the session object a in gMatchSessionMgr and
   fill its fields (state 0, id b, the e/d settings, the byte flags at 0x1C..0x1F,
   the record c at 0x28); every other field is cleared. */
void StartMatchSession(void *a,s32 b,s32 c,s32 d,s32 e);

/* Advance the registered communication session by one step. */
void func_0203aabc(void);

/* Start the match session's play phase: store its four callbacks and their data
   values, clear the player cursor, dirty flag and match step, mark the session
   running and take its first step - a second one too when the session has no
   player list yet. (The two leading pointers are not used here.) */
void MatchSession_Start(s32 unused0, s32 unused1, s32 eventCallback, s32 eventData,
                        s32 infoCallback, s32 infoData, s32 statsCallback, s32 statsData);

/* Reports the match-session error `error` (with `detail`) : records it as the net
 * error and, while the session is running, passes it to the session's event
 * callback along with the session's player-list-changed flag and data, then runs
 * the session's teardown step.  Nothing happens without a session or an error. */
void ReportMatchSessionError(s32 error,s32 detail);

/* Incoming signed buddy request: when a match session is running and has player
 * records, fetch the requester's profile (the request's sender id) and hand the
 * reply to AddBuddyProfileCallback, which adds the matching session player as a
 * buddy. */
void HandleBuddyAddRequest(M2C_UNK connection, void *request);

/* Handle the GameSpy buddy-add authorization message: when the player-info
 * message's text is the server's "I have authorized your request to add me to
 * your list", fetch the sender's profile through HandleGpiPlayerInfo and report
 * the message handled. */
s32 HandleBuddyAddAuthorizedMessage(s32 conn, void *message);

/* Kind-2 match-session message handler: when the session has an info callback, map
 * the request's target id to a player slot, fetch that buddy's GameSpy status and
 * pass it (with the status word from the filled record) to the callback. */
void MatchSession_ReportBuddyStatus(s32 conn,void *request);

/* Return the number of players in the live online match, or 0 without a session. */
s32 GetMatchPlayerCount(void);

/* GameSpy profile id of the match session's player at index `index`, or 0 when no
 * session is running or the player's record is empty or not resolved yet. */
s32 GetSessionPlayerId(s32 index);

