/* Split from ov000_0219B848.c; original range 0x0219C444–0x0219C7EC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
extern void **gCurrentMap;
extern u8 gAiTargetCandidates;
extern s8 gProductionSiteTerrain[],gTerrainPropertyType[],data_ov000_021b5500[],gAiRangeLayer[];
extern u16 gPlayerUnitIdBase[];
extern u8 data_ov000_021df41c[],data_ov000_021df424[];
s32 func_ov000_0219b848(void);
extern u8 *gAiCommandState;
extern u16 gMapConfig;
extern void **gCurrentMap;

extern u8 *gAiCommandState;
extern u8 gBattleEndState[8];

/* Gives out the AI orders of the side whose turn it is.  If any unit of the
 * current player's group is a foot unit (kinds 1..3) that has no order yet
 * (MAP_UNIT_AI_STATE nibble 0) the AI action chooser is run until it finds
 * nothing left to order. */
void Ov000_AssignAiOrders(void) {
    s32 found = 0, i;
    void *base = *gCurrentMap;
    u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];
    u8 (*units)[MAP_UNIT_STRIDE];
    u8 *unit;
    u32 kind;

    for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN; i++) {
        units = (void *)((u8 *)base + MAP_UNIT_RECORDS);
        unit = units[i];
        kind = (u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26;
        if (kind != 0 && (u8)(kind + 255) <= 2 &&
            ((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_AI_STATE) << 28) >> 28) == 0) {
            found = 1;
            break;
        }
    }
    if (!found) return;
    while (func_ov000_0219b848()) {}
}

/* Fills every cell of a byte-per-cell map layer (`layerBase`) with `value`, using
 * the map's row-offset table to find the start of each row, then selects the
 * order layer so the next redraw picks the change up. */
void FillMapCellLayer(s8 *layerBase, s8 value) {
extern void **gCurrentMap;
s8 *rows[40]; s32 y, x;
for(y=0; y<M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT); y++) {
 void *base=*gCurrentMap;
 rows[y] = (s8 *)(layerBase + ((u16 *)base)[y + 0x1bac]);
}
for(y=0; y<M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT); y++) {
 for(x=0; x<M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH); x++) {
  rows[y][x] = value;
 }
}
SelectMapLayer((void *)*gCurrentMap + MAP_CELL_ORDER);
}

/* Per-frame AI turn driver: runs the AI command phase handler over and over
 * (begin the turn, assign the orders, run the phase state machine), stopping as
 * soon as a phase has to wait for the screen; at the end of a campaign turn it
 * hands the map back instead. */
void ProcessAiCommandPhase(void) {
    for (;;) {
        switch (*gAiCommandState) {
        case 0:
            BeginAiTurn();
            break;
        case 1:
            RunAiUnitSelectionStep();
            break;
        case 2:
            PickAiUnitAction();
            break;
        case 4:
            if (((u32) gMapConfig << 22) >> 31) {
                if (IsPlayerHuman(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
                    M2C_FIELD(*gCurrentMap, u16 *, MAP_STATE) = 13;
                    return;
                }
            }
            ProcessAiTurnPlan();
            return;
        default:
            return;
        }
    }
}

/* True while the AI's turn is in one of the phases its planning task sprite
 * steps: begin the turn, run the turn plan, pick an action, or plan the orders. */
s32 IsAiCommandPlanningPhase(void) {
    switch (*gAiCommandState) {
    case AI_COMMAND_PHASE_START_TURN:
    case AI_COMMAND_PHASE_PLAN_UNITS:
    case AI_COMMAND_PHASE_PICK_ACTION:
    case AI_COMMAND_PHASE_PLAN_TURN:
        return 1;
    default:
        return 0;
    }
}

/* True while the AI's command task sprite (the one that steps the planning
 * phases) is running. */
u8 IsAiCommandTaskRunning(void) {
    s32 IsTaskSpriteRunning(M2C_UNK);
    u8 running;

    if (IsTaskSpriteRunning(AI_COMMAND_TASK_SPRITE_Z) != 0) {
        running = 1;
    } else {
        running = 0;
    }
    return running;
}

void EndAiTurn(void);
/* Per-frame handler of the AI's turn: hold still while a dialog is up or while
 * the AI command task sprite is already running, start that task while the
 * command phase is one of the planning phases, and otherwise step the phase that
 * works frame by frame: the unit's action, placing a built unit, or the end of
 * the turn. */
void UpdateAiTurn(void) {
    if (IsDialogActive()) return;
    if (IsTaskSpriteRunning(AI_COMMAND_TASK_SPRITE_Z)) return;
    if (IsAiCommandPlanningPhase()) {
        CreateTaskSprite(ProcessAiCommandPhase, AI_COMMAND_TASK_SPRITE_Z, 0x2000, 17, 0);
        return;
    }
    switch (*gAiCommandState) {
    case AI_COMMAND_PHASE_ACT:
        ProcessAiCommandStep();
        return;
    case AI_COMMAND_PHASE_PLACE_UNIT:
        AiPlaceBuildingUnit();
        return;
    case AI_COMMAND_PHASE_END_TURN:
        EndAiTurn();
        return;
    }
}

/* Ends the AI's turn: reveals the enemies it has spotted, hands the turn over
 * to the next player and resets the AI command phase, and in a link battle
 * broadcasts the turn handoff packet (weather and all) to the other consoles. */
void EndAiTurn(void) {
    MarkKnownEnemyUnits();
    EndPlayerTurn();
    gAiCommandState[AI_COMMAND_STATE_PHASE] = AI_COMMAND_PHASE_START_TURN;
    if (gBattleEndState[BATTLE_END_ENDED] != 0) {
        SendTurnEndPacket();
    }
}

/* The AI command phase of the current AI turn (AI_COMMAND_STATE_PHASE). */
u8 GetAiCommandPhase(void) {
    extern u8 *gAiCommandState;
    return gAiCommandState[AI_COMMAND_STATE_PHASE];
}

/* Move the AI's command state machine to the given AI_COMMAND_PHASE_* phase. */
void SetAiCommandPhase(u8 phase) {
    *gAiCommandState = phase;
}

/* Set the step within the current AI command phase (AI_COMMAND_STATE_STEP). */
void SetAiCommandStep(u8 step) {
    gAiCommandState[AI_COMMAND_STATE_STEP] = step;
}

