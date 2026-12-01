/* Split from ov010_02229D0C.c; original range 0x02229D0C–0x0222A320. */
#include "common.h"
#include "ds3dsprite.h"
#include "string_storage.h"
typedef struct { u8 value; } UnkA750Flag;
typedef struct { u32 flag:1; u32 rest:31; } UnkA750Bits;
static inline void *GetTextA320(void *s) { if (!((UnkA750Bits *)s)->flag) return (u8 *)s+1; return M2C_FIELD(s,void **,8); }

/* Forget the record of the online match being started, so the next start
 * request installs its own. */
void Ov010Online_ClearStartRecord(s32 arg0) {
    extern M2C_UNK gOv010OnlineSession;
    M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_START_RECORD) = NULL;
}

/* Submit an online match-start request node's start record to the session. */
void Ov010StartRequest_Submit(void *request) {
    M2C_UNK Ov010Online_SubmitStartRecord(void *, s32);
    Ov010Online_SubmitStartRecord(request + OV010_START_REQUEST_RECORD, M2C_FIELD(request, s32 *, OV010_START_REQUEST_ID));
}

/* Online match-start request node: report whether every peer has acknowledged
 * the node's start record. */
void Ov010StartRequest_IsAcknowledged(s32 request) {
    M2C_UNK Ov010Online_IsStartAcknowledged(s32);
    Ov010Online_IsStartAcknowledged(request + OV010_START_REQUEST_RECORD);
}

/* Online match-start request node: forget the session's start record so the next
 * start request installs its own. */
void Ov010StartRequest_ClearRecord(s32 request) {
    void Ov010Online_ClearStartRecord(s32);
    Ov010Online_ClearStartRecord(request + OV010_START_REQUEST_RECORD);
}

/* Create the online (Wi-Fi) match start-request node tagged with `matchId` and
 * owned by `owner`, once the online session is running. */
M2C_UNK **Ov010Online_CreateStartRequest(s32 matchId, M2C_UNK owner) {
    M2C_UNK **CreateSpriteObject(M2C_UNK *, M2C_UNK);
    s32 IsOnlineSessionFlagSet(M2C_UNK);
    extern M2C_UNK gOv010StartRequestClass;
    extern M2C_UNK gOv010StartRequestVtbl;
    M2C_UNK **node;

    if (IsOnlineSessionFlagSet(OV010_FLAG_RUNNING) == 0) return NULL;
    node = CreateSpriteObject(&gOv010StartRequestClass, owner);
    if (node != NULL) {
        *node = &gOv010StartRequestVtbl;
        M2C_FIELD(node, s32 *, 0x34) = matchId;
    }
    return node;
}

/* Start announcing the local player: while the online session is running, fill the
 * local player's join record with this console's player bit and whether its status
 * was published, then register that record with the session. */
M2C_UNK Ov010Online_AnnounceLocalPlayer(s32 record) {
    s32 GetOnlineTransportPlayerId();
    s8 PublishLocalPlayerStatus();
    extern M2C_UNK gOv010OnlineSession;
    if (IsOnlineSessionFlagSet(OV010_FLAG_RUNNING) == 0) return;
    M2C_FIELD(record, u16 *, OV010_PLAYER_MASK) = 1 << GetOnlineTransportPlayerId();
    M2C_FIELD(record, u8 *, OV010_PLAYER_JOINED) = PublishLocalPlayerStatus();
    M2C_FIELD(&gOv010OnlineSession, s32 *, OV010_SESSION_PLAYER) = record;
}

/* Check the online session's local-player join record: returns 1 when the
 * record says the join succeeded, the session is running, there is no network
 * error and the current peer mask holds more than the local player's own bit
 * (another peer is present).  Returns 0 otherwise, after running the host
 * check. */
s32 Ov010Online_IsPlayerJoined(s32 self) {
    s32 GetOnlinePeerMask();
    s32 GetNetErrorCode();
    extern M2C_UNK gOv010OnlineSession;
    s32 v, b, t;
    if (M2C_FIELD(&gOv010OnlineSession, void * volatile *, OV010_SESSION_PLAYER)) {
        v = GetOnlinePeerMask();
        t = GetOnlinePeerMask();
        if (v != (M2C_FIELD(M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_PLAYER), u16 *, OV010_PLAYER_MASK) & t)) {
            v = 1;
            goto ready;
        }
    }
    v = 0;
