/* Split from main_020B4264.c; original range 0x020B4264–0x020B4A44. */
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
s32 func_020b4264(u8 *arg0) {
    void LoadMapTileset(void);
    s32 GetMapPlayerCount(s32);
    s32 GetMapName(s32);
    void StringCopy(u8 *, s32);
    void LoadMapTileData(s32);
    void BuildMapRowOffsets(void);
    void FreeMapTileData(void);
    void ApplyTerrainBlast(s32, s32);
    void SetPlayerTeam(s32, s32);
    void SetPlayerIdForSlot(s32, s32);
    void SetPlayerArmyId(s32, s32);
    void SetPlayerOwnerGroup(s32, s32);
    void SetMapOrderRecord(u8 *, s32);
    void DecodeTerrainHitPoints(u8 *);
    extern void *gCurrentMap;
    extern M2C_UNK gOptionBits;
    extern M2C_UNK gMapConfig;
    extern M2C_UNK gMapData;
    u8 *src;
    u8 *dst;
    u8 *unit;
    u8 *ps;
    u8 *pd;
    u16 v;
    u32 n;
    s32 i;
    u8 *rec;
    s32 j;
    s32 x;
    s32 y;
    u8 *map;
    u32 namePairs;

    M2C_FIELD(MAPBASE, u16 *, 0x52B0) = 0xC;
    M2C_FIELD(MAPBASE, u16 *, 0x52A2) = M2C_FIELD(arg0, u16 *, 0x16);
    M2C_FIELD(MAPBASE, u16 *, 0x52A4) = M2C_FIELD(arg0, u16 *, 0x14);
    M2C_FIELD(&gOptionBits, u16 *, 6) = (u16)((M2C_FIELD(&gOptionBits, u16 *, 6) & ~0x380) | ((u32)(M2C_FIELD(arg0, u8 *, 0x125B) & 7) << 7));
    map = MAPBASE;
    M2C_FIELD(map, u16 *, 0x52C2) = M2C_FIELD(arg0, s16 *, 0x18);
    M2C_FIELD(map + 0xC2, u16 *, 0x5202) = M2C_FIELD(arg0, s16 *, 0x1A);
    M2C_FIELD(MAPBASE, u16 *, 0x52A6) = M2C_FIELD(MAPBASE, u16 *, 0x52A4) << 5;
    M2C_FIELD(MAPBASE, u16 *, 0x52A8) = (M2C_FIELD(MAPBASE, u16 *, 0x52A4) - 1) << 6;
    M2C_FIELD(MAPBASE, u16 *, 0x52B6) = M2C_FIELD(MAPBASE, u16 *, 0x52A4);
    src = arg0 + 0x2C;
    dst = MAPBASE + 0x5120;
    pd = dst;
    namePairs = 0x10;
    do {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        pd[0] = a;
        pd[1] = b;
        pd += 2;
        namePairs -= 1;
    } while (namePairs != 0);
    M2C_FIELD(pd, u8 *, 0) = M2C_FIELD(src, u8 *, 0);
    M2C_FIELD(dst, u8 *, 0x21) = M2C_FIELD(arg0, u8 *, 0x4D);
    M2C_FIELD(dst, u16 *, 0x22) = M2C_FIELD(arg0, u16 *, 0x4E);
    M2C_FIELD(dst, u16 *, 0x24) = M2C_FIELD(arg0, u16 *, 0x50);
    M2C_FIELD(dst, u16 *, 0x26) = M2C_FIELD(arg0, u16 *, 0x52);
    M2C_FIELD(dst, u16 *, 0x28) = M2C_FIELD(arg0, s16 *, 0x54);
    M2C_FIELD(dst, u16 *, 0x2A) = M2C_FIELD(arg0, s16 *, 0x56);
    M2C_FIELD(dst, u16 *, 0x2C) = M2C_FIELD(arg0, s16 *, 0x58);
    M2C_FIELD(dst, u16 *, 0x2E) = M2C_FIELD(arg0, s16 *, 0x5A);
    M2C_FIELD(dst, u16 *, 0x30) = M2C_FIELD(arg0, u16 *, 0x5C);
    M2C_FIELD(dst, u16 *, 0x32) = M2C_FIELD(arg0, u16 *, 0x5E);
    M2C_FIELD(dst, u8 *, 0x34) = M2C_FIELD(arg0, u8 *, 0x60);
    M2C_FIELD(dst, u8 *, 0x35) = M2C_FIELD(arg0, u8 *, 0x61);
    M2C_FIELD(dst, u8 *, 0x36) = M2C_FIELD(arg0, u8 *, 0x62);
    M2C_FIELD(dst, u8 *, 0x37) = M2C_FIELD(arg0, u8 *, 0x63);
    M2C_FIELD(dst, u8 *, 0x38) = M2C_FIELD(arg0, u8 *, 0x64);
    M2C_FIELD(dst, u8 *, 0x39) = M2C_FIELD(arg0, u8 *, 0x65);
    M2C_FIELD(dst, u8 *, 0x3A) = M2C_FIELD(arg0, u8 *, 0x66);
    M2C_FIELD(dst, u8 *, 0x3B) = M2C_FIELD(arg0, u8 *, 0x67);
    M2C_FIELD(dst, u8 *, 0x3C) = M2C_FIELD(arg0, u8 *, 0x68);
    M2C_FIELD(dst, u8 *, 0x3D) = M2C_FIELD(arg0, u8 *, 0x69);
    M2C_FIELD(dst, u8 *, 0x3E) = M2C_FIELD(arg0, u8 *, 0x6A);
    M2C_FIELD(dst, u8 *, 0x3F) = M2C_FIELD(arg0, u8 *, 0x6B);
    src = arg0 + 0x6C;
    pd = dst + 0x40;
    n = 0xA1;
    do {
        u8 a = src[0];
        u8 b = src[1];
        src += 2;
        pd[0] = a;
        pd[1] = b;
        pd += 2;
        n -= 1;
    } while (n != 0);
    M2C_FIELD(&gMapConfig, u16 *, 0) = M2C_FIELD(arg0, u16 *, 0x1C);
    M2C_FIELD(&gMapConfig, u8 *, 2) = M2C_FIELD(arg0, u8 *, 0x1E);
    M2C_FIELD(&gMapConfig, u8 *, 3) = M2C_FIELD(arg0, u8 *, 0x1F);
    M2C_FIELD(&gMapConfig, u16 *, 4) = M2C_FIELD(arg0, u16 *, 0x20);
    M2C_FIELD(&gMapConfig, u16 *, 6) = M2C_FIELD(arg0, u16 *, 0x22);
    M2C_FIELD(&gMapConfig, u32 *, 8) = M2C_FIELD(arg0, u32 *, 0x24);
    M2C_FIELD(&gMapConfig, u32 *, 0xC) = M2C_FIELD(arg0, u32 *, 0x28);
    LoadMapTileset();
    dst = MAPBASE;
    M2C_FIELD(dst, u8 *, 0x5141) = GetMapPlayerCount(M2C_FIELD(dst, u16 *, 0x5142));
    dst = MAPBASE;
    StringCopy(dst + 0x5120, GetMapName(M2C_FIELD(dst, u16 *, 0x5142)));
    LoadMapTileData(M2C_FIELD(MAPBASE, u16 *, 0x5142));
    BuildMapRowOffsets();
    map = MAPBASE;
    for (y = 0; y < M2C_FIELD(map, u16 *, 0x5146); y++) {
        for (x = 0; x < M2C_FIELD(map, u16 *, 0x5144); x++) {
            s32 index = x + M2C_FIELD(map + y * 2, u16 *, 0x3758);
            M2C_FIELD(map + index * 2, u16 *, 0xA10) =
                M2C_FIELD((u8 *)M2C_FIELD(&gMapData, u16 **, 0) + index * 2, u16 *, 2);
            map = MAPBASE;
        }
    }
    FreeMapTileData();
    {
    s32 x;
    u8 *map = MAPBASE;
    for (y = 0; y < M2C_FIELD(map, u16 *, 0x5146); y++) {
        for (x = 0; x < M2C_FIELD(map, u16 *, 0x5144); x++) {
            s32 row = M2C_FIELD(map + y * 2, u16 *, 0x3758);
            u16 tile = M2C_FIELD(map + (x + row) * 2, u16 *, 0xA10);
            M2C_FIELD(row + (map + x), u8 *, 0x1420) = M2C_FIELD(map + tile, u8 *, 0x6A60);
            map = MAPBASE;
        }
    }
    }
    rec = arg0 + 0xF08;
    for (i = 0; i < 0x63; i++) {
        v = M2C_FIELD(rec, u16 *, 2);
        x = M2C_FIELD(rec, u8 *, 0);
        y = M2C_FIELD(rec, u8 *, 1);
        if (v != 0xFFFF) {
            u8 *recordMap = MAPBASE;
            s32 index = x + M2C_FIELD(recordMap + y * 2, u16 *, 0x3758);
            u16 *tile = (u16 *)(recordMap + index * 2 + 0xA10);
            if ((M2C_FIELD(recordMap + *tile, u8 *, 0x6A60) & 0x1F) == 0x1C) {
                ApplyTerrainBlast(x, y);
            } else {
                *tile = v;
                recordMap = MAPBASE;
                M2C_FIELD(M2C_FIELD(recordMap + y * 2, u16 *, 0x3758) + (recordMap + x), u8 *, 0x1420) =
                    M2C_FIELD(recordMap + v, u8 *, 0x6A60);
            }
        }
        rec += 4;
    }
    src = arg0;
    for (j = 0; j < 4; j++) {
        dst = MAPBASE + 0x67A4 + (j + 1) * 0x8C;
        M2C_FIELD(dst, u32 *, 0) = M2C_FIELD(src, u32 *, 0x1B0);
        M2C_FIELD(dst, u32 *, 4) = M2C_FIELD(src, u32 *, 0x1B4);
        M2C_FIELD(dst, u32 *, 8) = M2C_FIELD(src, u32 *, 0x1B8);
        M2C_FIELD(dst, u32 *, 0xC) = M2C_FIELD(src, u32 *, 0x1BC);
        M2C_FIELD(dst, u8 *, 0x10) = M2C_FIELD(src, u8 *, 0x1C0);
        M2C_FIELD(dst, u8 *, 0x11) = M2C_FIELD(src, u8 *, 0x1C1);
        M2C_FIELD(dst, u8 *, 0x12) = M2C_FIELD(src, u8 *, 0x1C2);
        M2C_FIELD(dst, u8 *, 0x13) = M2C_FIELD(src, u8 *, 0x1C3);
        M2C_FIELD(dst, u8 *, 0x14) = M2C_FIELD(src, u8 *, 0x1C4);
        M2C_FIELD(dst, u8 *, 0x15) = M2C_FIELD(src, u8 *, 0x1C5);
        M2C_FIELD(dst, u8 *, 0x16) = M2C_FIELD(src, u8 *, 0x1C6);
        M2C_FIELD(dst, u8 *, 0x17) = M2C_FIELD(src, u8 *, 0x1C7);
        M2C_FIELD(dst, u8 *, 0x18) = M2C_FIELD(src, u8 *, 0x1C8);
        M2C_FIELD(dst, u8 *, 0x19) = M2C_FIELD(src, u8 *, 0x1C9);
        M2C_FIELD(dst, u16 *, 0x1A) = M2C_FIELD(src, u16 *, 0x1CA);
        M2C_FIELD(dst, u8 *, 0x1C) = M2C_FIELD(src, u8 *, 0x1CC);
        M2C_FIELD(dst, u8 *, 0x1D) = M2C_FIELD(src, u8 *, 0x1CD);
        M2C_FIELD(dst, u8 *, 0x1E) = M2C_FIELD(src, u8 *, 0x1CE);
        M2C_FIELD(dst, u8 *, 0x1F) = M2C_FIELD(src, u8 *, 0x1CF);
        M2C_FIELD(dst, u16 *, 0x20) = M2C_FIELD(src, u16 *, 0x1D0);
        M2C_FIELD(dst, u16 *, 0x22) = M2C_FIELD(src, u16 *, 0x1D2);
        M2C_FIELD(dst, s8 *, 0x24) = M2C_FIELD(src, s8 *, 0x1D4);
        M2C_FIELD(dst, u8 *, 0x25) = M2C_FIELD(src, u8 *, 0x1D5);
        M2C_FIELD(dst, u8 *, 0x26) = M2C_FIELD(src, u8 *, 0x1D6);
        M2C_FIELD(dst, u8 *, 0x27) = M2C_FIELD(src, u8 *, 0x1D7);
        M2C_FIELD(dst, u8 *, 0x28) = M2C_FIELD(src, u8 *, 0x1D8);
        M2C_FIELD(dst, u8 *, 0x29) = M2C_FIELD(src, u8 *, 0x1D9);
        M2C_FIELD(dst, u8 *, 0x2A) = M2C_FIELD(src, u8 *, 0x1DA);
        M2C_FIELD(dst, u8 *, 0x2B) = M2C_FIELD(src, u8 *, 0x1DB);
        M2C_FIELD(dst, u8 *, 0x2C) = M2C_FIELD(src, u8 *, 0x1DC);
        M2C_FIELD(dst, u8 *, 0x2D) = M2C_FIELD(src, u8 *, 0x1DD);
        M2C_FIELD(dst, u8 *, 0x2E) = M2C_FIELD(src, u8 *, 0x1DE);
        M2C_FIELD(dst, u8 *, 0x2F) = M2C_FIELD(src, u8 *, 0x1DF);
        M2C_FIELD(dst, u8 *, 0x30) = M2C_FIELD(src, u8 *, 0x1E0);
        M2C_FIELD(dst, u8 *, 0x31) = M2C_FIELD(src, u8 *, 0x1E1);
        M2C_FIELD(dst, u8 *, 0x32) = M2C_FIELD(src, u8 *, 0x1E2);
        ps = dst + 0x33;
        pd = src + 0x1E3;
        n = 0xD;
        do {
            u8 a = pd[0];
            u8 b = pd[1];
            pd += 2;
            ps[0] = a;
            ps[1] = b;
            ps += 2;
            n -= 1;
        } while (n != 0);
        M2C_FIELD(ps, u8 *, 0) = M2C_FIELD(pd, u8 *, 0);
        ps = dst + 0x4E;
        pd = src + 0x1FE;
        n = 0xD;
        do {
            u8 a = pd[0];
            u8 b = pd[1];
            pd += 2;
            ps[0] = a;
            ps[1] = b;
            ps += 2;
            n -= 1;
        } while (n != 0);
        M2C_FIELD(ps, u8 *, 0) = M2C_FIELD(pd, u8 *, 0);
        {
            u32 first = M2C_FIELD(src, u32 *, 0x21C);
            u32 second = M2C_FIELD(src, u32 *, 0x220);
            M2C_FIELD(dst, u32 *, 0x6C) = first;
            M2C_FIELD(dst, u32 *, 0x70) = second;
        }
        M2C_FIELD(dst, MapQuad *, 0x74) = M2C_FIELD(src, MapQuad *, 0x224);
        M2C_FIELD(dst, u32 *, 0x84) = M2C_FIELD(src, u32 *, 0x234);
        M2C_FIELD(dst, u32 *, 0x88) = M2C_FIELD(src, u32 *, 0x238);
        src += 0x8C;
    }
    M2C_FIELD(MAPBASE, u8 *, 0x67C1) = 0;
    i = 0;
    unit = arg0;
    for (; i < 4; i++) {
        SetPlayerTeam(i + 1, M2C_FIELD(unit, u8 *, 0x1CE));
        SetPlayerIdForSlot(i + 1, M2C_FIELD(unit, u8 *, 0x1CD));
        SetPlayerArmyId(i + 1, M2C_FIELD(unit, u8 *, 0x1D6));
        SetPlayerOwnerGroup(i + 1, M2C_FIELD(unit, u8 *, 0x1E2));
        unit += 0x8C;
    }
    {
    s32 srcIndex = 0;
    s32 dstIndex = 0;
    for (y = 0; y < 4; y++, srcIndex += 0x33, dstIndex += 0x40) {
        ps = arg0 + srcIndex * 0xE;
        for (i = 0; i < 0x33; i++) {
            dst = MAPBASE + 0x59A4 + (i + dstIndex) * 0xE;
            M2C_FIELD(dst, u8 *, 0) = M2C_FIELD(ps, u8 *, 0x3E0);
            M2C_FIELD(dst, u8 *, 1) = M2C_FIELD(ps, u8 *, 0x3E1);
            M2C_FIELD(dst, u8 *, 2) = M2C_FIELD(ps, u8 *, 0x3E2);
            M2C_FIELD(dst, u16 *, 4) = M2C_FIELD(ps, u16 *, 0x3E4);
            M2C_FIELD(dst, u16 *, 6) = M2C_FIELD(ps, u16 *, 0x3E6);
            M2C_FIELD(dst, u16 *, 8) = M2C_FIELD(ps, u16 *, 0x3E8);
            M2C_FIELD(dst, u8 *, 0xA) = M2C_FIELD(ps, u8 *, 0x3EA);
            M2C_FIELD(dst, u8 *, 0xB) = M2C_FIELD(ps, u8 *, 0x3EB);
            {
                u8 a = M2C_FIELD(ps, u8 *, 0x3EC);
                u8 b = M2C_FIELD(ps, u8 *, 0x3ED);
                ps += 0xE;
                M2C_FIELD(dst, u8 *, 0xC) = a;
                M2C_FIELD(dst, u8 *, 0xD) = b;
            }
        }
    }
    }
    dst = arg0 + 0x1094;
    for (j = 0; j < 0x20; j++) {
        SetMapOrderRecord(dst, j);
        dst += 8;
    }
    DecodeTerrainHitPoints(arg0 + 0x1194);
}
#pragma opt_strength_reduction reset
/* Save the battle prefix into `record`: the random seed, the 32 low event flags
 * (gEventFlagsLow) and the saved battle-view state, then let func_020b3c48 fill
 * in the map and unit data behind them. */
