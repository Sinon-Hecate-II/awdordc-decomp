/* Split from ov007_0221B56C.c; original range 0x0221B56C–0x0221B754. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

s32 Map_GetCellTerrainKind();
s32 Map_GetCellTerrainOwner(s32,s32);
void Map_RefreshCellTile(s32,s32);
/* Map editor: tries to paint the selected tile `newTile`/`newDir` at cell
 * (x, y).  It only succeeds when Map_CanPlaceTile allows it, the tile kind is
 * placeable and the flood fill of the connected same-terrain region works; on
 * success every cell is refreshed and 1 is returned. */
s32 Map_TryPaintTile(s32 x,s32 y,s32 newTile,s32 newDir) {
extern s32 *gCurrentMap;
s32 Map_CanPlaceTile(s32,s32,s32,s32);
s32 IsPropertyTerrainKind(s32);
s32 Map_FloodFillRegion(s32,s32,s32,s32,s32,s32);
s32 oldTile=Map_GetCellTerrainKind(x,y),oldDir=Map_GetCellTerrainOwner(x,y);
s32 r=Map_CanPlaceTile(x,y,newTile,newDir); s32 cellX,cellY;
if(r!=1)return r;
if(IsPropertyTerrainKind(newTile))return 0;
if(Map_FloodFillRegion(x,y,newTile,newDir,oldTile,oldDir)){
for(cellY=0;cellY<M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT);cellY++)
for(cellX=0;cellX<M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH);cellX++)Map_RefreshCellTile(cellX,cellY);
return 1;
}
return 0;
}

/* Map editor: repair one cell.  When its terrain kind is no longer placeable
 * (e.g. rubble whose neighbours changed) the cell becomes wasteland ground. */
void Map_RefreshCellTile(s32 x, s32 y) {
    M2C_UNK Map_SetTileAndRefresh(s32, s32, u16, u16);
    s32 Map_IsTerrainKindPlaceable(s32, s32, s32);

    if (Map_IsTerrainKindPlaceable(x, y, Map_GetCellTerrainKind()) != 0) {
        return;
    }
    Map_SetTileAndRefresh(x, y, MAP_TERRAIN_WASTELAND, MAP_TILE_WASTELAND);
}

/* The terrain kind of map cell (x, y): a bridge drawn over wasteland (kind 0xE)
 * is reported as the ordinary bridge (0xD), the kind the editor's brush paints. */
