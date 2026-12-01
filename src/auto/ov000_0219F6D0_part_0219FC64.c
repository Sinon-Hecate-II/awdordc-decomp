/* Split from ov000_0219F6D0.c; original range 0x0219FC64–0x021A0624. */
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
void func_ov000_0219fabc(s32 n);
#pragma opt_common_subs reset
/* Submerge the unit under the cursor (hide it), splash in and, for a human
 * player, count the dive in the battle record. */
void SubmergeUnit(void) {
void SpawnRippleIn(u32);
s32 IsPlayerHuman(u16);
M2C_UNK AddRecordValue(M2C_UNK,M2C_UNK);
extern void **gCurrentMap;
void *p;
SpawnRippleIn(((UnitId6 *)M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT))->id);
p=M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT);
M2C_FIELD(p,u16 *,MAP_UNIT_FLAGS)|=UNIT_FLAG_SUBMERGED;
if(IsPlayerHuman(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER))) AddRecordValue(0x26,1);
}

/* Surface the unit under the cursor (show it again), splash out and, for a human
 * player, count the surfacing in the battle record. */
void SurfaceUnit(void) {
void SpawnRippleOut(u32);
s32 IsPlayerHuman(u16);
M2C_UNK AddRecordValue(M2C_UNK,M2C_UNK);
extern void **gCurrentMap;
void *p;
SpawnRippleOut(((UnitId6 *)M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT))->id);
p=M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT);
M2C_FIELD(p,u16 *,MAP_UNIT_FLAGS)&=~UNIT_FLAG_SUBMERGED;
if(IsPlayerHuman(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER))) AddRecordValue(0x25,1);
}

/* Destroy the unit under the map cursor: unless the map's unit-destroyed map event
 * handles it, play the unit's explosion effect and, for a human player, count the
 * loss in the battle record. */
void DestroyCursorUnit(void) {
    M2C_UNK AddRecordValue(M2C_UNK, M2C_UNK);
    M2C_UNK ExplodeUnit(s32);
    s32 IsPlayerHuman(u16);
    s32 RunUnitEvent(M2C_UNK, s32);
    extern void **gCurrentMap;
    if (RunUnitEvent(0x31, M2C_FIELD(*gCurrentMap, s32 *, MAP_CURSOR_UNIT)) != 0) {
        return;
    }
    ExplodeUnit(M2C_FIELD(*gCurrentMap, s32 *, MAP_CURSOR_UNIT));
    if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) == 0) {
        return;
    }
    AddRecordValue(0x11, 1);
}

/* The AI's turn-plan state machine.  Each pass runs the plan step for the current
 * AI_STATE_PHASE: the step either completes (advancing the phase and releasing the
 * targets it no longer needs) or returns so the machine is called again next frame.
 * A phase is skipped on the first turn, or when the AI fields no units at all;
 * once the army is at its unit cap the AI gives up and ends its turn. */
