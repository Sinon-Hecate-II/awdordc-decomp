/* Split from ov000_021A860C.c; original range 0x021A86DC–0x021A8BE8. */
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
s32 PlayerHasHealthyCounterUnit(void) {
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
s32 i;

void *base = *gCurrentMap;
u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];
for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN; i++) {
BattleMapUnitHead *entry = &((BattleMapUnitHead *)((u8 *)base + MAP_UNIT_RECORDS))[i];
u32 type = entry->kind;
if (type != 0 && type == AI_COUNTER_UNIT_KIND && entry->health >= AI_COUNTER_UNIT_MIN_HEALTH) { return 1; }
}
return 0;
}

/* Count the current player's units of the given kind, whatever AI state they
 * are in (units busy with an action included). */
s32 CountPlayerUnitsOfKindTotal(s32 kind) {
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
s32 count = 0;
s32 i;
void *base = *gCurrentMap;
u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];
for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN; i++) {
BattleMapUnitHead *entry = &((BattleMapUnitHead *)((u8 *)base + MAP_UNIT_RECORDS))[i];
u32 type = entry->kind;
if (type != 0 && type == kind) { count += 1; }
}
return count;
}

/* How many of the current player's units of `kind` have an AI action state
 * other than `aiState`: the AI asks this to find a unit of the kind that is
 * still free (the build code passes 5, the step a freshly built unit waits in). */
s32 CountPlayerUnitsOfKindNotInAiState(s32 kind, s32 aiState) {
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s32 count = 0;
    s32 i;
    void *base = *gCurrentMap;
    u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];
    for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN; i++) {
        BattleMapUnitHead *entry = &((BattleMapUnitHead *)((u8 *)base + MAP_UNIT_RECORDS))[i];
        u32 type = entry->kind;
        if (type != 0 && type == kind && entry->aiState != aiState) { count += 1; }
    }
    return count;
}

/* How many units the current player has of one kind that are not busy with an
 * action (IsMidActionStep): the AI's "do I still have a unit of kind X free?". */
s32 CountPlayerUnitsOfKind(s32 kind) {
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
u8 IsMidActionStep(s32);
s32 count=0,i;
void *base=*gCurrentMap;
/* the player's units are the ids after its base id up to the per-player limit */
u16 start=gPlayerUnitIdBase[M2C_FIELD(base,u16 *,MAP_CURRENT_PLAYER)];
for(i=start+1;i<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+MAP_UNIT_LIMIT+1;i++){
BattleMapUnitHead *unit=&((BattleMapUnitHead *)((u8 *)*gCurrentMap+MAP_UNIT_RECORDS))[i];
u32 unitKind=unit->kind;
if(unitKind!=0&&unitKind==kind&&IsMidActionStep(unit->aiState)==0)count++;
}
return count;
}

/* True while a unit's AI step is the one that carries out its chosen action,
 * i.e. the unit is busy with the attack or the capture it started. */
u8 IsMidActionStep(s32 aiStep) {
    u8 midAction;

    if (aiStep == AI_STEP_ATTACK) {
        return 1U;
    }
    if (aiStep == AI_STEP_CAPTURE) {
        midAction = 1;
    } else {
        midAction = 0;
    }
    return midAction;
}

/* How far the AI's unit can still travel this turn: its remaining fuel divided by
 * the player's movement fuel rate, capped by the unit kind's movement range. */
s32 GetAiUnitMoveRange(BattleMapUnitHead *a) {
    extern void **gCurrentMap;
    s32 GetPlayerFuelRate(s32);
    s32 Divide(s32, s32);
    s32 GetUnitMovement(void *);
    s32 range = Divide(a->fuel, GetPlayerFuelRate(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)));
    if (GetUnitMovement(a) <= range) range = GetUnitMovement(a);
    return range;
}

/* Distance between two map cells, counted in grid steps along x plus grid
 * steps along y (the map's four-way distance). */
