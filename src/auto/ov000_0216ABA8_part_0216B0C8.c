/* Split from ov000_0216ABA8.c; original range 0x0216B0C8–0x0216B104. */
#include "common.h"
#include "battle_map.h"
#pragma optimization_level 0
static inline u16 ScriptTurn16(void) { extern s32 *gCurrentMap; return M2C_FIELD(*gCurrentMap,u16*,0x52a2); }
static inline u16 ScriptPhase16(void) { extern s32 *gCurrentMap; return M2C_FIELD(*gCurrentMap,u16*,0x52a4); }
#pragma optimization_level reset
typedef struct ScriptPlayer16 { u8 pad[0x71]; u8 flag; u8 tail[26]; } ScriptPlayer16;
typedef struct ScriptPlayers16 { u8 pad[0x67a4]; ScriptPlayer16 players[4]; } ScriptPlayers16;
typedef struct ScriptMapNested16 { u8 pad[0x59a4]; struct { u8 entries[256][14]; } units; } ScriptMapNested16;

typedef struct ScriptUnit16 { u8 kind:6; u8 team:2; u8 rest[13]; } ScriptUnit16;
typedef struct ScriptMap16 { u8 pad[0x59a4]; ScriptUnit16 units[256]; } ScriptMap16;

/* An event script's condition list is a run of 8-byte commands.  An OR-group of
 * conditions ends with its action command (opcode 0x17, 0x18 or 0x19) and the
 * whole list ends with opcode 0x22. */
#define SCRIPT_CMD_BYTES     8    /* bytes per event-script command */
#define SCRIPT_OP_GROUP_END0 0x17 /* action command ending an OR-group of conditions */
#define SCRIPT_OP_GROUP_END1 0x18 /* ditto */
#define SCRIPT_OP_GROUP_END2 0x19 /* ditto */
#define SCRIPT_OP_LIST_END   0x22 /* ends the whole condition list */
#pragma optimization_level 0
typedef struct ScriptUnitsBlock16 { ScriptUnit16 entries[256]; } ScriptUnitsBlock16;
static inline ScriptUnitsBlock16 *ScriptBlock16(void) { extern s32 *gCurrentMap; return (ScriptUnitsBlock16*)&((ScriptMapNested16*)*gCurrentMap)->units; }
static inline ScriptUnit16 *ScriptUnits16(void) { return ScriptBlock16()->entries; }
static inline ScriptUnit16 *ScriptUnitAt16(s32 n) { return &ScriptBlock16()->entries[n]; }
static inline ScriptPlayer16 *ScriptPlayerAt16(s32 n) { extern s32 *gCurrentMap; return &((ScriptPlayers16*)*gCurrentMap)->players[n]; }
#pragma optimization_level reset

#pragma optimization_level 0
/* Evaluate a scripted condition list (8-byte commands, terminated by opcode 0x22):
 * return 1 when any condition/OR-group holds, otherwise 0. Failing groups are
 * skipped with SkipToNextConditionGroup; when applyEffects is set the action commands
 * of a satisfied group are also executed. */
s32 EvalScriptConditions(u8 *cmd, u8 *unit, u8 *target, s32 teamId, u8 applyEffects);
/* Skip the rest of the current OR-group of event-script conditions: advance one
 * command at a time until the group's terminating action command (0x17..0x19) or
 * the list terminator, and return it. */
u8 *SkipToNextConditionGroup(u8 *cmd);
#pragma optimization_level reset
/* Campaign maps have event scripts; other battle modes do not use this lookup.
 * The original reads a halfword at MAP_ID (byte offset 0x5142), not at a
 * scaled word-pointer offset. This is a corrected, still-unmatched C draft. */
void *GetMapEventScript(void) {
    void *MapData_GetEventScript(u16 mapId);
    s32 IsCampaignBattleRules(void);
    extern s32 *gCurrentMap;
    if (!IsCampaignBattleRules()) {
        return NULL;
    }
    return MapData_GetEventScript(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID));
}
#pragma optimization_level 0
/* Return whether the map's event-script condition list for the event at +0x28 of
 * the script block holds, without running that event's action commands.  A map
 * with no event script, or that event without a condition list, reports 0. */
s32 IsMapEventConditionMet(void);
#pragma optimization_level reset
/* Whether a battle-preview target of this GetTileTargetKind value is always shown
 * taking a fixed 1 damage.  The game applies no such rule, so this is always 0. */
s32 IsFixedOneDamageTarget(s32 targetKind);

/* Whether a box at (x, y) of size width x height overlaps the 256x192 screen;
 * the inlined copy of IsBoxOnScreen that clips ov000's overlay text sprites. */
s32 IsOv000BoxOnScreen(s32 x, s32 y, s32 width, s32 height);

#pragma opt_lifetimes off
void func_ov000_0216b194(void *arg0);
