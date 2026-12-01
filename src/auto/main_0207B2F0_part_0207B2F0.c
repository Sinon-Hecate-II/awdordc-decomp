/* Split from main_0207B2F0.c; original range 0x0207B2F0–0x0207B5AC. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
extern s32 gRandomSeed;
/* The current 3D sprite batch: gSpriteBatch holds a pointer to one. Up to ten sprites are
 * placed into the sprite engine's tile memory. */
typedef struct SpriteBatch {
    s32 baseX;          /* +0x00 tile x the batch is placed at */
    s32 baseY;          /* +0x04 tile y */
    s32 bank;           /* +0x08 sprite engine bank */
    s32 bank2;          /* +0x0C second sprite engine bank */
    s32 tileBase;       /* +0x10 */
    s32 tileOffset[10]; /* +0x14 running tile offset of each placed sprite */
    u8 kind[10];        /* +0x3C tile kind of each placed sprite, 0 = empty */
    u8 selected[10];    /* +0x46 selection state of each placed sprite */
    s32 paletteBase;    /* +0x50 first palette id of the batch's sprites (GetBatchPalette) */
    s32 count;          /* +0x54 sprites placed */
    s32 field58;        /* +0x58 */
    s32 field5C;        /* +0x5C */
    s32 tileStride;     /* +0x60 tiles between two placed sprites (GetBatchSpriteTile) */
    s32 field64;        /* +0x64 sprite kind drawn with the highlight palette (SetSpriteBatchHighlightKind), 0 = none */
} SpriteBatch;

#define SPRITE_BATCH ((SpriteBatch *)gSpriteBatch)

u8 IsMapViewScrolling(void);
void SetMapViewPositionToTileCentered(M2C_UNK, M2C_UNK);

#pragma push
#pragma optimization_level 2
s32 ClampMapViewToTile(s32 *px, s32 *py, s32 third) {
    s32 GetMapViewWidth(void);
    s32 GetMapViewHeight(void);
    void SetMapCursorTargetTile(s32, s32);
    extern void *gCurrentMap;
    s32 deltaX = 0;
    s32 deltaY = deltaX;
    s16 rawY = *(s16 *)((u8 *)*(volatile void **)gCurrentMap + 0x514A);
    s16 rawX = *(s16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5148);
    s32 tileX = rawX / 16;
    s32 tileY = rawY / 16;
    s32 halfX = GetMapViewWidth();
    s32 halfY = GetMapViewHeight();
    SetMapCursorTargetTile((s16)*px, (s16)*py);
    if (third != 0) {
        *px -= halfX >> 1;
        *py -= halfY >> 1;
        *py += 1;
        if (*px < 0) *px = 0;
        if (*py < 0) *py = 0;
        if (*px + halfX > *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5144)) *px = *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5144) - halfX;
        if (*py + halfY > *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5146)) *py = *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5146) - halfY;
        if (*px < 0) *px = 0;
        if (*py < 0) *py = 0;
        if (tileX == *px && tileY == *py) return 0;
        goto done_one;
    }
    if (*px < tileX + 1) {
        if (tileX != 0) deltaX = -1;
    }
    if (*py < tileY + 1) {
        if (tileY != 0) deltaY = -1;
    }
    if (*px > tileX + halfX - 2) {
        if (tileX + halfX < *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5144)) deltaX = -(halfX - 2);
    }
    if (*py > tileY + halfY - 2) {
        if (tileY + halfY < *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5146)) deltaY = -(halfY - 2);
    }
    if (deltaX != 0) { *px += deltaX; } else { *px = tileX; }
    if (deltaY != 0) { *py += deltaY; } else { *py = tileY; }
    if (*px < 0) *px = 0;
    if (*py < 0) *py = 0;
    if (*px + halfX > *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5144)) *px = *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5144) - halfX;
    if (*py + halfY > *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5146)) *py = *(u16 *)((u8 *)*(volatile void **)gCurrentMap + 0x5146) - halfY;
    if (*px < 0) *px = 0;
    if (*py < 0) *py = 0;
    if (*px == tileX && *py == tileY) return 0;
