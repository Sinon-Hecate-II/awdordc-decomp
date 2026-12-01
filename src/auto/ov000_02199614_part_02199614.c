/* Split from ov000_02199614.c; original range 0x02199614–0x02199CE0. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
#include "ov000_unit_entry.h"
typedef struct { u16 value:7; } Field7;

/* Builds the influence (threat) field of one player's units.  For each unit
 * that can act it computes an influence strength and either adds it to the
 * eligible map cells' field at map+0x2840 or lets AddUnitThreatInfluence apply
 * the unit's area of effect.  MAP_ACTIVE_PLAYER names the player processed. */
void BuildPlayerInfluence(u8 player) {
extern s32 *gCurrentMap;
extern u16 gPlayerUnitIdBase[];
s32 IsCurrentPlayerAiControlled(s32);
s32 GetModifiedDamagePercent(s32,s32);
s32 ApplyAttackBonus(s32,s32,s32);
s32 ApplyCoZoneBonus(s32,s32,void*);
s32 ApplyHealthBonus(s32,void*,s32);
void AddUnitThreatInfluence(void*,s32,s32,s32,s32,s32,s32);
s32 IsCarrierUnitKind(s32);
s32 GetUnitAttackClass(s32);
s32 GetUnitMoveRange(s32,s32);
s32 FloodFillUnitRange(s32,s32,s32,s32,s32);
void MarkAdjacentCells(s32);
s32 tileX,tileY;
s32 unitId,influence;
UnkStruct_ov000_021A860C *unit;
u8 *map,*cell;
s32 owner,id,amount;
if(!IsCurrentPlayerAiControlled(21))return;
M2C_FIELD(*gCurrentMap,u16 *,MAP_ACTIVE_PLAYER)=player;
for(unitId=gPlayerUnitIdBase[player]+1;unitId<gPlayerUnitIdBase[player]+51;unitId++){
map=(u8 *)*gCurrentMap;
unit=(UnkStruct_ov000_021A860C *)(map+MAP_UNIT_RECORDS+unitId*14);
if(!unit->unk0)continue;
if(M2C_FIELD(unit,u16 *,4)&8){
s32 unitY=((u8 *)unit)[2];s32 unitX=((u8 *)unit)[1];s32 row=M2C_FIELD(map+unitY*2,u16 *,MAP_ROW_OFFSETS);
id=M2C_FIELD(map+unitX+row,u8 *,0x508);
if(!IsCarrierUnitKind(((UnkStruct_ov000_021A860C *)(map+id*14+MAP_UNIT_RECORDS))->unk0))continue;
}
influence=GetModifiedDamagePercent(unit->unk0,21);
if(influence<25)continue;
influence=ApplyAttackBonus(influence,0,unit->unk0_6);
influence=ApplyCoZoneBonus(influence,0,unit);
influence=ApplyHealthBonus(influence,unit,unit->unk6);
if(!GetUnitAttackClass(unit->unk0)){
if(unit){if(!unit)id=0;else id=unit-(UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap+MAP_UNIT_RECORDS);owner=(id>>6)+1;}else owner=0;
owner=GetUnitMoveRange(owner,unit->unk0);
FloodFillUnitRange(((u8 *)unit)[1],((u8 *)unit)[2],unit->unk0,owner,1);
MarkAdjacentCells(111);
for(tileY=0;tileY<M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT);tileY++){
for(tileX=0;tileX<M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH);tileX++){
map=(u8 *)*gCurrentMap;
if(((s8 **)(map+0x52e8))[tileY][tileX]>=0){
cell=map+tileX+((u16 *)map)[tileY+0x1bac];
amount=influence+((u8 *)(cell+0x2000))[0x840];
if(amount>=255)amount=255;
M2C_FIELD(cell,u8 *,0x2840)=amount;
}
}
}
}else AddUnitThreatInfluence(unit,influence,21,100,0,1,0);
}
}

/* Rebuilds the influence maps from the units of every player hostile to the
 * current one: clear the AI influence maps, refresh the order overlays, build
 * each such player's unit influence, then restore the active player. */
