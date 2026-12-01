/* Split from main_0202F37C.c; original range 0x0202FA68–0x0202FB20. */
#include "common.h"
#include "wfc.h"
typedef struct SelectionEntryFlag { u8 low:4; u8 high:4; } SelectionEntryFlag;
typedef struct SelectionFlagBlock { u8 pad[0xc00]; u8 low:6; u8 mode:2; } SelectionFlagBlock;

/* Free owned WFC work blocks in reverse order, ending with the allocation state itself. */
void Wfc_FreeWorkBlocks(void);

/* Returns the WFC work block allocated for the given WFC_WORK_* tag (the manager
 * keeps them in reverse tag order), or 0 for a tag with no block. */
void *Wfc_GetWorkBlock(s32 tag);

void *Wfc_GetWorkBlock(s32);
u32 Wfc_FriendIdToSlot(u32);
/* Publish the WFC session state: store it in the control block and, when it is
 * higher than any state reached so far, remember it; for the friend
 * connection's link stages (above 7) also publish the selected friend's save
 * slot and its record's connection result. */
void Wfc_PublishState(u8 state);

/* The WFC session state Wfc_PublishState last recorded in the control block. */
u8 Wfc_GetSessionState(void);

/* Record the result code of the current connection step in the WFC control
 * block, together with the session state the step ran in. */
void Wfc_SetResultCode(s32 resultCode);

/* The result code of the last WFC connection step (WFC_CONTROL_RESULT of the
 * control work block). */
s32 Wfc_GetResultCode(void);

/* Publish the save slot of the friend id the WFC session is match-making with
 * into the control block. */
void Wfc_SetFriendSlot(u32 friendId);

/* Map a friend id to the slot its friend code is stored in: the first
 * WFC_SAVE_SLOT_COUNT ids are the save slots themselves, every larger id (a
 * save slot's second code or a built-in connection entry) is offset back by
 * WFC_SAVE_SLOT_COUNT so the entries follow the save slots. */
u32 Wfc_FriendIdToSlot(u32 friendId);

/* Release the WFC callbacks and friend-roster work blocks (the blocks a friend
 * session owns), leaving the session, control and auxiliary blocks allocated. */
void Wfc_ClearWorkFlags(void);

/* Whether the selected friend record may be connected to: returns 2 when another
 * record with a valid friend id carries the same code, 1 otherwise (also when the
 * selection resolves to no friend id). */
s32 Wfc_GetFriendConnectResult(void);

/* Applies an incoming friend message to the WFC friend roster: depending on the
   session state it either marks the friend id straight away (empty code) or
   matches the code against the friend rows (state 3), the friend records (state 4)
   or a single row (state 5), then updates and re-sorts the roster. */
void Wfc_HandleFriendMessage(s32 arg0);

/* Recognise a friend record whose code is one of the built-in connection codes:
 * when the roster's list mode includes it and the code carries the connection
 * flag, return the friend id of the NWCUSBAP USB access point (6) or of the
 * encoded NDWCSHAP shared access point (7); -1 for any other code. */
s32 Wfc_MatchFriendCode(void *record);

/* Match an incoming friend message against the first `count` rows of the WFC
 * friend-list `entries`: a row matches when its code length is the message's code
 * length and its code bytes are the same.  A friend code that is one of the
 * built-in connection codes is resolved first and wins when it is known; a matching
 * row returns its friend id, and no match at all returns -1. */
s32 Wfc_MatchFriendEntry(void *msg, s32 count, void *entries);

/* Matches an incoming friend message against the WFC friend records by the friend
 * code the message carries and returns the friend id the matching record resolved
 * to, or -1 when no record matches.  A 32-byte code is first tried against the
 * built-in connection codes. */
s32 Wfc_MatchFriendRecord(void *msg, void *friends);

/* Matches an incoming friend message against the WFC friend records by the
 * message's 6-byte friend code.  A matching record is updated (func_0202fab4);
 * otherwise the message is stored as a new record (func_0202fa68) in the roster's
 * scratch slot and the record count grows.  Returns the record index the roster
 * must be re-sorted from (10 for a newly stored record). */
s32 Wfc_StoreFriendRecord(s32 friendSlot, void *msg, M2C_UNK friendId, void *wfc);

