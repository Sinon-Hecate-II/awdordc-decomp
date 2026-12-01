/* Split from main_020B4264.c; original range 0x020B4A44–0x020B5258. */
#include "common.h"
#include "ds3dsprite.h"
#include "sound.h"

/* Base of the current map data: the global map pointer holds it at offset 0. */
#define MAPBASE ((u8 *)M2C_FIELD(gCurrentMap, u8 **, 0))

/* Effect sprites' sheets are appended in the sprite engine's texture bank from
 * this byte offset on (the pool cursor is the next free byte), and their palettes
 * go to the OBJ extended palette slots from EFFECT_SPRITE_PALETTE_BASE. */
#define EFFECT_SPRITE_TEXTURE_BASE 0x329a0
#define EFFECT_SPRITE_PALETTE_BASE 0xab

/* Four consecutive words, copied as one 16-byte block. */
typedef struct { u32 w0; u32 w1; u32 w2; u32 w3; } MapQuad;

#pragma opt_strength_reduction off
s32 func_020b4264(u8 *arg0);
#pragma opt_strength_reduction reset
/* Save the battle prefix into `record`: the random seed, the 32 low event flags
 * (gEventFlagsLow) and the saved battle-view state, then let func_020b3c48 fill
 * in the map and unit data behind them. */
void SaveBattleToRecord(void *record) {
    s32 GetRandomSeed();
    extern u8 gEventFlagsLow;
    extern M2C_UNK gBattleViewState;
    s32 i;
    u8 *p;
    u8 flagByte;

    M2C_FIELD(record, s32 *, 0) = GetRandomSeed();
    p = &gEventFlagsLow;
    i = 0;
    do {
        flagByte = *p++;
        M2C_FIELD(record + i, u8 *, 4) = flagByte;
        i++;
    } while (i < 4);
    M2C_FIELD(record, s16 *, 8) = M2C_FIELD(&gBattleViewState, s16 *, 0);
    M2C_FIELD(record, s16 *, 10) = M2C_FIELD(&gBattleViewState, s16 *, 2);
    M2C_FIELD(record, s16 *, 12) = M2C_FIELD(&gBattleViewState, s16 *, 4);
    M2C_FIELD(record, s16 *, 14) = M2C_FIELD(&gBattleViewState, s16 *, 6);
    M2C_FIELD(record, s32 *, 16) = M2C_FIELD(&gBattleViewState, s32 *, 8);
    func_020b3c48(record);
}

/* Restore the battle prefix from a save `record` (the inverse of SaveBattleToRecord):
 * rebuild the map, reseed the random generator, then put back the 32 low event
 * flags and the saved battle-view state. */
void RestoreBattleFromRecord(void *record) {
    M2C_UNK SetRandomSeed(s32);
    M2C_UNK func_020b4264();
    extern u8 gEventFlagsLow;
    extern M2C_UNK gBattleViewState;
    s32 index;
    u8 *flagPtr;
    u8 flagByte;

    func_020b4264();
    SetRandomSeed(M2C_FIELD(record, s32 *, 0));
    flagPtr = &gEventFlagsLow;
    index = 0;
    do {
        flagByte = M2C_FIELD((record + index), u8 *, 4);
        index += 1;
        *flagPtr = flagByte;
        flagPtr += 1;
    } while (index < 4);
    M2C_FIELD(&gBattleViewState, s16 *, 0) = (s16) M2C_FIELD(record, s16 *, 8);
    M2C_FIELD(&gBattleViewState, s16 *, 2) = (s16) M2C_FIELD(record, s16 *, 0xA);
    M2C_FIELD(&gBattleViewState, s16 *, 4) = (s16) M2C_FIELD(record, s16 *, 0xC);
    M2C_FIELD(&gBattleViewState, s16 *, 6) = (s16) M2C_FIELD(record, s16 *, 0xE);
    M2C_FIELD(&gBattleViewState, s32 *, 8) = (s32) M2C_FIELD(record, s32 *, 0x10);
}

/* Fade the music out to silence over a few frames (the quick mute used while a
 * battle panel is open); FadeMusicToFullVolume undoes it. */
