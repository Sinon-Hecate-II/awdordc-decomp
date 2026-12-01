/* Split from ov000_02199614.c; original range 0x02199F38–0x0219A584. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
#include "ov000_unit_entry.h"
typedef struct { u16 value:7; } Field7;

/* Builds the influence (threat) field of one player's units.  For each unit
 * that can act it computes an influence strength and either adds it to the
 * eligible map cells' field at map+0x2840 or lets AddUnitThreatInfluence apply
 * the unit's area of effect.  MAP_ACTIVE_PLAYER names the player processed. */
void BuildPlayerInfluence(u8 player);

/* Rebuilds the influence maps from the units of every player hostile to the
 * current one: clear the AI influence maps, refresh the order overlays, build
 * each such player's unit influence, then restore the active player. */
void BuildPlayerInfluenceMaps(void);

#pragma opt_common_subs off
#pragma opt_propagation off
/* AI phase 2, one step per frame: takes the unit id under gAiUnitListCursor,
 * makes it the map's cursor unit (looking up its transport and clearing the
 * tile it stands on), resets the AI command state and runs the installed
 * gAiUnitAction callback to fill in the unit's command.  A filled command moves
 * the AI on to its action phase; otherwise the unit's tile is restored, the
 * cursor advances, and an exhausted list returns to the unit-planning phase. */
void PickAiUnitAction(void);
#pragma opt_propagation reset
#pragma opt_common_subs reset
void func_ov000_02199ce0(void);
#pragma opt_lifetimes reset
void SetMapCursor(s32 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4);

/* Abandons the AI unit action the handler is planning: resumes the context
 * PickAiUnitAction saved with SaveContext, which then skips the handler and
 * moves the AI on to its next unit. */
void AbortAiUnitAction(void) {
    M2C_UNK RestoreContext(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gAiUnitActionContext;
    RestoreContext(&gAiUnitActionContext, 1);
}

/* Copies the cursor state into the battle command record gAiCommand: the actor
 * and command kind, the cursor and the tile it moved from, the two command
 * parameters and the random seed, plus the fuel the actor has left after the
 * move.  When the battle has ended the finished record is sent over the link. */
void SetBattleCommand(s32 kind, s32 actor, s32 arg, s32 argY) {
    s32 PackCommandPath(void *, void *);
    s32 GetRandomSeed(void);
    s32 GetUnitMoveFuelCost(s32, s32);
    void SendBattleCommandPacket(s32, s32, s32, s32);
    extern s32 *gCurrentMap;
    extern u8 gCommandPath[];
    extern u8 gAiCommand[];
    extern u8 gBattleEndState[];
    PackCommandPath((u8 *)*gCurrentMap + MAP_CURSOR_PATH, gCommandPath);
    gAiCommand[AI_COMMAND_ACTOR] = (u8)actor;
    *(s32 *)(gAiCommand + AI_COMMAND_SEED) = GetRandomSeed();
    gAiCommand[AI_COMMAND_KIND] = (u8)kind;
    gAiCommand[AI_COMMAND_CURSOR_X] = (u8)*(s16 *)((u8 *)*gCurrentMap + MAP_CURSOR_X);
    gAiCommand[AI_COMMAND_CURSOR_Y] = (u8)*(s16 *)((u8 *)*gCurrentMap + MAP_CURSOR_Y);
    gAiCommand[AI_COMMAND_OLD_X] = (u8)*(s16 *)((u8 *)*gCurrentMap + MAP_CURSOR_OLD_X);
    gAiCommand[AI_COMMAND_OLD_Y] = (u8)*(s16 *)((u8 *)*gCurrentMap + MAP_CURSOR_OLD_Y);
    gAiCommand[AI_COMMAND_UNIT] = (u8)arg;
    gAiCommand[AI_COMMAND_ARG_Y] = (u8)argY;
    if (*(s32 *)((u8 *)*gCurrentMap + MAP_CURSOR_UNIT) != 0) {
        s32 fuelCost = GetUnitMoveFuelCost(*(s32 *)((u8 *)*gCurrentMap + MAP_CURSOR_UNIT),
                                     (u8)*((u8 *)*gCurrentMap + MAP_CURSOR_DIR));
        volatile u8 *actingUnit = (volatile u8 *)*(s32 *)((u8 *)*gCurrentMap + MAP_CURSOR_UNIT);
        gAiCommand[AI_COMMAND_FUEL_LEFT] = (((u32)actingUnit[0xa] << 25) >> 25) - fuelCost;
    }
    if (gBattleEndState[0] != BATTLE_END_ENDED) {
        SendBattleCommandPacket(kind, actor, arg, argY);
    }
}

/* Keeps the AI-known mark of the unit under the cursor in step with the battle
 * command being replayed: a kind-4 command (a weather change) marks the unit as
 * known to the AI, while a command that moved the cursor to another tile clears
 * the mark.  A missing or dead unit under the cursor is left alone. */
void UpdateCursorUnitAiKnown(void) {
    extern s32 *gCurrentMap;
    extern u8 gAiCommand[];
    u8 *unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);

    if (!unit || !((BattleMapUnitHead *)unit)->health) return;

    if (gAiCommand[AI_COMMAND_KIND] == 4) {
        unit[MAP_UNIT_AI_STATE] |= MAP_UNIT_AI_KNOWN;
    } else if (gAiCommand[AI_COMMAND_CURSOR_X] != gAiCommand[AI_COMMAND_OLD_X] ||
               gAiCommand[AI_COMMAND_CURSOR_Y] != gAiCommand[AI_COMMAND_OLD_Y]) {
        unit[MAP_UNIT_AI_STATE] &= ~MAP_UNIT_AI_KNOWN;
    }
}

