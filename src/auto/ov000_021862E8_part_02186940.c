/* Split from ov000_021862E8.c; original range 0x02186940–0x02186A18. */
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
void MarkUnitThreatMap(void *unitRecord) {
    void MarkEnemyThreatsToUnit();
    void BuildAiRangeLayer(u8, u8);
    BattleMapUnitHead *unit = (BattleMapUnitHead *)unitRecord;

    MarkEnemyThreatsToUnit();
    BuildAiRangeLayer(unit->x, unit->y);
}

/* Whether the enemy unit is a worthwhile attack target for the AI's selected
 * ground unit: skip loaded units and units that have neither acted nor had a
 * move planned (bit 7 of the fuel byte); a unit whose capture completes this
 * turn, or the player's currently selected unit, always counts; otherwise only
 * indirect attackers that are not air kinds are considered. */
u8 IsAiAttackTarget(void *unit) {
    s32 IsUnitSelected(void *); s32 WillCaptureCompleteThisTurn(void *); s32 GetUnitAttackClass(u32);
    extern u8 gUnitKindFlags;
    u16 flags; u8 result;
    flags = M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS);
    if (flags & UNIT_FLAG_LOADED) return 0;
    if (!(flags & UNIT_FLAG_ACTED) && ((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_FUEL) << 24) >> 31) == 0) return 0;
    if (((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 16) >> 27) != 0 && WillCaptureCompleteThisTurn(unit) == 1) return 1;
    if (IsUnitSelected(unit) != 0) return 1;
    if (GetUnitAttackClass((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26) != UNIT_ATTACK_INDIRECT) return 0;
    result = !(*(&gUnitKindFlags + (((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26) * UNIT_KIND_STATS_SIZE)) & UNIT_KIND_FLAGS_AIR);
    return result;
}

void func_ov000_02186a18(void);

/* Whether a unit of kind `unitKind` may enter map cell (x, y): the cell must be
 * on the map, hold no ally, and its terrain must be enterable by the kind's
 * movement type (a negative move cost means the terrain is impassable). */
s32 IsCellEnterableByUnitKind(s32 x, s32 y, s32 unitKind);

s32 CountAdjacentAccessibleCells(s32 x, s32 y);