void SaveBattleToRecord(void *record);

/* Restore the battle prefix from a save `record` (the inverse of SaveBattleToRecord):
 * rebuild the map, reseed the random generator, then put back the 32 low event
 * flags and the saved battle-view state. */
void RestoreBattleFromRecord(void *record);

/* Fade the music out to silence over a few frames (the quick mute used while a
 * battle panel is open); FadeMusicToFullVolume undoes it. */
void FadeMusicToSilenceQuickly(void);

/* Fade the music back to full volume (undoes the quick mute). */
void RestoreMusicVolume(void);

/* Save step: stamp the battle record with the current date and day count, and when
 * the screen's save type has a slot select that slot; then write the battle prefix
 * (SaveBattleToRecord) into the save record buffer and store the whole 0x125c-byte
 * battle record under the screen's save type. */
void SaveCurrentBattle(void *state);

/* Show the message for the battle saved under `panel`'s save type: the
 * "no save data" text when no record of that type exists, nothing otherwise. */
void UpdateSavedBattleMessage(void *panel);

/* Create the saved-battle panel for save type `saveType`, owned by `owner`, and
 * record that type in its +0x5C field; nothing is created once the battle ended. */
void CreateSaveBattlePanel(s32 saveType, M2C_UNK owner);

/* Resume a saved battle: load the newest save record of `saveType`, restore the
 * map and the battle state (random seed, saved settings and view) from it,
 * remember the saved-battle slot the record belongs to (types 5..7; type 8 has
 * no slot), then rebuild the map's AI state, player teams and view. */
