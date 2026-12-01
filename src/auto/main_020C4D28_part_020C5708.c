/* Split from main_020C4D28.c; original range 0x020C5708–0x020C5B98. */
#include "common.h"
#include "battle_map.h"
#include "ov009_link.h"
static inline s32 IsNewerValue(u32 b, u32 a) {
register u32 result asm("lr") = a & 0xffff0000;
if(result==0xffff0000 && !(b&0xffff0000) && b!=0) result=0;
else if(!result && (b&0xffff0000)==0xffff0000 && a!=0) result=1;
else result=a>b;
return result;
}
extern void *gCur3DSpriteEngine;

/* Completion callback of the battle-save sprite: while the save task is still
 * running, wait for it; if the save archive turned out unusable, show the
 * missing-save-data message (which halts the game); otherwise continue the
 * sprite's animation. */
void FinishBattleSave(M2C_UNK sprite);

/* Create the battle-save screen sprite for the new-game path: the sprite of
 * gBattleSaveSpriteClass is owned by `owner` when it is nonzero (a child of that
 * owner) or else is a layer-3 object, and the battle save block is bound to it at
 * +0x34.  A zero `saveBlock` means the local battle save block. */
M2C_UNK CreateBattleSaveSprite(s32 saveBlock, s32 owner);

/* Create the save sprite bound to the local battle save block, parented to
 * `owner`. */
void CreateLocalBattleSaveSprite(M2C_UNK owner);

#pragma push
#pragma opt_strength_reduction off
void func_020c4de4(void *arg0);
#pragma pop
/* Completion callback of the profile-load sprite: while the load/save task is
 * still running, wait for it; if the save archive turned out unusable, show the
 * save-load failure message (which halts the game); otherwise continue the
 * sprite's animation. */
void FinishProfileLoad(M2C_UNK sprite);

/* Create the profile display sprite for the load/continue path: the sprite of
 * gProfileLoadSpriteClass is owned by `owner` when it is nonzero (a child of that
 * owner) or else is a layer-3 object, and the profile save block is bound to it at
 * +0x34.  A zero `profileBlock` means the local player's profile save block. */
void CreateProfileLoadSprite(s32 profileBlock, s32 owner);

/* Restores the newest type-3 battle save into the save buffer at obj+0x34, or,
 * when there is no complete one, fills in an empty block: the magic word, 60
 * cleared slot summaries and 60 cleared slot records. */
void LoadOrInitBattleSave(void *obj);

/* Completion callback of the battle-load sprite: while the load task is still
 * running, wait for it; if the save archive turned out unusable, show the
 * save-load failure message (which halts the game); otherwise continue the
 * sprite's animation. */
void FinishBattleLoad(M2C_UNK sprite);

/* Create the battle-save display sprite for the load/continue path: the sprite of
 * gBattleLoadSpriteClass is owned by `owner` when it is nonzero (a child of that
 * owner) or else is a layer-3 object, and the battle save block is bound to it at
 * +0x34.  A zero `saveBlock` means the local player's battle save block. */
M2C_UNK CreateBattleLoadSprite(s32 saveBlock, s32 owner);

/* Create the battle-load sprite bound to the local player's battle save block,
 * parented to `owner`. */
void CreateLocalBattleLoadSprite(M2C_UNK owner);

/* Return battle-save slot `slot`'s 12-byte summary, or NULL when there is no
 * battle save block or the slot holds no player record. */
s32 GetBattleSlotSummary(s32 slot);

#pragma optimize_for_size off
/* Return the 40-byte battle-save slot record for `slot` (SAVE_SLOT_RECORD_SIZE
 * bytes at SAVE_RECORDS_OFFSET), or NULL when there is no battle save block or
 * the slot holds no player record. */
s32 GetBattleSlotRecord(s32 slot);
#pragma optimize_for_size reset
/* Copy the 0x18-byte player record at `record` into battle-save slot `slot`'s
 * record (SAVE_SLOT_RECORD_SIZE bytes at SAVE_RECORDS_OFFSET) and return that
 * slot record, or NULL when there is no battle save block. */
s32 SetBattleSlotRecord(s32 slot, M2C_UNK record);

/* Return battle-save slot `slot`'s custom name text (the 26-byte text at the
 * start of its 0x28-byte slot record), or NULL when there is no battle save
 * block or the slot holds no custom name. */
s32 GetBattleSlotCustomName(s32 slot);

