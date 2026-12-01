/* Split from main_02030348.c; original range 0x02030348–0x02030400. */
#include "common.h"
#include "wfc.h"

/* Turn the result code of the last WFC step into the connection error code the
 * UI reports: the step results 0..3 map to -10..-7 and the failed link (4) to
 * -6; a finished connection (5) reports the no-friend error, anything later the
 * error of the friend result it ended with. */
s32 Wfc_GetConnectionErrorCode(void){
 void *Wfc_GetWorkBlock(s32);
 s32 Wfc_GetResultCode(void);
 s32 Wfc_GetFriendResultError(void *);
 void *control; s32 result;
 control=Wfc_GetWorkBlock(WFC_WORK_CONTROL);
 result=Wfc_GetResultCode();
 if(result<4)return Wfc_GetStepResultError(result);
 else if(result<5)return Wfc_GetLinkError();
 else if(result==5)return Wfc_GetNoFriendError(control);
 else return Wfc_GetFriendResultError(control);
}

/* Connection error code reported for a WFC step result 0..3: results 0 to 3 map
 * to -10, -9, -8 and -7; anything else has no error of its own. */
s32 Wfc_GetStepResultError(u32 stepResult) {
    switch (stepResult) {
    case 1: return -9;
    case 0: return -10;
    case 2: return -8;
    case 3: return -7;
    default: return 0;
    }
}

/* Error code reported when the WFC connection step failed to establish the link
 * (step result 4): the link error code the UI shows. */
s32 Wfc_GetLinkError(void) {
    return -6;
}

/* Error code reported for a connection attempt that ended without a friend:
 * when the control block's byte 0xB is 0 report -50099, otherwise -51099. */
s32 Wfc_GetNoFriendError(void *control) {
    if (M2C_FIELD(control, u8 *, 0xB) == 0) {
        return 0xFFFF3C4D;
    }
    return 0xFFFF3865;
}

s32 Wfc_GetFriendResultError(void *a);

/* Rebuilds the WFC friend-list row table for one source: the save slots (0),
 * the connected friend records (1) or the FREESPOT configuration (2).  Returns
 * the number of rows the table now holds. */
s32 Wfc_BuildFriendEntries(s32 source);

/* When the friend-list mode is ALL or FREESPOT, return the FREESPOT friend id for
 * a selected friend record whose code is the built-in "FREESPOT" code; otherwise 0. */
s32 Wfc_MatchFreespotCode(u8 *record);

/* Builds the friend-list rows from the save slots and, when the list mode is ALL
 * or FREESPOT, appends the built-in FREESPOT entry (friend id 8) after them.
 * Returns the number of rows built. */
s32 Wfc_BuildFriendCodeEntries(void *state);

/* Build the friend-list rows of the FREESPOT connection: after the rows of the
 * shared friend code (Wfc_BuildSaveSlotRows), append one row per enabled connection mode
 * - 6 = Wayport2, 9 = NINTENDOWFC, 10 = the game's own id - storing the mode's
 * code in the row.  Mode 0 of WFC_STATE_FLAGS builds all three. */
s32 Wfc_BuildFreespotEntries(void *a);

/* Builds the friend-list rows from the save slots' friend-code groups: for each
 * slot the list mode selects, copies its one or two 32-byte friend codes into
 * rows (stopping at the first zero byte), recording each row's length and friend
 * id.  Returns the number of rows built. */
u8 Wfc_BuildSaveSlotRows(void *state);

#pragma opt_strength_reduction off
/* Marks the friend records that still have to be sent for their current friend: a
 * record whose result is pending and whose friend id differs from the one stored
 * in its result entry loses its sent mark, every other record keeps it.  Returns
 * the number of records to send. */
s32 Wfc_MarkRecordsToSend(void *friends);
#pragma opt_strength_reduction on
/* Find the first friend record that has not been sent yet: walk the record flags
 * at WFC_STATE_RECORD_FLAGS (stride 4) and return the index of the first record
 * without the WFC_STATE_RECORD_SENT bit, or 0 when every record was sent. */
s32 Wfc_FindFirstRecordToSend(void *state);

/* Chooses the next result code based on the current mode of the shared state. */
u8 Wfc_StepLink(void);

/* Drives the WFC friend connection one step: asks for the chosen friend's code,
 * sends the friend records and the friend-list entries, and while the WFC link
 * is up hands each friend record whose result arrived over to the link step.
 * Returns the session state to continue in. */
s32 Wfc_StepSession(void);

