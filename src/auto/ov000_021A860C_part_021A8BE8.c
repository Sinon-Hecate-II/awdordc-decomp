/* Split from ov000_021A860C.c; original range 0x021A8BE8–0x021A8FC0. */
#include "common.h"
extern s8 *data_ov000_021b5c54[];

#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma pool_constants off
s32 EnemyHasSeaUnit(void);
#pragma pool_constants reset
/* Whether the current player's unit block already holds a unit of the AI's
 * counter kind that still has at least half its health. */
s32 PlayerHasHealthyCounterUnit(void);

/* Count the current player's units of the given kind, whatever AI state they
 * are in (units busy with an action included). */
s32 CountPlayerUnitsOfKindTotal(s32 kind);

/* How many of the current player's units of `kind` have an AI action state
 * other than `aiState`: the AI asks this to find a unit of the kind that is
 * still free (the build code passes 5, the step a freshly built unit waits in). */
s32 CountPlayerUnitsOfKindNotInAiState(s32 kind, s32 aiState);

/* How many units the current player has of one kind that are not busy with an
 * action (IsMidActionStep): the AI's "do I still have a unit of kind X free?". */
s32 CountPlayerUnitsOfKind(s32 kind);

/* True while a unit's AI step is the one that carries out its chosen action,
 * i.e. the unit is busy with the attack or the capture it started. */
u8 IsMidActionStep(s32 aiStep);

/* How far the AI's unit can still travel this turn: its remaining fuel divided by
 * the player's movement fuel rate, capped by the unit kind's movement range. */
s32 GetAiUnitMoveRange(BattleMapUnitHead *a);

/* Distance between two map cells, counted in grid steps along x plus grid
 * steps along y (the map's four-way distance). */
s32 ManhattanDistance(s32 x1, s32 y1, s32 x2, s32 y2);

/* Difference between the x and y cell distances of two map cells (0 when they
 * are diagonal to each other); the AI destination score adds it below the
 * Manhattan distance, so a diagonal approach wins a distance tie. */
s32 AxisDistanceDifference(s32 x1, s32 y1, s32 x2, s32 y2);

/* Capture points the unit would add this turn at the tile it stands on: its
 * capture rate for its own position.  Called by WillFinishCaptureThisTurn and
 * GetCaptureTurnsLeft (GetUnitCaptureRateHere is the same helper for
 * WillCaptureCompleteThisTurn). */
s32 GetUnitCaptureRateAtOwnTile(BattleMapUnit *unit);

/* Capture points the unit would add this turn at the tile it stands on: its
 * capture rate for its own position. */
s32 GetUnitCaptureRateHere(BattleMapUnit *unit);

/* Whether `unit` finishes capturing the property it stands on this turn: it must
 * already have capture points, and those plus the capture rate at its tile must
 * reach MAP_UNIT_CAPTURE_COMPLETE. */
u8 WillCaptureCompleteThisTurn(void *unit);

/* Whether the unit finishes capturing the property it stands on this turn: its
 * capture points plus the capture rate at its tile reach MAP_UNIT_CAPTURE_COMPLETE.
 * A unit with no capture progress is rejected first, unless it belongs to the
 * map's recorded current-player unit block (MAP_CURSOR_OWNER). */
s32 WillFinishCaptureThisTurn(void *unit);

/* Turns left for `unit` to capture the property it stands on: the unit's HP (the
 * low seven bits of its MAP_UNIT_CAPTURE word) must be nonzero, then its capture
 * points are advanced by its capture rate each turn until they reach
 * MAP_UNIT_CAPTURE_COMPLETE. */
s32 GetCaptureTurnsLeft(void *unit);

#pragma opt_strength_reduction off
s32 func_ov000_021a8be8(s32 x,s32 y,s32 radius){
extern void **gCurrentMap;
s32 IsUnitOnCurrentTeam(s32);
s32 IsUnitVisibleAtCell(u16,s32,s16,s16);
s32 IsUnitInSight(u16);
s32 i; s32 right; s32 ny; s32 j; s32 dy; s32 left; s32 top; s32 bottom; s32 d;void *base;
left=x-radius;if(left<0)left=0;
top=y-radius;if(top<0)top=0;
base=*gCurrentMap;
right=M2C_FIELD(base,u16 *,0x5144)-1;
if(x+radius<right)right=x+radius;
bottom=M2C_FIELD(base,u16 *,0x5146)-1;
if(y+radius<bottom)bottom=y+radius;
j=top;for(;j<=bottom;j++)for(i=left;i<=right;i++){
d=0;if(x-i>0)d+=x-i;else d+=i-x;dy=y-j;ny=j-y;if(dy>0)d+=dy;else d+=ny;
if(d>=0&&d<=radius){base=*gCurrentMap;
d=*((u8 *)base+i+M2C_FIELD((u8 *)base+((u32)j<<1),u16 *,0x3758));
if(!d)continue;
if(IsUnitOnCurrentTeam(d)==1)continue;
if(!IsUnitVisibleAtCell(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),1,(s16)i,(s16)j))continue;
base=*gCurrentMap;
d=*((u8 *)base+i+M2C_FIELD((u8 *)base+((u32)j<<1),u16 *,0x3758));
if(IsUnitInSight(d))return 1;
}}
return 0;
}
#pragma opt_strength_reduction reset
s32 func_ov000_021a8d7c(s32 x,s32 y,s32 radius){
extern void **gCurrentMap;u8 IsCurrentPlayerUnit(s32);
s32 i,j,right,left,top,bottom,d,dy,negDy;void *base;
left=x-radius;if(left<0)left=0;
top=y-radius;if(top<0)top=0;
base=*gCurrentMap;
right=M2C_FIELD(base,u16 *,0x5144)-1;
if(x+radius<right)right=x+radius;
bottom=M2C_FIELD(base,u16 *,0x5146)-1;
if(y+radius<bottom)bottom=y+radius;
j=top;
if(j<=bottom)do {
i=left;
if(i<=right){dy=y-j;negDy=j-y;do {
d=0;if(x-i>0)d+=x-i;else d+=i-x;if(dy>0)d+=dy;else d+=negDy;
if(d>=0&&d<=radius){base=*gCurrentMap;
d=*((u8 *)base+i+M2C_FIELD((u8 *)base+((u32)j<<1),u16 *,0x3758));
if(d&&IsCurrentPlayerUnit(d)!=1)return 1;
}
i++;
}while(i<=right);}
j++;
}while(j<=bottom);
return 0;
}

