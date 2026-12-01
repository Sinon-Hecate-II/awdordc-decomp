/* Split from ov000_0217ACD4.c; original range 0x0217B708–0x0217B8F0. */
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
s32 ExpandRangeSearchNode(s32 dir) {
extern void *gMoveSearchCurrent,*gMoveSearchState,*gMoveSearchWrite;extern s32 gMoveSearchCount;extern void **gCurrentMap;extern s32 (*gMoveSearchGoal)();
u8 *p;void *map;s32 x,y,w,h,c,limit;
M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH)=M2C_FIELD(gMoveSearchCurrent,u8 *,0);
M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT)=M2C_FIELD(gMoveSearchCurrent,u8 *,1);
switch((u32)dir){case 0:case 1:break;case 2:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT)--;break;case 3:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT)++;break;case 4:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH)--;break;case 5:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH)++;break;default:break;}
if(gMoveSearchCount>=MOVE_SEARCH_QUEUE_MAX)return 0;
map=*gCurrentMap;p=gMoveSearchState;
x=p[MOVE_SEARCH_WIDTH];w=M2C_FIELD(map,u16 *,MAP_WIDTH);if(x<w){y=p[MOVE_SEARCH_HEIGHT];h=M2C_FIELD(map,u16 *,MAP_HEIGHT);if(y<h)goto valid;}return 0;valid:;
if(!IsTerrainPassableForUnitKind(2,M2C_FIELD((u8 *)map+(x+M2C_FIELD((u8 *)map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&31))return 0;
c=M2C_FIELD(gMoveSearchCurrent,u8 *,3)+1;p=gMoveSearchState;limit=M2C_FIELD(p,s16 *,MOVE_SEARCH_COST_LIMIT);
if(c>limit)return 0;
if(gMoveSearchGoal(p[MOVE_SEARCH_WIDTH],p[MOVE_SEARCH_HEIGHT],p[MOVE_SEARCH_MOVEMENT_TYPE])==1)return 1;
M2C_FIELD(gMoveSearchWrite,u8 *,0)=M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH);
M2C_FIELD(gMoveSearchWrite,u8 *,1)=M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT);
M2C_FIELD(gMoveSearchWrite,u8 *,2)=dir;
M2C_FIELD(gMoveSearchWrite,u8 *,3)=c;
gMoveSearchWrite+=4;gMoveSearchCount++;return 0;
}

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
