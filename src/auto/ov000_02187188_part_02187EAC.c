/* Split from ov000_02187188.c; original range 0x02187EAC–0x02187F7C. */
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
s32 FindReachableProductionTile(s16 *tile) {
    extern void **gCurrentMap;
    u8 *map = *gCurrentMap;
    s32 x;
    s32 y;

    for (y = 0; y < M2C_FIELD(map, u16 *, MAP_HEIGHT); y++) {
        for (x = 0; x < M2C_FIELD(map, u16 *, MAP_WIDTH); x++) {
            if (M2C_FIELD(map + (y << 2), s8 **, MAP_GRID)[x] >= 0 &&
                IsUnitProductionTerrain(M2C_FIELD(M2C_FIELD(map + (y << 1), u16 *, MAP_ROW_OFFSETS) + (map + x), u8 *, MAP_CELL_TERRAIN))) {
                tile[0] = x;
                tile[1] = y;
                return 1;
            }
            map = *gCurrentMap;
        }
    }
    return 0;
}
#pragma opt_strength_reduction reset
