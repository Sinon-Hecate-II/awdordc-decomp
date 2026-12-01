/* Split from main_020C8CBC.c; original range 0x020C97C0–0x020C9B9C. */
#include "common.h"
#include "battle_map.h"
static inline u64 Pack_020c91ac(u64 x, u64 y, u64 z, u32 w) {
    return (x<<20) | (y<<36) | (z<<4) | (w&15);
}

/* Find the campaign map whose saved record matches `record`: scan this player's
 * campaign map slots (id MAP_ID_CAMPAIGN_FIRST + index) in order and return the
 * first valid record that matches, or 0 when none does. */
s32 FindCampaignMapId(M2C_UNK record);

/* Clear a campaign map's played, cleared and saved progress flags; when it is the
 * map held by the versus battle record, start a fresh battle record. */
s32 ClearCampaignMapProgress(s32 mapId);

/* Rebuild the live battle map's save record, clear the target campaign map's
 * progress flags and write that record to the map's save slot. */
void StoreCurrentMapAsCampaignMap(s32 mapId);

/* Refresh one campaign map's cached header from its save record: accept only
 * campaign map ids, load the newest record of that map's save type, require a
 * terminated name, then cache the record's 0x54-byte header.  Returns 0 when
 * any step fails. */
s32 LoadCampaignMapHeader(s32 mapId);

/* Rebuild the cached campaign map headers: clear them, then load the header of
 * each of the MAP_ID_CAMPAIGN_PER_PLAYER campaign maps from the first one. */
void LoadCampaignMapHeaders(void);

/* Reset the campaign-map header loader: rewind its slot index and clear every
 * cached campaign map header. */
void ResetCampaignMapHeaderLoader(void *loader);

/* Load the campaign map headers of every map left in the list, starting at the
 * loader's current index (0-based within the campaign's map slots). */
void LoadCampaignMapHeadersFrom(void *loader);

/* Per-frame step of a campaign-map header loader: load the header for the map at
 * the loader's current index (MAP_ID_CAMPAIGN_FIRST + counter), advance the
 * counter, and once all MAP_ID_CAMPAIGN_PER_PLAYER maps are done resume the sprite. */
void StepCampaignMapHeaderLoad(void *loader);

#pragma optimization_level 2
/* Create the campaign map header loader owned by `owner`: its child sprites first
 * clear and then load the cached campaign map headers. */
void CreateCampaignMapHeaderLoader(void *owner);
/* Clear the cached header of every campaign map (all player slots). */
s32 ClearCampaignMapHeaders(void);

/* Decodes a game text string into the font's glyph codes: ordinary characters go
 * through the shared text decoder, while the 0x1F escape supplies a raw glyph code
 * (with 0x8C/0x9C remapped). Returns the number of glyphs written, or -1 when the
 * decoder fails. */
s32 ConvertTextToGlyphs(s16 *dst,u8 *src);

#pragma optimization_level reset
/* Rewind the campaign map load queue to its first entry; when nothing is queued,
 * park its sprite at animation label 0. */
void ResetCampaignMapLoadQueue(void *queue);

/* Per-frame step of the campaign map list loader: expands the next queued map
 * record into the map headers - first clearing the flags and bumping the ten-bit
 * counter of its stamp word - and sets that map's label.  When every queued
 * record is done the loader resumes its waiting owner. */
void LoadNextCampaignMapRecord(void *loader);

/* Create an empty campaign map load queue for `owner`: AppendCampaignMapLoadEntry
 * then appends the map records the queue expands one per frame. */
void CreateCampaignMapLoadQueue(s32 owner);

/* Append a map id and its runtime record to the campaign map load queue; the
 * queue's per-frame step expands them into the campaign map headers. */
void AppendCampaignMapLoadEntry(s16 mapId, s32 record);

/* Erase the campaign map chosen in the map list: clear its progress flags and
 * delete its saved record, rewriting the shared settings record. */
void EraseCampaignMapSave(void *panel);

/* Open the erase-confirmation panel for the campaign map `mapId` chosen in the
 * campaign map list; the panel belongs to `owner` and erases that map's saved
 * progress once the player confirms (EraseCampaignMapSave). */
void OpenCampaignMapEraseDialog(s32 mapId, s32 owner);

#pragma opt_instruction_scheduling off
/* Pack a campaign map record into its shareable 64-bit map code: the low
 * nibble of the record's stamp counter in bits 0..3, the inverted halves of the
 * recording console's WFC player id in bits 4..19 and 36..51 (MapCode_GetPid
 * re-inverts them) and the record checksum in bits 20..35.  Returns 0 when the
 * map has no valid record or the stamp names no console. */
u64 PackMapCode(s32 mapId);
#pragma opt_instruction_scheduling reset
/* The WFC player id of the console that recorded map code `code`: the id is
 * stored inverted in two 16-bit halves, bits 4..19 (high) and 36..51 (low). */
s32 MapCode_GetPid(u64 code);

/* The campaign map record's checksum carried in the shareable map code `code`:
 * bits 20..35 (see PackMapCode). */
