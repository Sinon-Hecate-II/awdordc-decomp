/* Split from main_020C8CBC.c; original range 0x020C95E4–0x020C9730. */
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
void ReleaseHeldDirection(void) {
    extern M2C_UNK gHeldDirections;
    s32 CountHeldDirections();
    u32 selector = CountHeldDirections() + 1;
    u8 *directions = (u8 *)&gHeldDirections;

    selector = directions[selector];
    directions[selector] = 0;
    DeleteDirectionMarkerSprites();
}

/* Face the map action popup sprite at tile (tileX, tileY): use animation frame
 * `baseFrame` when the tile's screen x is in the left half, else the next frame. */
void OrientMapActionPopup(s32 tileX, s32 tileY, s32 baseFrame, void *sprite) {
    void MapTileToScreen(s32, s32, s32 *);
    void SetSpriteAnimFrame(void *, s32);
    s32 screenPos[3];
    MapTileToScreen(tileX, tileY, screenPos);
    if (screenPos[0] < 128) { SetSpriteAnimFrame(sprite, baseFrame); return; }
    SetSpriteAnimFrame(sprite, baseFrame + 1);
}

/* Plays the map action sound effect belonging to an action mode at tile (x, y):
 * the repair/refill and level-up popups, unit selection, and the army-specific
 * production sound share this dispatcher. */
void PlayMapActionSound(s32 x, s32 y, s32 mode) {
    M2C_UNK PlaySoundAtTile(s32, M2C_UNK, M2C_UNK);
    switch (mode) {
    case 0: PlaySoundAtTile(0x81, x, y); return;
    case 1: PlaySoundAtTile(0xE4, x, y); return;
    case 2: PlaySoundAtTile(0xE4, x, y); return;
    case 3: PlaySoundAtTile(0x114, x, y); return;
    case 4: PlaySoundAtTile(0x111, x, y); return;
    case 5: PlaySoundAtTile(0x111, x, y); return;
    case 6: PlaySoundAtTile(0x111, x, y); return;
    case 7: PlaySoundAtTile(0x111, x, y); return;
    }
}

#pragma optimization_level 3
void func_020c9730(void *arg0);
#pragma optimization_level reset
/* Per-frame update of a map action popup (repair/refill/level-up sprite): draw
 * its 3D sprite zoomed by the popup's scale, then count down the popup timer
 * or, while the zoom-in is still running, ease the scale toward 1x and start the
 * timer once it gets there.  A face button or the timer running out deletes the
 * popup. */
void UpdateMapActionPopup(void *arg0);

/* Map-action popup finish: release the hold the popup put on the map view and
 * clear the 3D animation sprite it was drawing. */
void FinishMapActionPopup(void *popup);

/* Nonzero while a map-action effect is playing (an object of the map-action
 * effect sprite class exists), which holds the map view during the animation. */
u8 IsMapActionEffectActive(void);

s32 func_020c98d8(s32 x, s32 y, s32 mode);

/* Enter the end-of-battle state: restore the active armies' players, run the
 * battle-end event and switch the map state machine to the battle-finish step. */
void EnterBattleEnd(void);

