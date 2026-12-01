/* Split from ov004_022138B0.c; original range 0x02213BB8–0x02213D90. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
#include "ov000_unit_entry.h"

/* Battle-script condition: true when the AI's standing command is a unit build
 * (kind 3) and its cursor sits on a city or base owned by player 1. */
s32 IsAiBuildingOnPlayerOneCityOrBase(void);

/* Battle-script condition: true when the unit under the cursor carries another
 * unit (its carry chain is nonempty). */
u8 IsCursorUnitCarryingUnit(void);

/* Battle-script condition: true when the standing command sets a player's AI mode
 * (kind 24) and the unit under the cursor is the Rig (kind 13). */
s32 IsSetAiModeCommandOnRig(void);

/* Battle-script condition: true when the standing command sets a player's AI
 * mode (kind 24) and the unit under the cursor stands on a temporary airfield
 * owned by player 1. */
s32 IsSetAiModeCommandOnPlayerOneTempAirfield(void);

/* Battle-script condition for player 1's opening move: on the first turn only,
 * returns 0 when exactly two of player 1's infantry stand east of column 13 and
 * one kind-4 unit stands east of column 12; 1 on any later turn or any other
 * arrangement. */
s32 CheckPlayerOneOpeningFormation(void);

/* True (1) when player 2's unit group holds no units: counts the group's
 * occupied records (ids gPlayerUnitIdBase[2]+1 .. +0x32). */
s32 PlayerTwoHasNoUnits(void);

/* Tests whether player 2 has any occupied unit records. */
s32 Ov004_IsPlayerTwoArmyEmpty(void);

void func_ov004_02213bb8(void) {
extern void **gCurrentMap; extern u16 gPlayerUnitIdBase[];
s32 RandomIntRange(s32,s32); s32 GetUnitKindBuildCost(s32); void SetEventValue(s32,u8);
u8 buf[27],out[27]; s32 i,t,cnt,maxCount,chosen,primCount,j; u32 outCount; void **map; s32 wt; u8 *dst;
for(j=0;j<27;j++)buf[j]=0;
map=gCurrentMap;
for(i=gPlayerUnitIdBase[M2C_FIELD(*map,u16 *,0x52a4)]+1;i<gPlayerUnitIdBase[M2C_FIELD(*map,u16 *,0x52a4)]+0x33;i++){
cnt=(u32)((s32)M2C_FIELD((char *)*(void * volatile *)map+i*14,u8 *,0x59a4)<<26)>>26;
if(cnt)buf[cnt]++;
}
outCount=0;dst=out;
primCount=outCount;
for (;;) {
maxCount=0;chosen=-1;
for(t=0;t<27;t++){
if(buf[t]==0)continue;
if(maxCount>buf[t])continue;
if(chosen!=-1 && maxCount==buf[t]){
wt=GetUnitKindBuildCost(t);
if(wt<GetUnitKindBuildCost(chosen))continue;
}
maxCount=buf[t];chosen=t;
}
if(chosen==-1)break;
buf[(u8)chosen]=0;
*dst++=chosen;
++outCount;
if (++primCount >= 3) break;
}
if(maxCount!=0){u8 *end=out+outCount;for(i=0;i<27;i++){if(maxCount==buf[i]){*end++=i;outCount++;}}}
if(outCount){i=RandomIntRange(0,outCount-1);SetEventValue(0,out[i]);}
else SetEventValue(0,0);
}

/* Battle-script command: show the name of the unit kind the AI has chosen for
 * production (event value 0), looked up in the kind-indexed name text table. */
void Ov004_ShowChosenUnitKindName(void);

/* Battle-script command: show the description of the unit kind the AI has
 * chosen for production (event value 0), looked up in the kind-indexed
 * description text table. */
void Ov004_ShowChosenUnitKindDescription(void);

/* Mark every unit of the current player whose kind is the AI's chosen kind as
 * having acted, so it is skipped for the rest of the turn.  Does nothing when
 * no kind was chosen (kind 0). */
void Ov004_MarkChosenKindActed(void);

/* Battle-script condition: true on the third turn of every four-turn cycle
 * (turn % 4 == 3, i.e. (turn + 1) divisible by 4). */
u8 IsTurnThirdOfFour(void);

/* Battle-script condition: true on the fourth (and last) turn of every four-turn
 * cycle, i.e. when the turn number is a positive multiple of four. */
u8 IsTurnFourthOfFour(void);

/* Battle-script condition: true when player 2 has no units left on the map, i.e.
 * none of its unit slots (base+1 .. base+MAP_UNIT_GROUP_SCAN) holds a live kind. */
s32 IsPlayerTwoUnitGroupEmpty(void);

/* Battle-script condition: true when the current player has a unit selected. */
u8 IsCurrentPlayerUnitSelected(void);

/* Battle-script action: mark the current player's selected unit as having acted
 * this turn. */
void Ov004_MarkSelectedUnitActed(void);

/* Battle-script condition: true when the map cursor sits on the scripted
 * tutorial tile (0, 4). */
s32 IsCursorAtScriptedTile(void);

/* Battle-script condition: true when story event flag 0 is set. */
u8 Ov004_IsEventFlag0Set(void);

/* Battle-script condition: true when player 1's CO power meter holds any points. */
u8 Ov004_IsPlayerOneCoMeterNonZero(void);

