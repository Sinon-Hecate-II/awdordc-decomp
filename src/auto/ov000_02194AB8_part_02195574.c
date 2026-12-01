/* Split from ov000_02194AB8.c; original range 0x02195574–0x02195750. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind1955;

#pragma opt_strength_reduction off
#pragma opt_common_subs on
#pragma opt_instruction_scheduling off
int FindEnemyUnitAttackPosition(short *arg0);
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
#pragma opt_propagation off
/* Scan reachable property tiles, filter by threat/reachability, retain the lowest range cost, then resolve the final attack position. Equal scores may replace an earlier candidate. */
s32 SelectCapturablePropertyDestination(s16 *out) {
s32 GetUnitAttackClass(s32);
void GetAiUnitRange(void);
void BuildAiUnitThreatRange(void);
s32 GetTerrainPropertyFlagsAt(s32,s32);
s32 CanReachEnemyUnit(s32,s32,s32,s32);
s32 FindAttackPosition(s16 *);
extern void **gCurrentMap;
extern void *gAiSettings;
s32 best=0x7fff;
s16 cand[2];
s32 x,y,kind;
kind=GetUnitAttackClass((*(UnitKind1955 **)((u8 *)*gCurrentMap+0x52d0))->kind)==1?2:1;
GetAiUnitRange();
BuildAiUnitThreatRange();
for(y=0;y<*(u16 *)((u8 *)*gCurrentMap+0x5146);y++){
for(x=0;x<*(u16 *)((u8 *)*gCurrentMap+0x5144);x++){
u8 *map;
register s32 cell;
if((*(s8 **)((u8 *)*gCurrentMap+0x52e8+y*4))[x]<0)continue;
if(!GetTerrainPropertyFlagsAt(x,y))continue;
map=(u8 *)*gCurrentMap;
cell=*(s8 *)(*(u16 *)(map+0x3758+y*2)+(map+x)+0x1928);
map = (u8 *)((u32)map + cell*6);
if((map+kind)[0x6c63]>=((u8 *)gAiSettings)[13])continue;
if(best<(*(s8 **)((u8 *)*gCurrentMap+0x52e8+y*4))[x])continue;
if(!CanReachEnemyUnit(x,y,2,5))continue;
cand[0]=x;cand[1]=y;
best=(*(s8 **)((u8 *)*gCurrentMap+0x52e8+y*4))[x];
}}
if(best==0x7fff)return 0;
if(!FindAttackPosition(cand))return 0;
out[0]=cand[0];out[1]=cand[1];return 1;
}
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

