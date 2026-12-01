/* Split from ov000_0219F6D0.c; original range 0x0219F6D0–0x0219FABC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 id:6; } UnitId6;

/* Command kinds 20 and 21 begin with the command-delay step: reset its hold
 * timer and let the dispatcher run the step at once. */
s32 EnterAiCommandDelay(void) {
    extern void *gAiCommandState;
    extern s32 gAiCommandTimer;
    gAiCommandTimer = 0;
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = AI_COMMAND_STEP_DELAY;
    return 1;
}

/* Begin the command-delay step for the other command kind that starts with it (the
 * twin of EnterAiCommandDelay): reset the hold timer and let the dispatcher run the
 * step at once. */
s32 EnterAiCommandDelayAlt(void) {
    extern void *gAiCommandState;
    extern s32 gAiCommandTimer;
    gAiCommandTimer = 0;
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = AI_COMMAND_STEP_DELAY;
    return 1;
}

/* Advance the delayed AI command state. On the immediate path, skip the wait
 * and select the next step based on command kind. Otherwise reveal/track a
 * visible acting unit, using the shorter timer when fast animation is enabled. */
s32 ProcessAiCommandDelay(void) {
    void DeleteTargetCursor(void);
    s32 IsPlayerHuman(u16);
    void MapCursor_StepTowardTarget(s32);
    s32 IsFastAnimation(void);
    extern u16 gMapConfig;
    extern void **gCurrentMap;
    extern u8 gAiCommand[];
    extern void *gAiCommandState;
    extern s32 gAiCommandTimer;
    u8 *unit;
    u8 col;
    u8 *base;
    u8 attr;
    u8 row;
    u8 bits;
    u32 cell;
    u16 player;
    s32 visible;
    s32 limit = 0x1e;

    /* Hold an AI command for a few frames: on a fog-of-war map move the cursor
       to the acting unit when its tile can be seen, then hand over to the next
       command step; a human-controlled or non-fog turn skips the wait. */
    if ((((u32)(gMapConfig << 22)) >> 31) == 0) {
        if (IsPlayerHuman(M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), u16 *, MAP_CURRENT_PLAYER)) != 0) {
            if ((u8)(gAiCommand[AI_COMMAND_KIND] + 0xfc) <= 1) {
                M2C_FIELD(gAiCommandState, u8 *, 1) = 3;
            } else if (gAiCommand[AI_COMMAND_KIND] == 0x13) {
                M2C_FIELD(gAiCommandState, u8 *, 1) = 4;
            } else {
                M2C_FIELD(gAiCommandState, u8 *, 1) = 6;
            }
            DeleteTargetCursor();
            return 1;
        }
    }
    if (gAiCommand[AI_COMMAND_KIND] == 4) {
        base = M2C_FIELD(gCurrentMap, void **, 0);
        player = M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER);
        attr = M2C_FIELD(base + player * 0x8c, u8 *, 0x67c3);
        unit = base + MAP_UNIT_RECORDS + gAiCommand[AI_COMMAND_UNIT] * MAP_UNIT_STRIDE;
        row = unit[2];
        col = unit[1];
        if (attr & 2) {
            visible = 1;
        } else {
            cell = col + M2C_FIELD(base + row * 2, u16 *, MAP_ROW_OFFSETS);
            bits = M2C_FIELD(base + (cell >> 3), u8 *, MAP_CELL_BITMAP) & (1 << (cell & 7));
            visible = (bits != 0);
        }
        if (visible != 0) {
            M2C_FIELD(base, u16 *, MAP_CURSOR_TARGET_X) = col;
            M2C_FIELD(M2C_FIELD(gCurrentMap, void **, 0), u16 *, MAP_CURSOR_TARGET_Y) = unit[2];
            MapCursor_StepTowardTarget(2);
        }
    }
    if (IsFastAnimation() != 0) limit = 0x14;
    gAiCommandTimer = gAiCommandTimer + 1;
    if (gAiCommandTimer > limit) {
        if ((u8)(gAiCommand[AI_COMMAND_KIND] + 0xfc) <= 1) {
            M2C_FIELD(gAiCommandState, u8 *, 1) = 3;
        } else if (gAiCommand[AI_COMMAND_KIND] == 0x13) {
            M2C_FIELD(gAiCommandState, u8 *, 1) = 4;
        } else {
            M2C_FIELD(gAiCommandState, u8 *, 1) = 6;
        }
    }
    return 0;
}

/* AI command step 3 (an attack command of kind 4 or 5): commit the attack the AI
 * picked.  An attack-target command (kind 4) resolves the fight on the named
 * unit's tile; an attack-tile command instead shows the battle preview on the
 * command's target tile.  Either way the AI then goes back to picking its next
 * action (phase 2, step 0). */
