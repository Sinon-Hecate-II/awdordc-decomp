/* Split from ov000_0217ACD4.c; original range 0x0217B8F0–0x0217BC34. */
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
s32 RunMoveRangeSearch(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ExpandRangeSearchNode(s32);
    s32 GetUnitMoveRange(u16, s32);
    extern s8 gMoveSearchBuffer;
    extern void *gMoveSearchCurrent;
    extern s32 gMoveSearchCount;
    extern void *gMoveSearchWrite;
    extern void *gMoveSearchState;
    extern void **gCurrentMap;
    void *p;
    u8 state;
    {
        u8 *work = gMoveSearchState;
        u8 *out = work + MOVE_SEARCH_QUEUE_A;
        u8 *in = work + MOVE_SEARCH_QUEUE_B;
        s32 empty = 0;
        gMoveSearchCount = empty;
        gMoveSearchCurrent = in;
        gMoveSearchBuffer = empty;
        gMoveSearchWrite = out;
    }
    M2C_FIELD(gMoveSearchState, s16 *, MOVE_SEARCH_COST_LIMIT) = arg3;
    M2C_FIELD(gMoveSearchState, s16 *, MOVE_SEARCH_MOVE_RANGE) = GetUnitMoveRange(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), arg2);
    M2C_FIELD(gMoveSearchState, s8 *, MOVE_SEARCH_MOVEMENT_TYPE) = arg2;
    M2C_FIELD(gMoveSearchWrite, s8 *, 0) = arg0;
    M2C_FIELD(gMoveSearchWrite, s8 *, 1) = arg1;
    M2C_FIELD(gMoveSearchWrite, s8 *, 2) = 1;
    M2C_FIELD(gMoveSearchWrite, s8 *, 3) = 0;
    p = gMoveSearchWrite + 4;
    gMoveSearchWrite = p;
    M2C_FIELD(p, s8 *, 2) = 0;
    for (;;) {
        if (gMoveSearchBuffer == 0) {
            gMoveSearchWrite = gMoveSearchState + MOVE_SEARCH_QUEUE_B;
            gMoveSearchCurrent = gMoveSearchState + MOVE_SEARCH_QUEUE_A;
            gMoveSearchBuffer = 1;
        } else {
            gMoveSearchWrite = gMoveSearchState + MOVE_SEARCH_QUEUE_A;
            gMoveSearchCurrent = gMoveSearchState + MOVE_SEARCH_QUEUE_B;
            gMoveSearchBuffer = 0;
            gMoveSearchCount = 0;
        }
        state = M2C_FIELD(gMoveSearchCurrent, u8 *, 2);
        if (state == 0)
            goto exhausted;
        while (state != 0) {
            switch (state) {
            case 0:
                break;
            case 1:
                if (ExpandRangeSearchNode(2) != 1 &&
                    ExpandRangeSearchNode(3) != 1 &&
                    ExpandRangeSearchNode(4) != 1 &&
                    ExpandRangeSearchNode(5) != 1)
                    goto advance;
                goto found;
            case 2:
                if (ExpandRangeSearchNode(2) != 1 &&
                    ExpandRangeSearchNode(4) != 1 &&
                    ExpandRangeSearchNode(5) != 1)
                    goto advance;
                goto found;
            case 3:
                if (ExpandRangeSearchNode(3) != 1 &&
                    ExpandRangeSearchNode(4) != 1 &&
                    ExpandRangeSearchNode(5) != 1)
                    goto advance;
                goto found;
            case 4:
                if (ExpandRangeSearchNode(2) != 1 &&
                    ExpandRangeSearchNode(3) != 1 &&
                    ExpandRangeSearchNode(4) != 1)
                    goto advance;
                goto found;
            case 5:
                if (ExpandRangeSearchNode(2) != 1 &&
                    ExpandRangeSearchNode(3) != 1 &&
                    ExpandRangeSearchNode(5) != 1)
                    goto advance;
                goto found;
            }
        advance:
            M2C_FIELD(gMoveSearchWrite, s8 *, 2) = 0;
            p = gMoveSearchCurrent + 4;
            gMoveSearchCurrent = p;
            state = M2C_FIELD(p, u8 *, 2);
        }
    }
exhausted:
    M2C_FIELD(gMoveSearchState, s8 *, MOVE_SEARCH_WIDTH) = M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH);
    M2C_FIELD(gMoveSearchState, s8 *, MOVE_SEARCH_HEIGHT) = M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT);
    return 0;
found:
    M2C_FIELD(gMoveSearchState, s8 *, MOVE_SEARCH_WIDTH) = M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH);
    M2C_FIELD(gMoveSearchState, s8 *, MOVE_SEARCH_HEIGHT) = M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT);
    return 1;
}
#pragma pop
/* Whether a unit at (x, y) can reach an enemy-occupied tile with movement type
 * `moveType` and at most `costLimit` movement points: check the starting tile
 * and then run the terrain-cost move search with the enemy-unit goal. */
s32 CanReachEnemyUnit(s32 x, s32 y, s32 moveType, s32 costLimit);

/* Whether a unit at (x, y) can reach a base tile owned by the current player
 * within `range` movement steps: check the starting tile and then run the
 * move-range search with the owned-base goal. */
s32 CanReachOwnedBase(s32 x, s32 y, s32 range);
