/* Split from ov000_021862E8.c; original range 0x02186D94–0x02187188. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Build the AI's danger map against the target unit: clear the influence/score
 * layer, then fold in the attack ranges of every active player that is not on the
 * current player's team.  The player being processed is saved and restored. */
void MarkEnemyThreatsToUnit(s32 target);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov000_0218639c(void);
#pragma pop
void BuildAiRangeLayer(u8 arg0,u8 arg1);

#pragma opt_strength_reduction on
/* Prepare the AI's threat map for the unit record `unitRecord`: mark the enemy
 * units that can reach it, then rebuild the AI range layer around its tile. */
void MarkUnitThreatMap(void *unitRecord);

/* Whether the enemy unit is a worthwhile attack target for the AI's selected
 * ground unit: skip loaded units and units that have neither acted nor had a
 * move planned (bit 7 of the fuel byte); a unit whose capture completes this
 * turn, or the player's currently selected unit, always counts; otherwise only
 * indirect attackers that are not air kinds are considered. */
u8 IsAiAttackTarget(void *unit);

void func_ov000_02186a18(void);

/* Whether a unit of kind `unitKind` may enter map cell (x, y): the cell must be
 * on the map, hold no ally, and its terrain must be enterable by the kind's
 * movement type (a negative move cost means the terrain is impassable). */
s32 IsCellEnterableByUnitKind(s32 x, s32 y, s32 unitKind) {
    extern void **gCurrentMap;
    u8 IsAllyUnitAtCell(u32, s32);
    extern u8 gMovementTypeTable[];
    extern M2C_UNK gMovementCostTable;
    void *map;
    s32 kindOffset;
    s32 rowOffset;
    s32 terrain, moveType;
    s8 *moveCosts;

    if (x < 0 || y < 0) goto fail;
    map = *gCurrentMap;
    if (x < M2C_FIELD(map, u16 *, MAP_WIDTH) && y < M2C_FIELD(map, u16 *, MAP_HEIGHT)) goto valid;
fail:
    return 0;
valid:
    if (IsAllyUnitAtCell((s16)x, (s16)y)) return 0;
    kindOffset = unitKind * 0x70;
    map = *gCurrentMap;
    rowOffset = M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
    moveCosts = M2C_FIELD(&gMovementCostTable, s8 **, 0x64);
    terrain = M2C_FIELD(map + (x + rowOffset), u8 *, MAP_CELL_TERRAIN);
    moveType = gMovementTypeTable[kindOffset];
    return ((moveCosts + (moveType << 5))[terrain & MAP_TERRAIN_KIND_MASK] >= 0) ? 1 : 0;
}

/* Evaluate the four orthogonal cells for the units carried by the cursor unit.
 * With one carried kind, return its enterable-cell count. With two, use the
 * movement-cost entries to choose fallback kinds; some branches return only
 * a nonzero availability flag, not the full count. */
s32 CountAdjacentAccessibleCells(s32 x, s32 y) {
    extern void **gCurrentMap;
    extern u8 gMovementTypeTable[];
    extern M2C_UNK gMovementCostTable;
    s32 IsCellEnterableByUnitKind(s32, s32, s32);
    void *base;
    u8 *units;
    s8 *tbl;
    s32 carriedOffset, secondKind;
    s32 res;

    base = *gCurrentMap;
    units = (u8 *)base + MAP_UNIT_RECORDS;
    carriedOffset = M2C_FIELD(M2C_FIELD(base, u8 **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_FIRST_CARRIED) * MAP_UNIT_STRIDE;
    secondKind = (u32)(M2C_FIELD((u8 *)base + M2C_FIELD(M2C_FIELD(base, u8 **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_NEXT_CARRIED) * MAP_UNIT_STRIDE, u8 *, MAP_UNIT_RECORDS) << 26) >> 26;

    if (secondKind == 0) {
        res = IsCellEnterableByUnitKind(x - 1, y, (u32)(M2C_FIELD(units + carriedOffset, u8 *, 0) << 26) >> 26);
        res += IsCellEnterableByUnitKind(x + 1, y, (u32)(M2C_FIELD(units + carriedOffset, u8 *, 0) << 26) >> 26);
        res += IsCellEnterableByUnitKind(x, y - 1, (u32)(M2C_FIELD(units + carriedOffset, u8 *, 0) << 26) >> 26);
        res += IsCellEnterableByUnitKind(x, y + 1, (u32)(M2C_FIELD(units + carriedOffset, u8 *, 0) << 26) >> 26);
        return res;
    }

    tbl = M2C_FIELD(&gMovementCostTable, s8 **, 0x64);
    if (M2C_FIELD(tbl + gMovementTypeTable[secondKind * 0x70] * 32, s8 *, 4) < 0) {
        s32 res2;
        if (M2C_FIELD(tbl + gMovementTypeTable[((u32)(M2C_FIELD(units + carriedOffset, u8 *, 0) << 26) >> 26) * 0x70] * 32, s8 *, 4) < 0) {
            res = IsCellEnterableByUnitKind(x - 1, y, 7);
            res += IsCellEnterableByUnitKind(x + 1, y, 7);
            res += IsCellEnterableByUnitKind(x, y - 1, 7);
            res += IsCellEnterableByUnitKind(x, y + 1, 7);
            return res;
        }
        res = IsCellEnterableByUnitKind(x - 1, y, 7);
        res += IsCellEnterableByUnitKind(x + 1, y, 7);
        res += IsCellEnterableByUnitKind(x, y - 1, 7);
        res += IsCellEnterableByUnitKind(x, y + 1, 7);
        if (res != 0) return res;
        res = IsCellEnterableByUnitKind(x - 1, y, 1);
        res += IsCellEnterableByUnitKind(x + 1, y, 1);
        res += IsCellEnterableByUnitKind(x, y - 1, 1);
        res += IsCellEnterableByUnitKind(x, y + 1, 1);
        return res != 0;
    } else {
        s32 res2;
        if (M2C_FIELD(tbl + gMovementTypeTable[((u32)(M2C_FIELD(units + carriedOffset, u8 *, 0) << 26) >> 26) * 0x70] * 32, s8 *, 4) < 0) {
            res = IsCellEnterableByUnitKind(x - 1, y, 7);
            res += IsCellEnterableByUnitKind(x + 1, y, 7);
            res += IsCellEnterableByUnitKind(x, y - 1, 7);
            res += IsCellEnterableByUnitKind(x, y + 1, 7);
            if (res >= 2) return res;
            res = IsCellEnterableByUnitKind(x - 1, y, 1);
            res += IsCellEnterableByUnitKind(x + 1, y, 1);
            res += IsCellEnterableByUnitKind(x, y - 1, 1);
            res += IsCellEnterableByUnitKind(x, y + 1, 1);
            return res != 0;
        }
        res = IsCellEnterableByUnitKind(x - 1, y, 1);
        res += IsCellEnterableByUnitKind(x + 1, y, 1);
        res += IsCellEnterableByUnitKind(x, y - 1, 1);
        res += IsCellEnterableByUnitKind(x, y + 1, 1);
        return res;
    }
}

