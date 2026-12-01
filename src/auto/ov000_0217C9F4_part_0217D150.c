/* Split from ov000_0217C9F4.c; original range 0x0217D150–0x0217D86C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
extern void **gCurrentMap;
static inline s32 UnitIndexC9f4(void *p) { s32 n; if(p)n=((u8 *)p-((u8 *)*gCurrentMap+0x59a4))/14;else n=0;return n; }
static inline s32 UnitOwnerC9f4(void *p) { if(p)return (UnitIndexC9f4(p)>>6)+1;return 0; }
typedef struct {
unsigned char kind:6, flags0:2;
u8 x,y,pad3[5];
unsigned short targetX:6,targetY:6,field12:2,mode:2;
u8 pad10;
unsigned char field11:5, active:1,field11hi:2;
u8 pad12[2];
} Unit0217d428;
static inline s32 DistanceC9f4(Unit0217d428 *p,s32 x,s32 y) {s32 d=0,t; t=p->x-x;if(t<=0)t=x-p->x;d+=t;t=p->y-y;if(t<=0)t=y-p->y;return d+t;}
typedef struct { u8 pad[3];u8 count;u8 pad4[2]; } Record0217d428;
static inline void SetTarget0217d428(Unit0217d428 *unit,u16 x,u16 y) {
unit->targetX=x;unit->targetY=y;
}

#pragma opt_strength_reduction off
s32 CountThreateningEnemies(Unit0217d428 *unit);
#pragma opt_propagation on
#pragma opt_strength_reduction on
int func_ov000_0217d000(int unitKind, int terrain);

#pragma opt_strength_reduction off
/* Build the selected unit's attack-range overlay around tile (x,y) and scan the map:
   return 1 if the covered cells contain a healthy, direct-attacking friendly unit (not the
   selected one) that can damage the target unit, 0 otherwise. Restores the order layer. */
s32 CanAttackUnitFrom(s32 x,s32 y,u8 *target){
extern void **gCurrentMap;
extern void *gAiCommandState;
extern u8 *gAiUnitTypeTuning;
void SelectMapLayer(void *);
void FloodFillUnitRange(s32,s32,u32,s32,s32);
u8 *candidate;
s32 row,col,map,unitIndex;
u8 *unitsBase;
s32 rowOffset;
u32 threshold;
SelectMapLayer((u8 *)*gCurrentMap+MAP_CELL_SCORE);
FloodFillUnitRange(x,y,((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT),u8 *,0)<<26)>>26),M2C_FIELD(gAiCommandState,u8 *,5),0);
map=(s32)*gCurrentMap;
row=0;
if(row<M2C_FIELD(map,u16 *,MAP_HEIGHT))do {
col=0;
if(col<M2C_FIELD(map,u16 *,MAP_WIDTH))do {
if(M2C_FIELD(M2C_FIELD(map+row*4,s8 **,MAP_GRID),s8 *,col)<0)goto next;
unitsBase=(u8 *)map+MAP_UNIT_RECORDS;
rowOffset=M2C_FIELD(map+row*2,u16 *,MAP_ROW_OFFSETS);
candidate=unitsBase+M2C_FIELD(rowOffset,u8 *,map+col)*14;
if(!((u32)(candidate[0]<<26)>>26)||candidate==M2C_FIELD(map,u8 **,MAP_CURSOR_UNIT))goto next;
unitIndex=candidate ? (candidate-unitsBase)/14:0;
if(!AreUnitIdsOnSameTeam(M2C_FIELD(map,u8 *,MAP_CURSOR_UNIT_ID),unitIndex))goto next;
if(!GetUnitDamagePercent((u32)(candidate[0]<<26)>>26,(u32)(target[0]<<26)>>26))goto next;
if(GetKindAttackClass((u32)(candidate[0]<<26)>>26))goto next;
if(IsFootUnitKind((u32)(candidate[0]<<26)>>26))goto next;
if(((u32)(candidate[0]<<26)>>26)==4)goto next;
if(((u32)(M2C_FIELD(candidate,u16 *,6)<<25)>>25)<60)goto next;
if(M2C_FIELD(candidate,u16 *,4)&1){
map=(s32)*gCurrentMap;
threshold=gAiUnitTypeTuning[2];
rowOffset=M2C_FIELD(map+row*2,u16 *,MAP_ROW_OFFSETS);
if(M2C_FIELD(rowOffset+(map+col),u8 *,0x2d48)<threshold)goto next;
}
SelectMapLayer((u8 *)*gCurrentMap+MAP_CELL_ORDER);
return 1;
next:
map=(s32)*gCurrentMap;
col++;
}while(col<M2C_FIELD(map,u16 *,MAP_WIDTH));
row++;
}while(row<M2C_FIELD(map,u16 *,MAP_HEIGHT));
SelectMapLayer((u8 *)map+MAP_CELL_ORDER);
return 0;
}
#pragma opt_strength_reduction on
/* Capture-order follow-up from SetMapCursor: when the order is a capture, the
 * cursor unit is healthy and the capture will finish this turn, mark the unit
 * as having its AI move target assigned so the AI keeps it on the property. */
