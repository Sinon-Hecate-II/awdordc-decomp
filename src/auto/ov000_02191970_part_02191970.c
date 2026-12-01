/* Split from ov000_02191970.c; original range 0x02191970–0x02192018. */
#include "common.h"
#include "battle_map.h"
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
extern u8 gAiUnitLoadCounts[];
extern s8 gTerrainPropertyType[];
#define MAP (*gCurrentMap)
#define SEL M2C_FIELD(MAP,void**,0x52d0)
#define KIND(p) ((u32)(M2C_FIELD(p,u8*,0)<<26)>>26)
#define ROW(y) M2C_FIELD(MAP+(y)*2,u16*,0x3758)
#define CELL(x,y,off) M2C_FIELD(MAP+(x)+ROW(y),s8*,off)
#define TILE(x,y) M2C_FIELD(MAP+(x)+ROW(y),u8*,0x1420)

#pragma optimization_level 4
#pragma opt_propagation on
#pragma opt_common_subs on
#pragma opt_strength_reduction off
void func_ov000_02191970(void){
void SelectMapLayer(void*);void FloodFillUnitRange(s32,s32,u32,s32,s32);
s32 GetAiUnitMoveRange(void*);s32 CanKindCarryKind(u32,u32);
s32 GetUnitMoveRange(u32,u32);s32 CanReachProperty(s32,s32,s32);
s32 CanReachAttackableEnemy(s32,s32,u32,s32);
s32 IsAllyUnitAtCell(s16,s16);s32 CanUnitKindStandAt(u32,s32,s32);
s32 IsPropertyCell(s32,s32);s32 IsTerrainOnUnitTeam(u32,u32);
void SetMapCursor(s16,s16,s32,s32,s32);void PlanMoveDestination(s32,s32);
s32 bestX=-1,bestY=-1,candidateX=-1,candidateY=-1;
s32 bestDistance=32767,chosen=0,special,index,offset,limit;
s32 distance,otherDistance,x,y,range,d,temporary;
void *unit;
if(M2C_FIELD(SEL,u8*,12))return;
SelectMapLayer(MAP+0x2338);
FloodFillUnitRange(M2C_FIELD(SEL,u8*,1),M2C_FIELD(SEL,u8*,2),KIND(SEL),110,1);
SelectMapLayer(MAP+0x1e30);
limit=GetAiUnitMoveRange(SEL)+1;
index=gPlayerUnitIdBase[M2C_FIELD(MAP,u16*,0x52a4)]+1;
if(index<gPlayerUnitIdBase[M2C_FIELD(MAP,u16*,0x52a4)]+51){
offset=index*14;
for(;
index<gPlayerUnitIdBase[M2C_FIELD(MAP,u16*,0x52a4)]+51;index++,offset+=14){
unit=MAP+0x59a4+offset;
if(!KIND(unit)||!CanKindCarryKind(KIND(SEL),KIND(unit))||
gAiUnitLoadCounts[index&63]||((u32)(M2C_FIELD(unit,u8*,11)<<24)>>31))continue;
switch(KIND(SEL)){
case 13:if(((u32)(M2C_FIELD(unit,u16*,8)<<16)>>30)==1)break;continue;
case 19:if(((u32)(M2C_FIELD(unit,u16*,8)<<16)>>30)!=0)break;continue;
}
range=GetUnitMoveRange(M2C_FIELD(MAP,u16*,0x52a4),KIND(unit));
{ s32 ux=M2C_FIELD(unit,u8*,1); s32 row=ROW(M2C_FIELD(unit,u8*,2)); d=M2C_FIELD(MAP+ux+row,s8*,0x2338); } special=0;
temporary=limit+range;
if(d<temporary&&(CanReachProperty(M2C_FIELD(unit,u8*,1),M2C_FIELD(unit,u8*,2),range*2-1)==1||
CanReachAttackableEnemy(M2C_FIELD(unit,u8*,1),M2C_FIELD(unit,u8*,2),KIND(unit),range)==1)){special=1;d=temporary;}
if(d>bestDistance+range)continue;
FloodFillUnitRange(M2C_FIELD(unit,u8*,1),M2C_FIELD(unit,u8*,2),KIND(unit),range,1);
distance=32767;otherDistance=32767;
if(((u32)(M2C_FIELD(unit,u16*,8)<<26)>>26)!=63){
SelectMapLayer(MAP+0x3250);
FloodFillUnitRange(M2C_FIELD(SEL,u8*,1),M2C_FIELD(SEL,u8*,2),KIND(SEL),110,0);
SelectMapLayer(MAP+0x1e30);
if(CELL(M2C_FIELD(SEL,u8*,1),M2C_FIELD(SEL,u8*,2),0x3250)<0)continue;
}
for(y=0;y<M2C_FIELD(MAP,u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(MAP,u16*,0x5144);x++){
if(M2C_FIELD(M2C_FIELD(MAP+y*4,s8**,0x52e8),s8*,x)<0||
CELL(x,y,0x2338)<0||IsAllyUnitAtCell(x,y)!=0||
!CanUnitKindStandAt(KIND(SEL),x,y)||IsPropertyCell(x,y)==1)continue;
if(IsTerrainOnUnitTeam(M2C_FIELD(MAP,u8*,0x52d4),TILE(x,y))==1&&gTerrainPropertyType[TILE(x,y)&31]!=0)continue;
d=CELL(x,y,0x2338);
if(((u32)(M2C_FIELD(unit,u16*,8)<<26)>>26)!=63){
temporary=CELL(x,y,0x3250);if(temporary<0)temporary=32767;
if(d<limit&&distance<limit){if(otherDistance>=temporary)goto accept;continue;}
else {if(d<=distance)goto accept;continue;}
}else{temporary=32767;if(d>distance)continue;}
accept: distance=d;otherDistance=temporary;candidateX=x;candidateY=y;
}
}
if(distance!=32767){
bestX=candidateX;bestY=candidateY;chosen=index;
if(special==1){if(bestDistance>limit)bestDistance=limit;}
else bestDistance=CELL(candidateX,candidateY,0x2338);
}
}
}
if(bestX==-1)return;
gAiUnitLoadCounts[chosen&63]++;
if(bestDistance<limit)SetMapCursor(bestX,bestY,2,0,0);
else PlanMoveDestination(bestX,bestY);
}
#pragma opt_strength_reduction off
/* AI destination scan: mark every cell a two-tile infantry move can reach from one
 * of the current player's own kind-0x11 properties, flood the acting unit's whole
 * movement range and, among the reachable marked cells that pass the AI target
 * checks, pick the closest one and plan the move to it. */
void SelectAiPropertyDestination(void);
#pragma opt_strength_reduction reset