#pragma push
#pragma opt_strength_reduction off
/* Remembers the enemy units the AI can see: for every cell of the first team's
 * visibility bitmap that holds a unit of another army, set MAP_UNIT_AI_KNOWN on
 * that unit so the AI keeps tracking it (targeting, movement blocking) even when
 * it later leaves the AI's sight.  Runs at the end of the AI's turn. */
void MarkKnownEnemyUnits(void) {
    extern s32 *gCurrentMap;
    s32 IsCellUnitOnSameArmy(s32, s16, s16);
    s32 x, y;
    u32 idx;
    u8 *map = (u8 *)*gCurrentMap;
    for (y = 0; y < M2C_FIELD(map, u16 *, MAP_HEIGHT); y++) {
        for (x = 0; x < M2C_FIELD(map, u16 *, MAP_WIDTH); x++) {
            idx = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            if ((u8)(M2C_FIELD(map + (idx >> 3), u8 *, MAP_CELL_BITMAP_TEAM_A) & (1 << (idx & 7))) &&
                M2C_FIELD(M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS) + (map + x), u8 *, MAP_CELL_VISIBLE_UNIT) != 0) {
                if (IsCellUnitOnSameArmy((u8)M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER), x, y) == 0) {
                    map = (u8 *)*gCurrentMap;
                    M2C_FIELD(map + MAP_UNIT_RECORDS + M2C_FIELD(M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS) + (map + x), u8 *, MAP_CELL_VISIBLE_UNIT) * MAP_UNIT_STRIDE, u8 *, MAP_UNIT_AI_STATE) |= MAP_UNIT_AI_KNOWN;
                }
            }
            map = (u8 *)*gCurrentMap;
        }
    }
}
/* Begins the AI's turn (the phase-0 handler of the AI command state machine):
 * points the cursor at the acting player's first unit, resets the command state,
 * runs the turn's setup steps (unit parameters, target areas, ...), and leaves
 * the state machine in phase 1. */
void BeginAiTurn(void) {
    void ClearHeldDirections(void);
    void SetupAiUnitParameters(u16);
    void UpdateAiCapabilityFlags(void);
    void ClearPropertyCellCounters(void);
    void MarkAiTargetAreas(void);
    void ClearAiUnitActions(void);
    void ClearAiUnitLoadCounts(void);
    void CountEnemyProperties(void);
    void Ov000_AssignAiOrders(void);
    void func_ov000_02181c88(void);
    void ResetAiTurnState(void);
    void UpdateAiSupplyStates(void);
    s32 AiMayAttackMapFeatures(void);
    extern s32 *gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 *gAiCommandState;

    {
        u8 *map = *(u8 **)gCurrentMap;
        u16 player = *(u16 *)(map + MAP_CURRENT_PLAYER);
        map[MAP_CURSOR_UNIT_ID] = (u8)gPlayerUnitIdBase[player];
    }
    {
        u8 *map = *(u8 **)gCurrentMap;
        *(u8 **)(map + MAP_CURSOR_UNIT) = map + MAP_UNIT_RECORDS + map[MAP_CURSOR_UNIT_ID] * 0xe;
    }
    ClearHeldDirections();
    gAiCommandState[AI_COMMAND_STATE_WEATHER] = (*(u8 **)gCurrentMap)[MAP_WEATHER];
    if ((*(u8 **)gCurrentMap)[MAP_WEATHER_MODE] == 1) {
        gAiCommandState[AI_COMMAND_STATE_PLAN_WEATHER] = 0;
    } else {
        gAiCommandState[AI_COMMAND_STATE_PLAN_WEATHER] = (*(u8 **)gCurrentMap)[MAP_WEATHER];
    }
    SetupAiUnitParameters(*(u16 *)(*(u8 **)gCurrentMap + MAP_CURRENT_PLAYER));
    UpdateAiCapabilityFlags();
    ClearPropertyCellCounters();
    MarkAiTargetAreas();
    ClearAiUnitActions();
    ClearAiUnitLoadCounts();
    CountEnemyProperties();
    Ov000_AssignAiOrders();
    func_ov000_02181c88();
    ResetAiTurnState();
    UpdateAiSupplyStates();
    if (AiMayAttackMapFeatures() == 1) {
        gAiCommandState[AI_COMMAND_STATE_FLAGS] |= 0x04;
    } else {
        gAiCommandState[AI_COMMAND_STATE_FLAGS] &= ~0x04;
    }
    gAiCommandState[AI_COMMAND_STATE_FLAGS] |= 0x08;
    gAiCommandState[0x2] = 0;
    gAiCommandState[AI_COMMAND_STATE_STEP] = 0;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = 1;
}

