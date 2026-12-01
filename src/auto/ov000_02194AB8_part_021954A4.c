/* Split from ov000_02194AB8.c; original range 0x021954A4–0x02195574. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind1955;

#pragma opt_strength_reduction off
#pragma opt_common_subs on
#pragma opt_instruction_scheduling off
int FindEnemyUnitAttackPosition(short *arg0);
#pragma opt_instruction_scheduling reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Pick a destination from which the AI's current unit can attack an enemy unit
 * and plan the move there. */
void PlanEnemyUnitAttackDestination(void) {
    s32 FindEnemyUnitAttackPosition(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 target[2];

    if (FindEnemyUnitAttackPosition(target) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(target[0], target[1]) == 0) {
        return;
    }
    PlanMoveDestination(target[0], target[1]);
}

/* Plan an attack on the enemy HQ: refresh the current unit's move range and
 * threat map, pick a destination next to the enemy HQ, and confirm the unit can
 * attack from there; on success writes the position to outPos and returns 1. */
s32 FindEnemyHqAttackPositionAlt(s16 *outPos) {
    void GetAiUnitRange();
    void BuildAiUnitThreatRange();
    s32 SelectEnemyHqDestination(s16 *);
    s32 FindAttackPosition(s16 *);
    s16 pos[2];

    GetAiUnitRange();
    BuildAiUnitThreatRange();
    if (SelectEnemyHqDestination(pos) == 0) {
        return 0;
    }
    if (FindAttackPosition(pos) == 0) {
        return 0;
    }
    outPos[0] = pos[0];
    outPos[1] = pos[1];
    return 1;
}

/* Plan an attack on the enemy HQ by the alternative picker: find a position
 * from which the enemy HQ can be attacked, drop it when the acting unit may not
 * end its move there, and otherwise plan the unit's move to that position. */
void PlanEnemyHqAttackDestinationAlt(void) {
    s32 FindEnemyHqAttackPositionAlt(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 sp0[2];

    if (FindEnemyHqAttackPositionAlt(sp0) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(sp0[0], sp0[1]) == 0) {
        return;
    }
    PlanMoveDestination(sp0[0], sp0[1]);
}

#pragma opt_strength_reduction off
s32 SelectCapturablePropertyDestination(s16 *out);
#pragma opt_strength_reduction reset
/* Plan the AI's current unit move to a capturable property: pick the destination
 * and, when the unit may not end its move there, plan the move to it. */
void PlanCapturablePropertyDestination(void);

#pragma opt_strength_reduction off
/* Picks a destination tile for an AI unit that should fall back to a friendly
 * property: among reachable tiles owned by the current player it takes the one
 * with the lowest movement cost, avoiding indirect-attack threat for indirect
 * attackers. Returns the tile in `out` (0 if none was found). */
s32 SelectPropertyDestination(s16 *out);
#pragma opt_strength_reduction reset

