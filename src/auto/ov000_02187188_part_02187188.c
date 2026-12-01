/* Split from ov000_02187188.c; original range 0x02187188–0x02187320. */
#include "common.h"
#include "battle_map.h"
extern void (*gAiPriorityScore)(void);
void AiFootUnitBalanceScore(void);
extern void **gCurrentMap;
extern u32 gFrameCounter;

/* Score a tile as an AI move destination for a unit: -1 when off-map, held by
 * an ally or impassable; otherwise a packed score from the terrain move cost,
 * the indirect threat on the tile and a capture-target bonus. */
s32 MoveDestinationScore(s32 x, s32 y, u8 *unit) {
    extern void **gCurrentMap;
    extern u8 gMovementTypeTable[];
    extern s8 gTerrainPropertyType[];
    extern M2C_UNK gMovementCostTable;
    s32 IsAllyUnitAtCell(s16, s16);
    s32 IsTerrainOnUnitTeam(s32, s32);
    s32 GetTerrainDefenseFromStars(s32, s32, s32);
    s32 Divide(s32, s32);
    s32 IsCaptureTargetAt(void *, s32, s32);
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 score = 0;
    s32 indirectThreat;
    void *map;
    s32 terrain, unitKind;

    if (x < 0 || y < 0 || x >= M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH) || y >= M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT)) {
        return -1;
    }
    if (IsAllyUnitAtCell((s16)x, (s16)y)) {
        return -1;
    }
    map = *gCurrentMap;
    unitKind = (u32)(unit[0] << 26) >> 26;
    terrain = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
    if (M2C_FIELD((s8 *)M2C_FIELD(&gMovementCostTable, void **, 0x64) + gMovementTypeTable[unitKind * 0x70] * 32, s8 *, terrain) < 0) {
        return -1;
    }
    indirectThreat = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_THREAT_INDIRECT);
    if (gTerrainPropertyType[terrain] == 0 || IsTerrainOnUnitTeam(M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID), M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_TERRAIN)) == 0) {
        map = *gCurrentMap;
        score += (Divide(GetTerrainDefenseFromStars(M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER), 1, terrain), 10) + 1) << 4;
    }
    score += (0x100 - indirectThreat) << 8;
    if (gTerrainPropertyType[terrain] == 0) {
        if (IsCaptureTargetAt(unit, x, y) == 1) {
            score += 0x10000;
        }
    }
    if (IsCaptureTargetAtAlt(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), x, y) == 1) {
        score += 0x20000;
    }
    return score;
}

s32 func_ov000_02187320(s32 arg0, s32 arg1, void *arg2, void *arg3);

#pragma push
#pragma optimize_for_size on
void func_ov000_02187664(s32 arg0, s32 arg1);
#pragma pop
#pragma push
#pragma optimize_for_size on
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Choose the AI's move destination for the unit under the cursor: build the
 * unit's move range, then scan the reachable cells for the one with the highest
 * range value (a transport that can unload gets a bonus) and the lowest threat,
 * breaking ties by the frame counter, and move the cursor there. */
void SelectBestMoveCell(void);
#pragma pop

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Pick where the AI's current unit should move: scan every reachable cell and
   take the lowest-cost one, preferring cells whose property flag bit 0x80 is
   set, then hand the choice to PlanMoveDestination. */
void ChooseMoveDestination(void);
#pragma pop
void func_ov000_02187c3c(void);
#pragma opt_strength_reduction reset
/* Finish planning the AI's next move: pick the best cell for the unit under the
 * cursor, choose its destination for the foot-unit priority, then run the
 * production move chooser. */
void FinalizeAiProductionMove(void);

#pragma optimization_level 2
u8 AiRangeReachesAssignedMoveTarget(void);
#pragma optimization_level reset
u8 IsUnitProductionTerrain(s32);
#pragma opt_strength_reduction off
/* Find the first map cell that can produce units and is reachable (its MAP_GRID
 * value is not negative).  Writes the cell's x and y to `tile` and returns 1, or
 * returns 0 when no such cell exists. */
s32 FindReachableProductionTile(s16 *tile);
#pragma opt_strength_reduction reset
