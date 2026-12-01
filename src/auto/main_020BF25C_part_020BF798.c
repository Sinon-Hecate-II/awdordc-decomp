/* Split from main_020BF25C.c; original range 0x020BF798–0x020BFC0C. */
#include "common.h"
#include "battle_map.h"
#include "sound.h"
extern char data_0215e5e4[], gCampaignSaveRecords[];
extern char data_021295c4[], data_021295d0[], data_021295d8[], data_021295dc[], data_021295e4[], data_021295ec[], data_021295f4[], data_021295f8[], data_021295fc[], data_02129604[];
static inline int SaveRangeA(s32 n) { int b=0; if(n>=0xa1) b=(n<0xbb); return b!=0; }
static inline int SaveRangeB(s32 n) { int b=0; if(n>=0xbb) b=(n<0xe1); return b!=0; }
static inline int SaveRangeAU(u32 n) { int b=0; if(n>=0xa1) b=(n<0xbb); return b!=0; }
static inline int SaveRangeBU(u32 n) { int b=0; if(n>=0xbb) b=(n<0xe1); return b!=0; }
typedef struct { u32 state:3; u32 unused:26; u32 rank:3; } SaveRankEntry;
typedef struct { u8 header[8]; SaveRankEntry entries[64]; u8 tail[16]; } SaveRankRecord;
typedef struct { u16 a, b; } SavePair;
typedef struct { u16 id:8; u16 index:4; u16 mode:4; } SaveInitEntry;
typedef struct {
    SaveInitEntry entries[4];
    u32 a:1; u32 b:11; u32 c:1; u32 d:3; u32 e:1;
    u32 f:4; u32 g:7; u32 h:4;
    u32 j:17; u32 k:14; u32 l:1;
} SaveInit;
typedef struct { u8 enabled:1; u8 mode:3; u8 unused:4; } SaveFlags;
typedef struct { u16 low:7; u16 mode:3; u16 high:6; } SaveMode;
extern M2C_UNK gGameSettings, gSaveRecordBuffer, gMovementCostTable;

#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void *BuildSaveSlotText(s32 arg0,s32 arg1);
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Snapshot the live game settings into the shared snapshot buffer and queue
 * that snapshot as the shared settings save record. */
void SaveGameSettings(void) {
    void SnapshotGameSettings(void *);
    void WriteSaveRecord(s32, void *, s32);
    extern M2C_UNK gSaveRecordBuffer;
    s32 size = SAVE_SETTINGS_RECORD_SIZE;
    SnapshotGameSettings(&gSaveRecordBuffer);
    WriteSaveRecord(SAVE_TYPE_SETTINGS, &gSaveRecordBuffer, size);
}
#pragma opt_propagation reset
/* Load the saved game-settings snapshot, restore its values, and initialise defaults if its magic is invalid. */
M2C_UNK LoadGameSettings(void) {
    void ApplyMusicVolumeSetting(void);
    void ApplySoundEffectVolumeSetting(void);
    s32 LoadNewestSaveRecord(s32, void *);
    void func_020beabc(void *);
    void InitDefaultGameSettings(void);

    if (!LoadNewestSaveRecord(4, &gSaveRecordBuffer)) {
        return;
    }
    func_020beabc(&gSaveRecordBuffer);
    if (M2C_FIELD(&gGameSettings, u32 *, 0x128) != GAME_SETTINGS_MAGIC) {
        InitDefaultGameSettings();
    }
    ApplyMusicVolumeSetting();
    ApplySoundEffectVolumeSetting();
}

/* Unlock every CO whose unlock map (ARMY_DATA_UNLOCK_MAP) is `mapId`, awarding
 * the COs a completed map unlocks. */
void UnlockCosForMap(s32 mapId) {
void SetCoUnlocked(s32,s32);
s32 i;u8 *army=(u8 *)&gMovementCostTable;
i=0;do{if(mapId==M2C_FIELD(army,u16 *,ARMY_DATA_UNLOCK_MAP))SetCoUnlocked(i,1);i++;army+=ARMY_DATA_SIZE;}while(i<CO_COUNT);
}

