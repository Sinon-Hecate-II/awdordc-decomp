/* Split from ov000_02179E48.c; original range 0x0217AB10–0x0217ACD4. */
#include "common.h"
#include "battle_map.h"
static inline s32 MapSearchDistance(s32 x0, s32 y0, s32 x1, s32 y1) {
    s32 distance = 0;
    if (x0 - x1 > 0) distance += x0 - x1;
    else distance += x1 - x0;
    if (y0 - y1 > 0) distance += y0 - y1;
    else distance += y1 - y0;
    return distance;
}

#pragma opt_strength_reduction off
/* Moves `pos` to the nearest free tile inside the selected unit's attack ring
 * (closer tiles win, then cheaper terrain); returns 0 when no tile is found.
 * Direct-only and non-attacking units leave the position unchanged. */
s32 FindAttackPosition(void *pos);
#pragma opt_strength_reduction off
/* True when a friendly unit within 4 tiles of the target would damage it better than the selected unit. */
s32 HasBetterAttackerNearby(void *target);
#pragma opt_strength_reduction reset
/* Expand one neighbour (in direction dir) of the current node of the movement
 * flood fill: enqueue the tile when it is on the map, within the cost limit and
 * cheaper than the tile was reached before. */
void ExpandMoveSearchNode(s32 dir);

void func_ov000_0217a59c(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#pragma opt_common_subs off
u8 func_ov000_0217a8a0(s32 x, s32 y, s32 arg2);
#pragma opt_common_subs reset
s32 func_ov000_0217aa2c(s32 x,s32 y);

/* Returns 1 when the cell (x, y) holds a unit the viewing player can see (its
 * MAP_CELL_VISIBLE_UNIT id is nonzero) that is not on the current player's team. */
u8 IsEnemyUnitAt(s32 x, s32 y, s32 unused) {
    extern void **gCurrentMap;
    s32 IsUnitOnCurrentTeam(s32);
    void *map = *gCurrentMap;
    u8 unitId = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_VISIBLE_UNIT);
    if (unitId == 0) return 0;
    return IsUnitOnCurrentTeam(unitId) != 1;
}

/* AI move-search goal: true when the tile (x, y) holds an enemy unit whose kind
 * the moving unit kind `attackerKind` damages for more than a token amount. */
u8 IsAttackableEnemyMoveGoal(s32 x, s32 y, s32 attackerKind) {
    extern void **gCurrentMap;
    s32 GetUnitDamagePercent(s32, s32);
    void *base;
    u8 unitId;
    if (IsEnemyUnitAt(x, y, 0) == 0) return 0;
    base = *gCurrentMap;
    unitId = M2C_FIELD(base + (x + M2C_FIELD(base + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, MAP_CELL_VISIBLE_UNIT);
    return GetUnitDamagePercent(attackerKind, ((u32)(M2C_FIELD(base + unitId * MAP_UNIT_STRIDE, u8 *, MAP_UNIT_RECORDS) << 26) >> 26)) > 1;
}

/* AI move-search goal for property tiles: true for a property cell that holds no
   unit, or holds a unit of the current player that is not a foot unit. */
u8 IsPropertyMoveGoal(s32 x, s32 y) {
    extern void **gCurrentMap;
    s32 IsPropertyCell(s32, s32);
    s32 IsCurrentPlayerUnit(s32);
    s32 IsFootUnitKind(s32);
    void *map;
    s32 unitId;

    if (IsPropertyCell(x, y) == 0) return 0;
    map = *gCurrentMap;
    unitId = M2C_FIELD(map + (x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS)), u8 *, 0);
    if (unitId == 0) return 1;
    if (IsCurrentPlayerUnit((s16)unitId) == 0) return 0;
    return IsFootUnitKind(((u32)(M2C_FIELD(*gCurrentMap + unitId * MAP_UNIT_STRIDE, u8 *, MAP_UNIT_RECORDS) << 26) >> 26)) == 0;
}

/* Move-search goal: true when tile (x, y) is a base owned by the current player
 * (its terrain kind is MAP_TERRAIN_BASE and its owner bits are the current
 * player's). */
u8 IsOwnedBaseMoveGoal(s32 x, s32 y) {
    extern void **gCurrentMap;
    u8 terrain;
    u8 isOwnedBase;
    void *map;

    map = *gCurrentMap;
    terrain = M2C_FIELD((map + (x + M2C_FIELD((map + (y * 2)), u16 *, MAP_ROW_OFFSETS))), u8 *, MAP_CELL_TERRAIN);
    if ((terrain & MAP_TERRAIN_KIND_MASK) != MAP_TERRAIN_BASE) {
        return 0U;
    }
    if (M2C_FIELD(map, u16 *, MAP_CURRENT_OWNER) == (terrain & MAP_TERRAIN_OWNER_MASK)) {
        isOwnedBase = 1;
    } else {
        isOwnedBase = 0;
    }
    return isOwnedBase;
}
