/* Split from ov000_0219B3C8.c; original range 0x0219B648–0x0219B848. */
#include "common.h"
#include "battle_map.h"

#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
void func_ov000_0219b3c8(void);
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
/* Chooses the unit a transport (unit kind 19) at (x, y) should pick up: the
 * farthest idle unit it can carry that stands in the area flooded on the AI
 * range layer (a mech, kind 2, is only taken within two tiles). Returns the
 * unit id, or 0 when there is no candidate. */
s32 SelectTransportTarget(s32 actX, s32 actY) {
 void SelectMapLayer(void *); void FloodFillUnitRange(s32,s32,s32,s32,s32);void MarkAdjacentCells(s32);
 s32 CanKindCarryKind(s32,s32); s32 ManhattanDistance(s16,s16,s16,s16);
 extern u8 gAiRangeLayer[],gUnitKindStats[],gMovementCostTable[];
 extern u16 gPlayerUnitIdBase[];
 extern void **gCurrentMap;
 s32 x=actX,y=actY; u16 best=0; s16 result=0; s32 i; void *map; s8 *costs;
 SelectMapLayer(gAiRangeLayer);
 map=*gCurrentMap;
 /* kind 1's movement type selects the infantry cost row */
 costs=M2C_FIELD(gMovementCostTable,s8 **,0x64)+gUnitKindStats[0x82]*32;
 FloodFillUnitRange(x,y,1,3-costs[M2C_FIELD((u8 *)map+(x+M2C_FIELD((u8 *)map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&31],1);
 MarkAdjacentCells(0x6f);
 SelectMapLayer((u8 *)*gCurrentMap+MAP_CELL_ORDER);
 for(i=gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+1;i<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+0x33;i++) {
 u8 *unit=(u8 *)*gCurrentMap+MAP_UNIT_RECORDS+i*MAP_UNIT_STRIDE;
 u32 kind=(u32)(unit[MAP_UNIT_KIND]<<26)>>26;
 if(kind==0)continue;
 if(!CanKindCarryKind(19,kind))continue;
 if(((u32)(unit[MAP_UNIT_AI_STATE]<<28)>>28)!=0)continue;
 if(((s8 *)gAiRangeLayer)[unit[MAP_UNIT_Y]*M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH)+unit[MAP_UNIT_X]]<0)continue;
 if(((u32)(unit[MAP_UNIT_KIND]<<26)>>26)==2 && ManhattanDistance(x,y,unit[MAP_UNIT_X],unit[MAP_UNIT_Y])>2)continue;
 if(best>ManhattanDistance(x,y,unit[MAP_UNIT_X],unit[MAP_UNIT_Y]))continue;
 best=ManhattanDistance(x,y,unit[MAP_UNIT_X],unit[MAP_UNIT_Y]);result=i;
 }return result;
}
