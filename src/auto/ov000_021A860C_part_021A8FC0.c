/* Split from ov000_021A860C.c; original range 0x021A8FC0–0x021A947C. */
#include "common.h"
extern s8 *data_ov000_021b5c54[];

#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma pool_constants off
s32 EnemyHasSeaUnit(void);
#pragma pool_constants reset
/* Whether the current player's unit block already holds a unit of the AI's
 * counter kind that still has at least half its health. */
s32 PlayerHasHealthyCounterUnit(void);

/* Count the current player's units of the given kind, whatever AI state they
 * are in (units busy with an action included). */
s32 CountPlayerUnitsOfKindTotal(s32 kind);

/* How many of the current player's units of `kind` have an AI action state
 * other than `aiState`: the AI asks this to find a unit of the kind that is
 * still free (the build code passes 5, the step a freshly built unit waits in). */
s32 CountPlayerUnitsOfKindNotInAiState(s32 kind, s32 aiState);

/* How many units the current player has of one kind that are not busy with an
 * action (IsMidActionStep): the AI's "do I still have a unit of kind X free?". */
s32 CountPlayerUnitsOfKind(s32 kind);

/* True while a unit's AI step is the one that carries out its chosen action,
 * i.e. the unit is busy with the attack or the capture it started. */
u8 IsMidActionStep(s32 aiStep);

/* How far the AI's unit can still travel this turn: its remaining fuel divided by
 * the player's movement fuel rate, capped by the unit kind's movement range. */
s32 GetAiUnitMoveRange(BattleMapUnitHead *a);

/* Distance between two map cells, counted in grid steps along x plus grid
 * steps along y (the map's four-way distance). */
s32 ManhattanDistance(s32 x1, s32 y1, s32 x2, s32 y2);

/* Difference between the x and y cell distances of two map cells (0 when they
 * are diagonal to each other); the AI destination score adds it below the
 * Manhattan distance, so a diagonal approach wins a distance tie. */
s32 AxisDistanceDifference(s32 x1, s32 y1, s32 x2, s32 y2);

/* Capture points the unit would add this turn at the tile it stands on: its
 * capture rate for its own position.  Called by WillFinishCaptureThisTurn and
 * GetCaptureTurnsLeft (GetUnitCaptureRateHere is the same helper for
 * WillCaptureCompleteThisTurn). */
s32 GetUnitCaptureRateAtOwnTile(BattleMapUnit *unit);

/* Capture points the unit would add this turn at the tile it stands on: its
 * capture rate for its own position. */
s32 GetUnitCaptureRateHere(BattleMapUnit *unit);

/* Whether `unit` finishes capturing the property it stands on this turn: it must
 * already have capture points, and those plus the capture rate at its tile must
 * reach MAP_UNIT_CAPTURE_COMPLETE. */
u8 WillCaptureCompleteThisTurn(void *unit);

/* Whether the unit finishes capturing the property it stands on this turn: its
 * capture points plus the capture rate at its tile reach MAP_UNIT_CAPTURE_COMPLETE.
 * A unit with no capture progress is rejected first, unless it belongs to the
 * map's recorded current-player unit block (MAP_CURSOR_OWNER). */
s32 WillFinishCaptureThisTurn(void *unit);

/* Turns left for `unit` to capture the property it stands on: the unit's HP (the
 * low seven bits of its MAP_UNIT_CAPTURE word) must be nonzero, then its capture
 * points are advanced by its capture rate each turn until they reach
 * MAP_UNIT_CAPTURE_COMPLETE. */
s32 GetCaptureTurnsLeft(void *unit);

#pragma opt_strength_reduction off
s32 func_ov000_021a8be8(s32 x,s32 y,s32 radius);
#pragma opt_strength_reduction reset
s32 func_ov000_021a8d7c(s32 x,s32 y,s32 radius);

s32 func_ov000_021a8eb0(s32 a,s32 b,s32 c);

/* Whether a unit id (a unit's slot index) belongs to the current player's unit
 * group: its owner-group bits match the base id the map keeps at
 * MAP_UNIT_GROUP_BASE. */
u8 IsCurrentPlayerUnit(s32 unitId) {
    extern void **gCurrentMap;
    u8 var_r0;

    if ((unitId & MAP_UNIT_ID_OWNER_MASK) == M2C_FIELD(*gCurrentMap, u16 *, MAP_UNIT_GROUP_BASE)) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    return var_r0;
}