ready:
    if (!M2C_FIELD(M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_PLAYER), u8 *, OV010_PLAYER_JOINED)) v = 0;
    if (!IsOnlineSessionFlagSet(OV010_FLAG_RUNNING)) v = 0;
    if (GetNetErrorCode()) b = 1; else b = 0;
    if (b) v = 0;
    if (!v) IsOnlineSessionHost();
    return v;
}

/* Forget the local player's join record, so the next announce installs its own. */
void Ov010Online_ClearPlayerRecord(s32 arg0) {
    extern M2C_UNK gOv010OnlineSession;
    M2C_FIELD(&gOv010OnlineSession, void **, OV010_SESSION_PLAYER) = NULL;
}

/* Online player-announce node: start announcing the node's local-player join
 * record to the session. */
void OnlinePlayerAnnounce_AnnounceLocalPlayer(s32 announce) {
    M2C_UNK Ov010Online_AnnounceLocalPlayer(s32);
    Ov010Online_AnnounceLocalPlayer(announce + OV010_ACTION_RECORD);
}

/* Online player-announce sprite's vtable method: report whether the local player
 * has joined the online session, reading the announce node's record at +0x34. */
void OnlinePlayerAnnounce_IsPlayerJoined(s32 announce) {
    M2C_UNK Ov010Online_IsPlayerJoined(s32);
    Ov010Online_IsPlayerJoined(announce + OV010_ACTION_RECORD);
}

/* Online player-announce sprite's vtable method: forget the local player's join
 * record (the announce node's record at +0x34), so the next announce installs its own. */
void OnlinePlayerAnnounce_ClearPlayerRecord(s32 announce) {
    void Ov010Online_ClearPlayerRecord(s32);
    Ov010Online_ClearPlayerRecord(announce + OV010_ACTION_RECORD);
}

/* Spawn the online (Wi-Fi) player-announce sprite under `owner`: it refreshes the
 * other players' view of this console's status as it changes.  Returns NULL unless
 * the online session is running. */
M2C_UNK **SpawnOnlinePlayerAnnounce(M2C_UNK owner) {
    M2C_UNK **CreateSpriteObject(M2C_UNK *, M2C_UNK);
    s32 IsOnlineSessionFlagSet(M2C_UNK);
    extern M2C_UNK gOnlinePlayerAnnounceClass;
    extern M2C_UNK gOnlinePlayerAnnounceVtbl;
    M2C_UNK **announce;

    if (IsOnlineSessionFlagSet(OV010_FLAG_RUNNING) == 0) {
        return NULL;
    }
    announce = CreateSpriteObject(&gOnlinePlayerAnnounceClass, owner);
    if (announce != NULL) {
        *announce = &gOnlinePlayerAnnounceVtbl;
    }
    return announce;
}

/* Start the WFC match query that looks up `count` player names on the WFC
 * connection: clears the caller's per-player flag buffer and count, then creates
 * the query with the default encoding.  Returns 0 when the connection is not up
 * or the query cannot be started. */
s32 Ov010_RequestWfcMatch(s32 names,s32 count,s32 timeout,s32 flagsOut,s32 countOut){s32 CreateWfcMatchForRegion(s32,s32,s32,s32,s32,s32,s32);if(!IsOnlineSessionFlagSet(OV010_FLAG_CONNECTED))return 0;MI_CpuFill8(flagsOut,0,count);M2C_FIELD(countOut,s32 *,0)=0;return CreateWfcMatchForRegion(names,count,0,timeout,flagsOut,countOut,255);}

/* Report whether the ov010 WFC match query is still running: 1 while
 * PollWfcMatchRequest reports WFC_HTTP_STEP_RUNNING, 0 once the query has
 * finished (done or failed) or was never started. */
s32 Ov010_IsWfcMatchRunning(void) {
    u32 PollWfcMatchRequest();
    s32 running;
    u32 step;

    running = 0;
    step = PollWfcMatchRequest();
    switch (step) {
    case 0: /* WFC_HTTP_STEP_NONE */
    case 2: /* WFC_HTTP_STEP_DONE */
    case 3: /* WFC_HTTP_STEP_FAILED */
        break;
    default:
        break;
    case 1: /* WFC_HTTP_STEP_RUNNING */
        running = 1;
        break;
    }
    return running;
}

/* Start the WFC match query of the online match-request node: forward the
 * name table, its count, the game type, the timeout and the caller's flags
 * buffer stored in the node to Ov010_RequestWfcMatch. */
