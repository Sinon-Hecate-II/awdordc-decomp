/* Split from main_020CE738.c; original range 0x020CED08–0x020CEEA8. */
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

void InitDestructibleTerrain(void) {
    extern void **gCurrentMap;
    extern s8 gTerrainPropertyFlags[];
    extern u16 data_ov000_021aeee8[];
    void RebuildMapPropertyCells(void);
    s32 IsPlayerPresent(s32);
    void SetPropertyOwnerTile(s32, s32, u8);
    register u8 tile;
    register s32 i;
    register s32 offset;
    register u8 xc;
    register u8 yc;
    register s32 found;
    s32 counter;

    RebuildMapPropertyCells();
    offset = 0;
    counter = 0;
    found = 0;
    do {
        void *p = *gCurrentMap;
        tile = ((u8 *)p)[offset + 0x6C60];
        xc = ((u8 *)p)[offset + 0x6C61];
        yc = ((u8 *)p)[offset + 0x6C62];
        if (tile == 0xFF) {
            return;
        }
        if (gTerrainPropertyFlags[tile & 0x1F] != 0) {
            u16 *rowTable = (u16 *)((u8 *)p + 0x3758);
            u16 row = rowTable[yc];
            u8 posTile = ((u8 *)p + xc)[row + 0x1420];
            if ((posTile & 0xE0) != 0) {
                found = 0;
                for (i = 1; i < 5; i++) {
                    if (IsPlayerPresent(i) != 0) {
                        void *p2 = *gCurrentMap;
                        u16 *rt2 = (u16 *)((u8 *)p2 + 0x3758);
                        u16 row2 = rt2[yc];
                        u8 pos2 = ((u8 *)p2 + xc)[row2 + 0x1420];
                        u16 tabval = data_ov000_021aeee8[i];
                        if (tabval == (pos2 & 0xE0)) {
                            found = 1;
                            break;
                        }
                    }
                }
                if (found == 0) {
                    if (tile == 0x0F) {
                        void *p3 = *gCurrentMap;
                        u16 *rt3 = (u16 *)((u8 *)p3 + 0x3758);
                        u16 row3 = rt3[yc];
                        ((u8 *)p3 + xc)[row3 + 0x1420] = 0x10;
                        p3 = *gCurrentMap;
                        rt3 = (u16 *)((u8 *)p3 + 0x3758);
                        row3 = rt3[yc];
                        *((u16 *)((u8 *)p3 + (xc + row3) * 2 + 0xA10)) = 0x1C2;
                    } else {
                        void *p4 = *gCurrentMap;
                        u16 *rt4 = (u16 *)((u8 *)p4 + 0x3758);
                        u16 row4 = rt4[yc];
                        ((u8 *)p4 + xc)[row4 + 0x1420] = tile;
                        SetPropertyOwnerTile(xc, yc, 0);
                    }
                }
            }
        }
        offset += 6;
        counter++;
    } while (counter < 99);
}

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
void SetMapCursorTargetTile(s16 tileX, s16 tileY);

/* Advance the smoothed cursor position stored in the game state toward (targetX, targetY):
   snap to the target if farther than 16 pixels, otherwise step 4 pixels closer. */
void StepMapCursorPosition(s16 targetX, s16 targetY, s32 unusedArg2, s16 *outX, s16 *outY);

void MapCursor_StepTowardTarget(s32 cursorType);

/* Place the map cursor at the 1/16-cell position (`x`, `y`) through the map-view
 * controller's cursor callback, when it has one; `kind` selects which cursor
 * (MAP_CURSOR_KIND_*). */
void MapView_SetCursorPosition(s16 x, s16 y, s32 kind);

