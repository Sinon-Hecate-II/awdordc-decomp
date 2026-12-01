/* Split from ov000_02194AB8.c; original range 0x02194AB8–0x021954A4. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind1955;

#pragma opt_strength_reduction off
#pragma opt_common_subs on
#pragma opt_instruction_scheduling off
int FindEnemyUnitAttackPosition(short *arg0) {
void GetAiUnitRange(void);
void BuildAiUnitThreatRange(void);
s32 GetUnitAttackClass(s32);
s32 GetUnitAttackRangeMax(void *);
s32 IsPlayerActive(s32);
s32 IsSameTeam(s32,s32);
s32 IsUnitVisibleAtCell(s32,s32,s32,s32);
s32 IsUnitInSight(u16);
s32 GetSubmergedAttackDamage(s32,s32,s32);
s32 GetAttackDamage(s32,s32,s32);
s32 IsFootUnitKind(s32);
s32 IsTerrainOnUnitTeam(s32,s32);
s32 func_ov000_0217d000(s32,s32);
void BuildUnitMoveRangeBlockingUnits(void *);
void MarkAdjacentCells(s32);
s32 GetAiUnitMoveRange(void *);
s32 FindAttackPosition(s16 *);
s32 RandomIntRange(s32,s32);
extern void **gCurrentMap;
extern void *gAiCommandState;
extern u16 gPlayerUnitIdBase[];
extern u8 gUnitKindStats[];
s32 high=0x7fff,mid=0x7fff,low=0x7fff;
s16 posHigh[2];
s32 a;
volatile u16 posMid[2],posLow[2];
s32 offset;
s32 threshold,team,cost,id,kind,value,y,x,terrain,index,yy,xx,x0,y0,x1,y1,sum,delta;
u8 *map,*unit,*selected;
GetAiUnitRange();
BuildAiUnitThreatRange();
if(!(M2C_FIELD(gAiCommandState,u16 *,8)&32)&&GetUnitAttackClass((*(UnitKind1955 **)((u8 *)*gCurrentMap+0x52d0))->kind)==1){
threshold=GetUnitAttackRangeMax(M2C_FIELD(*gCurrentMap,void **,0x52d0))+M2C_FIELD(gAiCommandState,u8 *,5);
}else threshold=0;
for(team=1;team<5;team++){
if(!IsPlayerActive(team))continue;
if(IsSameTeam(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),team)==1)continue;
id=gPlayerUnitIdBase[team]+1;
if(id<gPlayerUnitIdBase[team]+51){
offset=id*14;
for(;;){
map=*gCurrentMap;unit=(map+0x59a4)+offset;
kind=((UnitKind1955 *)unit)->kind;
if(!kind)goto next_unit;
if(M2C_FIELD(unit,u16 *,4)&8)goto next_unit;
x=unit[1];y=unit[2];
if(M2C_FIELD(map+(y)*4,s8 **,0x52e8)[x]<0)goto next_unit;
if(!((u32)(unit[11]<<25)>>31)&&!IsUnitVisibleAtCell(M2C_FIELD(map,u16 *,0x52a4),kind,x,y))goto next_unit;
if(((UnitKind1955 *)unit)->kind==22&&(*(UnitKind1955 **)((u8 *)*gCurrentMap+0x52d0))->kind!=23&&!IsUnitInSight((u16)id))goto next_unit;
if(M2C_FIELD(unit,u16 *,4)&32){
if(!GetSubmergedAttackDamage((*(UnitKind1955 **)((u8 *)*gCurrentMap+0x52d0))->kind,((UnitKind1955 *)unit)->kind,0))goto next_unit;
}
kind=(*(UnitKind1955 **)((u8 *)*gCurrentMap+0x52d0))->kind;
if(kind==21)value=GetAttackDamage(17,((UnitKind1955 *)unit)->kind,0);else value=GetAttackDamage(kind,((UnitKind1955 *)unit)->kind,0);
map=*gCurrentMap;
cost=M2C_FIELD(map+(unit[2])*4,s8 **,0x52e8)[unit[1]];
kind=(*(UnitKind1955 **)(map+0x52d0))->kind;
if(kind==23&&((UnitKind1955 *)unit)->kind==22)cost>>=2;
if(kind==16){if(gUnitKindStats[((UnitKind1955 *)unit)->kind*112+19]&16)value<<=1;else value>>=1;}
if(value<20){
if(!IsFootUnitKind(kind))goto next_unit;
if(low<=threshold){if(cost>threshold||cost<low)goto next_unit;}else if(cost>low)goto next_unit;
low=cost;posLow[0]=unit[1];posLow[1]=unit[2];
}else if(value<50){
if(mid<=threshold){if(cost>threshold||cost<mid)goto next_unit;}else if(cost>mid)goto next_unit;
posMid[0]=unit[1];posMid[1]=unit[2];mid=cost;
}else{
if(high<=threshold){if(cost>threshold||cost<high)goto next_unit;}else if(cost>high)goto next_unit;
posHigh[0]=unit[1];posHigh[1]=unit[2];high=cost;
}
next_unit:
++id;
offset+=14;
if(id>=gPlayerUnitIdBase[team]+51)break;
}}}
map=*gCurrentMap;
index=M2C_FIELD(map+(posHigh[1])*2,u16 *,0x3758)+posHigh[0];
id=M2C_FIELD(map+index,u8 *,0x508);
if(!id||((UnitKind1955 *)(map+0x59a4+id*14))->kind!=22||(*(UnitKind1955 **)(map+0x52d0))->kind!=23){
for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,0x5146);y++){
for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,0x5144);x++){
map=*gCurrentMap;
if(M2C_FIELD(map+(y)*4,s8 **,0x52e8)[x]<0)continue;
index=M2C_FIELD(map+(y)*2,u16 *,0x3758);
terrain=map[index+x+0x1420];
if(!(terrain&224))continue;
if(IsTerrainOnUnitTeam(M2C_FIELD(map,s16 *,0x52a8),terrain&255)==1)continue;
if(!func_ov000_0217d000((*(UnitKind1955 **)((u8 *)*gCurrentMap+0x52d0))->kind,terrain))continue;
map=*gCurrentMap;
if(high<=threshold){cost=M2C_FIELD(map+(y)*4,s8 **,0x52e8)[x];if(cost>threshold||cost<high)continue;}
else {if(M2C_FIELD(map+0x52e8,s8 ***,0)[y][x]>high)continue;}
posHigh[0]=x;posHigh[1]=y;
high=M2C_FIELD(*gCurrentMap+(y)*4,s8 **,0x52e8)[x];
}}}
if(high==0x7fff){if(mid==0x7fff){if(low==0x7fff)return 0;posHigh[0]=posLow[0];posHigh[1]=posLow[1];}
else{posHigh[0]=posMid[0];posHigh[1]=posMid[1];}}
map=*gCurrentMap;selected=M2C_FIELD(map,u8 **,0x52d0);
if(((UnitKind1955 *)selected)->kind==23){
index=M2C_FIELD(map+(posHigh[1])*2,u16 *,0x3758)+posHigh[0];id=M2C_FIELD(map+index,u8 *,0x508);
if(id){
unit=map+0x59a4+id*14;
if(!((u32)(unit[11]<<25)>>31)&&((UnitKind1955 *)unit)->kind==22&&(M2C_FIELD(unit,u16 *,4)&32)&&!(M2C_FIELD(unit,u16 *,4)&64)){
BuildUnitMoveRangeBlockingUnits(selected);MarkAdjacentCells(111);
map=*gCurrentMap;x=posHigh[0];y=posHigh[1];
high=M2C_FIELD(map+(y)*4,s8 **,0x52e8)[x];
if(high>=0){
if(high>110){
x0=x-1;if(x0<0)x0=0;y0=y-1;if(y0<0)y0=0;
x1=M2C_FIELD(map,u16 *,0x5144)-1;if(x+1<x1)x1=x+1;
y1=M2C_FIELD(map,u16 *,0x5146)-1;if(y+1<y1)y1=y+1;high=-1;
for(yy=y0;yy<=y1;yy++){for(xx=x0;xx<=x1;xx++){
sum=0;delta=x-xx;if(delta>0)sum+=delta;else sum+=xx-x;
delta=y-yy;if(delta>0)sum+=delta;else sum+=yy-y;
if(sum<1)continue;if(sum>1)continue;
{cost=M2C_FIELD(*gCurrentMap+(yy)*4,s8 **,0x52e8)[xx];
if(cost>=0&&cost<=110){if(cost < high)continue;high=cost;}}
}}
if(high==-1)high=GetAiUnitMoveRange(M2C_FIELD(map,void **,0x52d0));
}
map=*gCurrentMap;x=posHigh[0];y=posHigh[1];
x0=x-3;if(x0<0)x0=0;
x1=M2C_FIELD(map,u16 *,0x5144)-1;
y0=y-3;if(y0<0)y0=0;
if(x+3<x1)x1=x+3;
y1=M2C_FIELD(map,u16 *,0x5146)-1;if(y+3<y1)y1=y+3;
sum=1;
for(yy=y0;yy<=y1;yy++)for(xx=x0;xx<=x1;xx++){
value=0;delta=x-xx;if(delta>0)value+=delta;else value+=xx-x;
delta=y-yy;if(delta>0)value+=delta;else value+=yy-y;
if(value<1||value>3)continue;
cost=M2C_FIELD(*gCurrentMap+(yy)*4,s8 **,0x52e8)[xx];
if(cost<0||cost>110)continue;
if(cost>=high)sum++;
}
sum=RandomIntRange(0,sum-1);
if(sum){
map=*gCurrentMap;x=posHigh[0];y=posHigh[1];
x0=x-3;if(x0<0)x0=0;
x1=M2C_FIELD(map,u16 *,0x5144)-1;
y0=y-3;if(y0<0)y0=0;
if(x+3<x1)x1=x+3;
y1=M2C_FIELD(map,u16 *,0x5146)-1;if(y+3<y1)y1=y+3;
for(yy=y0;yy<=y1;yy++)for(xx=x0;xx<=x1;xx++){
value=0;delta=x-xx;if(delta>0)value+=delta;else value+=xx-x;
delta=y-yy;if(delta>0)value+=delta;else value+=yy-y;
if(value<1||value>3)continue;
cost=M2C_FIELD(*gCurrentMap+(yy)*4,s8 **,0x52e8)[xx];
if(cost<0||cost>110||cost<high)continue;
if(--sum==0){posHigh[0]=xx;posHigh[1]=yy;goto finish;}
}
}

}
}
}
}
finish:
if(!FindAttackPosition(posHigh))return 0;
arg0[0]=posHigh[0];arg0[1]=posHigh[1];return 1;
}
#pragma opt_instruction_scheduling reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Pick a destination from which the AI's current unit can attack an enemy unit
 * and plan the move there. */
