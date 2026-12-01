/* Split from ov000_0217C9F4.c; original range 0x0217C9F4–0x0217D150. */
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
s32 CountThreateningEnemies(Unit0217d428 *unit) {
s32 GetUnitAttackClass(u32);
s32 func_ov000_0217c4c8(void *);
s32 GetUnitMoveRange(s32,u32);
s32 UnitKindMasksOverlap(void *,void *);
s32 IsUnitOnCurrentTeam(s32);
extern u8 gUnitKindStats[],gUnitKindFlags[];
s32 count=0,maxY,minY,maxX,minX,x,y,dx,dy; u32 dist;
u8 *map,*record,*units; s32 id; void *dimensions;
if(GetUnitAttackClass(unit->kind)==1)return func_ov000_0217c4c8(unit);
if(GetUnitAttackClass(unit->kind)!=0)return count;
if(unit->kind==25 && ((u32)(M2C_FIELD(unit,u16*,6)<<21)>>28)==0)return count;
minX=unit->x-GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind);
if(minX<0)minX=0;
else minX=unit->x-GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind);
minY=unit->y-GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind);
if(minY<0)minY=0;
else minY=unit->y-GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind);
dimensions=(u8 *)*gCurrentMap+0x5120;
if(unit->x+GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind)>=M2C_FIELD(dimensions,u16*,0x24)-1)
maxX=M2C_FIELD(*gCurrentMap,u16*,0x5144)-1;
else maxX=unit->x+GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind);
dimensions=(u8 *)*gCurrentMap+0x5120;
if(unit->y+GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind)>=M2C_FIELD(dimensions,u16*,0x26)-1)
maxY=M2C_FIELD(*gCurrentMap,u16*,0x5146)-1;
else maxY=unit->y+GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind);
for(y=minY;y<=maxY;y++){
for(x=minX;x<=maxX;x++){
dx=unit->x-x;if(dx<=0)dx=x-unit->x;
dist=0;
dist=dx+dist;
dy=unit->y-y;if(dy<=0)dy=y-unit->y;
dist+=(u32)dy;
if(dist<0x80000000U){ if((s32)dist>GetUnitMoveRange(UnitOwnerC9f4(unit),unit->kind))continue;
map=*gCurrentMap;
id=map[x+M2C_FIELD(map+y*2,u16*,0x3758)];
if(id && IsUnitOnCurrentTeam(id)){
map=*gCurrentMap;
units=map+0x59a4;
id=map[x+M2C_FIELD(map+y*2,u16*,0x3758)];
record=units+id*14;
if(UnitKindMasksOverlap(record,unit)){
count++;
if(gUnitKindStats[((Unit0217d428 *)record)->kind*112+19]&16)count++;
}
}
}
}
}
if(UnitKindMasksOverlap(M2C_FIELD(*gCurrentMap,void**,0x52d0),unit)==1){
count++;
if(gUnitKindFlags[((Unit0217d428 *)M2C_FIELD(*gCurrentMap,void**,0x52d0))->kind*112]&16)count++;
}
return count;
}
#pragma opt_propagation on
#pragma opt_strength_reduction on
int func_ov000_0217d000(int unitKind, int terrain) {
    switch (terrain & 0x1F) {
    case 0x11:
        switch (unitKind) {
        case 0:
            goto unavailable;
        case 4: case 6: case 7: case 9: case 10: case 11:
        case 15: case 17: case 18: case 20: case 21: case 26:
            return 1;
        }
        break;
    case 0x12:
        switch (unitKind) {
        default:
        case 0:
            goto terrain13;
        case 6: case 12: case 14: case 16: case 17: case 21:
            return 1;
        }
        /* fall through */
    case 0x13:
terrain13:
        switch (unitKind) {
        case 15: case 17: case 18: case 20: case 21: case 22: case 23:
            return 1;
        }
        break;
    }
unavailable:
    return 0;
}

#pragma opt_strength_reduction off
/* Build the selected unit's attack-range overlay around tile (x,y) and scan the map:
   return 1 if the covered cells contain a healthy, direct-attacking friendly unit (not the
   selected one) that can damage the target unit, 0 otherwise. Restores the order layer. */
s32 CanAttackUnitFrom(s32 x,s32 y,u8 *target);
#pragma opt_strength_reduction on
/* Capture-order follow-up from SetMapCursor: when the order is a capture, the
 * cursor unit is healthy and the capture will finish this turn, mark the unit
 * as having its AI move target assigned so the AI keeps it on the property. */
void MarkCaptureUnitHasTarget(s32 command);

#pragma push
#pragma opt_strength_reduction off
/* AI: for each active unit of the current player, finds the reachable tile with
 * the lowest influence value, records how many units target it and sets the unit's
 * move target; clears the unit's active flag when the target is within its budget. */
void AssignUnitMoveTargets(void);
#pragma opt_strength_reduction off
/* AI action: releases the move targets assigned to the current player's active
 * foot units, decrementing the use count of each targeted property cell. */
void ReleaseUnitMoveTargets(void);
#pragma opt_strength_reduction on
/* Drop the action flag BeginAiTurn raises (bit 3 of the AI command state's
 * flags) once the AI starts picking its units' actions for the turn. */
void ClearAiActionFlags(void);
