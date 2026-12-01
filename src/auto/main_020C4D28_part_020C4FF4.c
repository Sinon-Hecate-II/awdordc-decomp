/* Split from main_020C4D28.c; original range 0x020C4FF4–0x020C5664. */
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
void FinishProfileLoad(M2C_UNK sprite) {
    if (IsSaveTaskRunning() != 0) {
        return;
    }
    if (IsSaveArchiveUnusable() != 0) {
        GetLocalizedText(TEXT_ID_SAVE_LOAD_FAILED);
        HaltWithMessage();
    }
    Sprite_ResumeAnimation(sprite);
}

/* Create the profile display sprite for the load/continue path: the sprite of
 * gProfileLoadSpriteClass is owned by `owner` when it is nonzero (a child of that
 * owner) or else is a layer-3 object, and the profile save block is bound to it at
 * +0x34.  A zero `profileBlock` means the local player's profile save block. */
void CreateProfileLoadSprite(s32 profileBlock, s32 owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *CreateSpriteObject(M2C_UNK *, s32);
    extern M2C_UNK gProfileLoadSpriteVtbl;
    extern M2C_UNK gProfileLoadSpriteClass;
    s32 block;
    void *sprite;
    void *sprite2;

    block = profileBlock;
    if (block == 0) {
        block = GetProfileSaveBlock();
    }
    if (owner != 0) {
        sprite = CreateSpriteObject(&gProfileLoadSpriteClass, owner);
        if (sprite == NULL) {
            return;
        }
        M2C_FIELD(sprite, M2C_UNK **, 0) = &gProfileLoadSpriteVtbl;
        M2C_FIELD(sprite, s32 *, 0x34) = block;
        return;
    }
    sprite2 = CreateSpriteFromClass(&gProfileLoadSpriteClass, 3);
    if (sprite2 != NULL) {
        M2C_FIELD(sprite2, M2C_UNK **, 0) = &gProfileLoadSpriteVtbl;
        M2C_FIELD(sprite2, s32 *, 0x34) = block;
    }
}

/* Restores the newest type-3 battle save into the save buffer at obj+0x34, or,
 * when there is no complete one, fills in an empty block: the magic word, 60
 * cleared slot summaries and 60 cleared slot records. */
void LoadOrInitBattleSave(void *obj){
M2C_UNK FillU16(s32,s32,s32);M2C_UNK MI_CpuFill8(void *,s32,s32);s32 LoadSaveRecord(u16,void *);s32 GetSaveRecordSize(u16);
void *GetSaveRecordList(void);s32 GetSaveRecordCount(void);
u8 *p,*best;s32 n,i,id,isNewer;s32 slot;void *slotRecord,*block;
p=GetSaveRecordList();best=0;n=GetSaveRecordCount();i=0;
if(n>0)do{if(p[SAVE_RECORD_TYPE]==SAVE_TYPE_BATTLE){if(best){isNewer=IsNewerValue(M2C_FIELD(best,u32 *,SAVE_RECORD_TIME),M2C_FIELD(p,u32 *,SAVE_RECORD_TIME));if(!isNewer)goto next;}best=p;}next:i++;p+=SAVE_RECORD_STRIDE;}while(i<n);
if(best)id=*(u16 *)best;else id=-1;
if(id!=-1 && GetSaveRecordSize((u16)id)==SAVE_BLOCK_SIZE){
LoadSaveRecord((u16)id,M2C_FIELD(obj,void **,0x34));
if(M2C_FIELD(M2C_FIELD(obj,void **,0x34),s32 *,0)==SAVE_BLOCK_MAGIC)return;
}
block=M2C_FIELD(obj,void **,0x34);*(s32 *)block=SAVE_BLOCK_MAGIC;MI_CpuFill8(block+SAVE_SUMMARIES_OFFSET,0,SAVE_SLOT_COUNT*SAVE_SLOT_SUMMARY_SIZE);
slot=0;slotRecord=block+SAVE_RECORDS_OFFSET;
do{FillU16(0,slotRecord,26);
M2C_FIELD(block,s16 *,0x2ee)=0;M2C_FIELD(block,s16 *,0x2f0)=0;M2C_FIELD(block,s16 *,0x2f2)=0;
M2C_FIELD(block,s8 *,0x2f4)=-1;M2C_FIELD(block,s8 *,0x2f5)=-2;slot++;M2C_FIELD(block,s8 *,0x2f6)=-2;slotRecord+=SAVE_SLOT_RECORD_SIZE;block+=SAVE_SLOT_RECORD_SIZE;
}while(slot<SAVE_SLOT_COUNT);
}

