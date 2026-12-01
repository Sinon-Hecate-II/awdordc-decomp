/* Split from main_0202F37C.c; original range 0x0202F37C–0x0202FA68. */
#include "common.h"
#include "wfc.h"
typedef struct SelectionEntryFlag { u8 low:4; u8 high:4; } SelectionEntryFlag;
typedef struct SelectionFlagBlock { u8 pad[0xc00]; u8 low:6; u8 mode:2; } SelectionFlagBlock;

/* Free owned WFC work blocks in reverse order, ending with the allocation state itself. */
void Wfc_FreeWorkBlocks(void) {
    void *Wfc_GetWorkBlock(s32);
    WfcAllocationState *state = Wfc_GetWorkBlock(WFC_WORK_CONTROL);
    void *block;

    if (state->ownedMask & WFC_WORK_FRIENDS) {
        block = Wfc_GetWorkBlock(WFC_WORK_FRIENDS);
        state->ownedMask &= ~WFC_WORK_FRIENDS;
        state->freeBlock(WFC_WORK_FRIENDS, block, WFC_FRIENDS_SIZE);
    }
    if (state->ownedMask & WFC_WORK_CALLBACKS) {
        block = Wfc_GetWorkBlock(WFC_WORK_CALLBACKS);
        state->ownedMask &= ~WFC_WORK_CALLBACKS;
        state->freeBlock(WFC_WORK_CALLBACKS, block, WFC_CALLBACKS_SIZE);
    }
    if (state->ownedMask & WFC_WORK_AUX) {
        block = Wfc_GetWorkBlock(WFC_WORK_AUX);
        state->ownedMask &= ~WFC_WORK_AUX;
        state->freeBlock(WFC_WORK_AUX, block, WFC_AUX_SIZE);
    }
    if (state->ownedMask & WFC_WORK_SESSION) {
        block = Wfc_GetWorkBlock(WFC_WORK_SESSION);
        state->ownedMask &= ~WFC_WORK_SESSION;
        state->freeBlock(WFC_WORK_SESSION, block, WFC_SESSION_SIZE);
    }
    if (state->ownedMask & WFC_WORK_CONTROL) {
        state->ownedMask &= ~WFC_WORK_CONTROL;
        state->freeBlock(WFC_WORK_CONTROL, state, WFC_CONTROL_SIZE);
    }
}

/* Returns the WFC work block allocated for the given WFC_WORK_* tag (the manager
 * keeps them in reverse tag order), or 0 for a tag with no block. */
void *Wfc_GetWorkBlock(s32 tag) {
 extern M2C_UNK gWfcManager;
 if (tag & WFC_WORK_CONTROL) return ((WfcManager *)&gWfcManager)->control;
 if (tag & WFC_WORK_SESSION) return ((WfcManager *)&gWfcManager)->session;
 if (tag & WFC_WORK_AUX) return ((WfcManager *)&gWfcManager)->aux;
 if (tag & WFC_WORK_CALLBACKS) return ((WfcManager *)&gWfcManager)->callbacks;
 if (tag & WFC_WORK_FRIENDS) return ((WfcManager *)&gWfcManager)->friends;
 return 0;
}

void *Wfc_GetWorkBlock(s32);
u32 Wfc_FriendIdToSlot(u32);
/* Publish the WFC session state: store it in the control block and, when it is
 * higher than any state reached so far, remember it; for the friend
 * connection's link stages (above 7) also publish the selected friend's save
 * slot and its record's connection result. */
void Wfc_PublishState(u8 state) {
 void *control = Wfc_GetWorkBlock(WFC_WORK_CONTROL);
 void *friends = Wfc_GetWorkBlock(WFC_WORK_FRIENDS);
 M2C_FIELD(control,u8 *,WFC_CONTROL_STATE) = state;
 if (state < 0x10) {
  if (state > M2C_FIELD(control,u8 *,WFC_CONTROL_STATE_MAX)) {
   M2C_FIELD(control,u8 *,WFC_CONTROL_STATE_MAX) = state;
   if (state > 7) {
    M2C_FIELD(control,u8 *,WFC_CONTROL_SLOT) = Wfc_FriendIdToSlot(M2C_FIELD(friends,u8 *,WFC_STATE_RESULT_ID));
    M2C_FIELD(control,u8 *,WFC_CONTROL_RECORD_RESULT) = M2C_FIELD((u8 *)friends + M2C_FIELD(friends,u8 *,WFC_STATE_RECORD_INDEX)*4,u8 *,WFC_STATE_RECORD_RESULT);
   }
  }
 }
}

/* The WFC session state Wfc_PublishState last recorded in the control block. */
u8 Wfc_GetSessionState(void) {
    extern M2C_UNK gWfcManager;
    return M2C_FIELD(((WfcManager *)&gWfcManager)->control, u8 *, WFC_CONTROL_STATE);
}

