/* Split from ov010_02229D0C.c; original range 0x0222A694–0x0222A9DC. */
#include "common.h"
#include "ds3dsprite.h"
#include "string_storage.h"
typedef struct { u8 value; } UnkA750Flag;
typedef struct { u32 flag:1; u32 rest:31; } UnkA750Bits;
static inline void *GetTextA320(void *s) { if (!((UnkA750Bits *)s)->flag) return (u8 *)s+1; return M2C_FIELD(s,void **,8); }

/* Forget the record of the online match being started, so the next start
 * request installs its own. */
void Ov010Online_ClearStartRecord(s32 arg0);

/* Submit an online match-start request node's start record to the session. */
void Ov010StartRequest_Submit(void *request);

/* Online match-start request node: report whether every peer has acknowledged
 * the node's start record. */
void Ov010StartRequest_IsAcknowledged(s32 request);

/* Online match-start request node: forget the session's start record so the next
 * start request installs its own. */
void Ov010StartRequest_ClearRecord(s32 request);

/* Create the online (Wi-Fi) match start-request node tagged with `matchId` and
 * owned by `owner`, once the online session is running. */
M2C_UNK **Ov010Online_CreateStartRequest(s32 matchId, M2C_UNK owner);

/* Start announcing the local player: while the online session is running, fill the
 * local player's join record with this console's player bit and whether its status
 * was published, then register that record with the session. */
M2C_UNK Ov010Online_AnnounceLocalPlayer(s32 record);

/* Check the online session's local-player join record: returns 1 when the
 * record says the join succeeded, the session is running, there is no network
 * error and the current peer mask holds more than the local player's own bit
 * (another peer is present).  Returns 0 otherwise, after running the host
 * check. */
s32 Ov010Online_IsPlayerJoined(s32 self);

/* Forget the local player's join record, so the next announce installs its own. */
void Ov010Online_ClearPlayerRecord(s32 arg0);

/* Online player-announce node: start announcing the node's local-player join
 * record to the session. */
void OnlinePlayerAnnounce_AnnounceLocalPlayer(s32 announce);

/* Online player-announce sprite's vtable method: report whether the local player
 * has joined the online session, reading the announce node's record at +0x34. */
void OnlinePlayerAnnounce_IsPlayerJoined(s32 announce);

/* Online player-announce sprite's vtable method: forget the local player's join
 * record (the announce node's record at +0x34), so the next announce installs its own. */
void OnlinePlayerAnnounce_ClearPlayerRecord(s32 announce);

/* Spawn the online (Wi-Fi) player-announce sprite under `owner`: it refreshes the
 * other players' view of this console's status as it changes.  Returns NULL unless
 * the online session is running. */
M2C_UNK **SpawnOnlinePlayerAnnounce(M2C_UNK owner);

/* Start the WFC match query that looks up `count` player names on the WFC
 * connection: clears the caller's per-player flag buffer and count, then creates
 * the query with the default encoding.  Returns 0 when the connection is not up
 * or the query cannot be started. */
s32 Ov010_RequestWfcMatch(s32 names,s32 count,s32 timeout,s32 flagsOut,s32 countOut);

/* Report whether the ov010 WFC match query is still running: 1 while
 * PollWfcMatchRequest reports WFC_HTTP_STEP_RUNNING, 0 once the query has
 * finished (done or failed) or was never started. */
s32 Ov010_IsWfcMatchRunning(void);

/* Start the WFC match query of the online match-request node: forward the
 * name table, its count, the game type, the timeout and the caller's flags
 * buffer stored in the node to Ov010_RequestWfcMatch. */
void OnlineMatchRequest_StartQuery(void *request);

/* Tail-call thunk: report whether the ov010 WFC match query is still running. */
s32 Ov010_IsWfcMatchRunningEntry(void);

/* Intentionally empty stub beside the WFC match-query thunks; nothing calls it. */
void Ov010WfcMatchQueryNoOp(void);

/* Creates the online overlay's match-request node, a 3D sprite that searches WFC
 * for a hosted game when it is stepped.  Returns NULL unless the WFC connection is
 * up or the node cannot be made; `owner` is the sprite it is parented to. */
void *CreateOnlineMatchRequest(s32 names, s32 nameCount, s32 type, s32 timeout, s32 flags, s32 owner);

/* Non-deleting destructor of the online session-state object (slot 0 of
 * gOv010SessionStateVtbl): the object owns nothing, so this is empty. */
void Ov010SessionState_Destructor(void);

/* Deleting destructor of the online session-state object (slot 1 of
 * gOv010SessionStateVtbl): the object owns nothing, so only free it. */
s32 Ov010SessionState_Delete(s32 state);

/* Reset an ov010 online connection's stream: release the packet it was chunking
 * out to the peers (OV010_CONNECTION_STREAM) and clear the slot.  Returns the
 * connection. */
void *Ov010Connection_ResetStream(void *connection);

/* Destructor of an ov010 online connection object: release the stream packet it
 * was chunking out to the peers (OV010_CONNECTION_STREAM), then free the object
 * itself.  Returns the freed pointer, as the sprite class's destructors do. */