void MarkCaptureUnitHasTarget(s32 command) {
    s32 WillFinishCaptureThisTurn(void *);
    extern void **gCurrentMap;
    void *unit;

    if (command != 3) return;
    unit = M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    if (((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_HEALTH) << 25) >> 25) < MAP_UNIT_HEALTH_HEALTHY) return;
    if (WillFinishCaptureThisTurn(unit) != 1) return;
    unit = M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    if (((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_AI_STATE) << 28) >> 28) == 0) {
        M2C_FIELD(unit, u8 *, MAP_UNIT_AI_STATE) |= MAP_UNIT_AI_HAS_TARGET;
    }
}

#pragma push
#pragma opt_strength_reduction off
/* AI: for each active unit of the current player, finds the reachable tile with
 * the lowest influence value, records how many units target it and sets the unit's
 * move target; clears the unit's active flag when the target is within its budget. */
void AssignUnitMoveTargets(void) {
extern void **gCurrentMap;extern u16 gPlayerUnitIdBase[];
s32 IsFootUnitKind(u32);s32 func_ov000_02179b08(void *);void FloodFillUnitRange(s32,s32,u32,s32,s32);
s32 IsPropertyCell(s32,s32);s32 GetAiUnitMoveRange(void *);
s32 unitId,unitOffset,bestX,bestY,bestScore,x,y,value,tileId;Unit0217d428 *unit;u8 *rec;void *p;
unitId=gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16*,0x52a4)]+1;
if(unitId>=gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16*,0x52a4)]+51)return;
unitOffset=unitId*14;do{
unit=(Unit0217d428*)((u8*)*gCurrentMap+0x59a4+unitOffset);
if(unit->kind==0)goto nextUnit;
if(!IsFootUnitKind(unit->kind))goto nextUnit;
if(unit->active==0)goto nextUnit;
value=func_ov000_02179b08(unit);
FloodFillUnitRange(unit->x,unit->y,unit->kind,value,0);
bestY=-1;bestX=-1;bestScore=32767;
for(y=0;y<M2C_FIELD(*gCurrentMap,u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(*gCurrentMap,u16*,0x5144);x++){
p=*gCurrentMap;
if(M2C_FIELD((u8*)p+y*4,s8 **,0x52e8)[x]<0)continue;
if(!IsPropertyCell(x,y))continue;
p=*gCurrentMap;tileId=M2C_FIELD((u8*)p+x+M2C_FIELD((u8*)p+y*2,u16*,0x3758),s8*,0x1928);
if(M2C_FIELD((u8*)p+tileId*6,u8*,0x6c63)!=0)continue;
value=M2C_FIELD((u8*)p+y*4,s8 **,0x52e8)[x];
if(bestScore>=value){bestX=x;bestY=y;bestScore=value;}
}}
if(bestScore==32767)goto nextUnit;
p=*gCurrentMap;tileId=M2C_FIELD((u8*)p+bestX+M2C_FIELD((u8*)p+bestY*2,u16*,0x3758),s8*,0x1928);
((Record0217d428*)((u8*)p+0x6c60))[tileId].count++;
SetTarget0217d428(unit,bestX,bestY);
if(bestScore<=GetAiUnitMoveRange(unit))unit->active=0;
else unit->mode=1;
nextUnit: unitId++;unitOffset+=14;
}while(unitId<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16*,0x52a4)]+51);
}
#pragma opt_strength_reduction off
/* AI action: releases the move targets assigned to the current player's active
 * foot units, decrementing the use count of each targeted property cell. */
