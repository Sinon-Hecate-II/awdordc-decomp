/* Split from ov000_021A4A98.c; original range 0x021A4E08–0x021A5564. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
extern void **gCurrentMap;
extern u8 gUnitKindFlags[],gUnitKindStats[];
#define MAP (*gCurrentMap)
#define KIND(p) ((u32)((p)[0]<<26)>>26)
#define ROW(y) M2C_FIELD(MAP+(y)*2,u16*,0x3758)
#define CELL(x,y,off) M2C_FIELD(MAP+(x)+ROW(y),u8*,off)
static inline s32 UnitIndexA4e08(u8 *p){return p?((s32)(p-(u8*)(MAP+0x59a4)))/14:0;}
static inline s32 UnitOwnerA4e08(u8 *p){return p?(UnitIndexA4e08(p)>>6)+1:0;}

#pragma push
#pragma opt_strength_reduction off
/* Evaluate whether the target group reached from candidate tile (candidateX,
 * candidateY) is worth capturing: flood its tank movement range and the ring
 * around it, reject impact terrain, bases of another team and enemy foot
 * defenders, then return the current player's foot units there plus one, with
 * bit 8 set when the group also holds a kind-24/25 production site. */
s32 EvaluateAiTargetGroupForCapture(u8 candidateX, u8 candidateY);
#pragma pop

/* Score the capture target the AI would pick: find a city target candidate (type 1)
 * and evaluate the target group that capturing its tile would take.  Returns 0 when
 * there is no such candidate. */
s32 EvaluateCaptureTargetCandidate(void);

#pragma push
#pragma opt_strength_reduction off
s32 func_ov000_021a4e08(s32 cx,s32 cy,s32 kind){
s32 GetUnitMoveRange(s32,u32);void FloodFillUnitRange(s32,s32,s32,s32,s32);
void MarkAdjacentCells(s8);s32 IsUnitOnCurrentTeam(s32);
s32 GetUnitDamagePercent(u32,s32);s32 Divide(s32,s32);
s32 GetUnitMaxAttackRange(s32,u32);s32 IsMobileIndirectUnitKind(u32);
s32 sum,max;u16 saved=M2C_FIELD(MAP,u16*,0x52b6);s32 x,y,minX,minY,maxX,maxY,distance,value;u32 range;
u8 flags=gUnitKindFlags[kind*112];
u16 health;
u8 *unit;
sum=0;max=0;health=0;
if(flags&16){
FloodFillUnitRange(cx,cy,14,GetUnitMoveRange(M2C_FIELD(MAP,u16*,0x52a4),14),1);
for(y=0;y<M2C_FIELD(MAP,u16*,0x5146);y++)for(x=0;x<M2C_FIELD(MAP,u16*,0x5144);x++){
if(M2C_FIELD(MAP+y*4,s8**,0x52e8)[x]<0||!CELL(x,y,0x508)||!IsUnitOnCurrentTeam(CELL(x,y,0)))continue;
{ void *base=MAP; unit=(u8*)(base+0x59a4)+M2C_FIELD(base+x+M2C_FIELD(base+y*2,u16*,0x3758),u8*,0x508)*14; }
if(KIND(unit)==14)health+=(u32)(M2C_FIELD(unit,u16*,6)<<25)>>25;
}}
minX=cx-9;if(minX<0)minX=0;
minY=cy-9;if(minY<0)minY=0;
maxX=M2C_FIELD(MAP,u16*,0x5144)-1;if(cx+9<maxX)maxX=cx+9;
maxY=M2C_FIELD(MAP,u16*,0x5146)-1;if(cy+9<maxY)maxY=cy+9;
for(y=minY;y<=maxY;y++)for(x=minX;x<=maxX;x++){
distance=0;if(cx-x>0)distance+=cx-x;else distance+=x-cx;if(cy-y>0)distance+=cy-y;else distance+=y-cy;
if(distance<1||distance>9||!CELL(x,y,0x508)||IsUnitOnCurrentTeam(CELL(x,y,0))==1)continue;
{ void *base=MAP; unit=(u8*)(base+0x59a4)+M2C_FIELD(base+x+M2C_FIELD(base+y*2,u16*,0x3758),u8*,0x508)*14; }
if(kind==22&&KIND(unit)!=23)continue;
if(health<100&&(KIND(unit)==14||(u8)(KIND(unit)+240)<=1)&&(gUnitKindStats[kind*112+19]&16)){

M2C_FIELD(MAP,u16*,0x52b6)=UnitOwnerA4e08(unit);
FloodFillUnitRange(unit[1],unit[2],KIND(unit),GetUnitMoveRange(UnitOwnerA4e08(unit),KIND(unit)),1);
MarkAdjacentCells(111);
if(M2C_FIELD(MAP+cy*4,s8**,0x52e8)[cx]<0)continue;
value=Divide(((u32)(M2C_FIELD(unit,u16*,6)<<25)>>25)*GetUnitDamagePercent(KIND(unit),kind),100);
if(kind!=14)sum+=value;else if(value>max)max=value;continue;
}
if((((gUnitKindStats[kind*112+19]&16)||kind==22||kind==25)&&KIND(unit)==23)||
((gUnitKindStats[kind*112+19]&16)&&KIND(unit)==6)||
((u32)(kind-20)<=1&&(KIND(unit)==22||KIND(unit)==15||KIND(unit)==17))){

M2C_FIELD(MAP,u16*,0x52b6)=UnitOwnerA4e08(unit);
FloodFillUnitRange(unit[1],unit[2],KIND(unit),GetUnitMoveRange(UnitOwnerA4e08(unit),KIND(unit)),1);
MarkAdjacentCells(111);
if(M2C_FIELD(MAP+cy*4,s8**,0x52e8)[cx]<0)continue;
value=Divide(((u32)(M2C_FIELD(unit,u16*,6)<<25)>>25)*GetUnitDamagePercent(KIND(unit),kind),100);
if(kind==15&&KIND(unit)==6)value>>=1;sum+=value;continue;
}
range=GetUnitMaxAttackRange(UnitOwnerA4e08(unit),KIND(unit));
if(range<=1)continue;
if(range<distance&&!IsMobileIndirectUnitKind(KIND(unit)))continue;
range=gUnitKindStats[KIND(unit)*112+12];if(range<=2)range=2;if(range>distance)continue;
value=Divide(((u32)(M2C_FIELD(unit,u16*,6)<<25)>>25)*GetUnitDamagePercent(KIND(unit),kind),100);
sum+=value;
}
M2C_FIELD(MAP,u16*,0x52b6)=saved;
return sum+max;
}
#pragma pop
#pragma push
#pragma opt_strength_reduction off
/* For one player, marks each of the player's type-22 units with a type-23 marker
 * and outlines its neighbours in the overlay grid, then adds one to the per-cell
 * influence layer across every valid cell unless the acting player already has a
 * type-23 marker on the map. */
void MarkPlayerInfluence(u8 player);
#pragma pop
/* Rebuilds the map's influence score layer: clear the score layer to zero,
 * select the layer the range fills work in, add one point to every cell each
 * other player's kind-22 unit can reach, then restore the player being
 * processed. */
void BuildInfluenceMap(void);