void PlanEnemyUnitAttackDestination(void);

/* Plan an attack on the enemy HQ: refresh the current unit's move range and
 * threat map, pick a destination next to the enemy HQ, and confirm the unit can
 * attack from there; on success writes the position to outPos and returns 1. */
s32 FindEnemyHqAttackPositionAlt(s16 *outPos);

/* Plan an attack on the enemy HQ by the alternative picker: find a position
 * from which the enemy HQ can be attacked, drop it when the acting unit may not
 * end its move there, and otherwise plan the unit's move to that position. */
void PlanEnemyHqAttackDestinationAlt(void);

#pragma opt_strength_reduction off
s32 SelectCapturablePropertyDestination(s16 *out);
#pragma opt_strength_reduction reset
/* Plan the AI's current unit move to a capturable property: pick the destination
 * and, when the unit may not end its move there, plan the move to it. */
void PlanCapturablePropertyDestination(void);

#pragma opt_strength_reduction off
/* Picks a destination tile for an AI unit that should fall back to a friendly
 * property: among reachable tiles owned by the current player it takes the one
 * with the lowest movement cost, avoiding indirect-attack threat for indirect
 * attackers. Returns the tile in `out` (0 if none was found). */
s32 SelectPropertyDestination(s16 *out);
#pragma opt_strength_reduction reset

