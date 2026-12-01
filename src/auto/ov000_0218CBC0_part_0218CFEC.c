/* Split from ov000_0218CBC0.c; original range 0x0218CFEC–0x0218D040. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

typedef struct { u8 kind:6; u8 flags:2; u8 pad[5]; u16 health:7; u16 flags2:4; u16 value:5; u8 tail[6]; } Unit0218C4;

#pragma opt_strength_reduction off
M2C_UNK SelectDirectAttackTarget(void);
#pragma opt_strength_reduction reset
/* AI: pick the attack target for the unit under the cursor. A direct-range unit
 * scans its neighbouring tiles for a target; an indirect unit runs the ranged
 * attack action instead. */
void SelectUnitAttackTarget(void) {
    M2C_UNK SelectIndirectAttackAction(M2C_UNK);
    M2C_UNK SelectDirectAttackTarget();
    s32 GetUnitAttackClass(u32);
    extern void **gCurrentMap;
    s32 attackClass;

    attackClass = GetUnitAttackClass((u32) (*M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT) << 0x1A) >> 0x1A);
    switch (attackClass) {
    case UNIT_ATTACK_DIRECT:
        SelectDirectAttackTarget();
        return;
    case UNIT_ATTACK_INDIRECT:
        SelectIndirectAttackAction(0);
        return;
    }
}

#pragma opt_strength_reduction off
void ChooseAiUnitMoveDestination(void *allowCurrentCell);
#pragma opt_strength_reduction reset
/* Whether the unit under the cursor is worth acting on during the AI turn:
 * it can act if it is healthy (>90 HP), or if it is otherwise in need of
 * attention: below half fuel (for non-infantry/mech kinds) or, for an
 * ammo-armed kind, down to 3 or fewer shots. */
s32 AiUnitCanAct(void);

#pragma opt_strength_reduction off
/* AI: scans the map for the best tile to move the currently selected unit to
 * (using the per-cell move score) or, if a transport is available, the tile of a
 * transport unit, then places the cursor on it. */
void FindBestMoveTarget(void);
#pragma opt_strength_reduction reset
