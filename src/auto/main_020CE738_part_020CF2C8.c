/* Split from main_020CE738.c; original range 0x020CF2C8–0x020CF498. */
#include "common.h"
#include "battle_map.h"
extern u8 gTilesetDir[],sTilesetDoomPnl[],sTilesetCliffPnl[],sTilesetRuinPnl[],sTilesetFlowerPnl[],sTilesetUraPnl[],sTilesetOwlPnl[],sTilesetNormalPnl[];

#pragma opt_strength_reduction off
/* Rebuild the danger-zone bitmaps: mark every unit's threat range and, for
 * each owned property tile, its (team-coloured) influence range. */
void MarkThreatRanges(void);
#pragma opt_strength_reduction reset
/* When the current player is on the human team, copy that team's sight bitmap
 * into the other team slot so both share one view; otherwise refill the other
 * slot's bitmap. Rebuild the danger-zone bitmaps afterwards when fog of war or
 * snow limits how far the teams can see. */
void RefreshTeamVisibility(void);

/* Recompute the fog-of-war visibility of the units of the teams in play: reset
 * the visibility bits of every active player's units, then mark the fogged enemy
 * units that are in sight of the viewing team as visible. */
void RefreshUnitVisibility(void);

/* Resets the battle map to its initial state: clears the cursor-target and view
 * fields, the view-zoom record, the per-player flags and the map header, resets
 * the map units and the current player/mode/turn, then clears the display
 * buffers. */
void ResetBattleMap(void);

void InitDestructibleTerrain(void);

/* Battle start: initialise the players and their units, begin the first player's
 * turn, re-apply the map's destructible terrain, clear the order queue and reset
 * the terrain hit points. */
void InitBattleState(void);

/* Load the current map's terrain tileset: when its tileset kind differs from the one
 * loaded, decompress that kind's ds2map_<kind>.pnl palette onto the map's tile table
 * and switch the terrain tile lookup over to it. */
void LoadMapTileset(void);

#pragma opt_strength_reduction off
/* Fill the map's row offsets: each row starts its index times the map width
 * into the per-cell arrays. */
void BuildMapRowOffsets(void);
#pragma opt_strength_reduction reset
/* Set every player slot's player id from map `mapId`'s per-player assignment:
 * slot 0 is always id 0, slots 1..4 take the id the map data gives them. */
void LoadPlayerArmies(M2C_UNK mapId);

#pragma opt_strength_reduction off
/* Load a map by id into gCurrentMap: copy its name, size and player count,
 * translate the decoded tile ids into cell tiles and terrain kinds, and set
 * each player's army.  Campaign maps (0xE1..0x1A8) come from a full record. */
void LoadBattleMap(s32 id);
#pragma opt_strength_reduction reset
/* Preload the terrain tileset graphics of the map with id `mapId`: point the
 * current map's tileset at that map's, reload the tileset, then put the current
 * map's own tileset back. */
void PreloadMapTileset(s32 mapId);

void RebuildMapPropertyCells(void) {
    extern void **gCurrentMap;
    extern s8 gTerrainPropertyFlags[];
    void SelectMapLayer(void *);
    void FillMapLayer(s32);
    s32 count;
    s32 i;
    s32 recordOffset = 0;
    s32 x;
    s32 y;
    s32 k;
    s32 a;
    s32 tile;
    u8 *base;
    u16 row;

    count = 0;
    SelectMapLayer((u8 *)*gCurrentMap + 0x1928);
    FillMapLayer(-1);
    for (i = 0; i < 5; i++)
        M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, u8 *, 0x67bc) = 0;
    for (y = 0; y < (s32)M2C_FIELD(*gCurrentMap, u16 *, 0x5146); y++) {
        for (x = 0; x < (s32)M2C_FIELD(*gCurrentMap, u16 *, 0x5144); x++) {
            base = *gCurrentMap;
            row = M2C_FIELD((u8 *)base + y * sizeof(u16), u16 *, 0x3758);
            tile = M2C_FIELD(row + ((u8 *)base + x), u8 *, 0x1420);
            k = tile & 0x1f;
            a = gTerrainPropertyFlags[k];
            if (a != 0 && k != 0x14 && k != 0x15)
                M2C_FIELD((u8 *)*gCurrentMap + ((tile & 0xe0) >> 5) * 0x8c, u8 *, 0x67bc) += 1;
            if (a != 0 || k == 0x18) {
                M2C_FIELD(M2C_FIELD((u8 *)*gCurrentMap + y * sizeof(u16), u16 *, 0x3758) + ((u8 *)*gCurrentMap + x), u8 *, 0x1928) = (u8)count;
                M2C_FIELD((u8 *)*gCurrentMap + recordOffset, u8 *, 0x6c60) = (u8)k;
                M2C_FIELD((u8 *)*gCurrentMap + recordOffset, u8 *, 0x6c61) = (u8)x;
                M2C_FIELD((u8 *)*gCurrentMap + recordOffset, u8 *, 0x6c62) = (u8)y;
                M2C_FIELD((u8 *)*gCurrentMap + recordOffset, u8 *, 0x6c63) = 0;
                count++;
                recordOffset += 6;
            }
        }
    }
    M2C_FIELD((u8 *)*gCurrentMap + count * 6, u8 *, 0x6c60) = 0xff;
}

/* Aim the map cursor at a tile: record the target tile and snap the smoothed
 * cursor position to it. */
void SetMapCursorTargetTile(s16 tileX, s16 tileY);

/* Advance the smoothed cursor position stored in the game state toward (targetX, targetY):
   snap to the target if farther than 16 pixels, otherwise step 4 pixels closer. */
void StepMapCursorPosition(s16 targetX, s16 targetY, s32 unusedArg2, s16 *outX, s16 *outY);

void MapCursor_StepTowardTarget(s32 cursorType);

/* Place the map cursor at the 1/16-cell position (`x`, `y`) through the map-view
 * controller's cursor callback, when it has one; `kind` selects which cursor
 * (MAP_CURSOR_KIND_*). */
void MapView_SetCursorPosition(s16 x, s16 y, s32 kind);