/* Battle-script condition: true when player 1's CO power meter holds exactly
 * the cost of the dual CO power (the meter's points equal that cost). */
u8 IsPlayerOneCoMeterAtDualCost(void);

/* ov004 battle-script condition: true (1) when player 2's unit group holds no
 * units (ids gPlayerUnitIdBase[2]+1 .. +0x32), false when any record is occupied. */
s32 IsPlayerTwoGroupEmpty(void);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Returns 1 when a cell owned by player 1 is a headquarters (0x0f) or base
 * (0x11) terrain and has a unit standing on it. */
s32 Ov004_IsHqOrBaseOccupied(void);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Battle-script condition: true when player 1's CO power meter is exactly full,
 * i.e. its points equal the dual-power cost and are nonzero. */
s32 IsPlayerOneCoPowerReady(void);

/* Battle-script condition: true when the map's order queue holds no active
 * radius-5 area attack (MAPORDER_ATTACK_AREA) order. */
u8 IsNoAreaAttackOrderActive(void);

/* Battle-script condition: true while story event flag 0 is clear. */
u8 Ov004_IsEventFlag0Clear(void);

/* Mark every unit of the current player as having acted, so the rest of the
 * turn skips it.  The player's unit group starts at gPlayerUnitIdBase, and the
 * ids scanned are base+1 .. base+MAP_UNIT_GROUP_SCAN; empty records (kind 0) are
 * left alone. */
void Ov004_MarkPlayerUnitsActed(void);

/* ov004 battle-script condition: from the second turn on, with event flag 0
 * clear, true when a unit is selected and the map cursor sits on the scripted
 * watch tile (4, 12). */
s32 IsSelectedUnitAtScriptTile(void);

/* Battle-script condition that succeeds when player 2 has no units. */
s32 Ov004_IsPlayerTwoArmyEmpty_0221435C(void);

/* Battle-script condition: player 2 is defeated.  True when the player's lost
 * flag is set or when none of its unit slots (base+1 .. base+MAP_UNIT_GROUP_SCAN)
 * holds a live unit kind. */
s32 IsPlayerTwoDefeated(void);

/* Battle-script condition that is always satisfied: the branch it guards runs on
 * every turn. */
s32 Ov004_AlwaysTrueCondition(void);

/* Battle-event script command: show an area-effect marker (range 3, power 50)
 * at tile (9, 6) for the script object `owner`. */
void ScriptCmd_ShowAreaEffectMarkerAt9_6(s32 owner);

/* Battle-script condition: true on battle turns 3 to 5 inclusive. */
u8 IsTurnThreeToFive(void);

/* Battle-event script command: pick the best area-effect target for player 2
 * (range 3, power 50) and create a target marker sprite there for the script
 * object `owner`.  Nothing is marked when no target scores. */
void ScriptCmd_ShowAreaEffectTarget(s32 owner);

/* Battle-script condition that succeeds when player 2 has no units. */
s32 Ov004_IsPlayerTwoArmyEmpty_02214510(void);

/* ov004 battle-script condition: player 2 has at most three units.  It counts
 * the non-empty records of player 2's unit group (base+1 .. base+MAP_UNIT_GROUP_SCAN). */
s32 Ov004_IsPlayerTwoUnitCountAtMostThree(void);

/* Kind of unit to reinforce with this turn: `kinds` is a -1 terminated list of
 * unit kinds, cycled by the 1-based battle turn number. */
s32 GetTurnReinforcementKind(s8 *kinds);

/* Battle-script command: when tile (10,8) is empty, spawn player 2's unit of the
 * kind the turn reinforcement table picks for this turn there. */
void SpawnReinforcementAt10_8(void);

/* Battle-script command: when tile (14,8) is empty, spawn player 2's unit of
 * the kind the turn reinforcement table picks for this turn there. */
void SpawnReinforcementAt14_8(void);

/* Battle-script command: start a screen shake that loops for the rest of the
 * scene.  Offset target 4 follows path 2 at half (50%) scale with 0 steps, so
 * the track never hands the sprite back to its regular animation. */
void StartLoopingScreenShake(void);

/* ov004 battle-script condition: true when no active map order covers tile (6, 6). */
u8 IsNoMapOrderActiveAt6_6(void);

/* ov004 battle-script condition: true when no active map order covers tile
 * (11, 5). */
u8 IsNoMapOrderAt11_5(void);

/* Battle-script condition: true when no active map order covers tile (12,5). */
u8 IsNoMapOrderActiveAt12_5(void);

/* ov004 battle-script condition: true when tile (13, 5) holds no active map
 * order (no queued attack or movement order there). */
u8 IsNoActiveMapOrderAt13_5(void);

/* Battle-script condition: true when no active map order covers tile (18,6). */
u8 IsNoMapOrderActiveAt18_6(void);

/* ov004 battle-script condition: true when no line attack is queued or active,
 * neither the plain nor the player-facing variant. */
u8 IsNoLineAttackOrderActive(void);

/* Draw the outline of the rectangle (x0,y0)-(x1,y1) as four GX lines at depth
 * z: top and bottom run one pixel past the right edge, right and left one
 * pixel past the bottom edge. */
void DrawGxRectFrame(s32 x0, s32 y0, s32 x1, s32 y1, s32 z, s32 color);

