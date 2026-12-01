/* Split from ov000_02179E48.c; original range 0x02179E48–0x0217A59C. */
#include "common.h"
#include "battle_map.h"
static inline s32 MapSearchDistance(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 distance = 0;
    if (x0 - x1 > 0) distance += x0 - x1;
    else distance += x1 - x0;
    if (y0 - y1 > 0) distance += y0 - y1;
    else distance += y1 - y0;
    return distance;
}

#pragma opt_strength_reduction off
/* Moves `pos` to the nearest free tile inside the selected unit's attack ring
 * (closer tiles win, then cheaper terrain); returns 0 when no tile is found.
 * Direct-only and non-attacking units leave the position unchanged. */
s32 FindAttackPosition(void *pos){
extern void **gCurrentMap;
extern u8 gUnitMinAttackRange;
s32 GetUnitAttackClass(s32);
u16 GetUnitMoveRange(u16,s32);
s32 GetUnitMaxAttackRange(u16,u32);
s32 bestX,bestY,scanValue,minRange,maxRange,bestDist;
s32 x,dist,dy,targetX,y,maxX,targetY,minX,maxY,negDy;
void **mapSlot;
void *map;
if(GetUnitAttackClass((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT),u8 *,0)<<26)>>26)!=UNIT_ATTACK_INDIRECT){
if(((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT),u8 *,0)<<26)>>26)!=21)return 1;
}
dist=0;
bestY=9999;bestX=bestY;
map=*gCurrentMap;
scanValue=(u32)(M2C_FIELD(M2C_FIELD(map,u8 **,MAP_CURSOR_UNIT),u8 *,0)<<26)>>26;
if(scanValue==21){
minRange=0;
maxRange=GetUnitMoveRange(M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER),17)+1;
}else{
minRange=M2C_FIELD(&gUnitMinAttackRange,u8 *,scanValue*112);
maxRange=GetUnitMaxAttackRange(M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER),scanValue);
}
bestDist=maxRange+1;
targetX=M2C_FIELD(pos,s16 *,0);
minX=targetX-maxRange;if(minX<0)minX=0;
targetY=M2C_FIELD(pos,s16 *,2);
y=targetY-maxRange;if(y<0)y=0;
mapSlot=gCurrentMap;
map=*mapSlot;
maxX=M2C_FIELD(map,u16 *,MAP_WIDTH)-1;
if(targetX+maxRange<maxX)maxX=targetX+maxRange;
maxY=M2C_FIELD(map,u16 *,MAP_HEIGHT)-1;
if(targetY+maxRange<maxY)maxY=targetY+maxRange;
if(y<=maxY)do {
x=minX;
if(x<=maxX)do {
dist=0;
if(targetX-x>0)dist+=targetX-x;else dist+=x-targetX;
dy=targetY-y;negDy=y-targetY;
if(dy>0)dist+=dy;else dist+=negDy;
if(dist>=minRange && dist<=maxRange && dist<=bestDist){
map=*mapSlot;
scanValue=M2C_FIELD(M2C_FIELD((u8 *)map+y*4,s8 **,MAP_GRID),s8 *,x);
if(scanValue<0||scanValue>110)goto next;
if(bestX!=9999 && dist==bestDist){
if(scanValue>M2C_FIELD(M2C_FIELD((u8 *)map+bestY*4,s8 **,MAP_GRID),s8 *,bestX))goto next;
}
bestDist=dist;bestX=x;bestY=y;
}
next:
x++;
}while(x<=maxX);
y++;
}while(y<=maxY);
if(bestX==9999)return 0;
M2C_FIELD(pos,s16 *,0)=bestX;
M2C_FIELD(pos,s16 *,2)=bestY;
return 1;
}
#pragma opt_strength_reduction off
/* True when a friendly unit within 4 tiles of the target would damage it better than the selected unit. */
s32 HasBetterAttackerNearby(void *target) {
extern void **gCurrentMap;
extern u8 gUnitKindFlags[],gUnitKindStats[];
s32 GetUnitAttackClass(s32);s32 IsCurrentPlayerUnit(s32);s32 GetAttackDamage(s32,s32,s32);
u8 *p=target,*map=*gCurrentMap,*sel,*unit;
s32 kind,tileX,tileY,minX,minY,maxX,maxY,cellX;
u32 ck;
s32 cellY,distance,selectedDamage,candidateDamage;
sel=M2C_FIELD(map,u8 **,0x52d0);
kind=(u32)(sel[0]<<26)>>26;
if(!(gUnitKindFlags[kind*112]&0x27))return 0;
if(GetUnitAttackClass(kind))return 0;
map=*gCurrentMap;
if(!M2C_FIELD(map,s16 *,0x6ee6))return 0;
if(M2C_FIELD(map,s16 *,0x6ef2)>=30)goto done;
tileX=p[1];tileY=p[2];minX=tileX-4;if(minX<0)minX=0;
minY=tileY-4;if(minY<0)minY=0;
maxX=M2C_FIELD(map,u16 *,0x5144)-1;if(tileX+4<maxX)maxX=tileX+4;
maxY=M2C_FIELD(map,u16 *,0x5146)-1;if(tileY+4<maxY)maxY=tileY+4;
for(cellY=minY;cellY<=maxY;cellY++)for(cellX=minX;cellX<=maxX;cellX++){
distance=0;
if(p[1]-cellX>0)distance+=p[1]-cellX;else distance+=cellX-p[1];
if(p[2]-cellY>0)distance+=p[2]-cellY;else distance+=cellY-p[2];
if(distance<0||distance>4)continue;
map=*gCurrentMap;
kind=M2C_FIELD(map+cellX+M2C_FIELD(map+cellY*2,u16 *,0x3758),u8 *,0);
if(!kind)continue;
if(!IsCurrentPlayerUnit(kind))continue;
map=*gCurrentMap;sel=M2C_FIELD(map,u8 **,0x52d0);
if(cellX==sel[1]&&cellY==sel[2])continue;
unit=map+0x59a4+kind*14;
if(GetUnitAttackClass((u32)(unit[0]<<26)>>26)==1)continue;
ck=(u32)(unit[0]<<26)>>26;
if(gUnitKindStats[ck*112+19]&16)continue;
if(M2C_FIELD(unit,u16 *,4)&1)continue;
if(ck==0)continue;
if((u32)(M2C_FIELD(unit,u16 *,6)<<16)>>27)continue;
map=*gCurrentMap;sel=M2C_FIELD(map,u8 **,0x52d0);
selectedDamage=GetAttackDamage((u32)(sel[0]<<26)>>26,(u32)(p[0]<<26)>>26,0);
candidateDamage=GetAttackDamage(ck,(u32)(p[0]<<26)>>26,0);
map=*gCurrentMap;sel=M2C_FIELD(map,u8 **,0x52d0);
if((s32)((u32)(M2C_FIELD(sel,u16 *,6)<<25)>>25)*selectedDamage+2000 < (s32)((u32)(M2C_FIELD(unit,u16 *,6)<<25)>>25)*candidateDamage)return 1;
}
done:return 0;
}
#pragma opt_strength_reduction reset
/* Expand one neighbour (in direction dir) of the current node of the movement
 * flood fill: enqueue the tile when it is on the map, within the cost limit and
 * cheaper than the tile was reached before. */
