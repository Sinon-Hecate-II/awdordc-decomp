/* Split from ov000_0219E6D4.c; original range 0x0219F0D8–0x0219F3FC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma inline_depth(0)
static inline s32 E6D4Offset(s16 index) { return index * (s16)14; }
static inline s32 E6D4Call(u8 *p,s16 index) { s32 StepMapViewToTile(u8,u8); u8 *q=p+0x59a4+E6D4Offset(index);return StepMapViewToTile(q[1],q[2]); }
static inline s32 E6D4Check(u8 *p, s16 index) { u8 *q=p+0x59a4+E6D4Offset(index); s32 yes=M2C_FIELD(p+M2C_FIELD(p,u16*,0x52a4)*0x8c,u8*,0x67c3); s32 y=q[2]; u32 x=q[1],bit; if(yes&2)yes=1;else{bit=x+M2C_FIELD(p+y*2,u16*,0x3758);yes=1;if((u8)(M2C_FIELD(p+(bit>>3),u8*,0x5201)&(1<<(bit&7)))==0)yes=0;} return yes; }

/* AI turn-plan phase 7: no single unit is picked.  Install the army-wide
 * MarkAiUnitAttackCells action, which marks the cells each of the current
 * player's units can attack; the AI_UNIT_LIST_NO_UNIT entry runs it once
 * without a cursor unit. */
void StartAiAttackCellScanPhase(void);

/* AI turn phase starter for kind-5 units (the kind-5..6 family, such as
 * submarines): collect the current player's available kind-5 units into
 * gAiUnitList and install their action callback. */
void SelectAiKind5Unit(void);

/* AI state setter: hand control back to the turn-planning phase, so the next
 * frame runs the turn plan's order step again. */
void ReturnToAiTurnPlan(void);

/* Run the AI's unit-selection step for the current plan phase: call the routine
 * the normal role table holds for that phase, or the blind one when the AI cannot
 * see its units (fog of war, or snow cutting vision), then move on to the next
 * plan phase. */
void RunAiUnitSelectionStep(void);

/* Whether the AI action view may be skipped: the battle has ended while another
 * console's AI command is being replayed, unless this console is the host and the
 * current player is a CPU. */
s32 ShouldSkipAiActionView(void);

/* Runs the handler of the AI command's current step (AI_COMMAND_STATE_STEP) and
 * keeps dispatching while the handler returns nonzero: the handlers advance the
 * step themselves and return 0 once the AI has to wait for the screen. */
s32 ProcessAiCommandStep(void);

#pragma push
#pragma opt_common_subs off
s32 func_ov000_0219e9f4(void);
#pragma pop
/* AI command step 1: clear the old cursor sprites, restore the command's path
 * onto the map and line the acting unit up for its move, then work out whether
 * the path ends in an attack (which records a battle command).  Starts the unit
 * move, advances the command to step 2 and returns 1 when the path is already at
 * its destination (MOVE_DIR_STOP), so the command machine can carry on at once. */
s32 RunAiCommandMoveStep(void);