/* Record the result code of the current connection step in the WFC control
 * block, together with the session state the step ran in. */
void Wfc_SetResultCode(s32 resultCode) {
    void *Wfc_GetWorkBlock(M2C_UNK);
    void *control;

    control = Wfc_GetWorkBlock(WFC_WORK_CONTROL);
    M2C_FIELD(control, s32 *, WFC_CONTROL_RESULT) = resultCode;
    M2C_FIELD(control, s8 *, WFC_CONTROL_STEP_STATE) = Wfc_GetSessionState();
}

/* The result code of the last WFC connection step (WFC_CONTROL_RESULT of the
 * control work block). */
s32 Wfc_GetResultCode(void) {
    extern M2C_UNK gWfcManager;

    return M2C_FIELD(M2C_FIELD(&gWfcManager, void **, 0x10), s32 *, WFC_CONTROL_RESULT);
}

/* Publish the save slot of the friend id the WFC session is match-making with
 * into the control block. */
void Wfc_SetFriendSlot(u32 friendId) {
    extern M2C_UNK gWfcManager;
    M2C_FIELD(M2C_FIELD(&gWfcManager, void **, 0x10), u8 *, WFC_CONTROL_FRIEND_SLOT) = Wfc_FriendIdToSlot(friendId);
}

/* Map a friend id to the slot its friend code is stored in: the first
 * WFC_SAVE_SLOT_COUNT ids are the save slots themselves, every larger id (a
 * save slot's second code or a built-in connection entry) is offset back by
 * WFC_SAVE_SLOT_COUNT so the entries follow the save slots. */
u32 Wfc_FriendIdToSlot(u32 friendId) {
 if (friendId > WFC_SAVE_SLOT_COUNT - 1) friendId = (u8)(friendId - WFC_SAVE_SLOT_COUNT);
 return friendId;
}

/* Release the WFC callbacks and friend-roster work blocks (the blocks a friend
 * session owns), leaving the session, control and auxiliary blocks allocated. */
void Wfc_ClearWorkFlags(void) {
 void Wfc_ReleaseWorkBlock(s32, void *, s32);
 extern M2C_UNK gWfcManager;
 Wfc_ReleaseWorkBlock(WFC_WORK_CALLBACKS, ((WfcManager *)&gWfcManager)->callbacks, WFC_CALLBACKS_SIZE);
 Wfc_ReleaseWorkBlock(WFC_WORK_FRIENDS, ((WfcManager *)&gWfcManager)->friends, WFC_FRIENDS_SIZE);
}

/* Whether the selected friend record may be connected to: returns 2 when another
 * record with a valid friend id carries the same code, 1 otherwise (also when the
 * selection resolves to no friend id). */
s32 Wfc_GetFriendConnectResult(void) {
 s32 StringCompareN(void *, void *, s32);
 extern M2C_UNK gWfcManager;
 s32 offset;
 void *base;
 u8 i;
 u8 selected;
 void *p;
 u8 count;
 p = M2C_FIELD(&gWfcManager, void **, 0);
 selected = M2C_FIELD(p,u8 *,WFC_STATE_RECORD_INDEX);
 base = p + WFC_STATE_RECORDS + WFC_RECORD_CODE_ALT;
 offset = (s16)selected * (s16)WFC_RECORD_STRIDE;
 if (M2C_FIELD(p,u8 *,WFC_STATE_RESULT_ID) >= 6) return 1;
 count = M2C_FIELD(p,u8 *,WFC_STATE_RECORD_COUNT);
 for (i=0;i<count;i++) {
  if (i != selected && M2C_FIELD(p + i*4,u8 *,WFC_STATE_RECORD_ID)<6) {
   s32 off = i*WFC_RECORD_STRIDE;
   if (StringCompareN(base+offset,base+off,M2C_FIELD(p+off,u16 *,WFC_STATE_RECORDS+WFC_RECORD_CODE_LEN))==0) return 2;
  }
 }
 return 1;
}

/* Applies an incoming friend message to the WFC friend roster: depending on the
   session state it either marks the friend id straight away (empty code) or
   matches the code against the friend rows (state 3), the friend records (state 4)
   or a single row (state 5), then updates and re-sorts the roster. */