void BuildPlayerInfluenceMaps(void) {
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(u16, s32);
    void ClearAiInfluenceMaps(void);
    void func_ov000_02197990(void);
    void BuildInfluenceMapsNoOp(void);
    void BuildPlayerInfluence(u8);
    extern s32 *gCurrentMap;
    u16 savedPlayer;
    s32 player;

    savedPlayer = M2C_FIELD(*gCurrentMap, u16 *, MAP_ACTIVE_PLAYER);
    ClearAiInfluenceMaps();
    func_ov000_02197990();
    BuildInfluenceMapsNoOp();
    for (player = 1; player < 5; player++) {
        if (IsPlayerActive(player) != 0 && IsSameTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), player) == 0) {
            BuildPlayerInfluence(player);
        }
    }
    M2C_FIELD(*gCurrentMap, u16 *, MAP_ACTIVE_PLAYER) = savedPlayer;
}

#pragma opt_common_subs off
#pragma opt_propagation off
/* AI phase 2, one step per frame: takes the unit id under gAiUnitListCursor,
 * makes it the map's cursor unit (looking up its transport and clearing the
 * tile it stands on), resets the AI command state and runs the installed
 * gAiUnitAction callback to fill in the unit's command.  A filled command moves
 * the AI on to its action phase; otherwise the unit's tile is restored, the
 * cursor advances, and an exhausted list returns to the unit-planning phase. */
void PickAiUnitAction(void)
{
    s32 NextRandomValue(void);
    s32 Modulo(s32, s32);
    s32 SaveContext(void *);
    s32 GetAiUnitMoveRange(BattleMapUnitHead *);
    extern s32 *gCurrentMap;
    extern u8 *gAiUnitListCursor;
    extern u8 *gAiCommandState;
    extern u8 *gAiSettings;
    extern u8 *gAiUnitTypeTuning;
    extern u8 gAiCommand[];
    extern M2C_UNK gAiUnitActionContext;
    extern void (*gAiUnitAction)(void);

    s32 id = *gAiUnitListCursor;
    if (id == AI_UNIT_LIST_END) {
        gAiCommandState[AI_COMMAND_STATE_PHASE] = AI_COMMAND_PHASE_PLAN_UNITS;
        return;
    }

    if (id != AI_UNIT_LIST_NO_UNIT) {
        BattleMapUnitHead *unit;
        u8 *map;
        u16 flags;
        s32 slot;
        M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_UNIT_ID) = id;
        map = (u8 *)*gCurrentMap;
        slot = M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID);
        M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT) =
            (BattleMapUnitHead *)(map + MAP_UNIT_RECORDS) + slot;
        {
            u8 *settings = gAiSettings;
            unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
            gAiUnitTypeTuning = settings + 0x14 + 12 * (unit->kind - 1);
        }
        M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_CARRIER) = 0;
        unit = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT);
        flags = unit->flags;
        if ((flags & 1) || !unit->kind) {
            gAiUnitListCursor++;
            return;
        }
        if (flags & 8) {
            s32 x, y, row;
            unit->flags = flags & ~8;
            map = (u8 *)*gCurrentMap;
            unit = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT);
            y = unit->y;
            x = unit->x;
            row = M2C_FIELD(map + 2 * y, u16 *, MAP_ROW_OFFSETS);
            M2C_FIELD(map, u8 *, MAP_CURSOR_CARRIER) = map[x + row];
        }

        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_X) = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->x;
        M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_X) = M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_X);
        M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_Y) = M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT)->y;
        M2C_FIELD(*gCurrentMap, s16 *, MAP_CURSOR_OLD_Y) = M2C_FIELD(*gCurrentMap, s16 *, MAP_PATH_Y);
        gAiCommandState[AI_COMMAND_STATE_FLAGS] &= ~1;
        gAiCommandState[AI_COMMAND_STATE_FLAGS] &= ~2;
        M2C_FIELD(gAiCommandState, u16 *, AI_COMMAND_STATE_ACTION_FLAGS) = 0;
        gAiCommand[AI_COMMAND_KIND] = 0;
        gAiCommand[AI_COMMAND_READY] = 0;
        gAiCommand[AI_COMMAND_UNIT] = 0;
        gAiCommand[AI_COMMAND_ARG_Y] = 0;
        map = (u8 *)*gCurrentMap;
        if (!M2C_FIELD(map, u8 *, MAP_CURSOR_CARRIER)) {
            s32 x, y, row;
            unit = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT);
            y = unit->y;
            x = unit->x;
            row = M2C_FIELD(map + 2 * y, u16 *, MAP_ROW_OFFSETS);
            map[x + row] = 0;
        }
        gAiCommandState[AI_COMMAND_STATE_TIEBREAK] = Modulo(NextRandomValue(), 100);
        gAiCommandState[AI_COMMAND_STATE_MOVE_RANGE] = GetAiUnitMoveRange(M2C_FIELD(*gCurrentMap, BattleMapUnitHead **, MAP_CURSOR_UNIT));
    } else {
        gAiCommand[AI_COMMAND_READY] = 0;
    }

    if (SaveContext(&gAiUnitActionContext) == 0)
        gAiUnitAction();
    if (!gAiCommand[AI_COMMAND_READY]) {
        if (*gAiUnitListCursor != AI_UNIT_LIST_NO_UNIT) {
            u8 *map = (u8 *)*gCurrentMap;
            if (M2C_FIELD(map, u8 *, MAP_CURSOR_CARRIER)) {
                M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT)->flags |= 8;
                M2C_FIELD(*gCurrentMap, u8 *, MAP_CURSOR_CARRIER) = 0;
            } else {
                BattleMapUnitHead *unit = M2C_FIELD(map, BattleMapUnitHead **, MAP_CURSOR_UNIT);
                s32 tileUnitId = M2C_FIELD(map, u8 *, MAP_CURSOR_UNIT_ID);
                s32 y = unit->y;
                s32 x = unit->x;
                s32 row = M2C_FIELD(map + 2 * y, u16 *, MAP_ROW_OFFSETS);
                map[x + row] = tileUnitId;
            }
        }
        gAiUnitListCursor++;
        return;
    }
    gAiUnitListCursor++;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = AI_COMMAND_PHASE_ACT;
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
void func_ov000_02199ce0(void);
#pragma opt_lifetimes reset
void SetMapCursor(s32 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4);