done_one:
    return 1;
}
#pragma pop
/* Start scrolling the map view to the target tile (x, y): do nothing while a
 * scroll is still running (its marker sprite exists) or when the view is already
 * there; otherwise clear the view's scroll state and create the map-scroll task,
 * storing the clamped tile the view will pan to.  A nonzero `pan` centers the
 * view on the tile instead of stepping it by one cell. */
s32 ScrollMapViewToTile(s32 x, s32 y, s32 pan);

/* Clamp the requested tile to the visible map bounds, update the map view, and notify its scroll callback. */
s32 SetMapViewPositionToTile(s32 tileX, s32 tileY, s32 centerOnTile);

/* Center the starting view on player 1's HQ if available, or on the middle of the map. */
void CenterMapViewAtBattleStart(void);

/* Set the map view to a tile without centering it on that tile. */
void SetMapViewToTile(s32 tileX, s32 tileY);

/* Set the map view to a tile, centering the view on it when possible. */
void SetMapViewPositionToTileCentered(s32 tileX, s32 tileY);

/* Scroll the map view one tile at a time toward the requested tile. */
s32 StepMapViewToTile(s32 tileX, s32 tileY);

/* Pan the map view so the requested tile is centered when possible. */
s32 PanMapViewToTile(s32 tileX, s32 tileY);

/* Sprite-state callback: step the map view to the tile coordinates stored in the state. */
s32 SpriteState_StepMapViewToTile(void *tilePosition);

/* Sprite-state callback: pan the map view to the tile the unit record `unit`
 * stands on. */
s32 PanMapViewToUnit(void *unit);

/* TRUE while the map view is panning: its scroll sprite exists. */
u8 IsMapViewScrolling(void);

/* Spawn the map-view scroll hold sprite that keeps the view from scrolling while it runs. */
void CreateMapViewScrollHold(s32 owner);

/* Point the current map at the built-in storage for its four blocks: the battle
 * map data, the map-view controller, the active unit-move controller slots and
 * the map effect state.  A fresh session calls this while resetting all state. */
void ResetCurrentMapBlocks(void);

/* Configure the current 3D sprite engine: set control bit 3, clear the low 3 bits of the sprite header, then initialise engine slots from the default data block (and a second pass / the alternate block when not on the secondary engine). */
void Init3DSpriteLayers1D(void);

/* Configure the current 3D sprite engine's layers for the 2D OBJ character VRAM
 * mapping: on the main engine clear the bank's 1D mapping bit and load the 2D layer
 * layout, otherwise reset the layer attribute's mode bits and use the sub layout. */
void Init3DSpriteLayers2D(void);

/* Convert a tile type into the movement/collision result used by callers. */
u32 func_0207b9f4(s32 tileX, s32 tileY, u32 tileType);

/* Return the sprite script for a map cell drawn at the 1/16-cell coordinates
 * (tileX, tileY): project the cell to screen space and add the quadrant it falls
 * in (0..3) to the four-script group based at `baseScript`. */
u32 GetMapCellSpriteVariant(s32 tileX, s32 tileY, M2C_UNK baseScript);

/* Converts a point on the main screen to a position on the map in
 * MAP_TILE_SUBPIXEL units per cell, clamped to the map's own bounds.  Returns 0
 * once the point had to be clamped (the touch was off the map), 1 when it was
 * already inside. */
s32 ScreenToMapPosition(s32 screenX, s32 screenY, s32 *mapPos);

/* Make the given 3D sprite batch the current one: gSpriteBatch, which every
 * per-batch helper reads (see SPRITE_BATCH). */
void SetCurrentSpriteBatch(s32 batch);

/* Initialises the current 3D sprite batch: remembers the two layers it draws on,
 * the tile offset of its first sprite and the first palette of its sprites,
 * points the batch at the first layer's VRAM address, clears the placed-sprite
 * list and sets the batch's default tile stride. */