#pragma pop
/* Reset the AI turn state's phase and built-unit placement step at the start of
 * the AI's turn (BeginAiTurn). */
void ResetAiTurnState(void) {
    extern void *gAiState;

    M2C_FIELD(gAiState, u8 *, AI_STATE_PHASE) = 0;
    M2C_FIELD(gAiState, u8 *, AI_STATE_PLACE_STEP) = 0;
}

/* Reset the per-property bookkeeping of the map's property-cell table for the AI
 * turn: the use count and the two extra counter bytes (0x04/0x05) of all
 * MAP_PROPERTY_MAX records. */
void ClearPropertyCellCounters(void) {
    extern s32 *gCurrentMap;
    s32 i;
    u8 *record;

    i = 0;
    record = *gCurrentMap + MAP_PROPERTY_CELLS;
    do {
        M2C_FIELD(record, s8 *, MAP_PROPERTY_COUNT) = 0;
        M2C_FIELD(record, s8 *, 4) = 0;
        i += 1;
        M2C_FIELD(record, s8 *, 5) = 0;
        record += MAP_PROPERTY_STRIDE;
    } while (i < MAP_PROPERTY_MAX);
}

/* Count player `player`'s properties from the eight per-kind counters in the
 * player's map record, plus one; the AI weighs the enemy total with it. */
s32 CountPlayerProperties(s32 player) {
    extern s32 *gCurrentMap;
    u8 *record = (u8 *)*gCurrentMap + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
    s32 sum = 0;
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 1];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 0];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 2];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 3];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 4];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 5];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 6];
    sum += record[PLAYER_REC_PROPERTY_COUNTS + 7];
    return sum + 1;
}

#pragma push
#pragma opt_strength_reduction off
/* For every property cell in the map's property list: if the cell is not marked
 * in the score layer yet, flood-fills a foot unit's movement range from it
 * (using the order layer as scratch), marks every reached cell in the score
 * layer, and counts the distinct target areas it found. */
void MarkAiTargetAreas(void) {
void SelectMapLayer(s32);
void FillMapLayer(s32);
M2C_UNK FloodFillUnitRange(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
extern s32 *gCurrentMap;
extern u8 *gAiCommandState;
s32 areaCount=0;
u8 *entry;
s32 col,row;
u8 *map;
SelectMapLayer((s32)*gCurrentMap+MAP_CELL_SCORE);
FillMapLayer(areaCount);
SelectMapLayer((s32)*gCurrentMap+MAP_CELL_ORDER);
map=(u8 *)*gCurrentMap;
for(entry=map+MAP_PROPERTY_CELLS;*entry!=MAP_PROPERTY_END;entry+=MAP_PROPERTY_STRIDE){
if(M2C_FIELD(map+M2C_FIELD(entry,u8 *,MAP_PROPERTY_X)+M2C_FIELD(map+M2C_FIELD(entry,u8 *,MAP_PROPERTY_Y)*2,u16 *,MAP_ROW_OFFSETS),s8 *,MAP_CELL_SCORE)==0){
FloodFillUnitRange(M2C_FIELD(entry,u8 *,MAP_PROPERTY_X),M2C_FIELD(entry,u8 *,MAP_PROPERTY_Y),1,0x6e,0);
map=(u8 *)*gCurrentMap;
for(row=0;row<M2C_FIELD(map,u16 *,MAP_HEIGHT);row++){
for(col=0;col<M2C_FIELD(map,u16 *,MAP_WIDTH);col++){
if(M2C_FIELD(map+row*4,s8 **,MAP_GRID)[col]>=0){
M2C_FIELD(map+col+M2C_FIELD(map+row*2,u16 *,MAP_ROW_OFFSETS),u8 *,MAP_CELL_SCORE)=1;
}
map=(u8 *)*gCurrentMap;
}
}
areaCount++;
}
}
M2C_FIELD(gAiCommandState,u8 *,AI_COMMAND_STATE_TARGET_AREAS)=areaCount;
}
#pragma pop