s32 func_ov000_021a8eb0(s32 a,s32 b,s32 c){
extern void **gCurrentMap;
s32 minx=a-c,x,dy1,dy2,y,maxx,maxy,d;u8 *p;u32 v;
if(minx<0)minx=0;
y=b-c;if(y<0)y=0;
maxx=M2C_FIELD(*gCurrentMap,u16 *,0x5144)-1;if(a+c<maxx)maxx=a+c;
maxy=M2C_FIELD(*gCurrentMap,u16 *,0x5146)-1;if(b+c<maxy)maxy=b+c;
if (y<=maxy) do {
x=minx;
if (x<=maxx) {
dy1=b-y; dy2=y-b;
do {
d=0;if(a-x>0)d+=a-x;else d+=x-a;
if(dy1>0)d+=dy1;else d+=dy2;
if(d>=0&&d<=c){
p=*gCurrentMap;
v=M2C_FIELD((u8 *)((u32)x+(u32)(p+M2C_FIELD(p+((u32)y<<1),u16 *,0x3758))),u8 *,0x1420);
if((v&31)==17&&M2C_FIELD(p,u16 *,0x52a6)==(v&224))return 1;
}
x++;
} while(x<=maxx);
}
} while (++y<=maxy);
return 0;
}

/* Whether a unit id (a unit's slot index) belongs to the current player's unit
 * group: its owner-group bits match the base id the map keeps at
 * MAP_UNIT_GROUP_BASE. */
u8 IsCurrentPlayerUnit(s32 unitId);

/* TRUE when a terrain kind (bits 0..4 of the cell's terrain byte) is a property,
 * from headquarters through the missile silo. */
u8 IsPropertyTerrain(s32 terrain);

/* Whether terrain byte `terrain` is a property a unit can capture: a property
 * terrain kind other than the missile silo, which is never captured. */
u8 IsCapturablePropertyTerrain(s32 terrain);

/* Whether terrain kind `terrain` is passable for a unit of kind `unitKind`: look
 * up the unit kind's movement type, then that type's row in the army's movement-
 * cost table, and require a positive cost. */
u8 IsTerrainPassableForUnitKind(s32 unitKind, s32 terrain);

/* Whether a cell's terrain byte names a terrain kind that can produce units. */
u8 IsUnitProductionTerrain(s32 terrain);

/* Whether the player owning cell (x,y) is from another army than the player
 * that owns unit `unitId`.  The cell's terrain owner (the high 3 bits of its
 * terrain byte) is looked up first; an unowned cell is never another army. */
u8 IsCellOwnedByOtherArmy(s32 unitId, s32 x, s32 y);

/* Whether the property on cell (x, y) is owned by the player that owns unit
 * `unitId`: the unit's player number ((unitId >> MAP_UNIT_OWNER_SHIFT) + 1) against
 * the terrain byte's owner bits. */
u8 IsCellOwnedByUnitPlayer(s32 unitId, s32 x, s32 y);

/* Whether the unit standing on cell (x, y) belongs to player `player`: both are
 * compared by their army (nation) id, so allied players count as the same army.
 * False when the cell is empty. */
u8 IsCellUnitOnSameArmy(s32 player,s32 x,s32 y);

/* True for the terrain kinds of the properties the AI treats as repair and
 * resupply points: headquarters, base, airport, port and communications tower.
 * A city (MAP_TERRAIN_CITY, 0x10) does not count. */
s32 IsRepairPropertyKind(s32 terrain);

/* Returns 1 when tile (x, y) holds a property the unit could capture: a capturable
   cell owned by another army, and the unit's kind may capture that terrain. */
s32 IsCaptureTargetAt(void *unit,s32 x,s32 y);

/* Whether tile (x, y) is a property the current team holds and a unit of `kind`
 * may use it: the current team must own the property and the kind's per-terrain
 * capture mask must allow the tile's terrain kind. */
u8 IsPropertyAllowedForKind(s32 kind, s32 x, s32 y);

/* Alternate "unit could capture the property at (x, y)" predicate, checked beside
 * IsCaptureTargetAt by AI targeting.  Constant-false stub in this build (the ROM
 * really is `mov r0, #0`). */
s32 IsCaptureTargetAtAlt(void *unit, s32 x, s32 y);

/* Check whether the terrain at (x, y) is excluded for the specified player. */
s32 IsCellTerrainExcludedForPlayer(s32 player, s32 x, s32 y);

/* Whether the current team can see tile (x, y): a unit standing there must be in
 * sight, and the tile must be marked in the first team's sight bitmap. */
s32 IsCellVisibleToCurrentTeam(s32 x,s32 y);

