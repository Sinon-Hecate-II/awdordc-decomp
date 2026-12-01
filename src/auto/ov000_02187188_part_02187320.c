/* Split from ov000_02187188.c; original range 0x02187320–0x02187820. */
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

s32 func_ov000_02187320(s32 arg0, s32 arg1, void *arg2, void *arg3) {
    s32 MoveDestinationScore(s32, s32, u8 *);
    long noResult = MAP_DESTINATION_NONE;
    s32 x = arg0;
    s32 y = arg1;
    s16 *out = arg2;
    s16 *out2 = arg3;
    s32 rowB;
    s32 offsetB;
    u8 *unitB;
    s32 minX;
    unsigned long offsetA;
    s32 maxY;
    u8 *unitA;
    s32 rowA;
    s32 dir;
    register s32 bestScore, tx, dy0, dy1, ty, maxX;
    void *base;
    s32 score;
    register s32 adx;
    s32 dist;

    dir = M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), u8 *, 0xC);
    if (!dir) return 0;
    offsetA = dir * MAP_UNIT_STRIDE;
    unitA = (u8 *) *gCurrentMap + MAP_UNIT_RECORDS;
    minX = x - 1;
    bestScore = 0;
    *out = (s16) noResult;
    if (minX < 0) minX = 0;
    ty = y - 1;
    if (ty < 0) ty = 0;
    base = *gCurrentMap;
    maxX = M2C_FIELD(base, u16 *, MAP_WIDTH) - 1;
    if (x + 1 < maxX) maxX = x + 1;
    maxY = M2C_FIELD(base, u16 *, MAP_HEIGHT) - 1;
    if (y + 1 < maxY) maxY = y + 1;
    if (ty <= maxY) {
        do {
            tx = minX;
            if (tx <= maxX) {
                do {
                    dy0 = y - ty;
                    dy1 = ty - y;
                    rowA = ty;
                    adx = x - tx;
                    if (adx <= 0) adx = tx - x;
                    dist = 0;
                    dist = adx + dist;
                    if (dy0 > 0) dist = dist + dy0;
                    else dist = dist + dy1;
                    if (dist >= 1 && dist <= 1) {
                        score = MoveDestinationScore(tx, ty, unitA + offsetA);
                        if (score >= bestScore && (score != bestScore || !(gFrameCounter & 1))) {
                            bestScore = score;
                            out[0] = (s16) tx;
                            out[1] = (s16) rowA;
                        }
                    }
                    tx++;
                } while (tx <= maxX);
            }
            ty++;
        } while (ty <= (int)maxY);
    }
    if (out[0] == (s16) noResult) return 0;

    dir = M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), u8 *, 0xD);
    if (dir == 0) return 1;
    offsetB = dir * MAP_UNIT_STRIDE;
    unitB = (u8 *) *gCurrentMap + MAP_UNIT_RECORDS;
    *out2 = (s16) noResult;
    minX = x - 1;
    bestScore = 0;
    if (minX < 0) minX = 0;
    ty = y - 1;
    if (0 > ty) ty = 0;
    base = *gCurrentMap;
    maxX = M2C_FIELD(base, u16 *, MAP_WIDTH) - 1;
    if (x + 1 < maxX) maxX = x + 1;
    maxY = M2C_FIELD(base, u16 *, MAP_HEIGHT) - 1;
    if (y + 1 < maxY) maxY = y + 1;
    if ((s32)ty <= maxY) {
        do {
            tx = minX;
            if (tx <= maxX) {
                do {
                    dy0 = y - ty;
                    dy1 = ty - y;
                    rowB = ty;
                    adx = x - tx;
                    if (0 >= adx) adx = tx - x;
                    dist = 0;
                    dist = adx + dist;
                    if (0 < dy0) dist = dist + dy0;
                    else dist = dist + dy1;
                    if (dist >= 1 && dist <= 1) {
                        if (tx != out[0] || ty != out[1]) {
                            score = MoveDestinationScore(tx, ty, unitB + offsetB);
                            if (score >= bestScore && (score != bestScore || !((s32)gFrameCounter & 1))) {
                                bestScore = score;
                                out2[0] = (s16) tx;
                                out2[1] = (s16) rowB;
                            }
                        }
                    }
                    ++tx;
                } while (maxX >= tx);
            }
            ty++;
        } while (maxY >= ty);
    }
    if (out2[0] == (s16) noResult) return 1;
    return 2;
}

#pragma push
#pragma optimize_for_size on
void func_ov000_02187664(s32 arg0, s32 arg1) {
    extern void **gCurrentMap;
    s32 func_ov000_02187320(s32, s32, void *, void *);
    s32 GetAiCargoDropDirection(s32, s32, s32, s32);
    s32 TryUnitAiActions(s32, s32);
    void SetMapCursor(s32, s32, s32, s32, s32);
    s32 IsFootUnitKind(u32);

    s16 pos1[2];
    s16 pos2[2];
    s32 t;
    u8 *unitC;
    u8 *unitD;

    s32 r = func_ov000_02187320(arg0, arg1, pos1, pos2);
    if (r == 0) return;
    t = GetAiCargoDropDirection(arg0, arg1, pos1[0], pos1[1]);
    if (r >= 2) {
    if (TryUnitAiActions(arg0, arg1) == 1) {
        r = GetAiCargoDropDirection(arg0, arg1, pos2[0], pos2[1]);
        SetMapCursor((s16)arg0, (s16)arg1, 8, (u8)t, (u8)r);
    } else {
    unitC = (u8 *)*gCurrentMap + 0x59A4 + M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52D0), u8 *, 0xC) * 0xE;
    if (!IsFootUnitKind((u32)(unitC[0] << 26) >> 26) && ((u32)(unitC[0] << 26) >> 26) != 0x0D && ((u32)(unitC[11] << 28) >> 28) < 6) {
    unitD = (u8 *)*gCurrentMap + 0x59A4 + M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52D0), u8 *, 0xD) * 0xE;
    if (!IsFootUnitKind((u32)(unitD[0] << 26) >> 26) && ((u32)(unitD[0] << 26) >> 26) != 0x0D && ((u32)(unitD[11] << 28) >> 28) < 6) {
    unitD[11] = (unitD[11] & 0xF0) | ((u32)(unitC[11] << 28) >> 28);
    SetMapCursor((s16)arg0, (s16)arg1, 8, t & 0xff, 0);
    }
    }
    }
    }
}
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