void ResumeSavedBattle(u8 saveType);

/* Update the continue-battle message for the current save type: show 0xC000032D
 * when there is no saved battle to resume, 0xC000032E when there is. */
void UpdateContinueBattleMessage(void);

/* Create the saved-battle panel for the current save type, owned by `owner`,
 * unless there is no saved battle to show. */
void CreateSaveBattlePanelForCurrentSave(M2C_UNK owner);

/* Open the battle menu's save screen (class gSaveBattleScreenClass) on the default
 * sprite layer, after the map menu sprites have been closed. */
void OpenSaveBattleScreen(void);

/* Create the saved-battle view for the current save type, unless there is no
 * saved battle to show. */
void CreateSavedBattleViewForCurrentSave(void);

/* Continue command: open the battle-loading transition screen (class
 * gContinueBattleScreenClass) on the default sprite layer; its animation script
 * holds the map view, fades the music down, shows its message, then rebuilds the
 * scene and creates the saved battle view that resumes the battle. */
void OpenContinueBattleScreen(void);

/* Begin a battle saved under the save type in the screen's +0x5C field: initialise
 * the battle record, remember the slot in the save-slot summary, then store the
 * current progress into that slot and save the game settings. */
void StartBattleAndSaveProgress(void *state);

/* Show the "no save data" message while the shared game-settings record is
 * missing, and clear it once the settings have been saved. */