void *Ov010Connection_Free(void *connection);

/* Reset an ov010 packet-assembly object: destroy its four per-peer assembly
 * slots (each frees the packet it was assembling, see FreePacketAssemblySlot)
 * without freeing the object itself. */
s32 ResetPacketAssembly(s32 assembly);

/* Destructor of an ov010 packet-assembly object: destroy its four per-peer
 * assembly slots (each frees the packet it was assembling, see
 * FreePacketAssemblySlot), then free the object itself. */
s32 DestroyPacketAssembly(s32 assembly);

/* Non-deleting destructor of the online match-start request node (slot 0 of
 * gOv010StartRequestVtbl): the node owns nothing to tear down, so it does
 * nothing. */
void Ov010StartRequest_Destroy(void);

/* Deleting destructor of the online match start-request node
 * Ov010Online_CreateStartRequest builds (slot 1 of gOv010StartRequestVtbl): the
 * node owns nothing, so only free it and return it. */
s32 Ov010StartRequest_Delete(s32 request);

/* Non-deleting destructor of the online player-announce sprite (slot 0 of
 * gOnlinePlayerAnnounceVtbl): the sprite owns nothing, so this is empty. */
void OnlinePlayerAnnounce_Destroy(void);

/* Deleting destructor of the online player-announce sprite
 * SpawnOnlinePlayerAnnounce builds (slot 1 of gOnlinePlayerAnnounceVtbl): the
 * sprite owns nothing, so only free it and return it. */
s32 OnlinePlayerAnnounce_Delete(s32 announce);

/* Non-deleting destructor of the online match-request node
 * CreateOnlineMatchRequest builds (slot 0 of gOnlineMatchRequestVtbl): the node
 * owns nothing, so this is empty. */
void OnlineMatchRequest_Destroy(void);

/* Deleting destructor of the online match-request node CreateOnlineMatchRequest
 * builds (slot 1 of gOnlineMatchRequestVtbl): the node owns nothing, so only
 * free it. */
s32 OnlineMatchRequest_Delete(s32 request);

/* Clear the first three words of an online node (its vtable, next and state slots). */
void func_ov010_0222a148(void *node);

/* Per-frame network error check: while an error is pending, report it once — mark
   the session's error flag and hand the error code, detail and category to the
   owner's error callback, if it has one. */
void ReportNetErrorToCallback(void *self);

/* Create the online match's network-error reporter: an object whose per-frame
 * check (ReportNetErrorToCallback) hands any network error to `callback`. */
void CreateNetErrorReporter(s32 callback);

/* Retain the online screen's net-error text: while its error text layer is up,
 * increment the child count of the net-error reporter sprite, if it exists. */
void Ov010Online_RetainTextLayer(void);

/* Release the online screen's net-error text layer: decrement the child count of
 * the net-error reporter sprite, if it exists. */
void Ov010Online_ReleaseTextLayer(void);

/* Destroy the online match's network-error reporter sprite, if it exists. */
void DeleteNetErrorReporter(void);

/* Whether a screen fade is currently running, as a plain 0/1 result. */
u8 Ov010_IsScreenFadeActive(void);

/* Online match screen update: start the split-screen fade on each screen whose
 * earlier split transition has finished.  Bits 1 and 2 of the sprite's flags
 * byte mark the main and sub screens that are waiting for their fade. */
void StartOnlineMatchSplitFades(void *sprite);

#pragma opt_common_subs off
#pragma scheduling on
void func_ov010_0222a320(void *a);
#pragma opt_common_subs reset
#pragma scheduling reset
/* Net-error sprite frame: release the text layer the text error classes (0..2)
 * left up so the sprite can draw the next error; the match-label classes (3..7)
 * keep their label and need nothing here. */
void Ov010Online_ReleaseNetErrorText(void *error){
 u32 errorClass;
 if(!M2C_FIELD(error,s32 *,NET_ERROR_CODE))return;
 errorClass=M2C_FIELD(error,u32 *,NET_ERROR_CLASS);
 switch(errorClass){
 case 0:case 1:case 2:Ov010Online_ReleaseTextLayer();return;
 default:Ov010Online_ReleaseTextLayer();return;
 case 3:case 4:case 5:case 6:case 7:return;
 }
}

/* Online net-error screen update: create the split-screen transition on each
 * screen whose transition flag is set, and set that screen's bit (1 main, 2 sub)
 * in the sprite's flags so the split fade starts once the transition finishes. */
void StartNetErrorSplitTransitions(void *sprite) {
    M2C_UNK CreateScreenTransitionChildren(M2C_UNK, M2C_UNK, M2C_UNK, void *);
    if (GetScreenFlag(0) == 1) {
        CreateScreenTransitionChildren(2, 8, 0, sprite);
        M2C_FIELD(sprite, u8 *, 0x34) = (u8) (M2C_FIELD(sprite, u8 *, 0x34) | 1);
    }
    if (GetScreenFlag(1) != 1) {
        return;
    }
    CreateScreenTransitionChildren(2, 8, 1, sprite);
    M2C_FIELD(sprite, u8 *, 0x34) = (u8) (M2C_FIELD(sprite, u8 *, 0x34) | 2);
}

