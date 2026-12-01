/* Split from ov000_0217ACD4.c; original range 0x0217BC34–0x0217BCD4. */
#include "common.h"
#include "battle_map.h"

#pragma scheduling off
/* Expands one neighbour (in direction dir) of the current node of the
 * terrain-cost reachability flood fill: reject the tile when it is off-map or
 * its accumulated terrain cost would exceed the movement limit, return 1 when
 * the goal predicate matches it, otherwise enqueue the new node. */
s32 ExpandCostSearchNode(s32 dir);

s32 RunMoveCostSearch(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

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
s32 CanReachEnemyUnit(s32 x, s32 y, s32 moveType, s32 costLimit) {
    s32 IsEnemyUnitAt();
    s32 RunMoveCostSearch(s32, s32, s32, s32);
    extern s32 (*gMoveSearchGoal)();

    gMoveSearchGoal = IsEnemyUnitAt;
    if (gMoveSearchGoal() == 1) {
        return 1;
    }
    return RunMoveCostSearch(x, y, moveType, costLimit);
}

/* Whether a unit at (x, y) can reach a base tile owned by the current player
 * within `range` movement steps: check the starting tile and then run the
 * move-range search with the owned-base goal. */
s32 CanReachOwnedBase(s32 x, s32 y, s32 range) {
    s32 IsOwnedBaseMoveGoal(s32, s32, s32);
    s32 RunMoveRangeSearch(s32, s32, s32, s32);
    extern s32 (*gMoveSearchGoal)();

    gMoveSearchGoal = IsOwnedBaseMoveGoal;
    if (gMoveSearchGoal(x, y, 0) == 1) {
        return 1;
    }
    return RunMoveRangeSearch(x, y, 0, range);
}
