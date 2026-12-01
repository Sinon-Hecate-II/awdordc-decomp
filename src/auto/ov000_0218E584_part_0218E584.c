/* Split from ov000_0218E584.c; original range 0x0218E584–0x0218EDD8. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct UnitKind18e584 { u8 kind:6; u8 flags:2; } UnitKind18e584;


#pragma opt_strength_reduction off
void SelectAiActionTargetInPlace(void) {
M2C_UNK FloodFillUnitRange(s32,s32,s32,s32,s32);
void SetMapCursor(u32,u32,u32,u32,u32);
u8 CanUnitAttackKind();
s32 IsCaptureTargetAt(void*,s32,s32);
s32 IsCaptureTargetAtAlt(void*,s32,s32);
u8 func_ov000_0217a8a0(s16,s16,s32);
void PlanMoveDestination(s32,s32);
void ClearUnitMoveTarget(void);
extern void **gCurrentMap;
extern void *gAiCommandState,*gAiUnitTypeTuning;
extern s8 gTerrainPropertyType[];
s32 bestX,bestY,x,y,best,score,cost;
u8 *selected,*unit;
u16 row;
u8 id;
func_ov000_0218df00();

selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
FloodFillUnitRange(selected[1],selected[2],((UnitKind18e584*)selected)->kind,0x6e,1);
bestY=-1;bestX=bestY;best=bestY+0x8000;

for(y=0;y<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5144);x++){
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
if(cost<0)goto next;
row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
id=(((u8*)*gCurrentMap)+x)[row];
if(id){
if(M2C_FIELD(((u8*)*gCurrentMap),u16*,0x52a8)!=(id&0xc0))goto next;
unit=((u8*)*gCurrentMap)+0x59a4+id*14;
if((((UnitKind18e584*)unit)->kind)!=0x15)goto next;
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if((((UnitKind18e584*)selected)->kind)==0x11)
if(cost<=best){bestX=x;bestY=y;best=score;}
if(cost>((u8*)gAiCommandState)[5])goto next;
if(!CanUnitAttackKind(unit))goto next;
SetMapCursor((s16)x,(s16)y,7,0,0);
}else{
if(!IsCaptureTargetAt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y)){

if(!IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y))goto next;
}
if(!func_ov000_0217a8a0(x,y,((u8*)gAiCommandState)[5]))goto next;

row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
if(M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2d48)>=((u8*)gAiUnitTypeTuning)[2])goto next;
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
score=cost;
if(gTerrainPropertyType[M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x1420)&31])score=cost+((u8*)gAiCommandState)[5];
if(cost<=((u8*)gAiCommandState)[5]){
if(func_ov000_02178778((s16)x,(s16)y)==1)goto next;

row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
if(M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2840)>((u8*)gAiUnitTypeTuning)[1] || M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2d48)>((u8*)gAiUnitTypeTuning)[2])goto next;
if(IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y)==1)score=0;
}
if(score<=best){bestX=x;bestY=y;best=score;}
}
next:
}
}
if(bestX==-1)return;
ClearUnitMoveTarget();

if(M2C_FIELD(((u8*)*gCurrentMap)+bestY*4,s8**,0x52e8)[bestX]<=((u8*)gAiCommandState)[5] && ((u8*)*gCurrentMap)[M2C_FIELD(((u8*)*gCurrentMap)+bestY*2,u16*,0x3758)+bestX]==0){
SetMapCursor((s16)bestX,(s16)bestY,2,0,0);return;
}
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if(IsCaptureTargetAt(selected,selected[1],selected[2])==1 && (M2C_FIELD(gAiCommandState,u16*,8)&0x80)){
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
SetMapCursor(selected[1],selected[2],2,0,0);return;
}
PlanMoveDestination(bestX,bestY);
}
#pragma opt_strength_reduction off
void SelectAiActionTargetAfterMove(void) {
M2C_UNK FloodFillUnitRange(s32,s32,s32,s32,s32);
void SetMapCursor(u32,u32,u32,u32,u32);
u8 CanUnitAttackKind();
s32 IsCaptureTargetAt(void*,s32,s32);
s32 IsCaptureTargetAtAlt(void*,s32,s32);
u8 func_ov000_0217a8a0(s16,s16,s32);
void PlanMoveDestination(s32,s32);
void ClearUnitMoveTarget(void);
extern void **gCurrentMap;
extern void *gAiCommandState,*gAiUnitTypeTuning;
extern s8 gTerrainPropertyType[];
s32 bestY,y,best,score,x,cost,bestX;
s16 buf[2];
u8 *selected,*unit;
u16 row;
u8 id;
s32 FindBestAdjacentTile(s32,s32,s16 *);
void MarkAdjacentCells(s8);
extern u8 gUnitKindStats[];

bestX=-1;bestY=bestX;best=bestX+0x8000;
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
FloodFillUnitRange(selected[1],selected[2],((UnitKind18e584*)selected)->kind,0x6e,1);
MarkAdjacentCells(0x6f);

for(y=0;y<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5144);x++){
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
if(cost<0)goto next;
row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
id=(((u8*)*gCurrentMap)+x)[row];
if(id){
if(M2C_FIELD(((u8*)*gCurrentMap),u16*,0x52a8)!=(id&0xc0))goto next;
unit=((u8*)*gCurrentMap)+0x59a4+id*14;
switch(((UnitKind18e584*)unit)->kind){
case 13:
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if(!gUnitKindStats[((UnitKind18e584*)selected)->kind*112+0x6a])goto next;
if(!(M2C_FIELD(unit,u16*,4)&1))goto next;
if(!FindBestAdjacentTile(x,y,buf))goto next;
if(M2C_FIELD(((u8*)*gCurrentMap)+buf[0]+M2C_FIELD(((u8*)*gCurrentMap)+buf[1]*2,u16*,0x3758),u8*,0x2d48)>=((u8*)gAiUnitTypeTuning)[2])goto next;
SetMapCursor(buf[0],buf[1],2,0,0);goto next;
case 21:break;case 23:goto case23;default:goto next;
}
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if((((UnitKind18e584*)selected)->kind)==0x11)
if(cost<=best){bestX=x;bestY=y;best=score;}
case23:
if(cost>((u8*)gAiCommandState)[5])goto next;
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if(!CanUnitAttackKind(unit,((UnitKind18e584*)selected)->kind))goto next;
SetMapCursor((s16)x,(s16)y,7,0,0);
}else{
if(!IsCaptureTargetAt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y)){

if(!IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y))goto next;
}
if(!func_ov000_0217a8a0(x,y,((u8*)gAiCommandState)[5]))goto next;

row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
if(M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2d48)>=((u8*)gAiUnitTypeTuning)[2])goto next;
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
score=cost;
if(gTerrainPropertyType[M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x1420)&31])score=cost+((u8*)gAiCommandState)[5];
if(IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,(short)y)==1)score=0;
if(score<=best){bestX=x;bestY=y;best=score;}
}
next:
}
}
if(best==0x7fff)return;
ClearUnitMoveTarget();

if(M2C_FIELD(((u8*)*gCurrentMap)+bestY*4,s8**,0x52e8)[bestX]<=((u8*)gAiCommandState)[5] && ((u8*)*gCurrentMap)[M2C_FIELD(((u8*)*gCurrentMap)+bestY*2,u16*,0x3758)+bestX]==0){
SetMapCursor((s16)bestX,(s16)bestY,2,0,0);return;
}
PlanMoveDestination(bestX,bestY);
}
#pragma opt_strength_reduction reset
/* Choose what the AI's acting unit does: fall back to joining a unit when the
 * unit has no action yet, then find the attack or capture target for the action
 * state in its target word (move-then-act, or act from where it stands). */
void SelectAiActionTarget(void);

/* Move-only counterpart of SelectAiActionTarget: when the acting unit has no
 * target yet, fall back to joining a neighbour; then, for units the AI ordered
 * to move, choose the tile the move ends on (an attack or capture target). */
void SelectAiMoveActionTarget(void);

/* AI: builds the cursor unit's move range, scans the map for the reachable
 * enemy it should attack (validated by IsSupplyTargetAt, target flag set, lowest
 * health), resolves a firing tile with FindBestAdjacentTile, then clears the
 * target flag and moves the cursor onto that tile (mode 6). */
void func_ov000_0218ef40(void);

void func_ov000_0218f0ec(void);

/* Keeps a capturing unit on its property: when the unit under the AI cursor is
 * a foot unit that is already capturing, mark the property as taken while the
 * capture needs two or more turns, clear the unit's move target and put the
 * cursor on the unit so the capture action runs. */
void SelectCaptureStayDestination(void);