void OnlineMatchRequest_StartQuery(void *request) {
    M2C_UNK Ov010_RequestWfcMatch(s32, s32, s32, s32, s32);
    Ov010_RequestWfcMatch(M2C_FIELD(request, s32 *, MATCH_REQUEST_NAMES), M2C_FIELD(request, s32 *, MATCH_REQUEST_NAME_COUNT), M2C_FIELD(request, s32 *, MATCH_REQUEST_TYPE), M2C_FIELD(request, s32 *, MATCH_REQUEST_TIMEOUT), M2C_FIELD(request, s32 *, MATCH_REQUEST_FLAGS));
}

/* Tail-call thunk: report whether the ov010 WFC match query is still running. */
s32 Ov010_IsWfcMatchRunningEntry(void) {
    s32 Ov010_IsWfcMatchRunning(void);
    return Ov010_IsWfcMatchRunning();
}

/* Intentionally empty stub beside the WFC match-query thunks; nothing calls it. */
void Ov010WfcMatchQueryNoOp(void) {

}

/* Creates the online overlay's match-request node, a 3D sprite that searches WFC
 * for a hosted game when it is stepped.  Returns NULL unless the WFC connection is
 * up or the node cannot be made; `owner` is the sprite it is parented to. */
void *CreateOnlineMatchRequest(s32 names, s32 nameCount, s32 type, s32 timeout, s32 flags, s32 owner) {
    extern M2C_UNK gOnlineMatchRequestClass;
    extern M2C_UNK gOnlineMatchRequestVtbl;
    void *request;

    if (IsOnlineSessionFlagSet(OV010_FLAG_CONNECTED) == 0) {
        return NULL;
    }
    request = CreateSpriteObject(&gOnlineMatchRequestClass, owner);
    if (request == NULL) {
        return request;
    }
    M2C_FIELD(request, M2C_UNK **, 0) = &gOnlineMatchRequestVtbl;
    M2C_FIELD(request, s32 *, MATCH_REQUEST_NAMES) = names;
    M2C_FIELD(request, s32 *, MATCH_REQUEST_NAME_COUNT) = nameCount;
    M2C_FIELD(request, s32 *, MATCH_REQUEST_TYPE) = type;
    M2C_FIELD(request, s32 *, MATCH_REQUEST_TIMEOUT) = timeout;
    M2C_FIELD(request, s32 *, MATCH_REQUEST_FLAGS) = flags;
    return request;
}

/* Non-deleting destructor of the online session-state object (slot 0 of
 * gOv010SessionStateVtbl): the object owns nothing, so this is empty. */
void Ov010SessionState_Destructor(void) {

}

/* Deleting destructor of the online session-state object (slot 1 of
 * gOv010SessionStateVtbl): the object owns nothing, so only free it. */
s32 Ov010SessionState_Delete(s32 state) {
    M2C_UNK MemFree();
    MemFree();
    return state;
}

/* Reset an ov010 online connection's stream: release the packet it was chunking
 * out to the peers (OV010_CONNECTION_STREAM) and clear the slot.  Returns the
 * connection. */
void *Ov010Connection_ResetStream(void *connection) {
    void Ov010Online_FreePacket(void *);

    if (M2C_FIELD(connection, void **, OV010_CONNECTION_STREAM) != NULL) {
        Ov010Online_FreePacket(M2C_FIELD(connection, void **, OV010_CONNECTION_STREAM));
        M2C_FIELD(connection, void **, OV010_CONNECTION_STREAM) = NULL;
    }
    return connection;
}

/* Destructor of an ov010 online connection object: release the stream packet it
 * was chunking out to the peers (OV010_CONNECTION_STREAM), then free the object
 * itself.  Returns the freed pointer, as the sprite class's destructors do. */
void *Ov010Connection_Free(void *connection) {
    if (M2C_FIELD(connection, void **, OV010_CONNECTION_STREAM) != NULL) {
        Ov010Online_FreePacket();
        M2C_FIELD(connection, void **, OV010_CONNECTION_STREAM) = NULL;
    }
    MemFree(connection);
    return connection;
}

/* Reset an ov010 packet-assembly object: destroy its four per-peer assembly
 * slots (each frees the packet it was assembling, see FreePacketAssemblySlot)
 * without freeing the object itself. */
