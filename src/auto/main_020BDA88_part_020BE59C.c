/* Split from main_020BDA88.c; original range 0x020BE59C–0x020BE718. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
extern M2C_UNK gGameSettings,data_0215d990,gOptionBits;
typedef struct { s16 a,b,c,d; } EntryBE;

static inline s32 IsNewerValue(u32 b, u32 a) {
    register u32 result asm("lr") = a & 0xffff0000;
    if (result == 0xffff0000 && !(b & 0xffff0000) && b != 0) result = 0;
    else if (!result && (b & 0xffff0000) == 0xffff0000 && a != 0) result = 1;
    else result = a > b;
    return result;
}

/* Convert the polled touch point to map tile coordinates and, when a tile is under it, record the touched tile in the map context (and in the hover-from-tile state when applicable), notifying the caller of the chosen tile index. */
void func_020bda88(s32 *outTileIndex, s32 arg);

/* Return confirm or cancel when the stylus is released on its starting cursor-option tile. */
s32 GetMapCursorOptionTouchAction(s32 optionMask);

/* Part of the battle-map cursor-settle check: answer MAP_ACTION_CANCEL (a nonzero
 * "settled") while the stylus is not being dragged, and 0 once a touch has been
 * held long enough to count as a drag. */
s32 GetMapSettleTouchAction(void);

/* Touch handler for the aiming cursor. Once a touch is held to a drag, delete the
 * touch cursor and clear the touched tile; when the stylus is released on the tile
 * the drag started on, hide the touch cursor and report a confirm action. */
s32 GetAimCursorTouchAction(void);

/* Update the selection cursor from the current stylus position and return any resulting action code. */
s32 GetMapCursorTouchAction(void);

/* Whether (x, y) is on the top middle touch button: confirm in cursor mode,
 * "next target" while picking a target. */
s32 IsTouchOnMiddleButton(s32 x, s32 y);

/* Whether a stylus position lies on the battle map's top-centre 32x16 touch
 * button (the A/confirm button, which also steps to the next target). */
s32 IsTouchOnCenterMapButton(s32 x, s32 y);

/* Whether a stylus position lies on the top-centre "next target" button that
 * cycles the selected target in the map's target-selection screens. */
s32 IsTouchOnNextButton(s32 x, s32 y);

/* Whether (x, y) is on the top left touch button (cancel/back). */
s32 IsTouchOnLeftButton(s32 x, s32 y);

/* Whether a stylus position lies on the battle map's top-right 32x16 touch
 * button, which opens the map menu (the R key's action). */
s32 IsTouchOnMapMenuButton(s32 x, s32 y);

/* Draw a 32x16 UI sprite at screen position (112, 0), with OAM flags 0x9000 and
 * base tile 0x1F0 (one of the small pieces the unit-info panel's cancel path
 * draws). */
void func_020bdfa8(void);

/* Draw the unit-info panel's 32x16 "next target" button sprite at (112, 0) using
 * base tile 0x1F8 (the tile sits inside the button's touch region, x 0x70..0x90). */
void DrawNextButtonSprite(void);

/* Draw a 32x16 UI sprite at screen position (112, 0), with OAM flags 0x9000 and
 * base tile 0x1E8 (one of the small pieces the unit-info panel's cancel path
 * draws). */
void func_020be010(void);

/* Draw a 32x16 UI sprite at screen position (64, 0), with OAM flags 0x9000 and
 * base tile 0x200 (one of the small pieces the unit-info panel's cancel path
 * draws). */
void func_020be044(void);

/* Draw the map-menu touch button: a 32x16 sprite at screen position (160, 0) with
 * OAM flags 0x9000 and base tile 0x208. Touching its region opens the map menu. */
void DrawMapMenuButtonSprite(void);

/* Draw a sprite using the size template and the active engine's OBJ tile boundary. */
M2C_UNK DrawSizedOamSprite(s32 screenX, s32 screenY, s32 width, s32 height, s32 objFlags, s32 baseTile);

/* Return the shared save-record staging buffer: a record is serialised into it
 * before being written, or loaded into it before being restored. */
void *GetSaveRecordBuffer(void);

/* Intentionally empty stub in the save-record section; nothing in this build calls it. */
void SaveRecordNoOp(void);

/* Free the save block a save-progress indicator sprite owns
 * (SAVE_INDICATOR_BLOCK), halting first with the load-failure message when the
 * save archive has become unusable. */
void FreeSaveIndicatorBlock(void *sprite);

/* Save-progress indicator completion: delete the indicator sprite once the
 * background save task has finished. */
void FinishSaveIndicator(void *sprite);

/* Create the save-progress indicator sprite on the default layer, handing it the
 * save block it will free once the background save task finishes. */
void CreateSaveIndicator(void *block);

/* Whether a save is in progress: the save indicator sprite exists, or the save
 * task is still running. */
u8 IsSaveInProgress(void);

void func_020be1dc(s32 arg0);