/* Abandons the AI unit action the handler is planning: resumes the context
 * PickAiUnitAction saved with SaveContext, which then skips the handler and
 * moves the AI on to its next unit. */
void AbortAiUnitAction(void);

/* Copies the cursor state into the battle command record gAiCommand: the actor
 * and command kind, the cursor and the tile it moved from, the two command
 * parameters and the random seed, plus the fuel the actor has left after the
 * move.  When the battle has ended the finished record is sent over the link. */
void SetBattleCommand(s32 kind, s32 actor, s32 arg, s32 argY);

/* Keeps the AI-known mark of the unit under the cursor in step with the battle
 * command being replayed: a kind-4 command (a weather change) marks the unit as
 * known to the AI, while a command that moved the cursor to another tile clears
 * the mark.  A missing or dead unit under the cursor is left alone. */
void UpdateCursorUnitAiKnown(void);

#pragma push
#pragma opt_strength_reduction off
/* Remembers the enemy units the AI can see: for every cell of the first team's
 * visibility bitmap that holds a unit of another army, set MAP_UNIT_AI_KNOWN on
 * that unit so the AI keeps tracking it (targeting, movement blocking) even when
 * it later leaves the AI's sight.  Runs at the end of the AI's turn. */
void MarkKnownEnemyUnits(void);
/* Begins the AI's turn (the phase-0 handler of the AI command state machine):
 * points the cursor at the acting player's first unit, resets the command state,
 * runs the turn's setup steps (unit parameters, target areas, ...), and leaves
 * the state machine in phase 1. */
void BeginAiTurn(void);

#pragma pop
/* Reset the AI turn state's phase and built-unit placement step at the start of
 * the AI's turn (BeginAiTurn). */
void ResetAiTurnState(void);

/* Reset the per-property bookkeeping of the map's property-cell table for the AI
 * turn: the use count and the two extra counter bytes (0x04/0x05) of all
 * MAP_PROPERTY_MAX records. */
void ClearPropertyCellCounters(void);

/* Count player `player`'s properties from the eight per-kind counters in the
 * player's map record, plus one; the AI weighs the enemy total with it. */
s32 CountPlayerProperties(s32 player);

#pragma push
#pragma opt_strength_reduction off
/* For every property cell in the map's property list: if the cell is not marked
 * in the score layer yet, flood-fills a foot unit's movement range from it
 * (using the order layer as scratch), marks every reached cell in the score
 * layer, and counts the distinct target areas it found. */
void MarkAiTargetAreas(void);
#pragma pop