void InitSpriteBatch(s32 layer, s32 layer2, s32 tileOffset, s32 paletteBase);

/* Draw the current 3D sprite batch's sprites of kind `kind` with the highlight
 * palette instead of the normal one; 0 highlights nothing. */
void SetSpriteBatchHighlightKind(s32 kind);

/* Set the current 3D sprite batch's two setup limits; InitSpriteBatch always
 * passes 10 (the batch's sprite capacity) and 2. */
void SetSpriteBatchLimits(s32 spriteLimit, s32 secondLimit);

/* Set the tile distance between two sprites placed in the current 3D sprite
 * batch. */
void SetSpriteBatchTileStride(s32 tileStride);

/* Append a sprite of the given kind and selection state to the current 3D sprite
 * batch, advancing the next placed sprite's tile offset past this sprite's tiles
 * (ceil(width / 8) * ceil(height / 8) tiles) and bumping the batch's count. */
void AddSpriteToBatch(s32 kind, s32 selected);

/* Running tile offset of the batch's placed sprite `sprite`: its tile index within
 * the batch's tile list, one entry per placed sprite. */
s32 GetBatchTileOffset(s32 sprite);

/* Reserve `tileCount` tiles for placed sprite `index`: the sprite placed next
 * starts that many tiles after it.  The batch's last slot has no successor. */
void AdvanceBatchTileOffset(s32 index, s32 tileCount);

/* Absolute tile (in the batch's tile bank) the placed sprite `sprite` draws at:
 * the batch's tile base plus its tile stride times the sprite's running offset. */
s32 GetBatchSpriteTile(s32 sprite);

/* Return the palette id of the current 3D sprite batch's `index`-th palette,
 * `index` entries after the batch's first palette id. */
s32 GetBatchPalette(s32 index);

#pragma push
#pragma opt_strength_reduction off
/* Load the current sprite batch's graphics: copy its palette bank, open the menu
 * NARC matching the first placed sprite's source width, then decompress every
 * placed sprite's own file into its tile index. */
void LoadSpriteBatchGraphics(void);
#pragma pop
/* Draw the current sprite batch with its graphics at pixel (x, y): place the batch's base tile,
 * submit its tiles, then offset each of the two layers' quads by the leftover sub-tile pixels. */
void DrawSpriteBatchAt(s32 x, s32 y);

/* Plots the current 3D sprite batch into the sprite engine's tile memory: each placed sprite is
 * written as consecutive tile ids at its position, using the palette of its kind or of the
 * selected sprite. */
void DrawSpriteBatch(void);

/* Number of 8x8 tile columns covered by the source image of placed sprite `index`. */
s32 GetBatchSpriteCols(s32 index);

/* Number of 8x8 cells tall that sprite `index`'s source graphic spans. */
s32 GetBatchSpriteRows(s32 index);

/* Width in pixels of the source tiles of placed sprite `index`, looked up by its kind. */
s32 GetBatchSpriteSourceWidth(s32 index);

/* Height in pixels of the source tiles of placed sprite `index`, looked up by its kind. */
s32 GetBatchSpriteSourceHeight(s32 index);

/* Load the demo battle's fixed graphics into VRAM: the compressed tile block into
 * the tile area at `tileDest`, then its 32-byte palette into the palette area at
 * `paletteDest`. */
void LoadDemoBattleGraphics(M2C_UNK tileDest, M2C_UNK paletteDest);

/* Seed the random generator from the RTC: the date (year, month, day) and the
 * time of day (hour, minute, second) are folded into one value, with a fixed
 * seed when the RTC could not be read. */
void SeedRandomFromRtc(void);

/* Set the pseudo-random generator's seed gRandomSeed (read back with
 * GetRandomSeed and advanced a step at a time by NextRandomValue). */
void SetRandomSeed(s32 seed);

/* Return the pseudo-random generator's current seed (see NextRandomValue). */
s32 GetRandomSeed(void);
