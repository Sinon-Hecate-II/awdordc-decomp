/* Split from ov000_0218D908.c; original range 0x0218E340–0x0218E584. */
#include "common.h"
#include "battle_map.h"
typedef struct {u8 pad[0x58];u16 row;} ScanRow;
static inline s32 ScanUnitIndex(u8 *unit,u8 *map){if(unit==0)return 0;return (s32)(unit-(map+0x59a4))/14;}
static inline s32 ScanAdjacentCount(u8 *unit){
extern void **gCurrentMap;s32 ex,ey,xmin,ymin,xmax,ymax,nx,ny,d,count=0;s32 zero=0;void **owner;u8 *map,*other;u32 index;
ex=unit[1];ey=unit[2];xmin=ex-1;if(xmin<0)xmin=0;ymin=ey-1;if(ymin<0)ymin=0;
owner=gCurrentMap;map=*owner;
xmax=M2C_FIELD(map,u16 *,0x5144)-1;if(ex+1<xmax)xmax=ex+1;
ymax=M2C_FIELD(map,u16 *,0x5146)-1;if(ey+1<ymax)ymax=ey+1;
for(ny=ymin;ny<=ymax;ny++)for(nx=xmin;nx<=xmax;nx++){
d=zero;if(ex-nx>0)d+=ex-nx;else d+=nx-ex;if(ey-ny>0)d+=ey-ny;else d+=ny-ey;
if(d<1||d>1)continue;
map=*owner;if(M2C_FIELD(M2C_FIELD(map+ny*4,s8 **,0x52e8),s8 *,nx)<0)continue;
index=M2C_FIELD(map+M2C_FIELD(map+ny*2,u16 *,0x3758)+nx,u8 *,0);
other=map+0x59a4+index*14;
if(((u32)(other[0]<<26)>>26)!=0&&(M2C_FIELD(other,u16 *,4)&1))continue;
count++;
}return count;
}
static inline u16 ScanHeight(void *p){return M2C_FIELD(p,u16 *,0x5146);}

#pragma opt_strength_reduction off
/* Chooses a reachable recovery destination, preferring a suitable transport or a low-score tile. */
void func_ov000_0218d908(void);
#pragma opt_loop_invariants off
void func_ov000_0218dda4(void);
void func_ov000_0218df00(void);

#pragma push
#pragma opt_propagation off
/* Chooses which friendly unit a damaged acting unit should join with: scans the
 * current player's units for a same-kind, same-owner one it can merge with,
 * scores the merge by the two units' combined health, and points the map cursor
 * at the best candidate with the join action. */
void SelectJoinTarget(void) {
extern void **gCurrentMap; extern u16 gPlayerUnitIdBase[];
M2C_UNK BuildUnitMoveRange(s32); s32 CanUnitsJoin(void *,void *); s32 IsCaptureTargetAtAlt(void *,s32,s32); s32 IsUnitSelected(void *); s32 IsFootUnitKind(s32); void func_ov000_0218dda4(void); M2C_UNK SetMapCursor(s16,s16,s32,u8,s32);
s32 targetX=-1,targetY=-1,bestScore=0,unitId; u8 *candidate; s32 offset; void *map; u8 *acting; s32 candidateHealth,actingHealth,score;
map=*gCurrentMap; acting=M2C_FIELD(map,u8 **,MAP_CURSOR_UNIT);
if (((u32)(M2C_FIELD(acting,u16 *,MAP_UNIT_HEALTH)<<25)>>25)>50) return;
if(M2C_FIELD(acting,u8 *,MAP_UNIT_CARRIED))return;
BuildUnitMoveRange((s32)acting);
map=*gCurrentMap;
unitId=gPlayerUnitIdBase[M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)]+1;
if(unitId<gPlayerUnitIdBase[M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)]+51){
offset=unitId*MAP_UNIT_STRIDE;
do {
candidate=(u8 *)((s32)map+MAP_UNIT_RECORDS)+offset;
if(!((u32)(M2C_FIELD(candidate,u8 *,MAP_UNIT_KIND)<<26)>>26))goto next;
if(M2C_FIELD((u8 *)map+M2C_FIELD(candidate,u8 *,MAP_UNIT_Y)*4,s8 **,MAP_GRID)[M2C_FIELD(candidate,u8 *,MAP_UNIT_X)]<0)goto next;
acting=M2C_FIELD(map,u8 **,MAP_CURSOR_UNIT);
if(acting==candidate)goto next;
if(M2C_FIELD(candidate,u16 *,MAP_UNIT_FLAGS)&8)goto next;
if(!CanUnitsJoin(acting,candidate))goto next;
if(IsCaptureTargetAtAlt(candidate,M2C_FIELD(candidate,u8 *,MAP_UNIT_X),M2C_FIELD(candidate,u8 *,MAP_UNIT_Y))==1)goto next;
if(IsUnitSelected(M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT))){
candidateHealth=(u32)(M2C_FIELD(candidate,u16 *,MAP_UNIT_HEALTH)<<25)>>25;
actingHealth=(u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT),u16 *,MAP_UNIT_HEALTH)<<25)>>25;
score=actingHealth+candidateHealth; if(score<=130)goto evaluate;
goto next;
}else{
candidateHealth=(u32)(M2C_FIELD(candidate,u16 *,MAP_UNIT_HEALTH)<<25)>>25;
actingHealth=(u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT),u16 *,MAP_UNIT_HEALTH)<<25)>>25;
score=actingHealth+candidateHealth; if(score>110)goto next;
}
evaluate:
if(score>100)score=300-actingHealth+candidateHealth;
if(score>=bestScore){targetX=M2C_FIELD(candidate,u8 *,MAP_UNIT_X);targetY=M2C_FIELD(candidate,u8 *,MAP_UNIT_Y);bestScore=score;}
next:
unitId++;offset+=MAP_UNIT_STRIDE;map=*gCurrentMap;
}while(unitId<gPlayerUnitIdBase[M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)]+51);
}
if(targetX==-1)return;
if(IsFootUnitKind((u32)(M2C_FIELD(M2C_FIELD(map,void **,MAP_CURSOR_UNIT),u8 *,MAP_UNIT_KIND)<<26)>>26))func_ov000_0218dda4();
acting=M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT);
M2C_FIELD(acting,u16 *,8)&=~0x3000;
SetMapCursor((s16)targetX,(s16)targetY,9,0,0);
}
#pragma pop
