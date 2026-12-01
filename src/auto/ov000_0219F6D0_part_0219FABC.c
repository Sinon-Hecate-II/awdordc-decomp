/* Split from ov000_0219F6D0.c; original range 0x0219FABC–0x0219FC64. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 id:6; } UnitId6;

/* Command kinds 20 and 21 begin with the command-delay step: reset its hold
 * timer and let the dispatcher run the step at once. */
s32 EnterAiCommandDelay(void);

/* Begin the command-delay step for the other command kind that starts with it (the
 * twin of EnterAiCommandDelay): reset the hold timer and let the dispatcher run the
 * step at once. */
s32 EnterAiCommandDelayAlt(void);

s32 ProcessAiCommandDelay(void);

/* AI command step 3 (an attack command of kind 4 or 5): commit the attack the AI
 * picked.  An attack-target command (kind 4) resolves the fight on the named
 * unit's tile; an attack-tile command instead shows the battle preview on the
 * command's target tile.  Either way the AI then goes back to picking its next
 * action (phase 2, step 0). */
s32 ResolveAiAttackCommand(void);

/* AI command step 4: after an attack action (command kind 19) has been carried
 * out, restore the unit cursor, draw the target cursor on the command's target
 * tile and play the attack effect aimed from the cursor tile there, then hand
 * over to the step that resets the command. */
s32 PlayAiAttackEffect(void);

/* AI command step 6, the last step of an attack action: restore the battle unit
 * cursor, draw the target cursor on the command's target tile and spend one point
 * of the acting unit's ammo, then hand back to step 5, which returns the AI to
 * picking its next action. */
s32 FinishAiAttackCommand(void);

/* AI command step 5: go back to picking the next AI unit's action (phase 2, step 0)
 * and let the dispatcher continue. */
s32 ReturnToAiActionSelection(void);

/* AI command step 8: once the action's unit-move animation has ended, delete the
 * two unit-move objects it created, restore the battle cursor and go back to
 * picking the next action. */
s32 FinishAiUnitMove(void);

/* AI command step 9, the last step of a build command (kinds 2 and 3): the unit has
 * been produced, so go back to picking the next AI unit's action (phase 2, step 0). */
s32 FinishAiProduceUnitCommand(void);

#pragma opt_common_subs off
void func_ov000_0219fabc(s32 n) {
extern u8 data_ov000_021df7d6[];
extern void *data_ov000_021e146c[];
extern void **gCurrentMap;
extern u16 data_ov000_021df58c[],data_ov000_021df584[];
extern s32 gMapCursorOptionValue;
void *CreateUnitMoveAndStart(u16,u16,s32,u32,void *);
void PlayUnitDropSound(u32,s32,s32);
void DropCarriedUnit(s32);
u32 state=data_ov000_021df7d6[n];
data_ov000_021e146c[n]=0;
if(state==5){
u8 *map=*gCurrentMap;
u8 *base=map+0x59a4;
u8 *unit=M2C_FIELD(map,u8 **,0x52d0);
u8 *entry=unit+n;
u32 index=(s16)entry[12]*14;
s32 player=0;
if(unit) player=(BattleMapUnitHead *)unit - (BattleMapUnitHead *)base;
data_ov000_021e146c[n]=CreateUnitMoveAndStart(M2C_FIELD(map,u16 *,0x52dc),M2C_FIELD(map,u16 *,0x52de),(player>>6)+1,((UnitId6 *)(base+index))->id,data_ov000_021df58c);
}else if(state!=0){
u8 *map;u8 *unit;u8 *entry;s32 index;u8 *base;s32 player=0;
gMapCursorOptionValue=state-1;
map=*gCurrentMap;unit=M2C_FIELD(map,u8 **,0x52d0);
entry=unit+n;index=(s16)entry[12]*14;base=map+0x59a4;
if(unit) player=(BattleMapUnitHead *)unit - (BattleMapUnitHead *)base;
data_ov000_021e146c[n]=CreateUnitMoveAndStart(M2C_FIELD(map,u16 *,0x52dc),M2C_FIELD(map,u16 *,0x52de),(player>>6)+1,((UnitId6 *)(base+index))->id,data_ov000_021df584+gMapCursorOptionValue);
PlayUnitDropSound(((UnitId6 *)(base+index))->id,M2C_FIELD(*gCurrentMap,s16 *,0x52dc),M2C_FIELD(*gCurrentMap,s16 *,0x52de));
DropCarriedUnit(n);
}}
#pragma opt_common_subs reset
/* Submerge the unit under the cursor (hide it), splash in and, for a human
 * player, count the dive in the battle record. */
void SubmergeUnit(void);

/* Surface the unit under the cursor (show it again), splash out and, for a human
 * player, count the surfacing in the battle record. */
void SurfaceUnit(void);

/* Destroy the unit under the map cursor: unless the map's unit-destroyed map event
 * handles it, play the unit's explosion effect and, for a human player, count the
 * loss in the battle record. */
void DestroyCursorUnit(void);

/* The AI's turn-plan state machine.  Each pass runs the plan step for the current
 * AI_STATE_PHASE: the step either completes (advancing the phase and releasing the
 * targets it no longer needs) or returns so the machine is called again next frame.
 * A phase is skipped on the first turn, or when the AI fields no units at all;
 * once the army is at its unit cap the AI gives up and ends its turn. */
void ProcessAiTurnPlan(void);

/* Clear the claimed flag of every AI target group built this turn, so the next
 * build can hand them out again. */
void ReleaseAiTargetGroups(void);

/* A new turn: the candidates skipped last turn become pickable again, while the
 * rejected ones stay rejected. */
void ResetAiTargetCandidates(void);

/* Drop the temporary rejection marks (0xFE/0xFF) the unit chooser leaves on
 * target candidates, so each one can be offered to the next unit kind again. */
void ResetRejectedAiTargetCandidates(void);

/* Release the AI's targets between build phases: unclaim every target group and
 * make the skipped candidates pickable again. */
void ReleaseAiTargets(void);

/* The AI's "unit built" step: show the target tile when it is visible, then once
 * the build animation is over create the unit from the AI command at the
 * candidate's tile and decide whether it should advance (its AI flag 0x0B bit 4)
 * or hold position for defence. Sets the cursor to the new unit and plays the
 * placement sound. */
void AiPlaceBuildingUnit(void);

