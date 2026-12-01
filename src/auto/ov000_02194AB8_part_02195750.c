/* Split from ov000_02194AB8.c; original range 0x02195750–0x021959CC. */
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
void PlanEnemyUnitAttackDestination(void);

/* Plan an attack on the enemy HQ: refresh the current unit's move range and
 * threat map, pick a destination next to the enemy HQ, and confirm the unit can
 * attack from there; on success writes the position to outPos and returns 1. */
s32 FindEnemyHqAttackPositionAlt(s16 *outPos);

/* Plan an attack on the enemy HQ by the alternative picker: find a position
 * from which the enemy HQ can be attacked, drop it when the acting unit may not
 * end its move there, and otherwise plan the unit's move to that position. */
void PlanEnemyHqAttackDestinationAlt(void);

#pragma opt_strength_reduction off
s32 SelectCapturablePropertyDestination(s16 *out);
#pragma opt_strength_reduction reset
/* Plan the AI's current unit move to a capturable property: pick the destination
 * and, when the unit may not end its move there, plan the move to it. */
void PlanCapturablePropertyDestination(void) {
    s32 SelectCapturablePropertyDestination(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 target[2];

    if (SelectCapturablePropertyDestination(target) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(target[0], target[1]) == 0) {
        return;
    }
    PlanMoveDestination(target[0], target[1]);
}

#pragma opt_strength_reduction off
/* Picks a destination tile for an AI unit that should fall back to a friendly
 * property: among reachable tiles owned by the current player it takes the one
 * with the lowest movement cost, avoiding indirect-attack threat for indirect
 * attackers. Returns the tile in `out` (0 if none was found). */
s32 SelectPropertyDestination(s16 *out) {
    s32 IsPropertyTerrain(s32);
    s32 GetUnitAttackClass(s32);
    s32 CanReachEnemyUnit(s32, s32, s32, s32);
    void FloodFillUnitRange(u8, u8, s32, s32, s32);
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags[];
    extern void *gAiUnitTypeTuning;
    UnitKind1955 *acting;
    s32 kind;
    u8 kindFlags;
    register s32 targetX=-1, targetY=-1, bestCost=0x7fff, y, x;
    s32 attackClass;
    acting = *(UnitKind1955 **)((u8 *)*gCurrentMap + MAP_CURSOR_UNIT);
    kind = acting->kind;
    kindFlags = gUnitKindFlags[kind * 0x70];
    if (kindFlags & 0x20) return 0;
    FloodFillUnitRange(M2C_FIELD(acting, u8 *, MAP_UNIT_X), M2C_FIELD(acting, u8 *, MAP_UNIT_Y), kind, 110, 0);
    for (y=0;y<M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT);y++) {
        for (x = 0; x < M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH); x++) {
            u8 *map; u16 rowOffset; u8 terrain; s8 moveCost; u8 threat; u8 threatLimit;
            if (M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x] < 0) continue;
            map = (u8 *)*gCurrentMap;
            rowOffset = *(u16 *)(map + MAP_ROW_OFFSETS + y * 2);
            terrain = *(u8 *)(map + x + rowOffset + MAP_CELL_TERRAIN);
            if (IsPropertyTerrain(terrain & MAP_TERRAIN_KIND_MASK) == 0) continue;
            map = (u8 *)*gCurrentMap;
            rowOffset = *(u16 *)(map + MAP_ROW_OFFSETS+y*2);
            terrain = *(u8 *)(map+x+rowOffset+MAP_CELL_TERRAIN);
            if (*(u16 *)(map + MAP_CURRENT_OWNER) != (terrain & MAP_TERRAIN_OWNER_MASK)) continue;
            moveCost = M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x];
            if (bestCost < moveCost) continue;
            if (!CanReachEnemyUnit(x, y, 2, 5)) continue;
            attackClass = GetUnitAttackClass((*(UnitKind1955 **)((u8 *)*gCurrentMap + MAP_CURSOR_UNIT))->kind);
            if (attackClass == 1) {
                threatLimit = ((u8 *)gAiUnitTypeTuning)[2];
                map=(u8 *)*gCurrentMap; rowOffset=*(u16 *)(map+MAP_ROW_OFFSETS+y*2);
                threat = *(u8 *)(map + x + rowOffset + MAP_CELL_THREAT_INDIRECT);
                if (threat >= threatLimit) continue;
            }
            targetX = x; targetY = y; bestCost = M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x];
        }
    }
finish:
    if (bestCost == 0x7fff) return 0;
    out[0] = (s16)targetX; out[1] = (s16)targetY;
    return 1;
}
#pragma opt_strength_reduction reset

