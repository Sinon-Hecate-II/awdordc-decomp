/* Split from main_020C4D28.c; original range 0x020C4DE4–0x020C4FF4. */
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
/* Select the newest type-2 save record using the stored timestamp comparison, then load and initialize its date/time fields. */
void func_020c4de4(void *arg0) {
    M2C_UNK MI_CpuFill8(void *, s32, s32);
    void *GetSaveRecordList(void);
    s32 GetSaveRecordCount(void);
    s32 GetSaveRecordSize(u16);
    s32 LoadSaveRecord(u16, void *);
    typedef struct { s32 v[4]; } SaveDate;
    typedef struct { s32 v[3]; } SaveTime;
    extern const SaveDate gDefaultProfileDate;
#define SaveTime_Clear(p) do { M2C_FIELD((u32)(p), s32 *, 0) = 0; M2C_FIELD((u32)(p), s32 *, 4) = 0; M2C_FIELD((u32)(p), s32 *, 8) = 0; } while (0)
    u8 *p, *best;
    s32 n, i, id;
    void *base;
    SaveDate initial;
    SaveTime b;
    SaveDate a;
    SaveTime d;
    SaveDate c;

    p = GetSaveRecordList();
    best = 0;
    n = GetSaveRecordCount();
    i = 0;
    if (n > 0) {
        do {
            if (p[2] == 2) {
                if (best) {
                    u32 bv=M2C_FIELD(best,u32 *,4), av=M2C_FIELD(p,u32 *,4);
                    s32 result=av & 0xffff0000;
                    if(result==0xffff0000 && !(bv&0xffff0000) && bv!=0)result=0;
                    else if(!result && (bv&0xffff0000)==0xffff0000 && av!=0)result=1;
                    else result=av>bv;
                    if(!result)goto skip_next;
                }
                best = p;
            }
            skip_next:
            i++;
            p += 0x28;
        } while (i < n);
    }
    if (best) id = *(u16 *)best; else id = -1;
    if (id != -1 && GetSaveRecordSize((u16)id) == 0x90) {
        LoadSaveRecord((u16)id, M2C_FIELD(arg0, void **, 0x34));
        if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s32 *, 0) == 0x07090600) {
            return;
        }
    }
    base = M2C_FIELD(arg0, void **, 0x34);
    M2C_FIELD(base, s32 *, 0) = 0x07090600;
    MI_CpuFill8((u8 *)base + 4, 0, 0x40);
    M2C_FIELD(base, s32 *, 0x44) = 0;
    M2C_FIELD(base, s32 *, 0x48) = 0;
    M2C_FIELD(base, s32 *, 0x4C) = 0;
    M2C_FIELD(base, s32 *, 0x50) = 0x5dc000;
    M2C_FIELD(base, s32 *, 0x54) = 0x5dc000;
    initial = gDefaultProfileDate;
    a = initial;
    M2C_FIELD(base, s32 *, 0x58) = a.v[0];
    M2C_FIELD(base, s32 *, 0x5C) = a.v[1];
    M2C_FIELD(base, s32 *, 0x60) = a.v[2];
    M2C_FIELD(base, s32 *, 0x64) = a.v[3];
    SaveTime_Clear(&b);
    M2C_FIELD(base, s32 *, 0x68) = 0;
    M2C_FIELD(base, s32 *, 0x6C) = b.v[1];
    M2C_FIELD(base, s32 *, 0x70) = b.v[2];
    c = initial;
    M2C_FIELD(base, s32 *, 0x74) = c.v[0];
    M2C_FIELD(base, s32 *, 0x78) = c.v[1];
    M2C_FIELD(base, s32 *, 0x7C) = c.v[2];
    M2C_FIELD(base, s32 *, 0x80) = c.v[3];
    SaveTime_Clear(&d);
    M2C_FIELD(base, s32 *, 0x84) = 0;
    M2C_FIELD(base, s32 *, 0x88) = d.v[1];
    M2C_FIELD(base, s32 *, 0x8C) = d.v[2];
}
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
s32 FindBattleSaveSlotByProfileId(s32 profileId);

double Pow(double, double);
s32 FX_Div(s32, s32);
s32 FX_Reciprocal(s32);
void ConvergeSyncedPositions(s32 mode, s32 *first, s32 *second);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5aac(s32 object);

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy(void);

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy5(void);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5ac8(s32 object);

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy2(void);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5ae0(s32 object);

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy3(void);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5af8(s32 object);

/* Non-deleting destructor of an empty class: owns nothing, so it is intentionally empty. */
void EmptyClass_Destroy4(void);

/* Deleting destructor of an empty class: free the object, then return it. */
s32 func_020c5b10(s32 object);

/* Remember where the battle cursor was (the map's pre-move cursor position) so
 * RestoreBattleCursorPosition can put it back after the help panel has moved it. */
void SaveBattleCursorPosition(void);

/* Put the battle cursor back where it was before the help panel took it over,
 * from the position SaveBattleCursorPosition saved. */
void RestoreBattleCursorPosition(void);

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