s32 ResetPacketAssembly(s32 assembly) {
    M2C_UNK DestroyArray(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK FreePacketAssemblySlot;
    DestroyArray(assembly + OV010_ASSEMBLY_SLOTS, OV010_ASSEMBLY_SLOT_COUNT, OV010_ASSEMBLY_SLOT_STRIDE, &FreePacketAssemblySlot);
    return assembly;
}

/* Destructor of an ov010 packet-assembly object: destroy its four per-peer
 * assembly slots (each frees the packet it was assembling, see
 * FreePacketAssemblySlot), then free the object itself. */
s32 DestroyPacketAssembly(s32 assembly) {
    M2C_UNK DestroyArray(s32, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK FreePacketAssemblySlot;
    DestroyArray(assembly + 0x34, 4, 8, &FreePacketAssemblySlot);
    MemFree(assembly);
    return assembly;
}

/* Non-deleting destructor of the online match-start request node (slot 0 of
 * gOv010StartRequestVtbl): the node owns nothing to tear down, so it does
 * nothing. */
void Ov010StartRequest_Destroy(void) {

}

/* Deleting destructor of the online match start-request node
 * Ov010Online_CreateStartRequest builds (slot 1 of gOv010StartRequestVtbl): the
 * node owns nothing, so only free it and return it. */
s32 Ov010StartRequest_Delete(s32 request) {
    M2C_UNK MemFree();
    MemFree();
    return request;
}

/* Non-deleting destructor of the online player-announce sprite (slot 0 of
 * gOnlinePlayerAnnounceVtbl): the sprite owns nothing, so this is empty. */
void OnlinePlayerAnnounce_Destroy(void) {

}

/* Deleting destructor of the online player-announce sprite
 * SpawnOnlinePlayerAnnounce builds (slot 1 of gOnlinePlayerAnnounceVtbl): the
 * sprite owns nothing, so only free it and return it. */
s32 OnlinePlayerAnnounce_Delete(s32 announce) {
    M2C_UNK MemFree();
    MemFree();
    return announce;
}

/* Non-deleting destructor of the online match-request node
 * CreateOnlineMatchRequest builds (slot 0 of gOnlineMatchRequestVtbl): the node
 * owns nothing, so this is empty. */
void OnlineMatchRequest_Destroy(void) {

}

/* Deleting destructor of the online match-request node CreateOnlineMatchRequest
 * builds (slot 1 of gOnlineMatchRequestVtbl): the node owns nothing, so only
 * free it. */
s32 OnlineMatchRequest_Delete(s32 request) {
    M2C_UNK MemFree();
    MemFree();
    return request;
}

/* Clear the first three words of an online node (its vtable, next and state slots). */
void func_ov010_0222a148(void *node) {
    M2C_FIELD(node, s32 *, 0) = 0;
    M2C_FIELD(node, s32 *, 4) = 0;
    M2C_FIELD(node, s32 *, 8) = 0;
}

/* Per-frame network error check: while an error is pending, report it once — mark
   the session's error flag and hand the error code, detail and category to the
   owner's error callback, if it has one. */
void ReportNetErrorToCallback(void *self) {
    s32 GetNetErrorCode();
    s32 GetNetErrorVeneer(s32 *, u32 *);
    s32 errorDetail;
    u32 errorType;
    void (*callback)(s32, s32, u32, s32);
    s32 errorCode, reported;
    if (GetNetErrorCode()) reported = 1; else reported = 0;
    if (!reported) return;
    errorCode = GetNetErrorVeneer(&errorDetail, &errorType);
    if (IsOnlineSessionFlagSet(OV010_FLAG_ERROR)) return;
    switch (errorType) {
    case 0:
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7:
        SetOnlineSessionFlag(OV010_FLAG_ERROR);
        callback = M2C_FIELD(self, void (**)(s32, s32, u32, s32), 0x34);
        if (!callback) return;
        callback(errorCode, errorDetail, errorType, M2C_FIELD(self, s32 *, 0x18));
        break;
    default:
        break;
    }
}

/* Create the online match's network-error reporter: an object whose per-frame
 * check (ReportNetErrorToCallback) hands any network error to `callback`. */
void CreateNetErrorReporter(s32 callback) {
    void *CreateSpriteFromClass(void *);
    extern M2C_UNK gNetErrorReporterClass, gNetErrorReporterVTable;
    void *reporter;
    reporter = CreateSpriteFromClass(&gNetErrorReporterClass);
    if (reporter != NULL) {
        M2C_FIELD(reporter, void **, 0) = &gNetErrorReporterVTable;
        M2C_FIELD(reporter, s32 *, 0x34) = callback;
    }
}

/* Retain the online screen's net-error text: while its error text layer is up,
 * increment the child count of the net-error reporter sprite, if it exists. */
void Ov010Online_RetainTextLayer(void) {
    M2C_UNK IncrementSpriteChildCount();
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gNetErrorReporterClass;
    s32 reporter;

    reporter = FindObjectByClass(&gNetErrorReporterClass);
    if (reporter == 0) {
        return;
    }
    IncrementSpriteChildCount(reporter);
}

/* Release the online screen's net-error text layer: decrement the child count of
 * the net-error reporter sprite, if it exists. */
void Ov010Online_ReleaseTextLayer(void) {
    M2C_UNK DecrementSpriteChildCount();
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gNetErrorReporterClass;
    s32 reporter;

    reporter = FindObjectByClass(&gNetErrorReporterClass);
    if (reporter == 0) {
        return;
    }
    DecrementSpriteChildCount(reporter);
}

/* Destroy the online match's network-error reporter sprite, if it exists. */
void DeleteNetErrorReporter(void) {
    M2C_UNK DeleteSpriteObject();
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gNetErrorReporterClass;
    s32 reporter;

    reporter = FindObjectByClass(&gNetErrorReporterClass);
    if (reporter == 0) {
        return;
    }
    DeleteSpriteObject(reporter);
}

/* Whether a screen fade is currently running, as a plain 0/1 result. */
u8 Ov010_IsScreenFadeActive(void) {
    s32 IsScreenFadeActive();
    u8 active;

    if (IsScreenFadeActive() != 0) {
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

/* Online match screen update: start the split-screen fade on each screen whose
 * earlier split transition has finished.  Bits 1 and 2 of the sprite's flags
 * byte mark the main and sub screens that are waiting for their fade. */
void StartOnlineMatchSplitFades(void *sprite) {
    s32 GetScreenFlag(M2C_UNK);
    M2C_UNK StartScreenFadeChildren(M2C_UNK, M2C_UNK, M2C_UNK, void *);
    if ((M2C_FIELD(sprite, u8 *, 0x34) & 1) && (GetScreenFlag(0) == 0)) {
        StartScreenFadeChildren(2, 8, 0, sprite);
    }
    if (!(M2C_FIELD(sprite, u8 *, 0x34) & 2)) {
        return;
    }
    if (GetScreenFlag(1) != 0) {
        return;
    }
    StartScreenFadeChildren(2, 8, 1, sprite);
}

#pragma opt_common_subs off
#pragma scheduling on
void func_ov010_0222a320(void *a);
#pragma opt_common_subs reset
#pragma scheduling reset
/* Net-error sprite frame: release the text layer the text error classes (0..2)
 * left up so the sprite can draw the next error; the match-label classes (3..7)
 * keep their label and need nothing here. */
void Ov010Online_ReleaseNetErrorText(void *error);

/* Online net-error screen update: create the split-screen transition on each
 * screen whose transition flag is set, and set that screen's bit (1 main, 2 sub)
 * in the sprite's flags so the split fade starts once the transition finishes. */
void StartNetErrorSplitTransitions(void *sprite);

/* Builds the text string `out` as `first` (a stored text string, inline or on the
 * heap) followed by the plain string `last`: clears `out`, reserves room for both,
 * then inserts `first` at position 0 and `last` right after it. */
void StringStorageConcat(void *out, void *first, void *last);

/* Create the sprite showing a network error on an online screen: a text layer of
 * the net-error class with the given engine, text value, error code, error
 * parameter and error class.  A zero error code means no sprite is created. */
void CreateNetErrorSprite(s8 engine, u16 value, s32 errorCode, s32 errorParam, u32 errorClass, void *owner);

/* Net-error sprite update: start the split-screen fade on each screen whose
 * earlier split transition has finished.  Bits 1 and 2 of the sprite's flags
 * byte mark the main and sub screens that are waiting for their fade. */
void StartNetErrorSplitFades(void *sprite);

/* Show the network error held by an online screen object (+0x38 code, +0x3C
 * parameter, +0x40 class): spawn its error sprite, and for error classes 3..7
 * also create the online match's name label. A screen with no error does
 * nothing. */
void Ov010Online_ShowNetError(void *error);

/* Delete callback of the online announce-refresher sprite's class script
 * (state 9 of gOnlineAnnounceRefresherClass): the sprite owns nothing extra,
 * so it is empty. */
void OnlineAnnounceRefresher_DeleteCallback(void);

/* Online match screen update: create the split-screen transition on each screen
 * whose transition flag is set, and set that screen's bit (1 main, 2 sub) in the
 * sprite's flags so the split fade (StartOnlineMatchSplitFades) starts once the
 * transition finishes. */
void StartOnlineMatchSplitTransitions(void *sprite);