/* Mark friend id `friendId` as taking part in the friend connection by setting
 * its bit in WFC_STATE_FRIEND_MASK; an id past the last one
 * (WFC_FRIEND_ID_COUNT) marks the last bit. */
void Wfc_MarkFriendId(u32 friendId);

/* Friend id (bit 0..12 of WFC_STATE_FRIEND_MASK) of the `index`-th friend taking
 * part in the friend connection, or -1 when the mask has no such friend. */
s8 Wfc_GetNthFriendId(s32 index);

/* Friend-connection states 3..5: restarts the timeout and submits one message to
 * the WFC engine (Wfc_SubmitMessage) - state 3 the selected friend's code, state 4
 * the next friend record (its code and entry count minus one), state 5 the
 * next friend-list row.  data_020ea758 is the empty sender code, so these
 * messages carry no code of their own. */
s32 Wfc_SendConnectionMessage(u8 mode);

/* WFC friend-connection state 3: restart the wait timer, clear the friend id
 * being processed and submit one empty-code request, so the selected friend's
 * code can be received.  Stays in state 3 (WFC_STEP_FRIEND_CODE). */
s32 Wfc_StartFriendCodeMessage(void *state);

/* WFC friend-connection state 3: waits for the selected friend's code.  Every
 * WFC_FRIEND_CODE_WAIT_MS it moves on to the next friend id and resends the
 * empty-code request; when the ids run out it asks Wfc_NextFriendStep for the
 * next state.  Returns 3 (stay in this state). */
s32 Wfc_StepFriendCodeMessage(void *state);

/* Start a fresh pass over the friend list of a WFC friend connection: clear the
 * retry count, advance the pass count in the high nibble of the connection flags,
 * rebuild the friend-list rows from the save slots' friend codes and point the
 * friend id at the first entry.  Returns the friend-code step. */
s32 Wfc_NextFriendPass(void *state);

/* WFC friend-connection state 4: sends the friend records one at a time.  A
 * record is sent once its slot is marked (bit 7 of its flag byte) or the send
 * times out, walking WFC_STATE_WORK_INDEX forward; when every record is done it
 * asks Wfc_NextFriendStep for the next state.  Each record lives at
 * WFC_STATE_RECORDS + index*WFC_RECORD_STRIDE and the code at +0xC is sent with
 * the u16 at +0x36 (minus one) as the entry count.  Returns the state to use. */
s32 Wfc_SendFriendRecords(void *state);

/* WFC friend-connection state 5: sends the friend-list entries one at a time,
   clearing each entry's mark as it goes and advancing WFC_STATE_WORK_INDEX; at the
   end of the list it picks the next friend with Wfc_GetNthFriendId.  When no friend is
   left it asks Wfc_NextFriendStep for the next state.  Returns the state to use. */
s32 Wfc_SendFriendEntries(void *state);

/* Choose the friend-connection step that follows `finishedStep` (the friend
 * code, the friend records or the friend entries) and submit the message the
 * new step starts: the next friend's entries, the record/result collection, or
 * another pass over the friends.  Returns the step chosen. */
s32 Wfc_NextFriendStep(void *state, s32 finishedStep);

/* Friend-connection results step: find the first friend record whose result is
 * still pending.  In the results state, report the end once every record has an
 * answer; otherwise, if that pending record's score is high enough, remember its
 * index and hand over to the link step - parking the session state first when
 * the WFC engine is not idle (WFC_ProcessConnectStep). */
s32 Wfc_StepFriendResults(void *friends, s32 state);

/* Select the next friend-connection source: when friends are taking part, rebuild
 * the FREESPOT rows and point WFC_STATE_FRIEND_ID at the first one, at the
 * friend-entries step; otherwise, once a pass has already been made, go straight
 * to the friend-results step; on the first pass ask Wfc_NextFriendPass. */
s32 Wfc_SelectNextFriend(void *state);

/* Submit one WFC friend request: pair the friend code `friendCode` with the
 * player name `playerName` and the request status bits `statusBits`, adding the
 * status bit of friend `friendIndex` (clamped to the last friend), and hand it
 * to the WFC engine (WFC_ProcessConnectOrMatch -> WFC_SubmitMatchRequest). */
void Wfc_SubmitMessage(s32 friendCode,s32 playerName,s32 friendIndex,s32 statusBits);

/* First step of a WFC friend connection: while the session has only started,
 * rebuild the friend-list rows from the save slots and ask the WFC engine to
 * open the connection with the stored connection mode.  A connect step that
 * cannot start (status 1) or fails (status 4 and above) records result 1 and
 * finishes the connection; otherwise the friend session runs from state 2. */
s32 Wfc_StepConnect(void);