/* Completion callback of the battle-load sprite: while the load task is still
 * running, wait for it; if the save archive turned out unusable, show the
 * save-load failure message (which halts the game); otherwise continue the
 * sprite's animation. */
void FinishBattleLoad(M2C_UNK sprite) {
    if (IsSaveTaskRunning() != 0) {
        return;
    }
    if (IsSaveArchiveUnusable() != 0) {
        GetLocalizedText(TEXT_ID_SAVE_LOAD_FAILED);
        HaltWithMessage();
    }
    Sprite_ResumeAnimation(sprite);
}

/* Create the battle-save display sprite for the load/continue path: the sprite of
 * gBattleLoadSpriteClass is owned by `owner` when it is nonzero (a child of that
 * owner) or else is a layer-3 object, and the battle save block is bound to it at
 * +0x34.  A zero `saveBlock` means the local player's battle save block. */
M2C_UNK CreateBattleLoadSprite(s32 saveBlock, s32 owner) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *CreateSpriteObject(M2C_UNK *, s32);
    extern M2C_UNK gBattleLoadSpriteVtbl;
    extern M2C_UNK gBattleLoadSpriteClass;
    s32 block;
    void *sprite;
    void *sprite2;

    block = saveBlock;
    if (block == 0) {
        block = GetBattleSaveBlock();
    }
    if (owner != 0) {
        sprite = CreateSpriteObject(&gBattleLoadSpriteClass, owner);
        if (sprite == NULL) {
            return;
        }
        M2C_FIELD(sprite, M2C_UNK **, 0) = &gBattleLoadSpriteVtbl;
        M2C_FIELD(sprite, s32 *, 0x34) = block;
        return;
    }
    sprite2 = CreateSpriteFromClass(&gBattleLoadSpriteClass, 3);
    if (sprite2 != NULL) {
        M2C_FIELD(sprite2, M2C_UNK **, 0) = &gBattleLoadSpriteVtbl;
        M2C_FIELD(sprite2, s32 *, 0x34) = block;
    }
}

/* Create the battle-load sprite bound to the local player's battle save block,
 * parented to `owner`. */
void CreateLocalBattleLoadSprite(M2C_UNK owner) {
    M2C_UNK CreateBattleLoadSprite(M2C_UNK, M2C_UNK);
    CreateBattleLoadSprite(0, owner);
}

/* Return battle-save slot `slot`'s 12-byte summary, or NULL when there is no
 * battle save block or the slot holds no player record. */
s32 GetBattleSlotSummary(s32 slot) {
    s32 GetBattleSaveBlock();
    s32 block;
    s32 summary;

    block = GetBattleSaveBlock();
    if (block == 0) {
        return 0;
    }
    summary = (slot * SAVE_SLOT_SUMMARY_SIZE) + (block + SAVE_SUMMARIES_OFFSET);
    if (IsPlayerRecordPresent(summary) == 0) {
        summary = 0;
    }
    return summary;
}

#pragma optimize_for_size off
/* Return the 40-byte battle-save slot record for `slot` (SAVE_SLOT_RECORD_SIZE
 * bytes at SAVE_RECORDS_OFFSET), or NULL when there is no battle save block or
 * the slot holds no player record. */
s32 GetBattleSlotRecord(s32 slot) {
s32 block=GetBattleSaveBlock();
if(block==0) return 0;
if(!IsPlayerRecordPresent(slot*SAVE_SLOT_SUMMARY_SIZE+(block+SAVE_SUMMARIES_OFFSET))) { block=0; return block; }
return slot*SAVE_SLOT_RECORD_SIZE+(block+SAVE_RECORDS_OFFSET);
}
#pragma optimize_for_size reset
/* Copy the 0x18-byte player record at `record` into battle-save slot `slot`'s
 * record (SAVE_SLOT_RECORD_SIZE bytes at SAVE_RECORDS_OFFSET) and return that
 * slot record, or NULL when there is no battle save block. */