void ExpandMoveSearchNode(s32 dir) {
extern void *gMoveSearchCurrent,*gMoveSearchState,*gMoveSearchWrite;
extern void *gMoveSearchCount;
extern void **gCurrentMap;
u8 *p,*prev;
s32 c,x,y;
void *map;
s32 w,h,limit,cost,steps,total;
s8 *row;
M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH)=M2C_FIELD(gMoveSearchCurrent,u8 *,0);
M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT)=M2C_FIELD(gMoveSearchCurrent,u8 *,1);
switch((u32)dir){case 0:case 1:break;case 2:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT)--;break;case 3:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT)++;break;case 4:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH)--;break;case 5:M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH)++;break;default:break;}
if((s32)gMoveSearchCount>=MOVE_SEARCH_QUEUE_MAX)return;
map=*gCurrentMap;p=gMoveSearchState;
x=p[MOVE_SEARCH_WIDTH];w=M2C_FIELD(map,u16 *,MAP_WIDTH);if(x<w){y=p[MOVE_SEARCH_HEIGHT];h=M2C_FIELD(map,u16 *,MAP_HEIGHT);if(y<h)goto valid;}return;valid:;
limit=M2C_FIELD(p,s16 *,MOVE_SEARCH_COST_LIMIT);
cost=p[M2C_FIELD((u8 *)map+(x+M2C_FIELD((u8 *)map+y*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_TERRAIN)&31];
prev=gMoveSearchCurrent;
c=prev[3]+cost;
if(c>limit)return;
limit=M2C_FIELD(p,s16 *,MOVE_SEARCH_MOVE_RANGE);
steps=M2C_FIELD((u8 *)map+(prev[0]+M2C_FIELD((u8 *)map+prev[1]*2,u16 *,MAP_ROW_OFFSETS)),s8 *,MAP_CELL_SCORE);
total=(s16)limit*(s16)steps;
if(total<c){c=total+cost;steps++;}
row=M2C_FIELD((u8 *)map+y*4,s8 **,MAP_GRID);
if(row[x]<=c && row[x]>=0)return;
row[x]=c;
map=*gCurrentMap;p=gMoveSearchState;
M2C_FIELD((u8 *)map+(p[MOVE_SEARCH_WIDTH]+M2C_FIELD((u8 *)map+p[MOVE_SEARCH_HEIGHT]*2,u16 *,MAP_ROW_OFFSETS)),u8 *,MAP_CELL_SCORE)=steps;
M2C_FIELD(gMoveSearchWrite,u8 *,0)=M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_WIDTH);
M2C_FIELD(gMoveSearchWrite,u8 *,1)=M2C_FIELD(gMoveSearchState,u8 *,MOVE_SEARCH_HEIGHT);
M2C_FIELD(gMoveSearchWrite,u8 *,2)=dir;
M2C_FIELD(gMoveSearchWrite,u8 *,3)=c;
gMoveSearchWrite+=4;gMoveSearchCount=(void *)((s32)gMoveSearchCount+1);
}

void func_ov000_0217a59c(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#pragma opt_common_subs off
u8 func_ov000_0217a8a0(s32 x, s32 y, s32 arg2);
#pragma opt_common_subs reset
s32 func_ov000_0217aa2c(s32 x,s32 y);

/* Returns 1 when the cell (x, y) holds a unit the viewing player can see (its
 * MAP_CELL_VISIBLE_UNIT id is nonzero) that is not on the current player's team. */
u8 IsEnemyUnitAt(s32 x, s32 y, s32 unused);

/* AI move-search goal: true when the tile (x, y) holds an enemy unit whose kind
 * the moving unit kind `attackerKind` damages for more than a token amount. */
u8 IsAttackableEnemyMoveGoal(s32 x, s32 y, s32 attackerKind);

/* AI move-search goal for property tiles: true for a property cell that holds no
   unit, or holds a unit of the current player that is not a foot unit. */
u8 IsPropertyMoveGoal(s32 x, s32 y);

/* Move-search goal: true when tile (x, y) is a base owned by the current player
 * (its terrain kind is MAP_TERRAIN_BASE and its owner bits are the current
 * player's). */
u8 IsOwnedBaseMoveGoal(s32 x, s32 y);