void UpdateNoSaveDataMessage(void);

/* Create the campaign save panel for save slot `saveSlot` and record that slot
 * in the panel's +0x5C field; confirming it starts the battle record for the
 * slot, stores the current progress there and saves the game settings. */
void CreateCampaignSavePanel(s32 saveSlot);

/* Start a new battle of the save type held in the panel state's +0x5C field:
 * begin its battle record, clear that save slot's record header so no earlier
 * progress can be resumed, then save the game settings. */
void StartNewBattle(void *state);

/* Confirm a used campaign save slot `saveSlot`: create its panel, owned by the
 * slot-list menu, and remember the slot in the panel's +0x5C field (its
 * StartNewBattle action starts a new battle under that save type). */
void CreateCampaignSaveSlotPanel(s32 saveSlot);

/* Spawn the action (owned by `owner`) that wipes every save record, restores the
 * default game settings and reloads the campaign map headers, fading the music
 * down and back up around it. */
void CreateEraseAllSaveDataAction(M2C_UNK owner);

/* Set up the 3D-sprite overlay of both screens for the map: reset each engine's
 * sprite-bank control bits and split rows, then reload the map's palette. */
void Init3DSpriteDisplay(void);

/* Places the map sprite object created from `kind` at map cell (x, y) and has the
 * sprite loader draw its tile: flags bit 5 says the coordinates are already in
 * pixels, bits 0..1 choose the orientation, bit 3 selects the runtime control
 * value at +0x40, bit 6 clears control bit 0x80000, and bit 4 picks the sprite
 * bank passed to the loader. */