/* Fill in the player code of the profile save block `profile` (the local profile
 * when it is 0) and return it as the player's friend code. */
u64 GetOwnFriendCode(s32 *profile);

/* Copy the local player's 12-byte identity record out of the profile save
 * block's profile-id block into `record`, and return whether that record is
 * present (its kind is nonzero). */
s32 CopyLocalPlayerRecord(void *record);

/* Thunk forwarding to InitPlayerCodeRecord: fill the 12-byte player record
 * `record` with the 64-bit player code given by its low and high words and mark
 * it as a code record. */
void InitPlayerCodeRecordThunk(void *record, s32 codeLow, s32 codeHigh);

/* The player code (the map code shown for the save) of battle-save slot summary
 * `record`, or 0 when the slot has no record. */
u64 GetBattleSlotMapCode(void *record);

/* The PLAYER_RECORD_KIND_* value of battle-save slot summary `record`, or 0
 * when the slot has no record. */
s32 GetBattleSlotPlayerType(void *record);

/* Return the player-record kind stored in a battle-save slot, or zero if absent. */
void GetBattleSlotType(void);

/* Whether `code` is a valid player (friend) code for this profile's game id: the
 * game id is read from the profile-id block GetProfileSaveBlock returns. */
s32 IsPlayerCodeValidForProfile(u64 code);

/* Format a player (map) code, given as its two 32-bit halves, into `out`, and
 * return the buffer.  Thin wrapper over FormatPlayerCode for overlay callers. */
char *FormatMapCodeString(char *out, u32 codeLow, u32 codeHigh);

/* Thunk forwarding to ParseFriendCodeDigits: parse the 12-digit friend code
 * held in `text` and return its numeric value. */
u64 ParseFriendCodeDigitsThunk(void *text);

/* Whether the battle save may be modified right now: always outside an online
 * session, and inside one only while it is still making a match (once the match
 * session has settled the save is locked). */
s32 CanModifyBattleSave(void);

/* Whether the battle save block already holds a slot for this 12-byte NAS player
 * record: a valid slot summary that equals the record, or carries the same
 * profile id, means the player already has a battle save. */
s32 BattleSaveSlotInUse(s32 playerRecord);

/* Registers a battle save in a slot: stores the 12-byte slot summary and
 * clears the slot's record, marking its tail fields empty. Returns the slot
 * index, or -1 when saving is not allowed or the slot is already in use. */
s32 CreateBattleSaveSlot(s32 slot, M2C_UNK summary);

/* Create a battle save in `slot` under the 64-bit player code given as its low
 * and high words: build the slot's player-code record and register it. */
void CreateBattleSaveSlotForPlayer(s32 slot, u32 codeLow, u32 codeHigh);

/* Find a free battle-save slot and register a battle save there from the 12-byte
 * slot summary `summary`; returns the slot index, or -1 when no slot is free. */
s32 CreateBattleSaveInFreeSlot(void *summary);

#pragma opt_common_subs off
s32 DeleteBattleSaveSlot(s32 arg0);
#pragma opt_common_subs reset
/* Return the index of the battle-save slot whose summary carries this profile
 * id, or -1 when there is no battle save block or no slot has the player. */
s32 FindBattleSaveSlotByProfileId(s32 profileId) {
    s32 GetRecordProfileId(s32);
    s32 block;
    s32 result;
    s32 slot;
    s32 summary;

    result = -1;
    if (profileId < 0) {
        return -1;
    }
    block = GetBattleSaveBlock();
    if (block == 0) {
        return -1;
    }
    summary = block + SAVE_SUMMARIES_OFFSET;
    slot = 0;
loop:
    if ((IsPlayerRecordPresent(summary) != 0) && (profileId == GetRecordProfileId(summary))) {
        result = slot;
    } else {
        slot += 1;
        summary += SAVE_SLOT_SUMMARY_SIZE;
        if (slot < SAVE_SLOT_COUNT) {
            goto loop;
        }
    }
    return result;
}