s32 Map_GetCellTerrainKind(s32 x, s32 y) {
    extern s32 *gCurrentMap;
    s32 map;
    s32 terrainKind;

    map = *gCurrentMap;
    terrainKind = M2C_FIELD((map + (x + M2C_FIELD((map + (y * 2)), u16 *, MAP_ROW_OFFSETS))), u8 *, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
    if (terrainKind == MAP_TERRAIN_BRIDGE_WASTELAND) {
        terrainKind = MAP_TERRAIN_BRIDGE;
    }
    return terrainKind;
}

/* Return the owning player for a property at (x, y), or zero for non-property terrain. */
s32 Map_GetCellTerrainOwner(s32 x, s32 y) {
    extern s32 *gCurrentMap;
    extern s8 gTerrainPropertyFlags[];
    s32 mapData = *gCurrentMap;
    s32 terrainValue = M2C_FIELD(mapData + (x + M2C_FIELD(mapData + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN);

    if (gTerrainPropertyFlags[terrainValue & MAP_TERRAIN_KIND_MASK]) {
        return (terrainValue & MAP_TERRAIN_OWNER_MASK) >> MAP_PROPERTY_TILE_OWNER_SHIFT;
    }
    return 0;
}

/* Whether the map generator treats cell (x, y) as wasteland: the barren ground
 * a destroyed property leaves behind.  Tiles of every terrain tileset that show
 * such ground count as wasteland, and so does every cell off the map, so the
 * generator never grows terrain into the border. */
s32 Map_IsWastelandTile(s32 x, s32 y);

/* Returns 1 if the map cell (x, y) holds a property tile -- a capturable
 * building (terrain kinds 0x0f..0x17, of any owner) -- and 0 otherwise. */
s32 Map_IsPropertyTile(s32 x, s32 y);

/* Map editor: whether the tile at (x, y) is one of the river/bridge tiles
 * (0x23, 0x25) that the bridge brush (terrain kinds 13/14) may be painted over. */
s32 Map_IsBridgeableTile(s32 x,s32 y);

/* Check whether the map editor's current unit brush may be placed on cell (x, y):
 * the terrain must let a unit of `unitKind` stand there and the player must still
 * have a free unit slot.  Returns 0 when the placement is refused, 2 when the very
 * same unit (owner, kind and AI state) already stands on the cell, else 1. */
s32 MapEditor_CanPlaceUnit(s32 x, s32 y, s32 unitKind, s32 player, s32 unitState);

/* Map editor unit brush: place a unit of `unitKind` owned by `player` with AI
 * state `unitState` on cell (x, y).  MapEditor_CanPlaceUnit's verdict is passed
 * through (0 refused, 2 the same unit already stands there); otherwise the unit
 * on the cell is destroyed and the new record created, its AI state stamped in.
 * Returns 0 when no free unit record was left. */
s32 MapEditor_PlaceUnit(s32 x,s32 y,s32 unitKind,s32 player,s32 unitState);

/* Map editor: destroy the unit standing on cell (x, y) if one is visible there.
 * Returns 1 when a unit was destroyed, 0 when the cell was empty. */
s32 MapEditor_DestroyUnitAt(s32 x, s32 y);

/* True when a unit of `unitKind` may stand on the cell at (x, y): the terrain
 * cost the kind's movement type gives that cell's terrain kind is not -1. */
u8 Map_CanUnitKindStandOnCell(s32 x, s32 y, s32 unitKind);

/* Map editor: the kind of unit standing on cell (x, y), or -1 when no unit is
 * visible there.  The kind is the low six bits of the unit record's kind byte. */
s32 MapEditor_GetUnitKindAt(s32 x, s32 y);

#pragma push
#pragma optimizewithasm off
#pragma peephole off
/* Map editor: return the owner player (1-based) of the unit standing on cell
 * (x, y), or -1 when that cell holds no visible unit. */
s32 MapEditor_GetUnitOwnerAt(s32 x, s32 y);
#pragma pop
/* Map editor: the AI state (the low nibble of MAP_UNIT_AI_STATE) of the unit on
 * cell (x, y), or -1 when the cell holds no unit. */
s32 MapEditor_GetUnitStateAt(s32 x, s32 y);

/* Copies the 64 unit records of a stashed unit group back into the map's group
 * `group` (1..4), field by field apart from the record's +0x03 byte. */
void CopyUnitGroup(u8 *source, s32 group);

/* Rearrange the map's four groups of 64 unit records: the group each parameter
 * names is copied into the player slot its position denotes (group1 -> slot 1,
 * group2 -> slot 2, ...). All records are stashed in a heap buffer first so a
 * group can be moved onto one still needed; a group already in place stays. */
void RemapUnitGroups(s32 group1,s32 group2,s32 group3,s32 group4);

#pragma optimization_level 4
#pragma opt_strength_reduction off
/* Reassign every property cell to the player slot (slot1..slot4) that owns it,
 * then refresh the cell's tile graphic from the new terrain byte. */
void Map_ReassignPropertyOwners(s32 slot1,s32 slot2,s32 slot3,s32 slot4);
/* Renumber the player ids so the players taking part (team != 0) sit in the
 * lowest slots with no gaps: reset each slot to its own id, then swap every
 * active slot's id into the next free slot. */
void CompactPlayerSlots(void);

/* Reset the player order to the identity: every slot keeps its own player id, and
 * the players' battle state is then rebuilt from the map. */
void ResetPlayerOrder(void);

/* Return the player slot whose player id is `playerId`, or slot 0 when no slot
 * holds that id. */
s32 GetSlotForPlayerId(s32 playerId);

/* Initialises the map-start panel for the map about to be played: shows the
 * status message for a replay of the last campaign map (0x4600000C), for a map
 * with two or more players (0x46000008) or for a single-player map (0x46000009),
 * then records the current map id in the panel and clears its campaign flag. */
void MapStart_InitState(void *state);

/* Prepare the next map once any menu/transition object is gone: compact the
 * player slots, remap the unit groups and property owners to the new player
 * order, select the map record (the next campaign map, or the current map),
 * remap back, then reset the player order and release the map object when the
 * campaign map list is exhausted. */
void StartNextMap(void *p);

/* Show the "no save data" message when the current campaign map has no save of
 * its save type, otherwise clear the message. */
void UpdateCampaignSaveMessage(void);

#pragma push
#pragma optimization_level 3
/* Spawn the scripted sprite that runs the map-start sequence: it holds the map
 * view, initialises the start panel and, once the player confirms, advances to
 * the next campaign map (its class callbacks are MapStart_InitState,
 * IsMapConfirmEnabled, StartNextMap and UpdateCampaignSaveMessage). */
void MapStart_SpawnSprite(void);