/* No-op: intentionally empty hook called by the battle-cursor update routines. */
void BattleCursorNoOp(void) {

}

/* Advance the battle turn counter, which saturates at MAP_TURN_MAX (999). */
void AdvanceMapTurn(void) {
    extern void **gCurrentMap;
    u16 turn;
    void *map;

    map = *gCurrentMap;
    turn = M2C_FIELD(map, u16 *, MAP_TURN);
    if ((s32) turn < MAP_TURN_MAX) {
        M2C_FIELD(map, u16 *, MAP_TURN) = (u16) (turn + 1);
    }
}

/* Whether the CO with id `coId` is unlocked in the CO roster. */
u32 IsCoUnlocked(s32 coId) {
extern M2C_UNK gCoUnlocked;
return ((SaveFlags *)&gCoUnlocked)[coId].enabled;
}

/* Set (flag 1) or clear (flag 0) the unlock bit of CO `coId` in the CO roster,
 * leaving the saved-mode bits beside it alone. */
void SetCoUnlocked(s32 coId, s32 flag) {
    extern M2C_UNK gCoUnlocked;
    u32 old = M2C_FIELD(&gCoUnlocked, u8 *, coId);

    flag &= 1;
    M2C_FIELD(&gCoUnlocked, u8 *, coId) = (old & ~1) | flag;
}

/* Return the mode a CO was left in: the 3-bit field beside the CO's unlock bit,
 * 0 for the empty roster entry 0 and for every entry past the roster. */
u32 GetCoSavedMode(s32 coId) {
    extern M2C_UNK gCoUnlocked;

    if (coId == 0 || coId >= CO_COUNT) return 0;
    return ((SaveFlags *)&gCoUnlocked)[coId].mode;
}

/* Store the mode a CO was left in: the 3-bit field beside the CO's unlock bit,
 * skipping the empty roster entry 0 and every entry past the roster. */
void SetCoSavedMode(s32 coId, s32 mode) {
    extern M2C_UNK gCoUnlocked;

    if (coId == 0) return;
    if (coId >= CO_COUNT) return;
    ((SaveFlags *)&gCoUnlocked)[coId].mode = (u8)mode;
}

/* Apply the saved map-view zoom option to `view`: the options word's 3-bit zoom
 * field selects zoom 0 (the zoomed-in value) when it is clear, and otherwise the
 * zoomed-out level GAME_OPTION_ZOOM_OUT. */
void ApplyViewZoomOption(void *view) {
    M2C_UNK SetViewZoomField(void *, s16);
    extern M2C_UNK data_0215d990;
    u32 zoomOption;

    zoomOption = (u32) (M2C_FIELD(&data_0215d990, u16 *, GAME_OPTIONS_WORD) << 0x16) >> 0x1D;
    switch (zoomOption) {                              /* irregular */
    case 0:
        SetViewZoomField(view, 0);
        return;
    case 1:
        SetViewZoomField(view, GAME_OPTION_ZOOM_OUT);
        return;
    default:
        SetViewZoomField(view, GAME_OPTION_ZOOM_OUT);
        return;
    }
}

#pragma opt_common_subs off
/* Saves the map view's zoom into the game-options word: 0 while the view is
 * zoomed in, GAME_OPTION_ZOOM_OUT while it is zoomed out.  The view whose zoom is
 * read arrives as the (otherwise unused) argument of the GetViewZoom call. */