/* Builds the text string `out` as `first` (a stored text string, inline or on the
 * heap) followed by the plain string `last`: clears `out`, reserves room for both,
 * then inserts `first` at position 0 and `last` right after it. */
void StringStorageConcat(void *out, void *first, void *last) {
    s32 StringLength(void *);
    void *StringStorageReplace(void *, s32, s32, void *, void *, UnkA750Flag);
    u32 i, firstLen;
    void *firstData;
    s32 lastLen;
    UnkA750Flag flags[2];
    void *r;

    for (i = 0; i < 3; i++) ((u32 *)out)[i] = 0;
    lastLen = StringLength(last);
    if (((StringStorage *)first)->large.flag) {
        firstData = ((StringStorage *)first)->large.data;
        firstLen = ((StringStorage *)first)->large.length;
    } else {
        firstData = ((StringStorage *)first)->small.data;
        firstLen = ((StringStorage *)first)->small.length;
    }
    StringStorageReserve(out, firstLen + lastLen);
    r = StringStorageReplace(out, 0, 0, firstData, firstData + firstLen, flags[1]);
    StringStorageReplace(r, firstLen, 0, last, last + lastLen, flags[0]);
}

/* Create the sprite showing a network error on an online screen: a text layer of
 * the net-error class with the given engine, text value, error code, error
 * parameter and error class.  A zero error code means no sprite is created. */
void CreateNetErrorSprite(s8 engine, u16 value, s32 errorCode, s32 errorParam, u32 errorClass, void *owner) {
 extern M2C_UNK gNetErrorSpriteClass, gNetErrorSpriteVTable;
 void *CreateSpriteForOwner(void *, void *);
 void *sprite;
 u32 i;
 u32 *extra;
 if (!errorCode) return;
 sprite = CreateSpriteForOwner(&gNetErrorSpriteClass, owner);
 if (!sprite) return;
 M2C_FIELD(sprite, void **, 0) = &gNetErrorSpriteVTable;
 M2C_FIELD(sprite, u8 *, TEXT_LAYER_FLAGS) = 0;
 M2C_FIELD(sprite, s8 *, TEXT_LAYER_ENGINE) = engine;
 M2C_FIELD(sprite, u16 *, TEXT_LAYER_VALUE) = value;
 M2C_FIELD(sprite, s32 *, 0x38) = errorCode;
 M2C_FIELD(sprite, s32 *, 0x3c) = errorParam;
 M2C_FIELD(sprite, u32 *, 0x40) = errorClass;
 extra = sprite + 0x44;
 for (i = 0; i < 3; i++) extra[i] = 0;
}

/* Net-error sprite update: start the split-screen fade on each screen whose
 * earlier split transition has finished.  Bits 1 and 2 of the sprite's flags
 * byte mark the main and sub screens that are waiting for their fade. */
void StartNetErrorSplitFades(void *sprite) {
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

/* Show the network error held by an online screen object (+0x38 code, +0x3C
 * parameter, +0x40 class): spawn its error sprite, and for error classes 3..7
 * also create the online match's name label. A screen with no error does
 * nothing. */
void Ov010Online_ShowNetError(void *error) {
M2C_UNK CreateOnlineMatchNameLabel(s32,u16,void *);
if(!M2C_FIELD(error,volatile s32 *,0x38))return;
CreateNetErrorSprite(M2C_FIELD(error,s8 *,0x35),M2C_FIELD(error,u16 *,0x36),M2C_FIELD(error,s32 *,0x38),M2C_FIELD(error,s32 *,0x3c),M2C_FIELD(error,u32 *,0x40),error);
switch(M2C_FIELD(error,u32 *,0x40)){case 0:case 1:case 2:break;case 3:case 4:case 5:case 6:case 7:CreateOnlineMatchNameLabel(-1,M2C_FIELD(error,u16 *,0x36),error);break;default:break;}}

/* Delete callback of the online announce-refresher sprite's class script
 * (state 9 of gOnlineAnnounceRefresherClass): the sprite owns nothing extra,
 * so it is empty. */
void OnlineAnnounceRefresher_DeleteCallback(void) {

}

/* Online match screen update: create the split-screen transition on each screen
 * whose transition flag is set, and set that screen's bit (1 main, 2 sub) in the
 * sprite's flags so the split fade (StartOnlineMatchSplitFades) starts once the
 * transition finishes. */
void StartOnlineMatchSplitTransitions(void *sprite) {
    M2C_UNK CreateScreenTransitionChildren(M2C_UNK, M2C_UNK, M2C_UNK, void *);
    if (GetScreenFlag(0) == 1) {
        CreateScreenTransitionChildren(2, 8, 0, sprite);
        M2C_FIELD(sprite, u8 *, 0x34) = (u8) (M2C_FIELD(sprite, u8 *, 0x34) | 1);
    }
    if (GetScreenFlag(1) != 1) {
        return;
    }
    CreateScreenTransitionChildren(2, 8, 1, sprite);
    M2C_FIELD(sprite, u8 *, 0x34) = (u8) (M2C_FIELD(sprite, u8 *, 0x34) | 2);
}

