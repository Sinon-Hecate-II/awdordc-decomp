/* Split from main_020CE738.c; original range 0x020CF498–0x020CF69C. */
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

void RebuildMapPropertyCells(void);

/* Aim the map cursor at a tile: record the target tile and snap the smoothed
 * cursor position to it. */
void SetMapCursorTargetTile(s16 tileX, s16 tileY) {
    extern void **gCurrentMap;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_X) = tileX;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_TARGET_Y) = tileY;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_PIXEL_X) = (s16) (tileX * MAP_CURSOR_TILE_UNITS);
    M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_PIXEL_Y) = (s16) (tileY * MAP_CURSOR_TILE_UNITS);
}

/* Advance the smoothed cursor position stored in the game state toward (targetX, targetY):
   snap to the target if farther than 16 pixels, otherwise step 4 pixels closer. */
void StepMapCursorPosition(s16 targetX, s16 targetY, s32 unusedArg2, s16 *outX, s16 *outY) {
    extern void **gCurrentMap;
    void *state = *gCurrentMap;
    u16 *cursor = (u16 *)((u8 *)state + 0x52C6);
    u16 curX = cursor[0];
    s32 dx = targetX - curX;
    u16 curY = cursor[1];
    s32 dy;
    s16 newX;
    s16 newY;

    if ((dx < 0 ? -dx : dx) > 0x10 || (dy = targetY - curY, (dy < 0 ? -dy : dy)) > 0x10) {
        curX = targetX;
        curY = targetY;
    } else {
        if ((dx < 0 ? -dx : dx) > 0) curX += (dx > 0 ? 1 : (dx < 0 ? -1 : 0)) * 4;
        if ((dy < 0 ? -dy : dy) > 0) curY += (dy > 0 ? 1 : (dy < 0 ? -1 : 0)) * 4;
    }
    newX = curX;
    newY = curY;
    cursor[0] = newX;
    cursor[1] = newY;
    *outX = newX;
    *outY = newY;
}

void MapCursor_StepTowardTarget(s32 cursorType) {
    void StepMapCursorPosition(s16, s16, s32, s16 *, s16 *);
    extern void **gCurrentMap;
    s16 cursorX;
    s16 cursorY;
    void (*cursorCallback)(s16, s16, s32);
    void *battleMap = (void *)*gCurrentMap;
    s16 *targetTile = (s16 *)((u8 *)battleMap + MAP_CURSOR_TARGET_X);

    /* Smoothly move the map cursor toward its target tile and notify the map view. */
    StepMapCursorPosition((s16)(targetTile[0] * 16), (s16)(targetTile[1] * 16), cursorType, &cursorX, &cursorY);
    cursorCallback = M2C_FIELD((void *)gCurrentMap[1], void (**)(s16, s16, s32), MAPVIEW_CURSOR_CB);
    if (cursorCallback != NULL) {
        cursorCallback(cursorX, cursorY, cursorType);
    }
}

/* Place the map cursor at the 1/16-cell position (`x`, `y`) through the map-view
 * controller's cursor callback, when it has one; `kind` selects which cursor
 * (MAP_CURSOR_KIND_*). */
void MapView_SetCursorPosition(s16 x, s16 y, s32 kind) {
    extern void **gCurrentMap;
    void (*cursorCallback)(s16, s16, s32);

    cursorCallback = M2C_FIELD((void *)gCurrentMap[1], void (**)(s16, s16, s32), MAPVIEW_CURSOR_CB);
    if (cursorCallback == NULL) {
        return;
    }
    cursorCallback(x, y, kind);
}

