/* Split from ov000_02199614.c; original range 0x02199CE0–0x02199F38. */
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
void func_ov000_02199ce0(void) {
void SendLinkCommand(void *,s32);
extern u8 data_ov000_021df7d0[];
extern u8 gBattleCommand[];
s32 i;
u8 *s;
u8 *d;
s=data_ov000_021df7d0;
d=gBattleCommand;
d[0]=s[0]; d[2]=s[2]; d[3]=s[3]; d[4]=s[4]; d[5]=s[5]; d[1]=s[1];
*(s32 *)(d+8)=*(s32 *)(s+8);
d[6]=s[6]; d[7]=s[7]; d[0x12]=s[0x12];
for(i=0;i<6;i++,s++,d++) d[12]=s[12];
SendLinkCommand(gBattleCommand,0x14);
}
#pragma opt_lifetimes reset
void SetMapCursor(s32 arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4) {
    void func_ov000_0217e798(M2C_UNK, M2C_UNK, u8 *, u8 *, u8 *);
    void MarkCaptureUnitHasTarget(s32);
    M2C_UNK RestoreContext(M2C_UNK *, M2C_UNK);
    void BuildUnitMoveRange(void *);
    void BuildMovePathForTile(M2C_UNK, M2C_UNK, s32);
    s32 PackCommandPath(void *, void *);
    s32 GetRandomSeed(void);
    s32 GetUnitMoveFuelCost(s32, s32);
    void func_ov000_02199ce0(void);
    extern s32 *gCurrentMap;
    extern M2C_UNK gAiUnitActionContext;
    extern u8 gCommandPath[];
    extern u8 gAiCommand[];
    extern u8 gBattleEndState[];

    u8 *unit;
    s32 result;
    u8 *state;

    func_ov000_0217e798(arg0, arg1, &arg2, &arg3, &arg4);

    MarkCaptureUnitHasTarget(arg2);

    unit = *(u8 **)((u8 *)*gCurrentMap + 0x52D0);

    if (unit[1] == arg0 && unit[2] == arg1 &&
        (arg2 == 2 || ((u8 *)*gCurrentMap)[0x52D6] != 0)) {

        unit[0xA] |= 0x80;
        RestoreContext(&gAiUnitActionContext, 1);
    }
    BuildUnitMoveRange(unit);
        BuildMovePathForTile(arg0, arg1, (s32)(((u8 *)*gCurrentMap) + 0x5388));
        PackCommandPath(((u8 *)*gCurrentMap) + 0x5388, gCommandPath);

        gAiCommand[1] = ((u8 *)*gCurrentMap)[0x52D4];

        *(s32 *)(gAiCommand + 8) = GetRandomSeed();

        gAiCommand[4] = (u8)*((s16 *)(((u8 *)*gCurrentMap) + 0x52D8));
        gAiCommand[5] = (u8)*((s16 *)(((u8 *)*gCurrentMap) + 0x52DA));
        gAiCommand[2] = (u8)arg0;
        gAiCommand[3] = (u8)arg1;
        gAiCommand[0] = arg2;
        gAiCommand[6] = arg3;
        gAiCommand[7] = arg4;

        result=GetUnitMoveFuelCost((s32)*(u8 **)((u8 *)*gCurrentMap+0x52d0),((u8 *)*gCurrentMap)[0x52d5]);
        state=gAiCommand;
        unit=*(u8 **)((u8 *)*gCurrentMap+0x52d0);
        ((volatile u8 *)state)[0x13] = 1;
        ((volatile u8 *)state)[0x12] = ((u32)(unit[10]<<25)>>25)-result;

    if (*(volatile u8 *)gBattleEndState != 0) {
        func_ov000_02199ce0();
    }
    RestoreContext(&gAiUnitActionContext, 1);
}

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
