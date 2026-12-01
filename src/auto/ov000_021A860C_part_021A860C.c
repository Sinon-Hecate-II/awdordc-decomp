/* Split from ov000_021A860C.c; original range 0x021A860C–0x021A86DC. */
#include "common.h"
extern s8 *data_ov000_021b5c54[];

#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma pool_constants off
/* Scan the active enemy players (1–4), skipping empty unit slots and returning immediately on the first naval kind. The retail loop scans IDs base+1 through base+0x32 inclusive. */
s32 EnemyHasSeaUnit(void) {
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(u16, s32);
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    s32 player;
    for (player = 1; player < 5; ++player) {
        if (IsPlayerActive(player) && !IsSameTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), player)) {
            u16 base = gPlayerUnitIdBase[player];
            s32 index = base + 1;
            s32 end = base + MAP_UNIT_GROUP_SCAN;
            BattleMapUnit *units = (BattleMapUnit *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS);
            for (; index < end; ++index) {
                u32 kind = units[index].kind & MAP_UNIT_KIND_MASK;
                if (kind && (gUnitKindStats[kind * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_FLAGS] & UNIT_KIND_FLAGS_SEA)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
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