void FadeMusicToSilenceQuickly(void) {
    M2C_UNK FadeMusicToVolume(M2C_UNK, M2C_UNK);
    FadeMusicToVolume(SOUND_VOLUME_MUTED, MUSIC_VOLUME_QUICK_FADE_FRAMES);
}

/* Fade the music back to full volume (undoes the quick mute). */
void RestoreMusicVolume(void) {
    M2C_UNK FadeMusicToFullVolume();
    FadeMusicToFullVolume();
}

/* Save step: stamp the battle record with the current date and day count, and when
 * the screen's save type has a slot select that slot; then write the battle prefix
 * (SaveBattleToRecord) into the save record buffer and store the whole 0x125c-byte
 * battle record under the screen's save type. */
void SaveCurrentBattle(void *state) {
    void *GetSaveRecordBuffer();
    s32 SaveTypeHasNoSlot(u8);
    s32 GetSaveSlot(s32, u8);
    u8 saveType = M2C_FIELD(state, s32 *, 0x5c);
    StampBattleRecord(saveType);
    if (!SaveTypeHasNoSlot(saveType)) {
        GetSaveSlot(0, saveType);
        StoreSaveSlotProgress();
    }
    SaveBattleToRecord(GetSaveRecordBuffer());
    WriteSaveRecord(saveType, GetSaveRecordBuffer(), 0x125c);
}

/* Show the message for the battle saved under `panel`'s save type: the
 * "no save data" text when no record of that type exists, nothing otherwise. */
void UpdateSavedBattleMessage(void *panel) {
    if (SaveRecordExistsForType((u8) M2C_FIELD(panel, s32 *, 0x5C)) == 0) {
        SetUiMessageText(TEXT_ID_NO_SAVE_DATA);
        return;
    }
    SetUiMessageText(0);
}

/* Create the saved-battle panel for save type `saveType`, owned by `owner`, and
 * record that type in its +0x5C field; nothing is created once the battle ended. */
void CreateSaveBattlePanel(s32 saveType, M2C_UNK owner) {
    extern u8 gBattleEndState;
    extern M2C_UNK gSaveBattlePanelClass;
    BattleSnapshotNoOp();
    if (gBattleEndState) return;
    M2C_FIELD(CreateSpriteForOwner(&gSaveBattlePanelClass, owner), s32 *, 0x5c) = saveType;
}

/* Resume a saved battle: load the newest save record of `saveType`, restore the
 * map and the battle state (random seed, saved settings and view) from it,
 * remember the saved-battle slot the record belongs to (types 5..7; type 8 has
 * no slot), then rebuild the map's AI state, player teams and view. */
void ResumeSavedBattle(u8 saveType) {
    s32 SaveTypeHasNoSlot(u8);
    s32 GetSaveSlot(s32, u8);
    extern M2C_UNK gOptionBits;
    extern void *gCurrentMap;
    void (*callback)(void);

    LoadNewestSaveRecord(saveType, GetSaveRecordBuffer());
    RestoreBattleFromRecord(GetSaveRecordBuffer());
    if (!SaveTypeHasNoSlot(saveType)) {
        M2C_FIELD(&gOptionBits, u16 *, 6) = (M2C_FIELD(&gOptionBits, u16 *, 6) & ~0x70) | ((u32) ((u16) GetSaveSlot(0, saveType) << 29) >> 25);
    }
    RebuildPropertyStatistics();
    callback = M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 4), void (**)(void), 0x50);
    if (callback) callback();
    SetupPlayerTeams();
    RefreshMapView();
    LoadUiSpritePalette(3);
}

/* Update the continue-battle message for the current save type: show 0xC000032D
 * when there is no saved battle to resume, 0xC000032E when there is. */
void UpdateContinueBattleMessage(void) {
    s32 IsUnitAvailable(s32);
    s32 GetCurrentSaveType(void);
    if (IsUnitAvailable(GetCurrentSaveType()) == 0) {
        SetUiMessageText(0xC000032D);
        return;
    }
    SetUiMessageText(0xC000032E);
}

/* Create the saved-battle panel for the current save type, owned by `owner`,
 * unless there is no saved battle to show. */
void CreateSaveBattlePanelForCurrentSave(M2C_UNK owner) {
    s32 GetCurrentSaveType();
    s32 saveType;

    saveType = GetCurrentSaveType();
    if (saveType == 0) {
        return;
    }
    CreateSaveBattlePanel(saveType, owner);
}

