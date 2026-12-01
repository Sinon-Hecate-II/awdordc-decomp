/* Split from ov000_02187188.c; original range 0x02187820–0x02187C3C. */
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
void SelectBestMoveCell(void) {
    extern void **gCurrentMap;
    extern u32 gFrameCounter;
    s32 IsAllyUnitAtCell(s16, s16);
    s32 CountAdjacentAccessibleCells(s32, s32);
    void BuildUnitMoveRange(void *);
    void *map;
    void *unit;
    s32 bestX = -1;
    s32 bestY = -1;
    s32 bestVal = 0;
    s32 bestSub = 0x7fff;
    s32 y;
    s32 x;
    s32 score;
    s32 threat;
    s32 adjacent;

    BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT));
    map = *gCurrentMap;
    y = bestVal;
    if (y < M2C_FIELD(map, u16 *, MAP_HEIGHT)) do {
        x = 0;
        if (x < M2C_FIELD(map, u16 *, MAP_WIDTH)) do {
            if (M2C_FIELD(M2C_FIELD(map + y * 4, s8 **, MAP_GRID), s8 *, x) < 0) {
                continue;
            }
            if (IsAllyUnitAtCell((s16)x, (s16)y) != 0) {
                continue;
            }
            map = *gCurrentMap;
            if (M2C_FIELD(map + x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS), s8 *, 0x3250) == 0) {
                continue;
            }
            adjacent = CountAdjacentAccessibleCells(x, y);
            if (adjacent == 0) {
                continue;
            }
            map = *gCurrentMap;
            unit = M2C_FIELD(map, void **, MAP_CURSOR_UNIT);
            score = M2C_FIELD(map + x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS), u8 *, 0x3250);
            if (M2C_FIELD(unit, u8 *, 0xD) != 0 && adjacent >= 2) {
                score |= 0x100;
            }
            if (bestVal > score) {
                continue;
            }
            {
                u8 *cell = (u8 *)map + x;
                threat = M2C_FIELD(cell + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS), u8 *, MAP_CELL_THREAT_DIRECT)
                  + M2C_FIELD(cell + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS), u8 *, MAP_CELL_THREAT_INDIRECT) * 2;
            }
            if (bestVal == score && bestSub < threat) {
                continue;
            }
            if (bestVal == score && bestSub == threat && (gFrameCounter & 1) != 0) {
                continue;
            }
            bestX = x;
            bestY = y;
            bestVal = score;
            bestSub = threat;
        } while (map = *gCurrentMap, ++x < M2C_FIELD(map, u16 *, MAP_WIDTH));
    } while (++y < M2C_FIELD(map, u16 *, MAP_HEIGHT));
    if (bestVal == 0) {
        return;
    }
    func_ov000_02187664(bestX, bestY);
}
#pragma pop

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Pick where the AI's current unit should move: scan every reachable cell and
   take the lowest-cost one, preferring cells whose property flag bit 0x80 is
   set, then hand the choice to PlanMoveDestination. */
void ChooseMoveDestination(void){
 extern u8 *gAiCommandState;
 s32 FloodFillUnitRange();
 s32 CountAdjacentAccessibleCells(s32,s32);
 s32 Divide(s32,s32);
 s32 Modulo(s32,s32);
 void PlanMoveDestination(s32,s32);
 u8 *unit;
 s32 bestX,bestY,bestCost,bestFlag,y,x,flag,cost,mask;
 void *mapBase;
 bestX=-1;bestY=-1;bestCost=32767;bestFlag=0;
 unit=M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT);
 FloodFillUnitRange(unit[1],unit[2],(u32)(unit[0]<<26)>>26,110,1);
 mapBase=*gCurrentMap;
 for(y=0;y<M2C_FIELD(mapBase,u16 *,MAP_HEIGHT);y++){
 for(x=0;x<M2C_FIELD(mapBase,u16 *,MAP_WIDTH);x++,mapBase=*gCurrentMap){
 s32 cellCost=M2C_FIELD(mapBase+y*4,s8 **,MAP_GRID)[x];
 if(cellCost<0 || cellCost<=gAiCommandState[5])continue;
 if(M2C_FIELD(mapBase+x+M2C_FIELD(mapBase+y*2,u16 *,MAP_ROW_OFFSETS),s8 *,0x3250)==0)continue;
 if(!CountAdjacentAccessibleCells(x,y))continue;
 cost=Divide(M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x],gAiCommandState[5])+1;
 if(Modulo(M2C_FIELD(*gCurrentMap+y*4,s8 **,MAP_GRID)[x],gAiCommandState[5])==0)--cost;
 mapBase=*gCurrentMap;
 flag=M2C_FIELD(mapBase+x+M2C_FIELD(mapBase+y*2,u16 *,MAP_ROW_OFFSETS),u8 *,0x3250);
 if(bestCost<cost){
 if(bestFlag&128)continue;
 if(!(flag&128))continue;
 if(bestCost+1<cost)continue;
 }
 mask=bestFlag&128;
 if(!mask && (flag&128)){
 if(bestCost+1>=cost)goto accept;
 continue;
 }
 else if(mask && !(flag&128)){
 if(bestCost-1>cost)goto accept;
 continue;
 }
 {
 if(bestCost<cost)continue;
 if(bestCost==cost && bestFlag>flag)continue;
 }
 accept: bestX=x;bestY=y;bestCost=cost;bestFlag=flag;
 }
 }
 if(bestX==-1)return;
 PlanMoveDestination(bestX,bestY);
}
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