s32 PlaceMapSprite(s32 sprite,s32 kind,s32 x,s32 y,s32 rawFlags,s32 base,s32 tileIndex);

/* Create an animated map sprite of class `name` for `owner` (a layer index or a
 * parent sprite) and place it at map cell (tileX, tileY) with `rawFlags`, the
 * graphic offset into its sheet and its tile index.  Returns the new sprite. */
s32 CreateAnimatedMapSprite(M2C_UNK name, M2C_UNK tileX, M2C_UNK tileY, s32 rawFlags, s32 graphicOffset, u16 tileIndex, s32 owner);

/* Create a battle-effect map sprite of class `name` attached to `owner` and place
 * it at map cell (tileX, tileY) with `rawFlags`, the graphic offset into its
 * sheet and its tile index.  Returns the new sprite. */
s32 CreateEffectMapSprite(M2C_UNK name, M2C_UNK tileX, M2C_UNK tileY, s32 rawFlags, s32 graphicOffset, u16 tileIndex, s32 owner);

/* Empty the battle-effect sprite texture pool: the next sheet LoadEffectSpriteSheet
 * loads goes back to the start of the pool (offset 0). */
void ResetEffectSpritePool(void);

/* Return the next free byte of the battle-effect sprite texture pool. */
s32 GetEffectSpritePoolOffset(void);

/* Load an effect sprite sheet's graphics at the next free byte of the effect
 * texture pool and its palette into the effect palette slot `paletteSlot`;
 * returns the texture offset the sheet was loaded at and advances the pool
 * past the sheet's graphics. */
s32 LoadEffectSpriteSheet(s32 assetName, s32 paletteSlot);

/* Tail-call thunk: open the effect NARC archive named by `assetName`
 * (forwards to OpenEffectNarcArchive). */
void OpenEffectNarcArchiveThunk(s32 assetName);

/* Tail-call thunk: close the effect NARC archive once its last user is done
 * (forwards to CloseEffectNarcArchive). */
void CloseEffectNarcArchiveThunk(void);

