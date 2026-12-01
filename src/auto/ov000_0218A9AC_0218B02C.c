/* 3 functions from 0x0218A9AC to 0x0218B0D8 (ov000), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind0218;
extern void **gCurrentMap;
extern void *gAiCommandState;
extern void (*gAiUnitAction)(void);
void ClearUnitMoveTarget(void);
void ChooseAiUnitMoveDestination(int);
void func_ov000_0218d908(void);
void ClearAiInfluenceMaps(void);
void SetMapCursor(int, int, int, int, int);


/* Last step of the acting AI unit's action: mark its destination as chosen, pick
   and finalize that destination, and - unless the caller already suppressed the
   fallback - clear the influence maps and run the unit's default action. Finally
   clear the move target and put the cursor on the unit. A carried unit does
   nothing. */
void FinishAiUnitAction(void) {
    u16 flags;
    u8 *unit;
    if (*(u8 *)((u8 *)*gCurrentMap + MAP_CURSOR_CARRIER)) return;
    *(u16 *)((u8 *)gAiCommandState + AI_COMMAND_STATE_ACTION_FLAGS) |= AI_ACTION_DESTINATION_CHOSEN;
    func_ov000_0218d908();
    ChooseAiUnitMoveDestination(1);
    flags = *(u16 *)((u8 *)gAiCommandState + AI_COMMAND_STATE_ACTION_FLAGS);
    if (!(flags & AI_ACTION_SKIP_REPLAN)) {
        *(u16 *)((u8 *)gAiCommandState + AI_COMMAND_STATE_ACTION_FLAGS) = flags | AI_ACTION_SKIP_REPLAN;
        ClearAiInfluenceMaps();
        gAiUnitAction();
    }
    ClearUnitMoveTarget();
    unit = *(u8 **)((u8 *)*gCurrentMap + MAP_CURSOR_UNIT);
    SetMapCursor(unit[1], unit[2], 2, 0, 0);
}
