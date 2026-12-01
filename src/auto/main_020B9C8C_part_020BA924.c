/* Split from main_020B9C8C.c; original range 0x020BA924–0x020BAAE0. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "ov000_ai.h"
static inline s32 DistanceBAAE0(s32 x,s32 y,s32 xx,s32 yy) { s32 d=0; if(x-xx>0)d+=x-xx;else d+=xx-x; if(y-yy>0)d+=y-yy;else d+=yy-y; return d; }
typedef struct { u8 pad0[0x508]; u8 cells[0x3250]; u16 rows[0x40]; u8 pad37d8[0x196c]; u16 width,height; u8 pad5148[0x85c]; u8 units[256][14]; } MapBAAE0;

/* Load the unit-production menu over the current battle map: run the map/screen
 * setup, reset the sprite bank's split corners, pull the menu's graphics
 * (menu_seisan) from its archive into the sprite engine's texture, tile-buffer
 * and palette areas, lay out the unit list and refresh the screen object. */
void LoadProductionMenuScreen(u8 *screen);

/* Intentionally empty stub between the production menu screen's load and unload handlers; nothing in this build calls it. */
void ProductionMenuNoOp(void);

/* Teardown handler of the production menu screen: clear the menu's sprite
 * layers, let the map view resume through its restore callback, then retire the
 * menu's remaining sprites. */
void UnloadProductionMenuScreen(void);

/* Report whether `player` may build a unit of `kind`: the map must not have
 * disabled the kind (MAPCONFIG_UNBUILDABLE_KINDS), and in team mode the kind
 * must also be one the current story map allows. */
s32 CanBuildUnitKind(s32 player, s32 kind);

/* Report whether unit kind `kind` may be built at all, apart from the current
 * map's own restrictions: the kind must not be marked unbuildable (-1) in
 * gUnitKindBuildable, must have a build cost, and kind 17 is never buildable. */
s32 CanBuildUnitKindIgnoringMap(s32 player,s32 kind);

/* Report whether facility type `facility` is available on the current map in
 * mode 0: reject it if the per-facility table (gUnitKindBuildable) marks it
 * invalid (-1) or its attribute word (gUnitKindBuildCosts[type*0x70]) is zero;
 * otherwise each facility type is blocked on the special maps whose id lies in
 * [0xa1, limit] (larger limits cover more facilities). */
s32 CanBuildUnitKindOnMap(s32 unit, s32 facility);

#pragma opt_common_subs off
/* Report whether a unit of kind `kind` may enter tile (x, y): the tile must be
 * on the map and hold no unit (the one a fogged viewer can see, or the real one
 * when useVisibleUnits is 0), and the kind's movement-cost row must allow the
 * tile's terrain. */
s32 CanUnitKindEnterTile(s32 x,s32 y,s32 kind,s32 useVisibleUnits);

/* Neighbour-tile mask for the unit in record `unitId` at (x, y): set each of the
 * four directions' bit when the cell is free for the unit's kind and the player
 * is not already holding that direction. */
s32 GetUnitMoveDirections(s32 x, s32 y, s32 unitId);

#pragma opt_common_subs reset
/* Direction mask (MAP_DIR_*) of the neighbours of (x, y) that hold a unit on the
 * same team as `unit`: a friendly unit sets its side's bit, anything else leaves
 * it clear. */
s8 GetAdjacentAllyDirections(s32 unit, s32 x, s32 y);

/* Whether `unit` can attack a direct (range 1) target right now: its kind has a
 * weapon that needs no ammo, or it still has ammo and its maximum range is 1. */
u8 CanUnitAttackDirectly(void *unit);

/* Whether `unit` can attack a target at range: its maximum attack range is 2 or
 * more and it still has ammo. */
u8 CanUnitAttackIndirectly(void *unit);

/* Report whether the tile (x, y) holds a unit the viewing side can see that is
 * on the same team as `unit`: the tile must be on the map and occupied, and its
 * unit record must belong to the same owner. */
s32 IsFriendlyUnitAt(s32 unit, s32 x, s32 y);

/* True when the cell (x, y) holds a unit of the cursor's owner, other than the
 * selected unit, that still needs resupply: its kind may be resupplied and it is
 * low on ammo (transports only count fuel) or on fuel. */
s32 IsSupplyTargetAt(s32 x, s32 y);

/* Check whether the unit carried in slot `slot` may be dropped at tile (x, y): the
 * carried kind must have a legal direction there, and the tile must be allowed for a
 * carrier of movement type 7 and enterable by the carried unit's own movement type. */
