/* Split from main_020CE738.c; original range 0x020CEEA8–0x020CF2C8. */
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
void InitBattleState(void) {
    M2C_UNK ResetTerrainHitPoints();
    M2C_UNK ClearMapOrdersThunk();
    void InitDestructibleTerrain(void);
    M2C_UNK AdvancePlayerTurn();
    M2C_UNK InitMapPlayers();
    M2C_UNK InitPlayerStates();
    InitPlayerStates();
    InitMapPlayers();
    AdvancePlayerTurn();
    InitDestructibleTerrain();
    ClearMapOrdersThunk();
    ResetTerrainHitPoints();
}

/* Load the current map's terrain tileset: when its tileset kind differs from the one
 * loaded, decompress that kind's ds2map_<kind>.pnl palette onto the map's tile table
 * and switch the terrain tile lookup over to it. */
void LoadMapTileset(void) {
extern void **gCurrentMap;
s32 GetTerrainTileset(void);void SetFileDirectory(void*);void LoadDecompressedFileTo(void*,void*);void SetTerrainTileset(u8);
u8 *p=(u8*)*gCurrentMap+MAP_NAME;
s32 loadedTileset=GetTerrainTileset();
if(loadedTileset==p[MAP_TILESET-MAP_NAME])return;
p=(u8*)*gCurrentMap+0xa60;
SetFileDirectory(gTilesetDir);
switch(M2C_FIELD(*gCurrentMap,u8*,MAP_TILESET)){
case 4:LoadDecompressedFileTo(sTilesetDoomPnl,p+0x6000);break;
case 5:LoadDecompressedFileTo(sTilesetCliffPnl,p+0x6000);break;
case 6:LoadDecompressedFileTo(sTilesetRuinPnl,p+0x6000);break;
case 7:LoadDecompressedFileTo(sTilesetFlowerPnl,p+0x6000);break;
case 8:LoadDecompressedFileTo(sTilesetUraPnl,p+0x6000);break;
case 9:LoadDecompressedFileTo(sTilesetOwlPnl,p+0x6000);break;
default:LoadDecompressedFileTo(sTilesetNormalPnl,p+0x6000);break;
}
SetTerrainTileset(M2C_FIELD(*gCurrentMap,u8*,MAP_TILESET));
}

#pragma opt_strength_reduction off
/* Fill the map's row offsets: each row starts its index times the map width
 * into the per-cell arrays. */
void BuildMapRowOffsets(void) {
    extern void **gCurrentMap;
    s32 row;

    for (row = 0; row < M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT); row++)
        M2C_FIELD((u8 *)*gCurrentMap + row * 2, u16 *, MAP_ROW_OFFSETS) = row * M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH);
}
#pragma opt_strength_reduction reset
/* Set every player slot's player id from map `mapId`'s per-player assignment:
 * slot 0 is always id 0, slots 1..4 take the id the map data gives them. */
void LoadPlayerArmies(M2C_UNK mapId) {
    M2C_UNK SetPlayerIdForSlot(s32, s32);
    s32 GetMapPlayerId(M2C_UNK, s32);
    s32 player;

    player = 0;
    do {
        if (player == 0) {
            SetPlayerIdForSlot(player, 0);
        } else {
            SetPlayerIdForSlot(player, GetMapPlayerId(mapId, player));
        }
        player += 1;
    } while (player < 5);
}

#pragma opt_strength_reduction off
/* Load a map by id into gCurrentMap: copy its name, size and player count,
 * translate the decoded tile ids into cell tiles and terrain kinds, and set
 * each player's army.  Campaign maps (0xE1..0x1A8) come from a full record. */
void LoadBattleMap(s32 id)
{
  void *GetMapRecordBuffer(void);
  s32 IsLinkSessionActive(void);
  s32 LoadMapRecord(s32, s32);
  void ApplyMapRecord(s32);
  void LoadMapTileData(u16);
  u32 GetMapPlayerCount(u16);
  void *GetMapName(u16);
  void *StringCopy(void *, const void *);
  void BuildMapRowOffsets(void);
  void LoadPlayerArmies(s32);
  void FreeMapTileData(void);
  extern void **gCurrentMap;
  extern u8 *gMapData;
  void *record;
  u8 *dest;
  u8 *new_var;
  s32 x;
  s32 y;
  u16 row;
  u16 tileId;
  u8 look;
  M2C_FIELD(*gCurrentMap, u16 *, MAP_ID) = (u16) id;
  if ((id >= MAP_ID_CAMPAIGN_FIRST) && (id < MAP_ID_CAMPAIGN_END))
  {
    record = GetMapRecordBuffer();
    if (IsLinkSessionActive() == 0)
    {
      LoadMapRecord(id, (s32) record);
    }
    ApplyMapRecord((s32) record);
    return;
  }
  LoadMapTileData(id);
  *((u16 *) (((u8 *) (*gCurrentMap)) + MAP_WIDTH)) = (u16) gMapData[MAPDATA_WIDTH];
  *((u16 *) (((u8 *) (*gCurrentMap)) + MAP_HEIGHT)) = (u16) gMapData[MAPDATA_HEIGHT];
  dest = ((u8 *) (*gCurrentMap)) + MAP_NAME;
  dest[MAP_PLAYER_COUNT - MAP_NAME] = (u8) GetMapPlayerCount(id);
  dest = ((u8 *) (*gCurrentMap)) + 0x120;
  new_var = dest + 0x5000;
  StringCopy(new_var, GetMapName(id));
  BuildMapRowOffsets();
  LoadPlayerArmies(id);
  for (y = 0; y < (*((u16 *) (((u8 *) (*gCurrentMap)) + MAP_HEIGHT))); y++)
  {
    for (x = 0; x < (*((u16 *) (((u8 *) (*gCurrentMap)) + MAP_WIDTH))); x++)
    {
      u8 *map = *gCurrentMap;
      row = *((u16 *) ((map + MAP_ROW_OFFSETS) + (y * 2)));
      tileId = ((u16 *) gMapData)[(x + row) + 1];
      look = map[MAP_TILE_TERRAIN + tileId];
      *((u16 *) ((map + MAP_CELL_TILE_ID) + ((x + row) * 2))) = tileId;
      map = *gCurrentMap;
      row = *((u16 *) ((map + MAP_ROW_OFFSETS) + (y * 2)));
      map[(MAP_CELL_TERRAIN + x) + row] = look;
    }

  }

  FreeMapTileData();
}
#pragma opt_strength_reduction reset
/* Preload the terrain tileset graphics of the map with id `mapId`: point the
 * current map's tileset at that map's, reload the tileset, then put the current
 * map's own tileset back. */
void PreloadMapTileset(s32 mapId) {
s32 MapData_GetTileset(s32); void LoadMapTileset(void);
extern void **gCurrentMap;
u8 oldTileset=M2C_FIELD(*gCurrentMap,u8 *,MAP_TILESET);
M2C_FIELD(*gCurrentMap,u8 *,MAP_TILESET)=MapData_GetTileset(mapId);
LoadMapTileset();
M2C_FIELD(*gCurrentMap,u8 *,MAP_TILESET)=oldTileset;
}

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

