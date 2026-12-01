/* Split from ov000_021862E8.c; original range 0x02186A18–0x02186D94. */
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

void func_ov000_02186a18(void) {
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags;
    extern u8 gUnitKindStats[];
    extern u16 gPlayerUnitIdBase[];
    extern u8 *gAiUnitTypeTuning;
    extern s8 gAiRangeLayer[];
    s32 GetUnitAttackClass(u32);
    u8 IsAiAttackTarget(void *);
    s32 IsWithinAttackRange(void *, void *, s32);
    void MarkUnitThreatMap(void *);
    void BuildUnitMoveRange(void *);
    u8 IsAllyUnitAtCell(u32, s32);
    s32 IsOwnedProductionSite(s32, s32);
    void SetMapCursor(s32, s32, s32, s32, s32);
    s32 fy, i;
    register s32 y, x;
    s32 best, cell, fx, n;
    u8 *unit;

    if (GetUnitAttackClass((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 0) << 26) >> 26) == 1
        && ((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 0) << 26) >> 26) != 0x1a)
        return;
    if ((&gUnitKindFlags)[((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 0) << 26) >> 26) * 0x70] & 0x20)
        return;
    n = gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, 0x52a4)];
    i = n + 1;
    if (i >= n + 0x33) return;
    for (; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, 0x52a4)] + 0x33; i++) {
        unit = (u8 *)*gCurrentMap + 0x59a4;
        if (((u32)(unit[i * 0xe] << 26) >> 26) == 0) continue;
        if (!IsAiAttackTarget(unit + i * 0xe)) continue;
        if (!IsWithinAttackRange(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), unit + i * 0xe, 0)) continue;
        MarkUnitThreatMap(unit + i * 0xe);
        BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0));
        fy = -1;
        fx = -1;
        best = 0xff;
        for (y = 0; y < M2C_FIELD(*gCurrentMap, u16 *, 0x5146); y++) {
            for (x = 0; x < M2C_FIELD(*gCurrentMap, u16 *, 0x5144); x++) {
                if (((s8 **)((u8 *)*gCurrentMap + 0x52e8))[y][x] < 0) continue;
                cell = ((u8 *)gAiRangeLayer)[y * M2C_FIELD(*gCurrentMap, u16 *, 0x5144) + x];
                if (cell == 0) continue;
                if (cell >= best) continue;
                if (IsAllyUnitAtCell((s16)x, (s16)y)) continue;
                if (IsOwnedProductionSite(x, y)) continue;
                if ((gUnitKindStats[((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 0) << 26) >> 26) * 0x70 + 0x13] & 7) == 0) {
                    if (M2C_FIELD((u8 *)*gCurrentMap + x + ((u16 *)*gCurrentMap)[y + 0x1bac], u8 *, 0x2840) >= gAiUnitTypeTuning[1]) continue;
                }
                if (M2C_FIELD((u8 *)*gCurrentMap + x + ((u16 *)*gCurrentMap)[y + 0x1bac], u8 *, 0x2d48) >= gAiUnitTypeTuning[2]) continue;
                fx = x;
                fy = y;
                best = ((u8 *)gAiRangeLayer)[y * M2C_FIELD(*gCurrentMap, u16 *, 0x5144) + x];
            }
        }
        if (fx == -1) continue;
        SetMapCursor((s16)fx, (s16)fy, 2, 0, 0);
        return;
    }
}

/* Whether a unit of kind `unitKind` may enter map cell (x, y): the cell must be
 * on the map, hold no ally, and its terrain must be enterable by the kind's
 * movement type (a negative move cost means the terrain is impassable). */
s32 IsCellEnterableByUnitKind(s32 x, s32 y, s32 unitKind);

s32 CountAdjacentAccessibleCells(s32 x, s32 y);