/* Open the battle menu's save screen (class gSaveBattleScreenClass) on the default
 * sprite layer, after the map menu sprites have been closed. */
void OpenSaveBattleScreen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gSaveBattleScreenClass;
    CreateSpriteFromClass(&gSaveBattleScreenClass, DS3D_SPRITE_DEFAULT_LAYER);
}

/* Create the saved-battle view for the current save type, unless there is no
 * saved battle to show. */
void CreateSavedBattleViewForCurrentSave(void) {
    s32 GetCurrentSaveType(void);
    void CreateSavedBattleView();

    if (GetCurrentSaveType() == 0) {
        return;
    }
    CreateSavedBattleView();
}

/* Continue command: open the battle-loading transition screen (class
 * gContinueBattleScreenClass) on the default sprite layer; its animation script
 * holds the map view, fades the music down, shows its message, then rebuilds the
 * scene and creates the saved battle view that resumes the battle. */
void OpenContinueBattleScreen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gContinueBattleScreenClass;
    CreateSpriteFromClass(&gContinueBattleScreenClass, DS3D_SPRITE_DEFAULT_LAYER);
}

/* Begin a battle saved under the save type in the screen's +0x5C field: initialise
 * the battle record, remember the slot in the save-slot summary, then store the
 * current progress into that slot and save the game settings. */
void StartBattleAndSaveProgress(void *state) {
    M2C_UNK StartBattleRecord();
    M2C_UNK GetSaveType(M2C_UNK, s32);
    M2C_UNK StoreSaveSlotProgress(s32);
    M2C_UNK SaveGameSettings();
    extern s32 gSaveSlotSummary;
    s32 saveType;

    saveType = M2C_FIELD(state, s32 *, 0x5C);
    GetSaveType(0, saveType);
    StartBattleRecord();
    gSaveSlotSummary = (gSaveSlotSummary & ~0xF) | (saveType & 0xF);
    StoreSaveSlotProgress(saveType);
    SaveGameSettings();
}

/* Show the "no save data" message while the shared game-settings record is
 * missing, and clear it once the settings have been saved. */
void UpdateNoSaveDataMessage(void) {
    M2C_UNK SetUiMessageText(s32);
    s32 SaveRecordExistsForType(M2C_UNK);
    if (SaveRecordExistsForType(SAVE_TYPE_SETTINGS) == 0) {
        SetUiMessageText(TEXT_ID_NO_SAVE_DATA);
        return;
    }
    SetUiMessageText(0);
}

/* Create the campaign save panel for save slot `saveSlot` and record that slot
 * in the panel's +0x5C field; confirming it starts the battle record for the
 * slot, stores the current progress there and saves the game settings. */
void CreateCampaignSavePanel(s32 saveSlot) {
    extern M2C_UNK gCampaignSavePanelClass;

    M2C_FIELD(CreateSpriteForOwner(&gCampaignSavePanelClass), s32 *, 0x5C) = saveSlot;
}

/* Start a new battle of the save type held in the panel state's +0x5C field:
 * begin its battle record, clear that save slot's record header so no earlier
 * progress can be resumed, then save the game settings. */
void StartNewBattle(void *state) {
    M2C_UNK StartBattleRecord();
    s32 GetSaveType(s32, s32);
    M2C_UNK SaveGameSettings();
    void ClearSaveRecordHeader(s32);
    s32 saveType;

    saveType = M2C_FIELD(state, s32 *, 0x5C);
    GetSaveType(0, saveType);
    StartBattleRecord();
    ClearSaveRecordHeader(saveType);
    SaveGameSettings();
}

/* Confirm a used campaign save slot `saveSlot`: create its panel, owned by the
 * slot-list menu, and remember the slot in the panel's +0x5C field (its
 * StartNewBattle action starts a new battle under that save type). */
void CreateCampaignSaveSlotPanel(s32 saveSlot) {
    extern M2C_UNK data_0212874c;
    M2C_FIELD(CreateSpriteForOwner(&data_0212874c), s32 *, 0x5C) = saveSlot;
}

/* Spawn the action (owned by `owner`) that wipes every save record, restores the
 * default game settings and reloads the campaign map headers, fading the music
 * down and back up around it. */