/* TRUE when a terrain kind (bits 0..4 of the cell's terrain byte) is a property,
 * from headquarters through the missile silo. */
u8 IsPropertyTerrain(s32 terrain) {
    extern s8 gTerrainIsProperty[];
    u8 property;
    if (gTerrainIsProperty[terrain & MAP_TERRAIN_KIND_MASK] != 0) {
        property = 1;
    } else {
        property = 0;
    }
    return property;
}

/* Whether terrain byte `terrain` is a property a unit can capture: a property
 * terrain kind other than the missile silo, which is never captured. */
u8 IsCapturablePropertyTerrain(s32 terrain) {
    extern s8 gTerrainIsProperty[];
    s32 kind = terrain & MAP_TERRAIN_KIND_MASK;
    u8 capturable;

    if (kind == MAP_TERRAIN_SILO) return 0;
    if (gTerrainIsProperty[kind]) capturable = 1; else capturable = 0;
    return capturable;
}

/* Whether terrain kind `terrain` is passable for a unit of kind `unitKind`: look
 * up the unit kind's movement type, then that type's row in the army's movement-
 * cost table, and require a positive cost. */
u8 IsTerrainPassableForUnitKind(s32 unitKind, s32 terrain) {
    extern u8 gMovementTypeTable[];
    extern M2C_UNK gMovementCostTable;
    u32 row = gMovementTypeTable[unitKind * UNIT_KIND_STATS_SIZE];
    s8 *table = M2C_FIELD(&gMovementCostTable, s8 **, ARMY_DATA_MOVE_COSTS) + row * 32;
    u8 passable;
    if (table[terrain & MAP_TERRAIN_KIND_MASK] > 0) passable = 1; else passable = 0;
    return passable;
}

/* Whether a cell's terrain byte names a terrain kind that can produce units. */
u8 IsUnitProductionTerrain(s32 terrain) {
    extern s8 gUnitProductionTerrain[];
    u8 result;

    if (gUnitProductionTerrain[terrain & MAP_TERRAIN_KIND_MASK] != 0) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* Whether the player owning cell (x,y) is from another army than the player
 * that owns unit `unitId`.  The cell's terrain owner (the high 3 bits of its
 * terrain byte) is looked up first; an unowned cell is never another army. */
u8 IsCellOwnedByOtherArmy(s32 unitId, s32 x, s32 y) {
 extern void **gCurrentMap;
 u8 *map = *gCurrentMap;
 u8 owner = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN) >> 5;
 u8 other;
 if (!owner) return 0;
 if (M2C_FIELD(map + (((unitId >> 6) + 1) * MAP_PLAYER_STRIDE), u8 *, PLAYER_ARMY_OFF) != M2C_FIELD(map + (owner * MAP_PLAYER_STRIDE), u8 *, PLAYER_ARMY_OFF)) other = 1; else other = 0;
 return other;
}

/* Whether the property on cell (x, y) is owned by the player that owns unit
 * `unitId`: the unit's player number ((unitId >> MAP_UNIT_OWNER_SHIFT) + 1) against
 * the terrain byte's owner bits. */
u8 IsCellOwnedByUnitPlayer(s32 unitId, s32 x, s32 y) {
    extern void **gCurrentMap;
    u8 *map = *gCurrentMap;
    s32 player = (unitId >> MAP_UNIT_OWNER_SHIFT) + 1;
    u8 same;
    if (player == (M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN) >> MAP_PROPERTY_TILE_OWNER_SHIFT)) same = 1; else same = 0;
    return same;
}

/* Whether the unit standing on cell (x, y) belongs to player `player`: both are
 * compared by their army (nation) id, so allied players count as the same army.
 * False when the cell is empty. */