void SaveViewZoomOption(void) {
s32 GetViewZoom(void);extern M2C_UNK data_0215d990;
switch(GetViewZoom()){
case 0:M2C_FIELD(&data_0215d990,u16 *,GAME_OPTIONS_WORD)=(M2C_FIELD(&data_0215d990,u16 *,GAME_OPTIONS_WORD)&~GAME_OPTION_ZOOM_MASK);return;
case 0x80:M2C_FIELD(&data_0215d990,u16 *,GAME_OPTIONS_WORD)=(M2C_FIELD(&data_0215d990,u16 *,GAME_OPTIONS_WORD)&~GAME_OPTION_ZOOM_MASK)|GAME_OPTION_ZOOM_OUT;return;
default:M2C_FIELD(&data_0215d990,u16 *,GAME_OPTIONS_WORD)=(M2C_FIELD(&data_0215d990,u16 *,GAME_OPTIONS_WORD)&~GAME_OPTION_ZOOM_MASK)|GAME_OPTION_ZOOM_OUT;return;
}
}
#pragma opt_common_subs reset
/* The player's music volume setting (0..100, GAME_SETTINGS_MUSIC_VOLUME). */
u8 GetMusicVolumeSetting(void) {
    extern M2C_UNK gGameSettings;
    return M2C_FIELD(&gGameSettings, u8 *, GAME_SETTINGS_MUSIC_VOLUME);
}

/* Store the player's music volume `volume` in the game settings and apply it. */
void SetMusicVolumeSetting(s32 volume) {
extern M2C_UNK gGameSettings;void ApplyMusicVolumeSetting(void);
M2C_FIELD(&gGameSettings,u8 *,GAME_SETTINGS_MUSIC_VOLUME)=volume;
ApplyMusicVolumeSetting();
}

/* Apply the player's music volume setting to the music channel. */
void ApplyMusicVolumeSetting(void) {
    M2C_UNK SetMusicVolumeLevel(M2C_UNK, s32);
    SetMusicVolumeLevel(SOUND_VOLUME_LEVEL_PLAYER, GetMusicVolumeSetting());
}

/* The player's sound-effect volume setting (0..100) from the shared game settings. */
s32 GetSoundEffectVolumeSetting(void) {
    return M2C_FIELD(&gGameSettings, u8 *, GAME_SETTINGS_SFX_VOLUME);
}

/* Store the player's sound-effect volume `volume` in the game settings and apply it. */
void SetSoundEffectVolumeSetting(s32 volume) {
    void ApplySoundEffectVolumeSetting(void);

    M2C_FIELD(&gGameSettings, u8 *, GAME_SETTINGS_SFX_VOLUME) = volume;
    ApplySoundEffectVolumeSetting();
}

/* Push the saved sound-effect volume setting to the sound driver. */
void ApplySoundEffectVolumeSetting(void) {
    void SetSoundEffectVolumeLevel(M2C_UNK, s32);
    s32 GetSoundEffectVolumeSetting(void);

    SetSoundEffectVolumeLevel(1, GetSoundEffectVolumeSetting());
}

/* The battle save record of save type `saveType` (SAVE_RECORD_TYPE_CAMPAIGN + slot
 * or SAVE_RECORD_TYPE_VERSUS): one BATTLE_RECORD_SIZE-byte entry of
 * gBattleSaveRecords. */
void *GetBattleRecord(s32 saveType) {
extern M2C_UNK gBattleSaveRecords;
return (u8 *)&gBattleSaveRecords+((saveType-SAVE_RECORD_TYPE_CAMPAIGN)<<3);
}

/* The global map-settings record: the four player slots, the packed rules and the
 * packed value limits the setup screens read before a battle. */
M2C_UNK *GetMapSettings(void) {
    extern MapSettings gMapSettings;
    return (M2C_UNK *)&gMapSettings;
}

/* Resets a map-settings record (gMapSettings when none is given) to its defaults:
 * no map, no fog or weather, value limits of 1000, and the four player slots set
 * to the default CO with the player's army; player 1 gets team 1, the rest team 2. */
void MapSettings_SetDefaults(u16 *arg0) {
extern M2C_UNK gDefaultPlayerCoIds;
SaveInit *p=(SaveInit *)arg0;
s32 i;
if(!p) p=(SaveInit *)GetMapSettings();
p->a=0; p->b=0; p->c=0; p->d=0; p->e=0; p->f=0; p->g=0;
p->j=0; p->k=1000; p->h=2; p->l=1;
for(i=0;i<4;i++){
p->entries[i].id=((u8 *)&gDefaultPlayerCoIds)[i+1];
p->entries[i].index=(u16)(i+1);
if(i==0) p->entries[i].mode=1;
else p->entries[i].mode=2;
}
}