#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_ov000_0219f0d8(void) {
    s32 IsPlayerHuman(s32);
    void SetMapCursorTargetTile(s32, s32);
    void RevealUnitsAroundCursor(s32, s32, void *);
    void MarkPathThreatRange(s32, s32, void *);
    void RefreshMapView(void);
    void ShowPlayerUnitView(s32);
    void BattleUpdateUnitCursor(void);
    void AiProduceUnitAtCommandTile(void);
    void AiProduceUnitCommand(void);
    void ApplyWeatherCommand(void);
    u8 AiMoveCursorToCommandTile(void);
    u8 AiMoveCursorToCommandPoint(void);
    void LoadUnitIntoTransport(void);
    void func_ov000_0219fabc(s32);
    void func_020bb768(void);
    void SupplyCommand(void);
    void SubmergeUnit(void);
    void SurfaceUnit(void);
    void DestroyCursorUnit(void);
    void GiveUpCurrentPlayerAndScheduleBattleEnd(void);
    void AwardVictoryToCurrentPlayerForGiveUp(void);
    s32 EnterAiCommandDelay(void);
    s32 EnterAiCommandDelayAlt(void);
    void AiProduceCargoUnit(void);
    void func_020bc0e0(void);
    void BeginUnitAction(void);
    void ClearUnitMoveObjectsAndRefreshMap(void);
    void func_020bb110(void);
    extern u8 gAiCommand[];
    extern void **gCurrentMap;
    extern s8 *gAiCommandState;

    switch (gAiCommand[0]) {
    case 2: case 13: case 14: case 16: case 17:
    case 18: case 19: case 21: case 23:
        break;
    default:
        *(u16 *)(*(u8 **)((u8 *)*gCurrentMap + 0x52d0) + 4) |= 1;
        *(s8 *)(*(u8 **)((u8 *)*gCurrentMap + 0x52d0) + 1) = *(s16 *)((u8 *)*gCurrentMap + 0x52dc);
        *(s8 *)(*(u8 **)((u8 *)*gCurrentMap + 0x52d0) + 2) = *(s16 *)((u8 *)*gCurrentMap + 0x52de);
        if (IsPlayerHuman(*(u16 *)((u8 *)*gCurrentMap + 0x52a4)) != 0) {
            SetMapCursorTargetTile(*(s16 *)((u8 *)*gCurrentMap + 0x52dc), *(s16 *)((u8 *)*gCurrentMap + 0x52de));
            RevealUnitsAroundCursor(*(s16 *)((u8 *)*gCurrentMap + 0x52e0), *(s16 *)((u8 *)*gCurrentMap + 0x52e2), (u8 *)*gCurrentMap + 0x5388);
            MarkPathThreatRange(*(s16 *)((u8 *)*gCurrentMap + 0x52e0), *(s16 *)((u8 *)*gCurrentMap + 0x52e2), (u8 *)*gCurrentMap + 0x5388);
        }
        RefreshMapView();
        break;
    }

    switch (gAiCommand[0]) {
    case 0:
    case 1:
    case 16:
        break;
    case 2:
        AiProduceUnitAtCommandTile();
        break;
    case 3:
        AiProduceUnitCommand();
        break;
    case 4:
        ApplyWeatherCommand();
        break;
    case 5:
        ShowPlayerUnitView(*(u16 *)((u8 *)*gCurrentMap + 0x52a4));
        BattleUpdateUnitCursor();
        break;
    case 6:
        BattleUpdateUnitCursor();
        break;
    case 7:
        func_020bb110();
        BattleUpdateUnitCursor();
        break;
    case 8:
        return AiMoveCursorToCommandTile();
    case 9:
        return AiMoveCursorToCommandPoint();
    case 10:
        LoadUnitIntoTransport();
        BattleUpdateUnitCursor();
        break;
    case 11:
        func_ov000_0219fabc(1);
        func_ov000_0219fabc(0);
        gAiCommandState[1] = 8;
        break;
    case 12:
        func_020bb768();
        BattleUpdateUnitCursor();
        break;
    case 13:
        SupplyCommand();
        break;
    case 14:
        SubmergeUnit();
        BattleUpdateUnitCursor();
        break;
    case 15:
        SurfaceUnit();
        BattleUpdateUnitCursor();
        break;
    case 17:
        DestroyCursorUnit();
        break;
    case 18:
        GiveUpCurrentPlayerAndScheduleBattleEnd();
        break;
    case 19:
        AwardVictoryToCurrentPlayerForGiveUp();
        break;
    case 20:
        return EnterAiCommandDelay();
    case 21:
        return EnterAiCommandDelayAlt();
    case 22:
        AiProduceCargoUnit();
        BattleUpdateUnitCursor();
        break;
    case 23:
        func_020bc0e0();
        BattleUpdateUnitCursor();
        break;
    case 24: {
        u8 *d = gAiCommand;
        *(u8 *)((u8 *)*gCurrentMap + d[6] * 0x8c + 0x67ce) = d[7];
        break;
    }
    default: {
        BeginUnitAction();
        ClearUnitMoveObjectsAndRefreshMap();
        gAiCommandState[0] = 2;
        gAiCommandState[1] = 0;
        break;
    }
    }
}
#pragma opt_common_subs reset
#pragma opt_propagation reset
/* AI command 2 build action, the twin of AiProduceUnitCommand (command 3): build
 * the command's unit kind on its cursor tile, play the unit-arrival sound and move
 * on to command step 9. */
void AiProduceUnitAtCommandTile(void);

/* AI command 3 (build a unit): build the command's unit kind at its cursor
 * tile, play the unit-arrival sound and move on to command step 9. */
void AiProduceUnitCommand(void);

/* AI command kind 4: apply a weather change to the battle map.  It switches the
 * map to its weather state, spawns the weather sprite and resets the AI command
 * phase, then copies the command's weather start and the four per-player change
 * delays onto the map. */
void ApplyWeatherCommand(void);

#pragma opt_common_subs off
#pragma opt_propagation off
/* AI command 8, "move the cursor": when the command's target tile is on the current
   player's team (or in the second team's visibility bitmap), move the map cursor
   to that tile and report 1; then reset the command timer and advance the AI
   command step.  The target tile is the unit record's x/y at gAiCommand[6]. */
u8 AiMoveCursorToCommandTile(void);
/* AI command 9: move the cursor to the tile named by the command's two
 * parameters when the current player can see it; clear the command timer and
 * advance to step 7, otherwise fail to step 3.  Returns 1 when the move
 * failed. */
u8 AiMoveCursorToCommandPoint(void);