u16 MapCode_GetCrc(u64 code);

/* Format the packed code of map `mapIndex` as four base-10000 decimal groups
 * and draw it into the text sprite of `owner` at vertical position `y`. Returns
 * 0 when the map has no valid record. */
s32 DrawMapCode(s32 mapIndex,s32 y,s32 owner);

/* Clears the cursor's held-direction state: each input channel's held direction
 * (+0..+1), the two channels remembered as used (+2/+3), and the two
 * direction-marker slots. */
void ClearHeldDirections(void);

/* Set the direction held on cursor selector `selector` to `direction` (a
 * direction code + 1, 0 = none) and remember this selector as the last one used,
 * so that a release can clear that selector's direction. */
void SetHeldDirection(s32 selector, s32 direction);

/* Direction held on cursor input channel `channel` (0 or 1), as a direction code
 * + 1 (0 = none). Set by SetHeldDirection, cleared by ClearHeldDirections. */
u8 GetHeldDirection(s32 channel);

/* Resolves the direction held on cursor input channel `channel` into the code a
   battle command carries: it steps the cursor cell one cell that way and, when
   the step's cell is not marked in the player's bitmap but holds a unit, reports
   direction 5 instead. */
s32 ResolveHeldDirection(u32 x,s32 y,s32 channel);

/* Combine the MAP_DIR_* bits of the directions currently held on the two cursor
 * input channels, read from the gMapCursorDirs direction table. */
s32 GetHeldMapDirections(void);

/* How many of the two cursor input channels currently hold a direction
 * (0..2); the selector argument is not used. */
s32 CountHeldDirections(s32 unused);

#pragma optimization_level 3
void func_020c9580(s32 a);
#pragma optimization_level reset
/* Release the direction held on the cursor selector used most recently: how many
 * directions are held picks that selector out of the two "last used" bytes, and
 * its held direction is then cleared. */
void ReleaseHeldDirection(void);

/* Face the map action popup sprite at tile (tileX, tileY): use animation frame
 * `baseFrame` when the tile's screen x is in the left half, else the next frame. */
void OrientMapActionPopup(s32 tileX, s32 tileY, s32 baseFrame, void *sprite);

/* Plays the map action sound effect belonging to an action mode at tile (x, y):
 * the repair/refill and level-up popups, unit selection, and the army-specific
 * production sound share this dispatcher. */
void PlayMapActionSound(s32 x, s32 y, s32 mode);

#pragma optimization_level 3
void func_020c9730(void *arg0);
#pragma optimization_level reset
/* Per-frame update of a map action popup (repair/refill/level-up sprite): draw
 * its 3D sprite zoomed by the popup's scale, then count down the popup timer
 * or, while the zoom-in is still running, ease the scale toward 1x and start the
 * timer once it gets there.  A face button or the timer running out deletes the
 * popup. */
void UpdateMapActionPopup(void *arg0) {
    s32 GetFrameStep(void);
    s32 Divide(s32, s32);
    M2C_UNK DrawSprite3D(s32, s32 *, s32, M2C_UNK);
    s32 Sprite_ResumeAnimation(void *);
    extern u16 *gKeyState;
    s32 pos[3];
    s32 step;
    s32 timer;
    s32 next;
    s32 current;
    s32 eased;
    u32 delta;

    step = GetFrameStep();
    current = M2C_FIELD(arg0, s32 *, MAP_ACTION_SCALE);
    step = Divide(step * current, 0x100);
    pos[0] = M2C_FIELD(arg0, s32 *, MAP_ACTION_X) * 0x30;
    pos[1] = M2C_FIELD(arg0, s32 *, MAP_ACTION_Y) * 0x30;
    pos[2] = 0x8B1;
    DrawSprite3D(M2C_FIELD(arg0, s32 *, MAP_ACTION_SPRITE), pos, step, 0);
    timer = M2C_FIELD(arg0, s32 *, MAP_ACTION_TIMER);
    if (timer > 0) {
        next = timer - 1;
        M2C_FIELD(arg0, s32 *, MAP_ACTION_TIMER) = next;
        if ((next != 0) && !(*gKeyState & (KEY_A | KEY_B | KEY_START | KEY_X | KEY_Y))) {
            return;
        }
        Sprite_ResumeAnimation(arg0);
        return;
    }
    current = M2C_FIELD(arg0, s32 *, MAP_ACTION_SCALE);
    delta = (u32)(current - 0x100);
    eased = current - ((s32)((delta + (delta >> 31))) >> 1);
    if ((eased - 0x100) == 4) {
        M2C_FIELD(arg0, s32 *, MAP_ACTION_TIMER) = MAP_ACTION_HOLD;
        eased = 0x100;
    }
    M2C_FIELD(arg0, s32 *, MAP_ACTION_SCALE) = eased;
}

/* Map-action popup finish: release the hold the popup put on the map view and
 * clear the 3D animation sprite it was drawing. */
void FinishMapActionPopup(void *popup) {
    void Sprite_ClearHandle(s32 *);
    M2C_UNK ReleaseMapViewHold();

    ReleaseMapViewHold();
    Sprite_ClearHandle(M2C_FIELD(popup, s32 *, MAP_ACTION_SPRITE));
}