/* Copy a map-settings record (gMapSettings when none is given) into the map
 * settings at the start of gGameSettings: the four player slots, the packed rules
 * and the packed value limits. */
void MapSettings_CopyToGameSettings(void *settings) {
    if (!settings) settings = GetMapSettings();
    M2C_FIELD(&gGameSettings, SavePair *, 0) = M2C_FIELD(settings, SavePair *, 0);
    M2C_FIELD(&gGameSettings, SavePair *, 4) = M2C_FIELD(settings, SavePair *, 4);
    M2C_FIELD(&gGameSettings, u32 *, 8) = M2C_FIELD(settings, u32 *, 8);
    M2C_FIELD(&gGameSettings, u32 *, 12) = M2C_FIELD(settings, u32 *, 12);
}

/* Copy the current game settings' 16-byte player setup block (the four player
 * entries and the two option words) into the map settings record, or into
 * gMapSettings when no record is given. */
void MapSettings_CopyFromGameSettings(void *settings) {
    if (!settings) settings = GetMapSettings();
    M2C_FIELD(settings, SavePair *, 0) = M2C_FIELD(&gGameSettings, SavePair *, 0);
    M2C_FIELD(settings, SavePair *, 4) = M2C_FIELD(&gGameSettings, SavePair *, 4);
    M2C_FIELD(settings, u32 *, 8) = M2C_FIELD(&gGameSettings, u32 *, 8);
    M2C_FIELD(settings, u32 *, 12) = M2C_FIELD(&gGameSettings, u32 *, 12);
}

/* Pick a random map id among the maps a random battle may use: count them,
 * choose one of them by its index, then walk the ids again and return the chosen
 * one.  Returns 0 when no map can be picked. */
s32 RandomSelectableMapId(void);

/* Roll fog for a randomly generated map: true about 20% of the time (rolls above
 * 80). */
s32 RandomFog(void);

/* Roll the tileset a randomly generated map starts on: tileset 1 20% of the
 * time, tileset 2 or 3 20% each, otherwise tileset 0. */
s32 RandomTileset(void);

/* Pick the starting weather for a randomly generated map from its tileset:
 * tileset 1 brings rain, 2 sandstorms and 3 snow 30% of the time, tileset 0
 * brings snow 20% of the time, everything else stays clear. */
s32 WeatherForTileset(u32 tileset);

/* Fill a map-settings record for a randomly generated map: a random selectable
 * map id, random fog, tileset and weather, and the chosen map record's battle
 * setting and value limits, packed into the rules and values words. */
void MapSettings_Randomize(void *arg0);

/* Capture the current battle map and gMapConfig back into a packed settings
   record: the rules word (map id, fog, weather, tileset, setting and flags) and
   the value-limit word.  The inverse of MapSettings_Apply. */
void MapSettings_Capture(void *p);

/* Apply a packed settings record (map id, fog, weather, tileset and the value
 * limits) to the current battle map and to gMapConfig. */
void MapSettings_Apply(void *arg0);

/* Create a child sprite owned by `owner` for one of the save/load screen's actions;
 * its class (whose callbacks reference SaveGameSettings and IsSaveInProgress)
 * carries the action out. */
void func_020c01bc(M2C_UNK owner);

/* Create a child sprite owned by `owner` for one of the save/load screen's actions;
 * its class's callbacks reference LoadGameSettings and IsSaveInProgress, the load
 * counterpart of func_020c01bc's save class. */
void func_020c01d4(M2C_UNK owner);

/* Create a child sprite owned by `owner` from one of the save/load feature's data
 * classes; ov003's map-select transition starts it (with the screen object as
 * `owner`) when a new list entry is chosen. */
void func_020c01ec(M2C_UNK owner);

/* Open the save/load screen from the main menu: halt with the load-failure
 * message when the save archive is unusable, load the saved game settings, count
 * the opening of the screen, then create the screen's sprite. */
void OpenSaveLoadScreen(void);

/* Spawn the save/load screen "open" sprite, owned by layer `owner`. */
void CreateSaveLoadScreenOpenSprite(M2C_UNK owner);

