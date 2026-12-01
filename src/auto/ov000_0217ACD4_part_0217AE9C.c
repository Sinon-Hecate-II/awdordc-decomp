/* Split from ov000_0217ACD4.c; original range 0x0217AE9C–0x0217B1E8. */
#include "common.h"
#include "battle_map.h"

#pragma scheduling off
/* Expands one neighbour (in direction dir) of the current node of the
 * terrain-cost reachability flood fill: reject the tile when it is off-map or
 * its accumulated terrain cost would exceed the movement limit, return 1 when
 * the goal predicate matches it, otherwise enqueue the new node. */
s32 ExpandCostSearchNode(s32 dir);

s32 RunMoveCostSearch(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void LoadUnitMovementCosts(s32);
    s32 ExpandCostSearchNode(s32);
    s32 GetUnitMoveRange(u16, s32);
    extern s8 gMoveSearchBuffer;
    extern void *gMoveSearchCurrent;
    extern s32 gMoveSearchCount;
    extern void *gMoveSearchWrite;
    extern void *gMoveSearchState;
    extern void **gCurrentMap;
    void *p;
    u8 state;
    gMoveSearchCount = 0;
    gMoveSearchWrite = gMoveSearchState + 0x28;
    gMoveSearchBuffer = 0;
    gMoveSearchCurrent = gMoveSearchState + 0x5A0;
    M2C_FIELD(gMoveSearchState, s16 *, 0x20) = arg3;
    M2C_FIELD(gMoveSearchState, s16 *, 0x22) = GetUnitMoveRange(M2C_FIELD(*gCurrentMap, u16 *, 0x52A4), arg2);
    M2C_FIELD(gMoveSearchState, s8 *, 0x26) = arg2;
    LoadUnitMovementCosts(arg2);
    M2C_FIELD(gMoveSearchWrite, s8 *, 0) = arg0;
    M2C_FIELD(gMoveSearchWrite, s8 *, 1) = arg1;
    M2C_FIELD(gMoveSearchWrite, s8 *, 2) = 1;
    M2C_FIELD(gMoveSearchWrite, s8 *, 3) = 0;
    p = gMoveSearchWrite + 4;
    gMoveSearchWrite = p;
    M2C_FIELD(p, s8 *, 2) = 0;
    for (;;) {
        if (gMoveSearchBuffer == 0) {
            gMoveSearchWrite = gMoveSearchState + 0x5A0;
            gMoveSearchCurrent = gMoveSearchState + 0x28;
            gMoveSearchBuffer = 1;
        } else {
            gMoveSearchWrite = gMoveSearchState + 0x28;
            gMoveSearchCurrent = gMoveSearchState + 0x5A0;
            gMoveSearchBuffer = 0;
            gMoveSearchCount = 0;
        }
        state = M2C_FIELD(gMoveSearchCurrent, u8 *, 2);
        if (state == 0) {
            M2C_FIELD(gMoveSearchState, s8 *, 0x24) = M2C_FIELD(*gCurrentMap, u16 *, 0x5144);
            M2C_FIELD(gMoveSearchState, s8 *, 0x25) = M2C_FIELD(*gCurrentMap, u16 *, 0x5146);
            return 0;
        }
        while (state != 0) {
            switch (state) {
            case 1:
                if (ExpandCostSearchNode(2) == 1) goto found;
                if (ExpandCostSearchNode(3) == 1) goto found;
                if (ExpandCostSearchNode(4) == 1) goto found;
                if (ExpandCostSearchNode(5) == 1) goto found;
                break;
            case 2:
                if (ExpandCostSearchNode(2) == 1) goto found;
                if (ExpandCostSearchNode(4) == 1) goto found;
                if (ExpandCostSearchNode(5) == 1) goto found;
                break;
            case 3:
                if (ExpandCostSearchNode(3) == 1) goto found;
                if (ExpandCostSearchNode(4) == 1) goto found;
                if (ExpandCostSearchNode(5) == 1) goto found;
                break;
            case 4:
                if (ExpandCostSearchNode(2) == 1) goto found;
                if (ExpandCostSearchNode(3) == 1) goto found;
                if (ExpandCostSearchNode(4) == 1) goto found;
                break;
            case 5:
                if (ExpandCostSearchNode(2) == 1) goto found;
                if (ExpandCostSearchNode(3) == 1) goto found;
                if (ExpandCostSearchNode(5) == 1) goto found;
                break;
            }
            M2C_FIELD(gMoveSearchWrite, s8 *, 2) = 0;
            p = gMoveSearchCurrent + 4;
            gMoveSearchCurrent = p;
            state = M2C_FIELD(p, u8 *, 2);
        }
    }
found:
    M2C_FIELD(gMoveSearchState, s8 *, 0x24) = M2C_FIELD(*gCurrentMap, u16 *, 0x5144);
    M2C_FIELD(gMoveSearchState, s8 *, 0x25) = M2C_FIELD(*gCurrentMap, u16 *, 0x5146);
    return 1;
}

/* Expands one neighbour (in direction dir) of the current node of the
 * goal-directed movement search: reject it when the accumulated cost is already
 * over the limit or the tile is off-map, clamp the new cost to 255, and return 1
 * when the goal predicate matches; otherwise enqueue the node. */
s32 ExpandGoalSearchNode(s32 dir);

#pragma opt_common_subs off
s32 func_ov000_0217b3bc(s8 arg0, s8 arg1, s8 arg2, s16 arg3);
#pragma opt_common_subs on
/* Expands one neighbour (in direction dir) of the current node of the uniform
   step range search: enqueue the tile when it is on the map, its terrain is
   passable for the search's movement type, the step count is within the limit
   and it is not the goal tile (which returns 1). */
s32 ExpandRangeSearchNode(s32 dir);

#pragma push
#pragma optimization_level 3
s32 RunMoveRangeSearch(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma pop
/* Whether a unit at (x, y) can reach an enemy-occupied tile with movement type
 * `moveType` and at most `costLimit` movement points: check the starting tile
 * and then run the terrain-cost move search with the enemy-unit goal. */
s32 CanReachEnemyUnit(s32 x, s32 y, s32 moveType, s32 costLimit);

/* Whether a unit at (x, y) can reach a base tile owned by the current player
 * within `range` movement steps: check the starting tile and then run the
 * move-range search with the owned-base goal. */
s32 CanReachOwnedBase(s32 x, s32 y, s32 range);