s32 ManhattanDistance(s32 x1, s32 y1, s32 x2, s32 y2) {
    s32 total = 0;
    if (x1 - x2 > 0) total += x1 - x2; else total += x2 - x1;
    if (y1 - y2 > 0) total += y1 - y2; else total += y2 - y1;
    return total;
}

/* Difference between the x and y cell distances of two map cells (0 when they
 * are diagonal to each other); the AI destination score adds it below the
 * Manhattan distance, so a diagonal approach wins a distance tie. */
s32 AxisDistanceDifference(s32 x1, s32 y1, s32 x2, s32 y2) {
    s32 dx;
    s32 dy;
    s32 diff;

    dx = x1 - x2;
    if (dx <= 0) {
        dx = x2 - x1;
    }
    dy = y1 - y2;
    if (dy <= 0) {
        dy = y2 - y1;
    }
    diff = dx - dy;
    if (diff <= 0) {
        diff = dy - dx;
    }
    return diff;
}

/* Capture points the unit would add this turn at the tile it stands on: its
 * capture rate for its own position.  Called by WillFinishCaptureThisTurn and
 * GetCaptureTurnsLeft (GetUnitCaptureRateHere is the same helper for
 * WillCaptureCompleteThisTurn). */
s32 GetUnitCaptureRateAtOwnTile(BattleMapUnit *unit) {
    M2C_UNK GetUnitCaptureRate(void *, u8, u8);
    GetUnitCaptureRate(unit, unit->x, unit->y);
}

/* Capture points the unit would add this turn at the tile it stands on: its
 * capture rate for its own position. */
s32 GetUnitCaptureRateHere(BattleMapUnit *unit) {
    M2C_UNK GetUnitCaptureRate(void *, u8, u8);
    GetUnitCaptureRate(unit, unit->x, unit->y);
}

/* Whether `unit` finishes capturing the property it stands on this turn: it must
 * already have capture points, and those plus the capture rate at its tile must
 * reach MAP_UNIT_CAPTURE_COMPLETE. */
u8 WillCaptureCompleteThisTurn(void *unit) {
    u8 result;

    if (!((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 16) >> 27)) return 0;
    if (GetUnitCaptureRateHere(unit) + (s32)((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 16) >> 27) >= MAP_UNIT_CAPTURE_COMPLETE) result = 1;
    else result = 0;
    return result;
}

/* Whether the unit finishes capturing the property it stands on this turn: its
 * capture points plus the capture rate at its tile reach MAP_UNIT_CAPTURE_COMPLETE.
 * A unit with no capture progress is rejected first, unless it belongs to the
 * map's recorded current-player unit block (MAP_CURSOR_OWNER). */
s32 WillFinishCaptureThisTurn(void *unit) {
    extern void **gCurrentMap;
    s32 owner;

    if (unit) {
        if (!unit) owner = 0;
        else owner = ((s32)unit - (s32)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS)) / MAP_UNIT_STRIDE;
        owner = (owner >> 6) + 1;
    } else owner = 0;
    if (M2C_FIELD(*gCurrentMap, u16 *, MAP_CURSOR_OWNER) != owner) {
        if (!((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 16) >> 27)) return 0;
    }
    return GetUnitCaptureRateAtOwnTile(unit) + (s32)((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 16) >> 27) >= MAP_UNIT_CAPTURE_COMPLETE;
}

/* Turns left for `unit` to capture the property it stands on: the unit's HP (the
 * low seven bits of its MAP_UNIT_CAPTURE word) must be nonzero, then its capture
 * points are advanced by its capture rate each turn until they reach
 * MAP_UNIT_CAPTURE_COMPLETE. */
/* Estimate turns to finish capture from current progress. Zero HP returns the capture-completion constant; otherwise use the current tile capture rate. */
s32 GetCaptureTurnsLeft(void *unit){s32 Divide(s32,s32);u32 health;s32 rate,turns,points;health=(u32)(M2C_FIELD(unit,u16 *,MAP_UNIT_CAPTURE)<<25)>>25;if(!health)rate=0;else rate=Divide(health-1,10)+1;turns=0;points=(u32)(M2C_FIELD(unit,u16 *,MAP_UNIT_CAPTURE)<<16)>>27;if(rate<=0)return MAP_UNIT_CAPTURE_COMPLETE;rate=GetUnitCaptureRateAtOwnTile(unit);while(points<MAP_UNIT_CAPTURE_COMPLETE){points+=rate;turns++;}return turns;}