void CreateEraseAllSaveDataAction(M2C_UNK owner) {
    M2C_UNK CreateSpriteForOwner(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gEraseAllSaveDataClass;
    CreateSpriteForOwner(&gEraseAllSaveDataClass, owner);
}

/* Set up the 3D-sprite overlay of both screens for the map: reset each engine's
 * sprite-bank control bits and split rows, then reload the map's palette. */
void Init3DSpriteDisplay(void) {
    void Set3DSpriteVramBanks(void);
    void Apply3DSpriteDisplayConfig(void);
    void ScheduleBattleEndSpriteRemoval(void);
    void ResetTextTiles(s32);
    void LoadUiGraphics(void);
    void CopyToObjPaletteShadow(void *, s32, s32);
    void CreateMapModeWallpaperSprite(s32, s32);
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub, *g3DSpriteEngineMain, *g3DSpriteBankMain;
    extern u16 gMapSpritePalette[];
    u16 *volatile ctrl200, *volatile ctrl400, *volatile ctrl800, *volatile oamAttr;
    u16 *volatile ctrl10, *volatile ctrl20, *volatile ctrl40, *volatile ctrl80, *volatile ctrl100;
    void *saved;
    s32 i;

    Set3DSpriteVramBanks();
    saved = gCur3DSpriteEngine;
    i = 0;
    do {
        gCur3DSpriteEngine = i == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        Apply3DSpriteDisplayConfig();
        ctrl200 = *(u16 **)gCur3DSpriteEngine; *ctrl200 = *ctrl200 & ~0x200;
        ctrl400 = *(u16 **)gCur3DSpriteEngine; *ctrl400 = *ctrl400 & ~0x400;
        ctrl800 = *(u16 **)gCur3DSpriteEngine; *ctrl800 = *ctrl800 & ~0x800;
        oamAttr = &((DS3DSpriteBank *)*(void **)gCur3DSpriteEngine)->oamAttr; *oamAttr = *oamAttr & ~0xC0;
        ((DS3DSpriteBank *)*(void **)gCur3DSpriteEngine)->rowsAbove = 0;
        ((DS3DSpriteBank *)*(void **)gCur3DSpriteEngine)->rowsBelow = 0;
        ((DS3DSpriteBank *)*(void **)gCur3DSpriteEngine)->filler_53 = 0;
        ctrl10 = *(u16 **)gCur3DSpriteEngine; *ctrl10 = *ctrl10 | 0x10;
        ctrl20 = *(u16 **)gCur3DSpriteEngine; *ctrl20 = *ctrl20 | 0x20;
        ctrl40 = *(u16 **)gCur3DSpriteEngine; *ctrl40 = *ctrl40 | 0x40;
        ctrl80 = *(u16 **)gCur3DSpriteEngine; *ctrl80 = *ctrl80 | 0x80;
        ctrl100 = *(u16 **)gCur3DSpriteEngine; *ctrl100 = *ctrl100 | 0x100;
        i++;
    } while (i < 2);
    gCur3DSpriteEngine = saved;
    ScheduleBattleEndSpriteRemoval();
    M2C_FIELD(g3DSpriteBankMain, u16 *, 4) = (M2C_FIELD(g3DSpriteBankMain, u16 *, 4) & ~1) | 1;
    ResetTextTiles(0);
    LoadUiGraphics();
    CopyToObjPaletteShadow(gMapSpritePalette, 32, 32);
    CreateMapModeWallpaperSprite(3, 15);
}

/* Places the map sprite object created from `kind` at map cell (x, y) and has the
 * sprite loader draw its tile: flags bit 5 says the coordinates are already in
 * pixels, bits 0..1 choose the orientation, bit 3 selects the runtime control
 * value at +0x40, bit 6 clears control bit 0x80000, and bit 4 picks the sprite
 * bank passed to the loader. */
s32 PlaceMapSprite(s32 sprite,s32 kind,s32 x,s32 y,s32 rawFlags,s32 base,s32 tileIndex){
s32 GetFrameStep(void);u32 flags=*(u16 *)&rawFlags;u16 tile;s32 saved=*(volatile s32 *)&tileIndex;
if(!(flags&32)){x<<=4;y<<=4;}
switch(flags&3){
case 1:x=(x+8)*48;y=(y+16)*48;break;
case 0:x=(x+8)*48;y=(y+8)*48;break;
case 2:x*=48;y*=48;break;
}
M2C_FIELD(sprite,s32 *,0x34)=x;M2C_FIELD(sprite,s32 *,0x38)=y;M2C_FIELD(sprite,s32 *,0x3c)=0x8b1;
M2C_FIELD(sprite,s32 *,0x40)=flags&8?GetFrameStep():0x20000;
if(flags&64)M2C_FIELD(sprite,u32 *,0x44)&=~0x80000;
else M2C_FIELD(sprite,u32 *,0x44)|=0x80000;
tile=(u16)(saved+0xab);
if(flags&16)LoadAnimatedSpriteAssetsFromNarc(sprite,kind,base+0x329a0,tile,0);
else LoadAnimatedSpriteAssetsFromNarc(sprite,kind,base+0x329a0,tile,1);
}

/* Create an animated map sprite of class `name` for `owner` (a layer index or a
 * parent sprite) and place it at map cell (tileX, tileY) with `rawFlags`, the
 * graphic offset into its sheet and its tile index.  Returns the new sprite. */
s32 CreateAnimatedMapSprite(M2C_UNK name, M2C_UNK tileX, M2C_UNK tileY, s32 rawFlags, s32 graphicOffset, u16 tileIndex, s32 owner) {
    s32 CreateAnimatedSpriteObject(s32);
    M2C_UNK PlaceMapSprite(s32, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32, s32);
    s32 sprite;

    sprite = CreateAnimatedSpriteObject(owner);
    PlaceMapSprite(sprite, name, tileX, tileY, rawFlags, graphicOffset, (s32) tileIndex);
    return sprite;
}

/* Create a battle-effect map sprite of class `name` attached to `owner` and place
 * it at map cell (tileX, tileY) with `rawFlags`, the graphic offset into its
 * sheet and its tile index.  Returns the new sprite. */
s32 CreateEffectMapSprite(M2C_UNK name, M2C_UNK tileX, M2C_UNK tileY, s32 rawFlags, s32 graphicOffset, u16 tileIndex, s32 owner) {
    s32 CreateEffectSpriteObject(s32);
    s32 sprite;

    sprite = CreateEffectSpriteObject(owner);
    PlaceMapSprite(sprite, name, tileX, tileY, rawFlags, graphicOffset, (s32) tileIndex);
    return sprite;
}

/* Empty the battle-effect sprite texture pool: the next sheet LoadEffectSpriteSheet
 * loads goes back to the start of the pool (offset 0). */
void ResetEffectSpritePool(void) {
    extern s32 gEffectSpritePoolOffset;

    gEffectSpritePoolOffset = 0;
}

/* Return the next free byte of the battle-effect sprite texture pool. */
s32 GetEffectSpritePoolOffset(void) {
    extern s32 gEffectSpritePoolOffset;

    return gEffectSpritePoolOffset;
}

/* Load an effect sprite sheet's graphics at the next free byte of the effect
 * texture pool and its palette into the effect palette slot `paletteSlot`;
 * returns the texture offset the sheet was loaded at and advances the pool
 * past the sheet's graphics. */
s32 LoadEffectSpriteSheet(s32 assetName, s32 paletteSlot) {
    s32 LoadSpriteGraphics(s32, s32, u16);
    extern s32 gEffectSpritePoolOffset;
    s32 offset = gEffectSpritePoolOffset;

    gEffectSpritePoolOffset += LoadSpriteGraphics(assetName, offset + EFFECT_SPRITE_TEXTURE_BASE, (u16)(paletteSlot + EFFECT_SPRITE_PALETTE_BASE));
    return offset;
}

/* Tail-call thunk: open the effect NARC archive named by `assetName`
 * (forwards to OpenEffectNarcArchive). */
void OpenEffectNarcArchiveThunk(s32 assetName) {
    M2C_UNK OpenEffectNarcArchive();
    OpenEffectNarcArchive(assetName);
}

/* Tail-call thunk: close the effect NARC archive once its last user is done
 * (forwards to CloseEffectNarcArchive). */
void CloseEffectNarcArchiveThunk(void) {
    M2C_UNK CloseEffectNarcArchive();
    CloseEffectNarcArchive();
}

