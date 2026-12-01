/* Split from ov000_0217D86C.c; original range 0x0217DCD0–0x0217DE64. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6, flags:2; u8 x,y,pad; u16 status; u16 hp:7, other:4, cargo:5; u16 tx:6, ty:6, top:4; u8 a; u8 ammo:4, b:4; u8 c,d; } Unit7DE;
typedef struct { u8 x,y,type,z,cost,other; u8 rest[6]; } Candidate7DE;
typedef struct { u8 kind:6; u8 flags:2; u8 x,y; u8 rest[11]; } Unit7DC;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 func_ov000_0217d86c(void);
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
/* Returns 1 when an enemy unit of kind 22 stands inside the reachable area of
 * the cursor unit (kind 23), which the AI uses to bias its attack scoring.
 * The map grid is left pointing at the order layer on the way out. */
s32 CursorUnitReachesEnemyKind22(void){
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
void SelectMapLayer(void *);
s32 GetAiUnitRange(void);
void FloodFillUnitRange(s32,s32,s32,s32,s32);
void MarkAdjacentCells(s8);
s32 IsPlayerActive(s32);
s32 IsSameTeam(u16,s32);
u8 *cursorUnit;
s32 player,endId,unitId;
u32 kind;
if(((u32)(**(u8 **)((u8 *)*gCurrentMap+MAP_CURSOR_UNIT)<<26)>>26)!=23)return 0;
SelectMapLayer((u8 *)*gCurrentMap+MAP_CELL_SCORE);
cursorUnit=*(u8 **)((u8 *)*gCurrentMap+MAP_CURSOR_UNIT);
FloodFillUnitRange(cursorUnit[1],cursorUnit[2],((BattleMapUnitHead *)cursorUnit)->kind,GetAiUnitRange(),1);
MarkAdjacentCells(0x6f);
for(player=1;player<5;player++){
if(!IsPlayerActive(player))continue;
if(IsSameTeam(*(u16 *)((u8 *)*gCurrentMap+MAP_CURRENT_PLAYER),player)==1)continue;
unitId=gPlayerUnitIdBase[player]+1;endId=gPlayerUnitIdBase[player]+0x33;
for(;unitId<endId;unitId++){
BattleMapUnitHead *entry=&((BattleMapUnitHead *)((u8 *)*gCurrentMap+MAP_UNIT_RECORDS))[unitId];
kind=entry->kind;
if(kind && kind==22 && (*(s8 **)((u8 *)*gCurrentMap+MAP_GRID+entry->y*4))[entry->x]>=0){
SelectMapLayer((u8 *)*gCurrentMap+MAP_CELL_ORDER);return 1;
}
}}
SelectMapLayer((u8 *)*gCurrentMap+MAP_CELL_ORDER);return 0;
}

#pragma opt_strength_reduction on
#pragma opt_lifetimes off
s32 func_ov000_0217de64(s32 x,s32 y,s32 kind,s32 extra,s16 *result);
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
u8 IsMoveDestinationAllowed(s32 arg0,s32 arg1);
