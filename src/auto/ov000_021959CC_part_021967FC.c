/* Split from ov000_021959CC.c; original range 0x021967FC–0x0219694C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind959;

#pragma opt_propagation off
s32 func_ov000_021959cc(s32 x,s32 y,s32 data,s32 radius);
#pragma opt_propagation reset
#pragma opt_strength_reduction off
s32 func_ov000_02195b80(s16 *out);
#pragma opt_strength_reduction reset

/* Chooses the selected AI unit's step-4 destination: an indirect unit looks for a
 * tile to attack from (func_ov000_02195b80), anything else for a property to head
 * to; a destination the unit may not end its move on is dropped, otherwise the
 * move is planned to it. */
void PlanAiStep4Destination(void);

/* Return-to-HQ destination for the selected AI unit (AI state 5): marks the unit's
   movement range and, when the current player has an HQ and the unit can reach it,
   writes the HQ tile to `out` and returns 1; otherwise returns 0.  Kinds whose flag
   0x20 is set are excluded. */
s32 SelectHqDestination(s16 *out);

/* Plan the selected AI unit's return to its HQ: pick a reachable HQ tile and plan
 * the move there. */
void PlanHqDestination(void);

/* Resolve the selected AI unit's attack destination (AI steps 7 and 9): take the
 * unit's assigned AI move target, or its own tile when it has none, and, once the
 * tile is confirmed on the grid, move the position to a firing tile within range
 * of it (FindAttackPosition); write the result to outPos and return 0 when no
 * tile is found. */
s32 SelectAttackDestination(s16 *outPos);

/* Plan the selected AI unit's attack-move destination: pick a firing tile for its
 * assigned attack target (SelectAttackDestination), drop it when that tile is not a
 * usable move target, otherwise plan the move to it. */
void PlanReachableAttackDestination(void);

/* For the selected AI unit (state 8): fill in its movement range, set its packed
   MAP_UNIT_TARGET word to its own cell when it holds no target yet, and return the
   target cell - x in bits 0..5, y in bits 6..11 - through outPos when the unit can
   reach it.  Returns 0 when the target cell is unreachable. */
s32 SelectAssignedMoveDestination(s16 *outPos);

/* Plan the selected AI unit's capture move: take its assigned move target and,
 * when the destination is not rejected, plan the move to it. */
void PlanCaptureMoveDestination(void);

/* Returns 1 when an active player on the opposing team has a unit selected. */
s32 HasEnemySelectedUnit(void);

/* Plan an attack on the enemy HQ: refresh the current unit's move range and
 * threat map, pick a destination next to the enemy HQ, and confirm the unit can
 * attack from there; on success writes the position to outPos and returns 1. */
s32 FindEnemyHqAttackPosition(s16 *outPos);

/* Plan the selected AI unit's attack on the enemy HQ: find an attack position
 * beside the HQ and, when the destination is not rejected, plan the move to it. */
void PlanEnemyHqAttackDestination(void);

#pragma opt_strength_reduction off
/* Picks the destination the selected AI unit moves to, dispatched on the unit's
   AI state (MAP_UNIT_AI_STATE low nibble); writes the target tile to outPos and
   returns 0 when no destination could be chosen. */
s32 func_ov000_02196430(s16 *outPos);

#pragma opt_strength_reduction off
/* AI: pick the cheapest enemy-owned property the selected unit can attack, find
 * a firing position next to it and plan the move there. */
void SelectPropertyAttackDestination(void);
#pragma opt_strength_reduction reset
void SelectPortDestination(void) {
s32 CanKindCarryKind(u32,u32); void GetAiUnitRange(void);void BuildAiUnitThreatRange(void);s32 IsMoveDestinationAllowed(s16,s16);void PlanMoveDestination(s16,s16);
extern void **gCurrentMap;extern u8 **gAiCommandState;
s32 best=0x7fff; s16 sx,sy; s32 cols,t,x,y; s16 row;u8 *base; s8 *grid,*p;
if(!(((u32)(M2C_FIELD(gAiCommandState,u16 *,10)<<29)>>29)&4))return;
if(!CanKindCarryKind(24,((UnitKind959 *)M2C_FIELD(*gCurrentMap,void **,0x52d0))->kind))return;
GetAiUnitRange();BuildAiUnitThreatRange();
base=*gCurrentMap;
y=0; if((s32)M2C_FIELD(base,u16 *,0x5146)>0) do {
cols=M2C_FIELD(base,u16 *,0x5144);
if(cols<=0)goto rowend;
grid=M2C_FIELD(base+y*4,s8 **,0x52e8);p=grid;
row=y;x=0; do {
if(*p<0)goto next;
t=M2C_FIELD(M2C_FIELD(base+y*2,u16 *,0x3758)+base+x,u8 *,0x1420);
if((t&0xe0)==0 && (t&31)==19) {
best=grid[x];sx=x;sy=row;
}
next: x++;p++;
}while(x<cols); rowend:y++; }while(y<(s32)M2C_FIELD(base,u16 *,0x5146));
if(best==0x7fff)return;
if(!IsMoveDestinationAllowed(sx,sy))return;
PlanMoveDestination(sx,sy);
}