void Wfc_HandleFriendMessage(s32 arg0) {
 void *msg=(void *)arg0;
 void *Wfc_GetWorkBlock(s32); u8 Wfc_GetSessionState(void);
 void Wfc_MarkFriendId(u16); s32 Wfc_MatchFriendEntry(void *,s32,void *); s32 Wfc_MatchFriendRecord(void *,void *);
 s32 Wfc_StoreFriendRecord(s32,void *,M2C_UNK,void *); void Wfc_SortFriendRoster(s32,s32);
 s32 result=-1; u8 friendId; void *wfc=Wfc_GetWorkBlock(16);
 M2C_FIELD(Wfc_GetWorkBlock(1),u8 *,11)=1;
 switch(Wfc_GetSessionState()) {
 case 3:
 friendId=M2C_FIELD(wfc,u8 *,WFC_STATE_FRIEND_ID);
 if(M2C_FIELD(msg,u16 *,10)==0 || M2C_FIELD(msg,u8 *,12)==0) {Wfc_MarkFriendId(M2C_FIELD(msg,u16 *,0x36));}
 else if(M2C_FIELD(msg,u16 *,10)==1 || M2C_FIELD(msg,u8 *,12)==WFC_CODE_LEN_FRIEND) {
 Wfc_MarkFriendId(M2C_FIELD(msg,u16 *,0x36));
 result=Wfc_MatchFriendEntry(msg,M2C_FIELD(wfc,u8 *,WFC_STATE_ENTRY_COUNT),wfc+WFC_STATE_ENTRIES);
 }else result=Wfc_MatchFriendEntry(msg,M2C_FIELD(wfc,u8 *,WFC_STATE_ENTRY_COUNT),wfc+WFC_STATE_ENTRIES);
 break;
 case 4:
 friendId=M2C_FIELD(wfc+M2C_FIELD(wfc,u8 *,WFC_STATE_WORK_INDEX)*WFC_RECORD_STRIDE,u16 *,0x4A6)-1;
 result=Wfc_MatchFriendRecord(msg,wfc);
 if(result>=0) M2C_FIELD(wfc+0x447+M2C_FIELD(wfc,u8 *,WFC_STATE_WORK_INDEX)*4,u8 *,0)|=0x80;
 break;
 case 5:
 friendId=M2C_FIELD(wfc,u8 *,WFC_STATE_FRIEND_ID);
 result=Wfc_MatchFriendEntry(msg,1,wfc+WFC_STATE_ENTRIES+M2C_FIELD(wfc,u8 *,WFC_STATE_WORK_INDEX)*WFC_ENTRY_STRIDE);
 if(result>=0) {
 s32 i=(s16)M2C_FIELD(wfc,u8 *,WFC_STATE_WORK_INDEX)*(s16)WFC_ENTRY_STRIDE; void *q=wfc+WFC_STATE_ENTRIES;
 M2C_FIELD(q+i,u8 *,0)=(M2C_FIELD(q+i,u8 *,0)&~15)|1;
 } break;
 default:return;
 }
 if(result>=0) Wfc_SortFriendRoster(Wfc_StoreFriendRecord(result,msg,friendId,wfc),(s32)wfc);
}

/* Recognise a friend record whose code is one of the built-in connection codes:
 * when the roster's list mode includes it and the code carries the connection
 * flag, return the friend id of the NWCUSBAP USB access point (6) or of the
 * encoded NDWCSHAP shared access point (7); -1 for any other code. */
s32 Wfc_MatchFriendCode(void *record) {
 s32 Wfc_IsSharedApCode(void *);
 s32 Wfc_IsUsbApCode(void *);
 void *friends = Wfc_GetWorkBlock(WFC_WORK_FRIENDS);
 u32 mode = (u32)(M2C_FIELD(friends,u8 *,WFC_STATE_FLAGS)<<28)>>28;
 if ((mode==WFC_LIST_MODE_ALL || mode==WFC_LIST_MODE_USB_AP) && (((s32)M2C_FIELD(record,u16 *,WFC_RECORD_FLAGS)>>4)&1)==1 && Wfc_IsUsbApCode(record+WFC_RECORD_CODE)==1) return WFC_FRIEND_ID_USB_AP;
 mode = (u32)(M2C_FIELD(friends,u8 *,WFC_STATE_FLAGS)<<28)>>28;
 if ((mode==WFC_LIST_MODE_ALL || mode==WFC_LIST_MODE_SHARED_AP) && (((s32)M2C_FIELD(record,u16 *,WFC_RECORD_FLAGS)>>4)&1)==1 && Wfc_IsSharedApCode(record+WFC_RECORD_CODE)==1) return WFC_FRIEND_ID_SHARED_AP;
 return -1;
}

/* Match an incoming friend message against the first `count` rows of the WFC
 * friend-list `entries`: a row matches when its code length is the message's code
 * length and its code bytes are the same.  A friend code that is one of the
 * built-in connection codes is resolved first and wins when it is known; a matching
 * row returns its friend id, and no match at all returns -1. */