void func_0202fa68(u8 arg0, void *arg1, s32 arg2, s32 arg3) {
    M2C_UNK MIi_CpuCopy32(void *, s32, M2C_UNK);
    s32 value;
    u16 code;
    u8 byte;
    u8 *p;

    p = (u8 *)(arg3 + 0x6c);
    p[0x401] = arg0;
    code = M2C_FIELD(arg1, u16 *, 2);
    value = (s32)code >> 2;
    if (!(code & 2)) value += 25;
    byte = (u8)(value & 0xff);
    p[0x402] = byte;
    byte = p[0x403];
    byte = (u8)((byte & ~0x7f) | (arg2 & 0x7f));
    p[0x403] = byte;
    MIi_CpuCopy32(arg1, arg3 + 0xbf0, 0xc0);
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma optimization_level 2
void func_0202fab4(s32 arg0, void *arg1, s32 arg2, void *arg3) {
 M2C_UNK MIi_CpuCopy32(void *, s32, M2C_UNK);
 s32 n; void *base; s32 offset; void *p; u16 v;
 v=M2C_FIELD(arg1,u16 *,2);
 base=(u8 *)arg3+0x444;
 offset=arg0*0xC0;
 arg0=(s32)((u8 *)base+arg0*4);
 p=(void *)arg0;
 n=(s32)v>>2;
 n += (v & 2) ? 0 : 25;
 n=(u8)n;
 arg3=(u8 *)arg3+0x470;
 if((u32)(u8)n>M2C_FIELD(p,u8 *,2)) {
 M2C_FIELD(p,u8 *,2)=n;
 M2C_FIELD(p,u8 *,3)=(M2C_FIELD(p,u8 *,3)&~0x7F)|(arg2&0x7F);
 }
 MIi_CpuCopy32(arg1,(s32)arg3+offset,0xC0);
}
#pragma opt_common_subs off
/* Bubble-sorts the WFC friend roster backwards from `count`-1: while the entry
 * in front has the same or a lower byte at +0x2 than the one before it, the two
 * per-record result entries (WFC_STATE_RECORD_RESULT, 4 bytes each) and their
 * 0xC0-byte friend records (WFC_STATE_RECORDS) are swapped through the stack,
 * so the roster ends up ordered with its best entry at index 0.  Clears the
 * last result entry and the last record. */
void Wfc_SortFriendRoster(s32 count, s32 base);
#pragma opt_common_subs reset
/* Step callback of the WFC connect step: a connection-status message stores its
 * outcome as the friend connection's event (cancelled, reported, finished, or the
 * fourth event for any other code), and the peer's friend message is handed to the
 * friend roster's handler. */
void Wfc_HandleConnectMessage(void *msg);

/* WFC friend-connection dispatch: the state-7 step resolves the selected friend
 * and starts its link (Wfc_StepFriendLink), the state-8 step advances the friend
 * connection that is opening (Wfc_UpdateFriendConnection); any other state is
 * returned unchanged.  The work-block call feeds the friend block to the step
 * implicitly in r0. */
s32 Wfc_StepFriends(void);

/* Polls/refreshes the current entry for state 'p': clears the D0D slot, zeroes a temp buffer,
   calls func_020300e8 to (re)validate, then updates the D0B flags and reports 9 or 8. */
s32 Wfc_StepFriendLink(void *p);

#pragma dont_inline on
s32 Wfc_GetConnectFlags(void *);
/* One step of the WFC friend-connection phase (state 8): while the link is up it
 * hands the selected friend record and the outgoing command buffer to
 * WFC_StartConnection, retrying up to three times; a reported outcome (event
 * 1/2/3) either clears the pending connection flags or stores the record's
 * result and finishes the step; when the link has dropped (state 9) it stamps
 * the start time and advances. */
s32 Wfc_UpdateFriendConnection(u8 *wfc);

/* Resolves which friend-list row the selected friend record corresponds to.  In
 * collect mode (selection mode 0) it returns the id of the first row whose code
 * matches the record and marks the duplicate rows; in commit mode it clears the
 * mark of the single selected row, returns its id and resets the mode. */
u8 Wfc_ResolveFriendSelection(void *arg0);

#pragma dont_inline reset
/* Connection flags for WFC_StartConnection: bits 2-3 of WFC_STATE_CONN_FLAGS
 * say whether the selected friend's record has been validated, in which case the
 * connection status is also marked valid. */
s32 Wfc_GetConnectFlags(void *wfc);

/* The connection-mode flags to hand WFC_StartConnection: when the friend
 * record has been validated (bits 2-3 of WFC_STATE_CONN_FLAGS are 1) they also
 * set connection status bit 0x40000, giving 0xC0000; otherwise 0x80000. */
s32 Wfc_GetConnectModeFlags(void *wfc);

/* Builds an outgoing command/payload at `out` from game state `state` using mode `type` (0..9); returns whether out[0] is nonzero. */
s32 func_020300e8(void *state, u32 type, void *out);

/* Drive one step of the session state the pointer addresses: let Wfc_UpdateSession
 * run a session that is still starting, abort the HTTP matchmaking session once
 * it has been opened, and start a new match once the network has gone down.
 * Returns 1 when the session has ended (state 0 or 18), 0 while it continues. */
s32 Wfc_AdvanceSessionState(s32 stateAddress);

/* Drives the WFC session one step in whatever state it is in: releases a session
 * that has only just started, begins the wireless operation once it is ready,
 * runs the connect, link-wait and linked steps, and records result code 0 when
 * the session failed.  Returns 1 when the session is gone, -1 when it failed and
 * 0 while it is still running. */
s32 Wfc_UpdateSession(void);

/* Whether the network stack is down: nothing is being closed and shutting it
 * down reports success (or that it was not up in the first place). */
s32 Wfc_IsNetworkDown(void);

/* The waiting step that follows the finished friend connection (WFC_STEP_DONE at
 * WFC_CONTROL_STEP_STATE): advance the underlying WFC session and, once it has
 * ended, move on to WFC_SESSION_STATE_ENDED; otherwise stay at WFC_STEP_DONE. */
s32 Wfc_StepWait(void);

