/* Split from ov000_0217BCD4.c; original range 0x0217C4C8–0x0217C9F4. */
#include "common.h"
#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"
static inline s32 DistanceUnitC4c8(u8 *p,s32 x,s32 y){s32 v=0;s32 a=p[1],b;s32 dx=a-x;if(dx<=0)dx=x-a;v+=dx;b=p[2];dx=b-y;if(dx<=0)dx=y-b;v+=dx;return v;}
static inline s32 DistanceC4c8(s32 a,s32 b,s32 c,s32 d){s32 v=0;s32 dx=a-c;s32 dy;if(dx<=0)dx=c-a;v+=dx;dy=b-d;if(dy<=0)dy=d-b;v+=dy;return v;}
extern void **gCurrentMap;
extern u8 gUnitKindStats[];
static inline s32 UnitIndexC4c8(u8 *p){if(p)return (p-((u8 *)*gCurrentMap+0x59a4))/14;return 0;}
static inline s32 UnitOwnerC4c8(u8 *p){if(p)return (UnitIndexC4c8(p)>>6)+1;return 0;}

#pragma scheduling off
/* Whether the unit at (x, y), moving as unit kind `kind` for up to `range`
 * terrain-cost steps, can reach a tile that holds an enemy it can attack: run the
 * kind's move-range search with the attackable-enemy goal. */
s32 CanReachAttackableEnemy(s8 x, s8 y, s8 kind, s16 range);
/* Whether a unit at (x, y) can reach a property tile within `range` movement
 * steps: check the starting tile and then run the move-range search with the
 * property goal. */
s32 CanReachProperty(s32 x, s32 y, s32 range);

/* Encodes the drop tile relative to the transport, with a special code for a tile occupied by another unit. */
s32 GetAiCargoDropDirection(s32 transportX, s32 transportY, s32 dropX, s32 dropY);

#pragma opt_propagation off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 func_ov000_0217bdb4(s32 arg0, s32 arg1);
#pragma opt_propagation off
s32 func_ov000_0217c08c(s32 a0, s32 a1, s32 a2, s16 *a3, s32 a4);
#pragma opt_propagation on
/* Whether the unit can reach a property cell: flood its move range, then report
 * the first passable cell inside it that is a property. */
s32 UnitCanReachPropertyCell(u8 *unit);

/* Clear the AI move target of the unit under the cursor when that unit is an
 * infantry-like unit: the target x and the target y are both set to their
 * "no target" value (MAP_UNIT_TARGET_NONE / MAP_UNIT_TARGET_Y_NONE). */
void ClearUnitMoveTarget(void);

/* Whether two unit kinds pass the AI's kind-pair mask test: the mask byte at
 * +0x12 of `unit`'s kind record must share a bit with the mask byte at +0x11 of
 * `other`'s kind record (records are 112 = UNIT_KIND_STATS_SIZE bytes apart; the
 * two externs name those two columns).  Kinds 1, 2, 3, 13, 19, 24 and 25 never
 * pass. */
u8 UnitKindMasksOverlap(u8 *unit, u8 *other);

#pragma opt_propagation off
s32 func_ov000_0217c4c8(u8 *p){
s32 GetUnitMaxAttackRange(s32,u32);s32 IsUnitOnCurrentTeam(s32);
s32 count=0; s32 minX,minY,maxX,maxY; u8 *bounds; s32 dx,dy,x,dist,y;u8 *map;
minX=p[1]-GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26)<0?0:p[1]-GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26);
minY=p[2]-GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26)<0?0:p[2]-GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26);
bounds=(u8 *)*gCurrentMap+0x5120;
maxX=p[1]+GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26)>=M2C_FIELD(bounds,u16 *,36)-1?M2C_FIELD(*gCurrentMap,u16 *,0x5144)-1:p[1]+GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26);
bounds=(u8 *)*gCurrentMap+0x5120;
maxY=p[2]+GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26)>=M2C_FIELD(bounds,u16 *,38)-1?M2C_FIELD(*gCurrentMap,u16 *,0x5146)-1:p[2]+GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26);
for(y=minY;y<=maxY;y++)for(x=minX;x<=maxX;x++){
dx=p[1]-x;
if(dx<=0)dx=x-p[1];dist=0;dist+=dx;
dy=p[2]-y;if(dy<=0)dy=y-p[2];dist+=dy;
if(dist<(gUnitKindStats[((u32)(p[0]<<26)>>26)*112+12]<=2?2:gUnitKindStats[((u32)(p[0]<<26)>>26)*112+12]))continue;
if(dist>GetUnitMaxAttackRange(UnitOwnerC4c8(p),(u32)(p[0]<<26)>>26))continue;
map=*gCurrentMap;
{u16 row=M2C_FIELD(map+y*2,u16 *,0x3758);u8 id=map[x+row];if(!id)continue;if(!IsUnitOnCurrentTeam(id))continue;}
map=*gCurrentMap;
if(UnitKindMasksOverlap(map+0x59a4+map[x+M2C_FIELD(map+y*2,u16 *,0x3758)]*14,p))count++;
}
return count*3;
}
#pragma opt_propagation on