s32 Wfc_MatchFriendEntry(void *msg, s32 count, void *entries) {
    s32 StringCompareN(void *,void *,s32);
    s32 result; u8 codeLen; s32 row; u32 len; void *entry = entries;
    if (M2C_FIELD(msg,u16 *,WFC_MSG_CODE_LEN) == WFC_CODE_LEN_FRIEND) {
        result = Wfc_MatchFriendCode(msg);
        if (result > 0) return result;
    }
    row = 0;
    if (count > 0) {
        len = M2C_FIELD(msg,u16 *,WFC_MSG_CODE_LEN); codeLen = len;
        do {
            if (codeLen == M2C_FIELD(entry,u8 *,WFC_ENTRY_CODE_LEN) && StringCompareN((u8 *)msg + WFC_MSG_CODE, (u8 *)entry + WFC_ENTRY_CODE, len) == 0) return M2C_FIELD(entry,u8 *,WFC_ENTRY_ID);
            row++; entry = (u8 *)entry + WFC_ENTRY_STRIDE;
        } while (row < count);
    }
    return -1;
}

/* Matches an incoming friend message against the WFC friend records by the friend
 * code the message carries and returns the friend id the matching record resolved
 * to, or -1 when no record matches.  A 32-byte code is first tried against the
 * built-in connection codes. */
s32 Wfc_MatchFriendRecord(void *msg, void *friends) {
    s32 StringCompareN(void *, void *, s32);
    s32 t, i;
    void *p, *q;
    s32 len, n;

    if (M2C_FIELD(msg, u16 *, WFC_MSG_CODE_LEN) == WFC_CODE_LEN_FRIEND) {
        t = Wfc_MatchFriendCode(msg);
        if (t > 0) return t;
    }
    n = M2C_FIELD(friends, u8 *, WFC_STATE_RECORD_COUNT);
    i = 0;
    if (n > 0) {
        len = M2C_FIELD(msg, u16 *, WFC_MSG_CODE_LEN);
        p = friends;
        q = friends + WFC_STATE_RECORDS + WFC_RECORD_CODE;
        do {
            if (len == M2C_FIELD(p, u16 *, WFC_STATE_RECORDS + WFC_RECORD_CODE_LEN) &&
                StringCompareN(msg + WFC_MSG_CODE, q, len) == 0)
                return M2C_FIELD(friends + i * 4, u8 *, WFC_STATE_RECORD_ID);
            i++;
            p += WFC_RECORD_STRIDE;
            q += WFC_RECORD_STRIDE;
        } while (i < n);
    }
    return -1;
}

/* Matches an incoming friend message against the WFC friend records by the
 * message's 6-byte friend code.  A matching record is updated (func_0202fab4);
 * otherwise the message is stored as a new record (func_0202fa68) in the roster's
 * scratch slot and the record count grows.  Returns the record index the roster
 * must be re-sorted from (10 for a newly stored record). */
s32 Wfc_StoreFriendRecord(s32 friendSlot, void *msg, M2C_UNK friendId, void *wfc) {
    void func_0202fa68(u8, void *, s32, s32);
    void func_0202fab4(s32, void *, s32, void *);
    s32 i;
    s32 index;
    u8 count0;
    u8 recordCount;
    void *record;

    recordCount = M2C_FIELD(wfc, u8 *, WFC_STATE_RECORD_COUNT);
    index = -1;
    i = 0;
    if ((s32) recordCount > 0) {
        record = wfc + 0x474;
loop_2:
        if ((M2C_FIELD(msg, u8 *, 4) == M2C_FIELD(record, u8 *, 0)) && (M2C_FIELD(msg, u8 *, 5) == M2C_FIELD(record, u8 *, 1)) && (M2C_FIELD(msg, u8 *, 6) == M2C_FIELD(record, u8 *, 2)) && (M2C_FIELD(msg, u8 *, 7) == M2C_FIELD(record, u8 *, 3)) && (M2C_FIELD(msg, u8 *, 8) == M2C_FIELD(record, u8 *, 4)) && (M2C_FIELD(msg, u8 *, 9) == M2C_FIELD(record, u8 *, 5))) {
            index = i;
        } else {
            i += 1;
            record += 0xC0;
            if (i < (s32) recordCount) {
                goto loop_2;
            }
        }
    }
    if (index == -1) {
        func_0202fa68(friendSlot, msg, friendId, (s32)wfc);
        count0 = M2C_FIELD(wfc, u8 *, WFC_STATE_RECORD_COUNT);
        index = 0xA;
        if ((u32) count0 < 0xAU) {
            M2C_FIELD(wfc, u8 *, WFC_STATE_RECORD_COUNT) = (u8) (count0 + 1);
        }
    } else {
        func_0202fab4(index, msg, friendId, wfc);
    }
    return index;
}

void func_0202fa68(u8 arg0, void *arg1, s32 arg2, s32 arg3);
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma optimization_level 2
void func_0202fab4(s32 arg0, void *arg1, s32 arg2, void *arg3);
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