s32 SetBattleSlotRecord(s32 slot, M2C_UNK record) {
    M2C_UNK CopyU16(M2C_UNK, s32, M2C_UNK);
    s32 block;
    s32 offset;
    s32 recordBase;

    block = GetBattleSaveBlock();
    if (block == 0) {
        return 0;
    }
    offset = slot * SAVE_SLOT_RECORD_SIZE;
    recordBase = block + SAVE_RECORDS_OFFSET;
    CopyU16(record, recordBase + offset, 0x18);
    return recordBase + offset;
}

/* Return battle-save slot `slot`'s custom name text (the 26-byte text at the
 * start of its 0x28-byte slot record), or NULL when there is no battle save
 * block or the slot holds no custom name. */
s32 GetBattleSlotCustomName(s32 slot) {
    s32 records = GetBattleSaveBlock();
    if (!records) return 0;
    records += SAVE_RECORDS_OFFSET;
    if (M2C_FIELD(records + slot * SAVE_SLOT_RECORD_SIZE, u16 *, 0) == 0) return 0;
    return records + slot * SAVE_SLOT_RECORD_SIZE;
}

/* Fill in the player code of the profile save block `profile` (the local profile
 * when it is 0) and return it as the player's friend code. */
u64 GetOwnFriendCode(s32 *profile) {
    u64 BuildProfilePlayerCode(s32);
    s32 GetProfileSaveBlock();
    if (profile == NULL) profile = (s32 *)GetProfileSaveBlock();
    return BuildProfilePlayerCode((s32)((u8 *)profile + PROFILE_ID_BLOCK));
}

/* Copy the local player's 12-byte identity record out of the profile save
 * block's profile-id block into `record`, and return whether that record is
 * present (its kind is nonzero). */
s32 CopyLocalPlayerRecord(void *record) {
    M2C_UNK IsPlayerRecordPresent(M2C_UNK);
    M2C_UNK GetLocalPlayerRecord(s32, M2C_UNK);
    GetLocalPlayerRecord(GetProfileSaveBlock() + PROFILE_ID_BLOCK, record);
    return IsPlayerRecordPresent(record);
}

/* Thunk forwarding to InitPlayerCodeRecord: fill the 12-byte player record
 * `record` with the 64-bit player code given by its low and high words and mark
 * it as a code record. */
void InitPlayerCodeRecordThunk(void *record, s32 codeLow, s32 codeHigh) {
    void InitPlayerCodeRecord(void *record, s32 codeLow, s32 codeHigh);
    InitPlayerCodeRecord(record, codeLow, codeHigh);
}

/* The player code (the map code shown for the save) of battle-save slot summary
 * `record`, or 0 when the slot has no record. */
u64 GetBattleSlotMapCode(void *record) {
    u64 GetPlayerRecordCode(void *);
    if (record == NULL) return 0;
    return GetPlayerRecordCode(record);
}

/* The PLAYER_RECORD_KIND_* value of battle-save slot summary `record`, or 0
 * when the slot has no record. */
s32 GetBattleSlotPlayerType(void *record) {
    s32 GetPlayerRecordType();
    if (record == NULL) return 0;
    return GetPlayerRecordType();
}

/* Return the player-record kind stored in a battle-save slot, or zero if absent. */
void GetBattleSlotType(void) {
    M2C_UNK GetBattleSlotPlayerType();
    M2C_UNK GetBattleSlotSummary();
    GetBattleSlotSummary();
    GetBattleSlotPlayerType();
}

/* Whether `code` is a valid player (friend) code for this profile's game id: the
 * game id is read from the profile-id block GetProfileSaveBlock returns. */
s32 IsPlayerCodeValidForProfile(u64 code) {
    M2C_UNK IsPlayerCodeValidForGameId(s32, u64);
    return IsPlayerCodeValidForGameId(GetProfileSaveBlock() + 4, code);
}

/* Format a player (map) code, given as its two 32-bit halves, into `out`, and
 * return the buffer.  Thin wrapper over FormatPlayerCode for overlay callers. */
char *FormatMapCodeString(char *out, u32 codeLow, u32 codeHigh) {
    void FormatPlayerCode(char *, u32, u32);
    FormatPlayerCode(out, codeLow, codeHigh);
    return out;
}

/* Thunk forwarding to ParseFriendCodeDigits: parse the 12-digit friend code
 * held in `text` and return its numeric value. */
u64 ParseFriendCodeDigitsThunk(void *text) {
    u64 ParseFriendCodeDigits(void *);
    return ParseFriendCodeDigits(text);
}