/* Queue the `size`-byte save record `block` as save type `type` on the global
 * save manager: the queue writer takes a record name too, which these records
 * do not use (0). */
void QueueSaveRecord(void *block, s32 size, s32 type);

/* Snapshot the live game settings into `buffer`, drop the old shared settings
 * record, and queue the snapshot as save record type 4. */
void QueueSettingsRecord(void *buffer);

/* Load the newest save-directory record of type `type`: walk the save directory,
 * keep the record of that type with the largest timestamp, load it, and show the
 * load-failure message when the load reports a problem. */
u8 LoadNewestSaveRecord(s32 type,M2C_UNK arg1);

/* Queue a save: write the `size`-byte record in `buffer` as record type
 * `saveType`, and unless that is the shared settings type (4) also snapshot the
 * global settings into a fresh block and queue that as the shared record.  Then
 * start the save task and hand the block to the save indicator sprite. */
void WriteSaveRecord(s32 saveType, void *buffer, s32 size);

/* Delete the previously saved record of `saveType` (the old copy of a record
 * about to be replaced or cleared) and then write the current game-settings
 * snapshot as the shared settings record, unless `saveType` is that settings
 * record itself: start the save and hand the settings block to the save
 * progress indicator. */
void DeleteSaveRecordAndSaveSettings(s32 saveType);

s32 SaveRecordExistsForType(s32 arg0);

/* Erase the save directory: prune every record of each save type from the shared
 * settings type (SAVE_TYPE_SETTINGS) up to 0x3A down to none, then start the save
 * flush and show the save indicator. */
void EraseAllSaveData(void) {
    M2C_UNK PruneSaveRecords(s32, M2C_UNK);
    M2C_UNK SaveList_StartFlush();
    s32 saveType;

    saveType = SAVE_TYPE_SETTINGS;
    do {
        PruneSaveRecords(saveType, 0);
        saveType += 1;
    } while (saveType < 0x3B);
    SaveList_StartFlush();
    CreateSaveIndicator(0);
}

/* Restore the game settings to their defaults: mark the settings block valid,
 * clear and re-stamp the option/zoom word, reset the army/unit option tables
 * and the save records, set the default slot words and clear the per-slot
 * setting words. Runs at startup and whenever the settings magic is missing. */
void InitDefaultGameSettings(void) {
M2C_UNK func_02086b9c();M2C_UNK ClearRecordValues();M2C_UNK UnlockCosForMap(M2C_UNK);M2C_UNK SetCoUnlocked(s32,s32);M2C_UNK SetCoSavedMode(s32,s32);M2C_UNK SetMusicVolumeSetting(M2C_UNK);M2C_UNK SetSoundEffectVolumeSetting(M2C_UNK);M2C_UNK MapSettings_SetDefaults(M2C_UNK);M2C_UNK ClearAllCampaignSaveHeaders();M2C_UNK ResetCampaignProgress();
s32 i,slot,entry; s32 flagOff,modeOff;
M2C_FIELD(&gGameSettings,s32 *,0x128)=GAME_SETTINGS_MAGIC;
M2C_FIELD(&data_0215d990,u16 *,0x2e)&=~15;
M2C_FIELD(&data_0215d990,u16 *,0x2e)&=~0x70;
M2C_FIELD(&data_0215d990,u16 *,0x2e)&=~0xc00;
M2C_FIELD(&data_0215d990,u16 *,0x2e)&=~0x3000;
M2C_FIELD(&data_0215d990,u16 *,0x2e)|=0x4000;
M2C_FIELD(&data_0215d990,u16 *,0x2e)&=~0x8000;
MapSettings_SetDefaults(0);
i=0;flagOff=0;modeOff=0;
do{SetCoUnlocked(i,flagOff);SetCoSavedMode(i,modeOff);++i;}while(i<15);
UnlockCosForMap(0);ClearAllCampaignSaveHeaders();ResetCampaignProgress();func_02086b9c();ClearRecordValues();
M2C_FIELD(&data_0215d990,u16 *,0x2e)=(M2C_FIELD(&data_0215d990,u16 *,0x2e)&~0x380)|0x80;
SetMusicVolumeSetting(95);SetSoundEffectVolumeSetting(95);
slot=0;
M2C_FIELD(&gGameSettings,s32 *,0x140)=0;
M2C_FIELD(&gGameSettings,s32 *,0x144)=1;
M2C_FIELD(&gGameSettings,s32 *,0x148)=1;
M2C_FIELD(&gGameSettings,s32 *,0x14c)=6;
M2C_FIELD(&gGameSettings,s32 *,0x150)=0;
M2C_FIELD(&gGameSettings,s32 *,0x154)=0;
M2C_FIELD(&gGameSettings,s32 *,0x158)=0;
do{M2C_FIELD((u8 *)&gOptionBits+(u32)slot*8,s16 *,0x36)=0;++slot;}while(slot<4);
entry=0;
do{M2C_FIELD((u8 *)&gOptionBits+(u32)entry*2,s16 *,8)=0;++entry;}while(entry<4);
}