void ProcessAiTurnPlan(void) {
    void InitAiTurn(void);
    void BuildThreatMapAgainstKind6(void);
    s32 BuildAiKind6Unit(void);
    s32 BuildAiUnitForBestTarget(void);
    s32 BuildAiCounterUnit(void);
    s32 func_ov000_021a1c24(void);
    s32 func_ov000_021a1d08(void);
    s32 func_ov000_021a21f8(s32);
    s32 BuildAiBasicUnit(void);
    void UpdateAiCandidateCosts(void);
    s32 TryBuildSpecialistUnits(void);
    s32 BuildAiSubmarine(void);
    s32 func_ov000_021a2db8(void);
    s32 BuildAiScoredUnit(void);
    void CommitAiAction(s32);
    void ReleaseAiTargets(void);
    extern u8 *gAiState;
    extern void *gAiCommandState;
    extern u8 gAiCommand[];
    extern void **gCurrentMap;

    for (;;) {
        u8 *state = gAiState;
        u8 phase = state[AI_STATE_PHASE];
        if (phase != 0 && state[AI_STATE_UNIT_COUNT] >= AI_STATE_UNIT_COUNT_MAX) {
            M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_PHASE) = AI_COMMAND_PHASE_END_TURN;
            return;
        }
        switch (phase) {
        case 0:
            InitAiTurn();
            gAiState[AI_STATE_PHASE]++;
            BuildThreatMapAgainstKind6();
            break;
        case 1:
            if (BuildAiKind6Unit()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 2:
            if (M2C_FIELD(gCurrentMap[0], u16 *, MAP_TURN) == 1 && state[AI_STATE_UNIT_COUNT] == 0) {
                state[AI_STATE_PHASE]++;
                break;
            }
            if (BuildAiUnitForBestTarget()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 3:
            if (M2C_FIELD(gCurrentMap[0], u16 *, MAP_TURN) == 1 || state[AI_STATE_UNIT_COUNT] == 0) {
                state[AI_STATE_PHASE]++;
                break;
            }
            if (BuildAiCounterUnit()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 4:
            if (M2C_FIELD(gCurrentMap[0], u16 *, MAP_TURN) == 1 || state[AI_STATE_UNIT_COUNT] == 0) {
                state[AI_STATE_PHASE]++;
                break;
            }
            if (func_ov000_021a1c24()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 5:
            if (M2C_FIELD(gCurrentMap[0], u16 *, MAP_TURN) == 1 || state[AI_STATE_UNIT_COUNT] == 0) {
                state[AI_STATE_PHASE]++;
                break;
            }
            if (func_ov000_021a1d08()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 6:
            if (state[AI_STATE_ACTION] != 0) {
                gAiCommand[AI_COMMAND_UNIT] = state[AI_STATE_ACTION];
                CommitAiAction(state[0xd]);
                gAiCommand[AI_COMMAND_ARG_Y] = 1;
                gAiState[AI_STATE_ACTION] = 0;
                return;
            }
            if (func_ov000_021a21f8(1)) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 7:
            if ((s32)M2C_FIELD(gCurrentMap[0], u16 *, MAP_TURN) > 1) {
                state[AI_STATE_PHASE]++;
                break;
            }
            if (state[AI_STATE_ACTION] != 0) {
                gAiCommand[AI_COMMAND_UNIT] = state[AI_STATE_ACTION];
                CommitAiAction(state[0xd]);
                gAiCommand[AI_COMMAND_ARG_Y] = 1;
                gAiState[AI_STATE_ACTION] = 0;
                return;
            }
            if (func_ov000_021a21f8(0)) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 8:
            if (BuildAiBasicUnit()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 9:
            UpdateAiCandidateCosts();
            gAiState[AI_STATE_PHASE]++;
            break;
        case 10:
            if (TryBuildSpecialistUnits()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 11:
            if (BuildAiSubmarine()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 12:
            if (func_ov000_021a2db8()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        case 13:
            if (BuildAiScoredUnit()) return;
            gAiState[AI_STATE_PHASE]++;
            ReleaseAiTargets();
            break;
        default:
            M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_PHASE) = AI_COMMAND_PHASE_END_TURN;
            return;
        }
    }
}

/* Clear the claimed flag of every AI target group built this turn, so the next
 * build can hand them out again. */
void ReleaseAiTargetGroups(void) {
    extern u8 *gAiState;
    extern u8 gAiTargetGroups[];
    u8 *state = gAiState;
    s32 i;
    u8 *group = gAiTargetGroups;

    for (i = 0; i < state[AI_STATE_GROUP_COUNT]; i++, group += AI_GROUP_STRIDE)
        group[AI_GROUP_CLAIMED] = 0;
}

/* A new turn: the candidates skipped last turn become pickable again, while the
 * rejected ones stay rejected. */
void ResetAiTargetCandidates(void) {
    extern u8 *gAiState;
    extern u8 gAiTargetCandidates;
    u8 *state;
    s32 i;
    u8 *candidate;
    u8 status;

    state = gAiState;
    candidate = &gAiTargetCandidates;
    i = 0;
    if ((s32)state[0] <= 0) return;
    do {
        status = candidate[AI_CANDIDATE_STATUS];
        i++;
        if ((u32)status >= AI_CANDIDATE_SKIPPED) candidate[AI_CANDIDATE_STATUS] = AI_CANDIDATE_FRESH;
        candidate += AI_CANDIDATE_STRIDE;
    } while (i < (s32)state[0]);
}

/* Drop the temporary rejection marks (0xFE/0xFF) the unit chooser leaves on
 * target candidates, so each one can be offered to the next unit kind again. */
void ResetRejectedAiTargetCandidates(void) {
    extern u8 *gAiState;
    extern u8 gAiTargetCandidates;
    u8 *state;
    s32 i;
    u8 *candidate;
    u8 status;

    state = gAiState;
    candidate = &gAiTargetCandidates;
    i = 0;
    if ((s32)*state <= 0) return;
    do {
        status = candidate[AI_CANDIDATE_STATUS];
        i++;
        if ((u32)status > AI_CANDIDATE_SKIPPED) candidate[AI_CANDIDATE_STATUS] = AI_CANDIDATE_FRESH;
        candidate += AI_CANDIDATE_STRIDE;
    } while (i < (s32)*state);
}

/* Release the AI's targets between build phases: unclaim every target group and
 * make the skipped candidates pickable again. */
void ReleaseAiTargets(void) {
    void ResetAiTargetCandidates(void);
    void ReleaseAiTargetGroups(void);
    ReleaseAiTargetGroups();
    ResetAiTargetCandidates();
}

/* The AI's "unit built" step: show the target tile when it is visible, then once
 * the build animation is over create the unit from the AI command at the
 * candidate's tile and decide whether it should advance (its AI flag 0x0B bit 4)
 * or hold position for defence. Sets the cursor to the new unit and plays the
 * placement sound. */
void AiPlaceBuildingUnit(void) {
 extern u8 *gAiState,*gAiSettings;
 extern u8 gAiTargetCandidates,gAiCommand[],gBattleEndState[];
 extern void *gAiCommandState;
 extern void **gCurrentMap;
 void PanMapViewToTile(u8,u8);s32 IsMapViewScrolling(void);
 BattleMapUnitHead *ProduceUnit(u8,u8,u8);
 s32 IsFootUnitKind(u32);u32 CountFootUnitsWithAiFlag(s32,s32);
 s32 GetUnitKindMaxAttackRange(u32);
 void SendBattleCommandPacket(s32,s32,s32,s32);
 void PlaySoundAtTile(s32,s32,s32);
 BattleMapUnitHead *unit;
 u8 *state=gAiState;
 u8 *target;
 u8 *map;u8 x,y,bits,attr;u32 cell;
 s32 visible; s32 id;
 target=&gAiTargetCandidates+state[4]*12;
 switch(state[3]) {
 case 1:
 state[3]++;
 map=*gCurrentMap;y=target[1];x=target[0];
 attr=M2C_FIELD(map+M2C_FIELD(map,u16 *,0x52a4)*0x8c,u8 *,0x67c3);
 if(attr&2)visible=1;
 else {
 cell=x+M2C_FIELD(map+y*2,u16 *,0x3758);
 bits=M2C_FIELD(map+(cell>>3),u8 *,0x5201)&(1<<(cell&7));
 visible=(bits!=0);
 }
 if(visible)PanMapViewToTile(x,y);
 return;
 case 2:
 if(IsMapViewScrolling())return;
 gAiState[3]=0;
 unit=ProduceUnit(target[0],target[1],gAiCommand[6]);
 unit->aiState=gAiCommand[7];
 unit->unk8_12=0;unit->unk8_14=0;
 if((u8)(gAiState[2]+0xfa)<=1) {unit->targetX=gAiState[14];unit->targetY=gAiState[15];}
 else {unit->targetX=63;unit->targetY=63;}
 if(IsFootUnitKind(unit->kind)) {
 if(unit)id=(unit-(BattleMapUnitHead *)(*gCurrentMap+0x59a4));else id=0;
 if(CountFootUnitsWithAiFlag(id,1)<gAiSettings[9]) {unit->unkB4=1;goto finish;}
 if(unit)id=(unit-(BattleMapUnitHead *)(*gCurrentMap+0x59a4));else id=0;
 if(CountFootUnitsWithAiFlag(id,0)<gAiSettings[8]) {unit->unkB4=0;goto finish;}
 }
 /* No AI role for this kind (or too many of it already): a kind that cannot shoot
  * holds position, otherwise build more only while the turn's tiebreak number is
  * below the kind's threshold, else hold position. */
 if(GetUnitKindMaxAttackRange(unit->kind)==0)unit->unkB4=1;
 else {
 if(M2C_FIELD(gAiCommandState,u8 *,3)<M2C_FIELD(gAiSettings+(unit->kind-1)*12,u8 *,0x19))unit->unkB4=0;
 else unit->unkB4=1;
 }
 finish:
 M2C_FIELD(*gCurrentMap,u16 *,0x52dc)=target[0];
 M2C_FIELD(*gCurrentMap,u16 *,0x52de)=target[1];
 if(gBattleEndState[0])SendBattleCommandPacket(13,gAiCommand[6],gAiCommand[7],0);
 PlaySoundAtTile(0x111,target[0],target[1]);
 return;
 default:
 M2C_FIELD(gAiCommandState,u8 *,0)=4;
 return;
 }
}