/* Whether the battle save may be modified right now: always outside an online
 * session, and inside one only while it is still making a match (once the match
 * session has settled the save is locked). */
s32 CanModifyBattleSave(void) {
    s32 MatchSession_IsSettled();
    s32 GetActiveOverlay();
    s32 IsOnlineSessionFlagSet(M2C_UNK);
    if (GetActiveOverlay() != NET_OVERLAY_ONLINE) {
        return 1;
    }
    if (IsOnlineSessionFlagSet(OV010_FLAG_MATCHMAKING) == 0) {
        return 1;
    }
    return MatchSession_IsSettled();
}

/* Whether the battle save block already holds a slot for this 12-byte NAS player
 * record: a valid slot summary that equals the record, or carries the same
 * profile id, means the player already has a battle save. */
s32 BattleSaveSlotInUse(s32 playerRecord) {
    s32 PlayerRecordsEqual(s32, s32);
    s32 summary, result = 0, slot, profileId;

    summary = GetBattleSaveBlock();
    if (summary == 0) return result;
    slot = result;
    profileId = GetRecordProfileId(playerRecord);
    summary += SAVE_SUMMARIES_OFFSET;
    do {
        if (IsPlayerRecordPresent(summary) != 0 && (PlayerRecordsEqual(summary, playerRecord) != 0 || (profileId > 0 && profileId == GetRecordProfileId(summary)))) { result = 1; break; }
        slot++;
        summary += SAVE_SLOT_SUMMARY_SIZE;
    } while (slot < SAVE_SLOT_COUNT);
    return result;
}

/* Registers a battle save in a slot: stores the 12-byte slot summary and
 * clears the slot's record, marking its tail fields empty. Returns the slot
 * index, or -1 when saving is not allowed or the slot is already in use. */
s32 CreateBattleSaveSlot(s32 slot, M2C_UNK summary) {
    M2C_UNK FillU16(M2C_UNK, s32, M2C_UNK);
    M2C_UNK MI_CpuCopy8(M2C_UNK, s32, u32);
    s32 CanModifyBattleSave(void);
    s32 BattleSaveSlotInUse(M2C_UNK);
    s32 GetBattleSaveBlock(void);
    void *block;
    s32 offset;

    if (CanModifyBattleSave() == 0) return -1;
    if (BattleSaveSlotInUse(summary) != 0) return -1;
    block = (void *)GetBattleSaveBlock();
    if (!block) return -1;
    MI_CpuCopy8(summary, block + SAVE_SUMMARIES_OFFSET + slot * SAVE_SLOT_SUMMARY_SIZE, SAVE_SLOT_SUMMARY_SIZE);
    offset = slot * SAVE_SLOT_RECORD_SIZE;
    FillU16(0, block + SAVE_RECORDS_OFFSET + offset, 0x1a);
    {
        /* the record's tail: counts at +0x1A..+0x1E, then three empty markers */
        void *record = block + offset;
        M2C_FIELD(record, s16 *, 0x2ee) = 0;
        M2C_FIELD(record, s16 *, 0x2f0) = 0;
        M2C_FIELD(record, s16 *, 0x2f2) = 0;
        M2C_FIELD(record, s8 *, 0x2f4) = -1;
        M2C_FIELD(record, s8 *, 0x2f5) = -2;
        M2C_FIELD(record, s8 *, 0x2f6) = -2;
    }
    return slot;
}

/* Create a battle save in `slot` under the 64-bit player code given as its low
 * and high words: build the slot's player-code record and register it. */
void CreateBattleSaveSlotForPlayer(s32 slot, u32 codeLow, u32 codeHigh) {
    u8 summary[12];

    InitPlayerCodeRecord(summary, codeLow, codeHigh);
    CreateBattleSaveSlot(slot, (s32) summary);
}

/* Find a free battle-save slot and register a battle save there from the 12-byte
 * slot summary `summary`; returns the slot index, or -1 when no slot is free. */
s32 CreateBattleSaveInFreeSlot(void *summary) {
    s32 FindFreeBattleSaveSlot();
    s32 CreateBattleSaveSlot(s32, M2C_UNK);
    s32 slot;

    slot = FindFreeBattleSaveSlot();
    if (slot < 0) {
        return -1;
    }
    return CreateBattleSaveSlot(slot, (M2C_UNK) summary);
}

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