/* Nonzero while a map-action effect is playing (an object of the map-action
 * effect sprite class exists), which holds the map view during the animation. */
u8 IsMapActionEffectActive(void) {
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gMapActionEffectClass;
    u8 active;

    if (FindObjectByClass(&gMapActionEffectClass) != 0) {
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

s32 func_020c98d8(s32 x, s32 y, s32 mode) {
    M2C_UNK FindObjectByClass(M2C_UNK *);
    void SetFileDirectory(M2C_UNK *);
    M2C_UNK GetLocalizedFileName(M2C_UNK *);
    M2C_UNK QueueFileToTextureBank(M2C_UNK, M2C_UNK);
    M2C_UNK QueueFileToObjExtPalette(M2C_UNK *, M2C_UNK, s32);
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, s32);
    s32 StepMapViewToTile(s32, s32);
    M2C_UNK CreateAnimatedMapSprite(M2C_UNK *, s32, s32, s32, s32, s32, s32);
    void PlayMapActionSound(s32, s32, s32);
    extern void **gCurrentMap;
    extern M2C_UNK gMapActionEffectClass;
    extern M2C_UNK data_0212b77c;
    extern M2C_UNK data_0212b788;
    extern M2C_UNK data_0212b794;
    extern M2C_UNK data_0212b79c;
    extern M2C_UNK data_0212b7a4;
    extern M2C_UNK data_0212b7b0;
    extern M2C_UNK data_0212b7bc;
    extern M2C_UNK data_0212b7c8;
    s32 px;
    s32 py;
    u16 height;
    s32 xs;
    s32 ys;
    u8 terrain;
    void *obj;
    s32 pass;
    u16 row;
    s32 idx;
    u8 occ;
    s32 low;

    height = M2C_FIELD(*gCurrentMap, u16 *, 0x52a4);
    xs = x << 4;
    ys = y << 4;
    terrain = M2C_FIELD((s8 *)(*gCurrentMap) + height * 0x8c + 0x6000, u8 *, 0x7c3);
    px = xs + 8;
    py = ys + 8;

    if (terrain & 0x2) {
        pass = 1;
    } else {
        row = M2C_FIELD((s8 *)(*gCurrentMap) + y * 2 + 0x3700, u16 *, 0x58);
        idx = x + row;
        if ((u8)(M2C_FIELD((s8 *)(*gCurrentMap) + ((u32)idx >> 3) + 0x5000, u8 *, 0x201) & (1 << (idx & 7)))) pass = 1;
        else pass = 0;
    }
    if (!pass) return 0;

    if (mode != 0 && mode != 1 && mode != 2) goto second_path;

    if (FindObjectByClass(&gMapActionEffectClass) == 0) {
        SetFileDirectory(&data_0212b77c);
        QueueFileToTextureBank(GetLocalizedFileName(&data_0212b788), 0x329a0);
        QueueFileToObjExtPalette(&data_0212b794, 0x1560, 0x20);
    }
    obj = (void *)CreateSpriteFromClass(&gMapActionEffectClass, 7);
    M2C_FIELD(obj, s32 *, 0x34) = px;
    M2C_FIELD(obj, s32 *, 0x38) = py;
    M2C_FIELD(obj, s32 *, 0x3c) = x;
    M2C_FIELD(obj, s32 *, 0x40) = y;
    M2C_FIELD(obj, s32 *, 0x44) = mode;
    switch(mode) { case 0: M2C_FIELD(obj,s32 *,0x48)=0;break; case 1:M2C_FIELD(obj,s32 *,0x48)=2;break; case 2:M2C_FIELD(obj,s32 *,0x48)=4;break; }
    StepMapViewToTile(x, y);
    return 1;

second_path:
    switch (mode) {
        case 3: CreateAnimatedMapSprite(&data_0212b79c, x, y, 8, 0, 0, 7); break;
        case 4: CreateAnimatedMapSprite(&data_0212b7a4, x, y, 8, 0, 0, 7); break;
        case 5: CreateAnimatedMapSprite(&data_0212b7b0, x, y, 8, 0, 0, 7); break;
        case 6: CreateAnimatedMapSprite(&data_0212b7bc, x, y, 8, 0, 0, 7); break;
        case 7: CreateAnimatedMapSprite(&data_0212b7c8, x, y, 8, 0, 0, 7); break;
        default: break;
    }
    PlayMapActionSound(x, y, mode);
    return 1;
}

/* Enter the end-of-battle state: restore the active armies' players, run the
 * battle-end event and switch the map state machine to the battle-finish step. */
void EnterBattleEnd(void) {
    M2C_UNK RestorePlayersOfActiveArmies();
    M2C_UNK RunBattleEndEvent();
    extern void **gCurrentMap;
    RestorePlayersOfActiveArmies();
    RunBattleEndEvent();
    M2C_FIELD(*gCurrentMap, s16 *, MAP_STATE) = MAP_STATE_BATTLE_FINISH;
}