void ReleaseUnitMoveTargets(void) {
    extern u16 gPlayerUnitIdBase[];
    s32 IsFootUnitKind(u32);

    register u16 *groupBaseTable = gPlayerUnitIdBase;

    void **mapSlot;
    void *map;
    register s32 unitIndex;
    u16 groupBase;
    register BattleMapUnitHead *unit;
    register s32 unitOffset;
    u8 *property;

    mapSlot = gCurrentMap;
    map = *mapSlot;
    groupBase = groupBaseTable[M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)];
    unitIndex = (s32)groupBase + 1;
    if (unitIndex >= (s32)groupBase + MAP_UNIT_GROUP_SCAN) return;

    unitOffset = unitIndex * MAP_UNIT_STRIDE;

    for (;;) {
        mapSlot = gCurrentMap;
        map = *mapSlot;
        unit = (BattleMapUnitHead *)((u8 *)map + MAP_UNIT_RECORDS + unitOffset);

        if (!unit->kind || !IsFootUnitKind(unit->kind) || !unit->unkB5) goto loopinc;

        {
            u32 targetX = unit->targetX;
            if (targetX != MAP_UNIT_TARGET_NONE) {
                u32 targetY = unit->targetY;
                u16 row = *(u16 *)((u8 *)*gCurrentMap + targetY * 2 + MAP_ROW_OFFSETS);
                s8 cellIndex = *(s8 *)((u8 *)*gCurrentMap + targetX + row + MAP_CELL_PROPERTY_INDEX);
                property = (u8 *)*gCurrentMap + MAP_PROPERTY_CELLS + (s32)cellIndex * MAP_PROPERTY_STRIDE;
            } else {
                u8 y = unit->y;
                u16 row = *(u16 *)((u8 *)*gCurrentMap + (u32)y * 2 + MAP_ROW_OFFSETS);
                s8 cellIndex = *(s8 *)((u8 *)*gCurrentMap + (u32)unit->x + row + MAP_CELL_PROPERTY_INDEX);
                property = (u8 *)*gCurrentMap + MAP_PROPERTY_CELLS + (s32)cellIndex * MAP_PROPERTY_STRIDE;
            }
        }

        if (property[MAP_PROPERTY_COUNT] != 0) property[MAP_PROPERTY_COUNT]--;
        unit->targetX = MAP_UNIT_TARGET_NONE;
        unit->targetY = MAP_UNIT_TARGET_NONE;
        unit->unkB5 = 0;

loopinc:
        mapSlot = gCurrentMap;
        map = *mapSlot;
        unitIndex++;
        unitOffset = unitOffset + MAP_UNIT_STRIDE;
        groupBase = groupBaseTable[M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)];
        if (unitIndex < (s32)groupBase + MAP_UNIT_GROUP_SCAN) continue;
        break;
    }
}
#pragma opt_strength_reduction on
/* Drop the action flag BeginAiTurn raises (bit 3 of the AI command state's
 * flags) once the AI starts picking its units' actions for the turn. */
void ClearAiActionFlags(void) {
    extern void *gAiCommandState;

    M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_FLAGS) =
        (u8)(M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_FLAGS) & ~8);
}