u8 IsCellUnitOnSameArmy(s32 player,s32 x,s32 y){
extern void **gCurrentMap;u8 *map=*gCurrentMap;
s32 unitId=M2C_FIELD(map+(x+M2C_FIELD(map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_UNIT_ID);u8 same;if(!unitId)return 0;
if(M2C_FIELD(map+player*MAP_PLAYER_STRIDE,u8 *,PLAYER_ARMY_OFF)==M2C_FIELD(map+((unitId>>6)+1)*MAP_PLAYER_STRIDE,u8 *,PLAYER_ARMY_OFF))same=1;else same=0;return same;}

/* True for the terrain kinds of the properties the AI treats as repair and
 * resupply points: headquarters, base, airport, port and communications tower.
 * A city (MAP_TERRAIN_CITY, 0x10) does not count. */
s32 IsRepairPropertyKind(s32 terrain) {
    switch (terrain & MAP_TERRAIN_KIND_MASK) {
    case MAP_TERRAIN_HQ:
    case MAP_TERRAIN_BASE:
    case MAP_TERRAIN_AIRPORT:
    case MAP_TERRAIN_PORT:
    case MAP_TERRAIN_COM_TOWER:
        return 1;
    default:
        return 0;
    }
}

/* Returns 1 when tile (x, y) holds a property the unit could capture: a capturable
   cell owned by another army, and the unit's kind may capture that terrain. */
s32 IsCaptureTargetAt(void *unit,s32 x,s32 y){
extern void **gCurrentMap;s32 IsPropertyOwnedByTeam();
u8 *p=*gCurrentMap;s32 n;
if(IsPropertyTerrain(M2C_FIELD(p+(x+M2C_FIELD(p+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN))==1){
if(!unit)n=0;else n=((s32)unit-(s32)((u8 *)*gCurrentMap+MAP_UNIT_RECORDS))/14;
if(IsPropertyOwnedByTeam((n>>6)+1,x,y)){
p=*gCurrentMap;
if(M2C_FIELD(data_ov000_021b5c54,s8 **,((u32)(M2C_FIELD(unit,u8 *,0)<<26)>>26)*UNIT_KIND_STATS_SIZE)[M2C_FIELD(p+(x+M2C_FIELD(p+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&MAP_TERRAIN_KIND_MASK])return 1;
}}return 0;}

/* Whether tile (x, y) is a property the current team holds and a unit of `kind`
 * may use it: the current team must own the property and the kind's per-terrain
 * capture mask must allow the tile's terrain kind. */
u8 IsPropertyAllowedForKind(s32 kind, s32 x, s32 y) {
    extern void **gCurrentMap;
    s32 IsPropertyOwnedByTeam(s32, s32, s32);
    void *map;

    if (!IsPropertyOwnedByTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), x, y)) return 0;
    map = *gCurrentMap;
    return M2C_FIELD(data_ov000_021b5c54, s8 **, kind * UNIT_KIND_STATS_SIZE)[M2C_FIELD((u8 *)map + (x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK] != 0;
}

/* Alternate "unit could capture the property at (x, y)" predicate, checked beside
 * IsCaptureTargetAt by AI targeting.  Constant-false stub in this build (the ROM
 * really is `mov r0, #0`). */
s32 IsCaptureTargetAtAlt(void *unit, s32 x, s32 y) {
    return 0;
}

/* Check whether the terrain at (x, y) is excluded for the specified player. */
s32 IsCellTerrainExcludedForPlayer(s32 player, s32 x, s32 y) {
    extern void **gCurrentMap;
    s32 IsTerrainExcludedForPlayer(u8, u8);
    void *map = *gCurrentMap;
    return IsTerrainExcludedForPlayer(player, M2C_FIELD((u8 *)map + (x + M2C_FIELD((u8 *)map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN));
}

/* Whether the current team can see tile (x, y): a unit standing there must be in
 * sight, and the tile must be marked in the first team's sight bitmap. */
s32 IsCellVisibleToCurrentTeam(s32 x,s32 y){
extern void **gCurrentMap;s32 IsUnitInSight(u16);void *p=*gCurrentMap;u32 n;
u32 id=M2C_FIELD((u8 *)p+(x+M2C_FIELD((u8 *)p+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_VISIBLE_UNIT);
if(id&&!IsUnitInSight((u16)id))return 0;
p=*gCurrentMap;n=x+M2C_FIELD((u8 *)p+y*2,u16 *,MAP_ROW_OFFSETS);
return (u8)(M2C_FIELD((u8 *)p+(n>>3),u8 *,MAP_CELL_BITMAP_TEAM_A)&(1<<(n&7)))!=0;
}