s32 ResolveAiAttackCommand(void) {
void StartBattlePreviewOnTargetUnit(u8);
void StartBattlePreviewOnTile(u8,u8);
extern u8 gAiCommand[];
extern void *gAiCommandState;
if(gAiCommand[AI_COMMAND_KIND] == AI_COMMAND_ATTACK_TARGET) StartBattlePreviewOnTargetUnit(gAiCommand[AI_COMMAND_UNIT]);
else StartBattlePreviewOnTile(gAiCommand[AI_COMMAND_UNIT],gAiCommand[AI_COMMAND_ARG_Y]);
M2C_FIELD(gAiCommandState,s8 *,AI_COMMAND_STATE_PHASE)=AI_COMMAND_PHASE_PICK_ACTION;
M2C_FIELD(gAiCommandState,s8 *,AI_COMMAND_STATE_STEP)=0;
return 0;
}

/* AI command step 4: after an attack action (command kind 19) has been carried
 * out, restore the unit cursor, draw the target cursor on the command's target
 * tile and play the attack effect aimed from the cursor tile there, then hand
 * over to the step that resets the command. */
s32 PlayAiAttackEffect(void) {
void BattleUpdateUnitCursor(void);
void CreateTargetCursor(u8,u8);
void CreateAttackTargetEffect(u8,u8,u8,u8,s32);
extern u8 gAiCommand[];
extern void *gAiCommandState;
BattleUpdateUnitCursor();
CreateTargetCursor(gAiCommand[AI_COMMAND_UNIT],gAiCommand[AI_COMMAND_ARG_Y]);
CreateAttackTargetEffect(gAiCommand[AI_COMMAND_CURSOR_X],gAiCommand[AI_COMMAND_CURSOR_Y],gAiCommand[AI_COMMAND_UNIT],gAiCommand[AI_COMMAND_ARG_Y],7);
M2C_FIELD(gAiCommandState,s8 *,AI_COMMAND_STATE_STEP)=5;
return 0;
}

/* AI command step 6, the last step of an attack action: restore the battle unit
 * cursor, draw the target cursor on the command's target tile and spend one point
 * of the acting unit's ammo, then hand back to step 5, which returns the AI to
 * picking its next action. */
s32 FinishAiAttackCommand(void) {
    void BattleUpdateUnitCursor(void);
    void CreateTargetCursor(u8, u8);
    void AiDecrementUnitAmmo(u8, u8, s32);
    extern u8 gAiCommand[];
    extern void *gAiCommandState;

    BattleUpdateUnitCursor();
    CreateTargetCursor(gAiCommand[AI_COMMAND_UNIT], gAiCommand[AI_COMMAND_ARG_Y]);
    AiDecrementUnitAmmo(gAiCommand[AI_COMMAND_UNIT], gAiCommand[AI_COMMAND_ARG_Y], 0);
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = 5;
    return 0;
}

/* AI command step 5: go back to picking the next AI unit's action (phase 2, step 0)
 * and let the dispatcher continue. */
s32 ReturnToAiActionSelection(void) {
    extern void *gAiCommandState;

    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_PHASE) = AI_COMMAND_PHASE_PICK_ACTION;
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = 0;
    return 0;
}

/* AI command step 8: once the action's unit-move animation has ended, delete the
 * two unit-move objects it created, restore the battle cursor and go back to
 * picking the next action. */
s32 FinishAiUnitMove(void) {
    s32 IsUnitMoveActive(void);
    void DeleteUnitMoveObject(void *);
    void BattleUpdateUnitCursor(void);
    extern s32 gAiCommandTimer;
    extern void *gAiCommandState;
    if (IsUnitMoveActive() == 0) {
        if (M2C_FIELD(&gAiCommandTimer, void **, AI_COMMAND_MOVE_OBJECT_0))
            DeleteUnitMoveObject(M2C_FIELD(&gAiCommandTimer, void **, AI_COMMAND_MOVE_OBJECT_0));
        if (M2C_FIELD(&gAiCommandTimer, void **, AI_COMMAND_MOVE_OBJECT_1))
            DeleteUnitMoveObject(M2C_FIELD(&gAiCommandTimer, void **, AI_COMMAND_MOVE_OBJECT_1));
        BattleUpdateUnitCursor();
        M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_PHASE) = AI_COMMAND_PHASE_PICK_ACTION;
        M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_STEP) = 0;
    }
    return 0;
}

/* AI command step 9, the last step of a build command (kinds 2 and 3): the unit has
 * been produced, so go back to picking the next AI unit's action (phase 2, step 0). */
s32 FinishAiProduceUnitCommand(void) {
    extern void *gAiCommandState;

    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_PHASE) = AI_COMMAND_PHASE_PICK_ACTION;
    M2C_FIELD(gAiCommandState, s8 *, AI_COMMAND_STATE_STEP) = 0;
    return 0;
}

#pragma opt_common_subs off
void func_ov000_0219fabc(s32 n);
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