double Pow(double, double);
s32 FX_Div(s32, s32);
s32 FX_Reciprocal(s32);
void ConvergeSyncedPositions(s32 mode, s32 *first, s32 *second)
{
    s32 start, end, forward, backward;

    end = *second;
    start = *first;
    forward = FX_Div(end - start, POS_CONVERGE_SCALE);
    backward = FX_Div(start - end, POS_CONVERGE_SCALE);
    {
        float rounded;
        if ((float)Pow(10.0, (double)((float)forward / 4096.0f)) > 0.0f) {
            rounded = 0.5f + 4096.0f * (float)Pow(10.0, (double)((float)forward / 4096.0f));
        } else {
            rounded = 4096.0f * (float)Pow(10.0, (double)((float)forward / 4096.0f)) - 0.5f;
        }
        forward = (s32)rounded;
    }
    {
        float rounded;
        if ((float)Pow(10.0, (double)((float)backward / 4096.0f)) > 0.0f) {
            rounded = 0.5f + 4096.0f * (float)Pow(10.0, (double)((float)backward / 4096.0f));
        } else {
            rounded = 4096.0f * (float)Pow(10.0, (double)((float)backward / 4096.0f)) - 0.5f;
        }
        backward = (s32)rounded;
    }
    forward = FX_Reciprocal(forward + POS_FX_ONE);
    backward = FX_Reciprocal(backward + POS_FX_ONE);
    switch (mode) {
    case 0:
        *first += (s32)(((long long)(POS_FX_ONE - forward) * POS_CONVERGE_CELL + 0x800) >> 12);
        *second += (s32)(((long long)-backward * POS_CONVERGE_CELL + 0x800) >> 12);
        break;
    case 1:
        *first += (s32)(((long long)-forward * POS_CONVERGE_CELL + 0x800) >> 12);
        *second += (s32)(((long long)(POS_FX_ONE - backward) * POS_CONVERGE_CELL + 0x800) >> 12);
        break;
    case 2:
        *first += (s32)(((long long)(POS_FX_HALF - forward) * POS_CONVERGE_CELL + 0x800) >> 12);
        *second += (s32)(((long long)(POS_FX_HALF - backward) * POS_CONVERGE_CELL + 0x800) >> 12);
        break;
    }
}

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5aac(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy(void) {

}

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy5(void) {

}

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5ac8(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy2(void) {

}

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5ae0(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy3(void) {

}

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5af8(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy4(void) {

}

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5b10(s32 object) {
    M2C_UNK MemFree();
    MemFree(object);
    return object;
}

/* Remember where the battle cursor was (the map's pre-move cursor position) so
 * RestoreBattleCursorPosition can put it back after the help panel has moved it. */
void SaveBattleCursorPosition(void) {
    extern M2C_UNK gBattleHelpPanel;
    extern void **gCurrentMap;
    M2C_FIELD(&gBattleHelpPanel, s16 *, MAP_HELP_SAVED_X) = (s16) M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_X);
    M2C_FIELD(&gBattleHelpPanel, s16 *, MAP_HELP_SAVED_Y) = (s16) M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_Y);
}

/* Put the battle cursor back where it was before the help panel took it over,
 * from the position SaveBattleCursorPosition saved. */
void RestoreBattleCursorPosition(void) {
    extern M2C_UNK gBattleHelpPanel;
    extern void **gCurrentMap;

    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_X) = M2C_FIELD(&gBattleHelpPanel, s16 *, MAP_HELP_SAVED_X);
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_Y) = M2C_FIELD(&gBattleHelpPanel, s16 *, MAP_HELP_SAVED_Y);
}

#pragma opt_common_subs off
M2C_UNK func_020c5b98(s32 a);
#pragma opt_common_subs reset
/* Highlight callback of a battle-menu row: show the row's localized help text
 * (MAP_MENU_ROW_HELP_TEXT) in the battle help panel. */
void ShowBattleHelpPanelForRow(void *row);

/* Cancel callback (row entry +0x1C) shared by every battle-menu row: close the
 * battle menu by deleting its map-menu sprites. */
void CloseBattleMenuCommand(void);

/* Close the carried-unit menu and reopen its parent at `selection` (the row the
 * parent menu is restored with), dropping the map menus' sprites first. */
void CloseCarriedUnitMenuWithSelection(M2C_UNK menu, s32 selection);

/* Availability of a battle-menu entry that only free-play battles offer: 0
 * (available) when gMapConfig's battle mode is free play, 2 (hidden) in any
 * other mode. */
s32 CanUseFreePlayOnlyCommand(void);

/* Availability of a battle-menu entry that only opens once the battle has
 * finished: available (0) after it ends, hidden (2) while it is still running. */
s32 CanUseAfterBattleEndCommand(void);

/* Availability of a battle-menu entry that is only usable while the battle is
 * running: available (0) until the battle ends, hidden (2) afterwards. */
s32 CanUseDuringBattleCommand(void);

