/* Split from ov000_0219E6D4.c; original range 0x0219E9F4–0x0219EFA4. */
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
s32 func_ov000_0219e9f4(void)
{
    s32 SetRandomSeed(s32);
    s32 StepMapViewToTile(u8, u8);
    void UnpackCommandPath(u8 *, u8 *);
    void func_020d61f0(void);
    s32 IsPlayerLocallyControlled(s32);
    s32 IsLocalSessionHost(void);
    u8 IsUnitSubmerged(void *);
    u8 IsUnitVisibleToTeamB(void *);
    s32 ShouldSkipAiActionView(void);
    extern u8 gAiCommand[];
    extern s8 *gAiCommandState;
    extern void **gCurrentMap;
    extern u8 gCommandPath[];
    extern u8 gBattleEndState;

    u8 *map;
    u8 *unit;
    u16 player;
    u16 flags;
    u32 cell;
    u8 x, y;
    u8 kind;
    s32 visible;
    s32 scrolling;

    SetRandomSeed(M2C_FIELD(gAiCommand, s32 *, AI_COMMAND_SEED));
    kind = gAiCommand[AI_COMMAND_KIND];
    if (kind == 20) {
        gAiCommandState[AI_COMMAND_STATE_STEP] = 2;
        return 1;
    }

    switch (kind) {
    case 1:
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
    case 18:
        scrolling = 0;
        if (kind == 15) {
            M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_UNIT_ID) = gAiCommand[AI_COMMAND_ACTOR];
            map = *gCurrentMap;
            M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT) =
                map + MAP_UNIT_RECORDS + M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID) * MAP_UNIT_STRIDE;
            unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
            if (unit != NULL)
                ((BattleMapUnitHead *)unit)->fuel = gAiCommand[AI_COMMAND_FUEL_LEFT];
        }
        if (gAiCommand[AI_COMMAND_KIND] == 16) {
            M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_UNIT_ID) = gAiCommand[AI_COMMAND_ACTOR];
            map = *gCurrentMap;
            M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT) =
                map + MAP_UNIT_RECORDS + M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID) * MAP_UNIT_STRIDE;
            map = *gCurrentMap;
            player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
            unit = M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT);
            y = unit[MAP_UNIT_Y];
            x = unit[MAP_UNIT_X];
            if (M2C_FIELD(map + player * MAP_PLAYER_STRIDE, u8 *, 0x67c3) & 2) {
                visible = 1;
            } else {
                visible = 1;
                    cell = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
                if ((u8)(M2C_FIELD(map + (cell >> 3), u8 *, MAP_CELL_BITMAP) & (visible << (cell & 7))) == 0)
                    visible = 0;
            }
            if (visible)
                scrolling = StepMapViewToTile(x, y);
        }
        gAiCommandState[AI_COMMAND_STATE_STEP] = 2;
        return (u8)(scrolling == 0);
    }

    M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_UNIT_ID) = gAiCommand[AI_COMMAND_ACTOR];
    map = *gCurrentMap;
    M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT) =
        map + MAP_UNIT_RECORDS + M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID) * MAP_UNIT_STRIDE;
    M2C_FIELD(*gCurrentMap, u16 *, MAP_PATH_X) = gAiCommand[AI_COMMAND_OLD_X];
    M2C_FIELD(*gCurrentMap, u16 *, MAP_PATH_Y) = gAiCommand[AI_COMMAND_OLD_Y];
    M2C_FIELD(*gCurrentMap, u16 *, MAP_CURSOR_OLD_X) = gAiCommand[AI_COMMAND_OLD_X];
    M2C_FIELD(*gCurrentMap, u16 *, MAP_CURSOR_OLD_Y) = gAiCommand[AI_COMMAND_OLD_Y];
    M2C_FIELD(*gCurrentMap, u16 *, MAP_CURSOR_X) = gAiCommand[AI_COMMAND_CURSOR_X];
    M2C_FIELD(*gCurrentMap, u16 *, MAP_CURSOR_Y) = gAiCommand[AI_COMMAND_CURSOR_Y];

    if ((u8)(gAiCommand[AI_COMMAND_KIND] + 0xea) <= 1) {
        scrolling = 0;
        if (!ShouldSkipAiActionView()) {
            map = *gCurrentMap;
            player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
            unit = M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT);
            y = unit[MAP_UNIT_Y];
            x = unit[MAP_UNIT_X];
            if (M2C_FIELD(map + player * MAP_PLAYER_STRIDE, u8 *, 0x67c3) & 2) {
                visible = 1;
            } else {
                visible = 1;
                    cell = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
                if ((u8)(M2C_FIELD(map + (cell >> 3), u8 *, MAP_CELL_BITMAP) & (visible << (cell & 7))) == 0)
                    visible = 0;
            }
            if (visible)
                scrolling = StepMapViewToTile(x, y);
        }
        UnpackCommandPath(gCommandPath, (u8 *)*gCurrentMap + MAP_CURSOR_PATH);
        func_020d61f0();
        gAiCommandState[AI_COMMAND_STATE_STEP] = 2;
        return (u8)(scrolling == 0);
    }

    if (!IsPlayerLocallyControlled(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
        map = *gCurrentMap;
        unit = M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT);
        flags = M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS);
        if (!(flags & 8)) {
            M2C_FIELD(map, u8 *, MAP_CURSOR_CARRIER) = 0;
        } else {
            M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS) = flags & ~8;
            map = *gCurrentMap;
            y = gAiCommand[AI_COMMAND_OLD_Y];
            x = gAiCommand[AI_COMMAND_OLD_X];
            cell = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            M2C_FIELD(map, u8 *, MAP_CURSOR_CARRIER) = map[cell];
        }
    }

    if ((M2C_FIELD(*gCurrentMap, u16 *, MAP_STATE) == 14 && gBattleEndState && !IsLocalSessionHost()) ||
        M2C_FIELD(*gCurrentMap, u16 *, MAP_STATE) == 19) {
        M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_DIR) = 0;
        unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
        ((BattleMapUnitHead *)unit)->fuel = gAiCommand[AI_COMMAND_FUEL_LEFT];
        gAiCommandState[AI_COMMAND_STATE_STEP] = 1;
    }

    scrolling = 0;
    if (!ShouldSkipAiActionView()) {
        map = *gCurrentMap;
        player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
        unit = M2C_FIELD(map, u8 **, MAP_CURSOR_UNIT);
        visible = M2C_FIELD(map + player * MAP_PLAYER_STRIDE, u8 *, 0x67c3);
        y = unit[MAP_UNIT_Y];
        x = unit[MAP_UNIT_X];
        if (visible & 2) {
            visible = 1;
        } else {
            cell = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            visible = 1;
            if ((u8)(M2C_FIELD(map + (cell >> 3), u8 *, MAP_CELL_BITMAP) & (visible << (cell & 7))) == 0)
                visible = 0;
        }
        if ((u8)!visible == 0 && (!IsUnitSubmerged(unit) ||
            IsUnitVisibleToTeamB(M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT)))) {
            unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
            scrolling = StepMapViewToTile(unit[MAP_UNIT_X], unit[MAP_UNIT_Y]);
        }
    }
    gAiCommandState[AI_COMMAND_STATE_STEP] = 1;
    return (u8)(scrolling == 0);
}
#pragma pop
/* AI command step 1: clear the old cursor sprites, restore the command's path
 * onto the map and line the acting unit up for its move, then work out whether
 * the path ends in an attack (which records a battle command).  Starts the unit
 * move, advances the command to step 2 and returns 1 when the path is already at
 * its destination (MOVE_DIR_STOP), so the command machine can carry on at once. */
s32 RunAiCommandMoveStep(void);

#pragma opt_common_subs off
#pragma opt_propagation off
s32 func_ov000_0219f0d8(void);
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

