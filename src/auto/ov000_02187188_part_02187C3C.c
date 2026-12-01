/* Split from ov000_02187188.c; original range 0x02187C3C–0x02187E20. */
#include "common.h"
#include "battle_map.h"
extern void (*gAiPriorityScore)(void);
void AiFootUnitBalanceScore(void);
extern void **gCurrentMap;
extern u32 gFrameCounter;

/* Score a tile as an AI move destination for a unit: -1 when off-map, held by
 * an ally or impassable; otherwise a packed score from the terrain move cost,
 * the indirect threat on the tile and a capture-target bonus. */
s32 MoveDestinationScore(s32 x, s32 y, u8 *unit);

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
void func_ov000_02187c3c(void) {
    extern void **gCurrentMap;
    extern u8 *gAiCommandState;
    s32 FloodFillUnitRange(s32, s32, s32, s32, s32, s32);
    s32 CountAdjacentAccessibleCells(s32, s32);
    s32 Divide(s32, s32);
    s32 Modulo(s32, s32);
    void PlanMoveDestination(s32, s32);

    s32 bestX = -1;
    s32 bestY = -1;
    s32 bestSub = 0x7fff;
    s32 bestVal = 0;
    s32 y, x, score;

    FloodFillUnitRange(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0x1),
                  M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0x2),
                  ((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0x0) << 26) >> 26),
                  0x6e, 1, -1);

    for (y = 0; y < M2C_FIELD(*gCurrentMap, u16 *, 0x5146); y++) {
        for (x = 0; x < M2C_FIELD(*gCurrentMap, u16 *, 0x5144); x++) {
            s32 val;
            if (M2C_FIELD(*gCurrentMap + y * 4, s8 **, 0x52e8)[x] < 0) continue;
            if (M2C_FIELD(*gCurrentMap + y * 4, s8 **, 0x52e8)[x] <= gAiCommandState[5]) continue;
            if (M2C_FIELD(*gCurrentMap + x + M2C_FIELD(*gCurrentMap + y * 2, u16 *, 0x3758), s8 *, 0x3250) == 0) continue;
            if (CountAdjacentAccessibleCells(x, y) == 0) continue;
            val = Divide(M2C_FIELD(*gCurrentMap + y * 4, s8 **, 0x52e8)[x], gAiCommandState[5]) + 1;
            if (Modulo(M2C_FIELD(*gCurrentMap + y * 4, s8 **, 0x52e8)[x], gAiCommandState[5]) == 0) val--;
            if (bestSub < val) continue;
            score = M2C_FIELD(*gCurrentMap + x + M2C_FIELD(*gCurrentMap + y * 2, u16 *, 0x3758), u8 *, 0x3250);
            if (bestSub != val) goto update;
            if (bestVal > score) continue;
        update:
            bestX = x;
            bestY = y;
            bestSub = val;
            bestVal = score;
        }
    }
    if (bestVal == 0) return;
    PlanMoveDestination(bestX, bestY);
}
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