s32 CanDropCarriedUnit(s32 arg0,s32 x,s32 y,s32 slot);

/* Whether the unit carried in a transport's first slot may be dropped at tile
 * (x, y). */
s32 CanDropFirstCarriedUnit(s32 carrier, s32 x, s32 y);

/* Whether the unit carried in a transport's second slot may be dropped at tile
 * (x, y): CanDropCarriedUnit's check with carried-slot index 1. */
s32 CanDropSecondCarriedUnit(s32 carrier, s32 x, s32 y);

u8 CanLoadUnitAt(s32 x,s32 y);

/* Property flags of the terrain kind at cell (x, y): 0 when the cell's owner
 * bits put it on the cursor unit's team (an own property is not a capture
 * target), otherwise its entry in gTerrainPropertyFlags (1 for the capturable
 * property kinds). */
s32 GetTerrainPropertyFlagsAt(s32 x, s32 y) {
    extern void **gCurrentMap;
    extern u8 gTerrainPropertyFlags[];
    s32 IsTerrainOnUnitTeam(s32, s32);
    s32 map = (s32)*gCurrentMap;
    u8 terrain = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN);
    if (IsTerrainOnUnitTeam(M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID), terrain)) return 0;
    return gTerrainPropertyFlags[terrain & MAP_TERRAIN_KIND_MASK];
}

/* Report whether the unit standing at (x, y) can be selected: the cell must be
 * on the map, hold a unit, and that unit must belong to the player the view
 * belongs to (MAP_CURRENT_PLAYER) and not have acted yet (UNIT_FLAG_ACTED clear). */
u8 IsSelectableUnitAt(s32 x,s32 y) {
 extern void **gCurrentMap;
 u8 *map; s32 unitId; u8 result;
 if(x<0||y<0)goto fail;
 map=*gCurrentMap;
 if(x>=M2C_FIELD(map,u16 *,MAP_WIDTH)||y>=M2C_FIELD(map,u16 *,MAP_HEIGHT))goto fail;
 goto valid;
 fail:return 0;
 valid:unitId=map[x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)];
 if(!unitId)return 0;
 if((unitId>>MAP_UNIT_OWNER_SHIFT)+1!=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER))return 0;
 if(M2C_FIELD(map+unitId*MAP_UNIT_STRIDE,u16 *,MAP_UNIT_RECORDS+MAP_UNIT_FLAGS)&UNIT_FLAG_ACTED)result=0;else result=1;
 return result;
}

#pragma opt_if-conversion off
/* Whether map cell (x, y) holds a missile silo (terrain kind MAP_TERRAIN_SILO). */
s32 IsMissileSiloCell(s32 x,s32 y) {
 extern void **gCurrentMap;
 s32 map=(s32)*gCurrentMap;
 switch(M2C_FIELD(map+(x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK){case MAP_TERRAIN_SILO:return 1;default:return 0;}
}
#pragma opt_if-conversion on
/* Clear the capture points of the unit the cursor now sits on, but only when the
 * cursor has moved since its tile was last synced (MAP_CURSOR_OLD_X/Y differ from
 * the current tile); while the cursor has not moved there is nothing to reset. */
void ClearCursorUnitCapture(void) {
    extern void **gCurrentMap;
    void *map = *gCurrentMap;
    void *unit;

    if (M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_X) == M2C_FIELD(map, s16 *, MAP_CURSOR_X) &&
        M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_Y) == M2C_FIELD(map, s16 *, MAP_CURSOR_Y)) return;
    unit = M2C_FIELD(map, void **, MAP_CURSOR_UNIT);
    M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) &= ~MAP_UNIT_CAPTURE_MASK;
}

/* Record where the cursor is now as its old position, so the cursor-moved test
 * (MAP_CURSOR_OLD_X/Y against MAP_CURSOR_X/Y) comes out false. */
void SyncCursorOldPosition(void) {
    extern void **gCurrentMap;
    void *map;

    map = *gCurrentMap;
    M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_X) = M2C_FIELD(map, s16 *, MAP_CURSOR_X);
    map = *gCurrentMap;
    M2C_FIELD(map, s16 *, MAP_CURSOR_OLD_Y) = M2C_FIELD(map, s16 *, MAP_CURSOR_Y);
}

void RevealUnitsNextToTile(s16 x,s16 y);

/* Reveal the units on the four tiles next to the map cursor, so a unit the
 * cursor reaches becomes known. */
void RevealUnitsAroundCursor(void);