#pragma opt_strength_reduction off
s32 func_ov000_021a8be8(s32 x,s32 y,s32 radius);
#pragma opt_strength_reduction reset
s32 func_ov000_021a8d7c(s32 x,s32 y,s32 radius);

s32 func_ov000_021a8eb0(s32 a,s32 b,s32 c);

/* Whether a unit id (a unit's slot index) belongs to the current player's unit
 * group: its owner-group bits match the base id the map keeps at
 * MAP_UNIT_GROUP_BASE. */
u8 IsCurrentPlayerUnit(s32 unitId);

/* TRUE when a terrain kind (bits 0..4 of the cell's terrain byte) is a property,
 * from headquarters through the missile silo. */
u8 IsPropertyTerrain(s32 terrain);

/* Whether terrain byte `terrain` is a property a unit can capture: a property
 * terrain kind other than the missile silo, which is never captured. */
u8 IsCapturablePropertyTerrain(s32 terrain);

/* Whether terrain kind `terrain` is passable for a unit of kind `unitKind`: look
 * up the unit kind's movement type, then that type's row in the army's movement-
 * cost table, and require a positive cost. */
u8 IsTerrainPassableForUnitKind(s32 unitKind, s32 terrain);

/* Whether a cell's terrain byte names a terrain kind that can produce units. */
u8 IsUnitProductionTerrain(s32 terrain);

/* Whether the player owning cell (x,y) is from another army than the player
 * that owns unit `unitId`.  The cell's terrain owner (the high 3 bits of its
 * terrain byte) is looked up first; an unowned cell is never another army. */
u8 IsCellOwnedByOtherArmy(s32 unitId, s32 x, s32 y);

/* Whether the property on cell (x, y) is owned by the player that owns unit
 * `unitId`: the unit's player number ((unitId >> MAP_UNIT_OWNER_SHIFT) + 1) against
 * the terrain byte's owner bits. */
u8 IsCellOwnedByUnitPlayer(s32 unitId, s32 x, s32 y);

/* Whether the unit standing on cell (x, y) belongs to player `player`: both are
 * compared by their army (nation) id, so allied players count as the same army.
 * False when the cell is empty. */
u8 IsCellUnitOnSameArmy(s32 player,s32 x,s32 y);

/* True for the terrain kinds of the properties the AI treats as repair and
 * resupply points: headquarters, base, airport, port and communications tower.
 * A city (MAP_TERRAIN_CITY, 0x10) does not count. */
s32 IsRepairPropertyKind(s32 terrain);

/* Returns 1 when tile (x, y) holds a property the unit could capture: a capturable
   cell owned by another army, and the unit's kind may capture that terrain. */
s32 IsCaptureTargetAt(void *unit,s32 x,s32 y);

/* Whether tile (x, y) is a property the current team holds and a unit of `kind`
 * may use it: the current team must own the property and the kind's per-terrain
 * capture mask must allow the tile's terrain kind. */
u8 IsPropertyAllowedForKind(s32 kind, s32 x, s32 y);

/* Alternate "unit could capture the property at (x, y)" predicate, checked beside
 * IsCaptureTargetAt by AI targeting.  Constant-false stub in this build (the ROM
 * really is `mov r0, #0`). */
s32 IsCaptureTargetAtAlt(void *unit, s32 x, s32 y);

/* Check whether the terrain at (x, y) is excluded for the specified player. */
s32 IsCellTerrainExcludedForPlayer(s32 player, s32 x, s32 y);

/* Whether the current team can see tile (x, y): a unit standing there must be in
 * sight, and the tile must be marked in the first team's sight bitmap. */
s32 IsCellVisibleToCurrentTeam(s32 x,s32 y);

