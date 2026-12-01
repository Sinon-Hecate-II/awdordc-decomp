/* Split from ov000_0218CBC0.c; original range 0x0218D40C–0x0218D908. */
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
void SelectUnitAttackTarget(void);

#pragma opt_strength_reduction off
void ChooseAiUnitMoveDestination(void *allowCurrentCell);
#pragma opt_strength_reduction reset
/* Whether the unit under the cursor is worth acting on during the AI turn:
 * it can act if it is healthy (>90 HP), or if it is otherwise in need of
 * attention: below half fuel (for non-infantry/mech kinds) or, for an
 * ammo-armed kind, down to 3 or fewer shots. */
s32 AiUnitCanAct(void) {
    extern void **gCurrentMap;
    extern u8 gUnitKindMaxFuel[], gUnitKindMaxAmmo[];
    u8 *unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
    u32 kind;
    if (((u32)(M2C_FIELD(unit, volatile u16 *, MAP_UNIT_HEALTH) << 25) >> 25) <= 90)
        return 1;
    kind = (u32)(unit[MAP_UNIT_KIND] << 26) >> 26;
    if ((s32)((u32)(unit[MAP_UNIT_FUEL] << 25) >> 25) < (s32)gUnitKindMaxFuel[kind * UNIT_KIND_STATS_SIZE] >> 1) {
        if (kind != UNIT_KIND_INFANTRY && kind != UNIT_KIND_MECH)
            return 1;
    }
    if (gUnitKindMaxAmmo[kind * UNIT_KIND_STATS_SIZE] >= 6U && ((u32)(M2C_FIELD(unit, volatile u16 *, MAP_UNIT_AMMO) << 21) >> 28) <= 3)
        return 1;
    return 0;
}

#pragma opt_strength_reduction off
/* AI: scans the map for the best tile to move the currently selected unit to
 * (using the per-cell move score) or, if a transport is available, the tile of a
 * transport unit, then places the cursor on it. */
void FindBestMoveTarget(void) {
    extern void **gCurrentMap;
    extern u8 *gAiUnitTypeTuning;
    s32 AiUnitCanAct(void);
    M2C_UNK BuildUnitMoveRange(s32);
    s32 CanKindCarryKind(s32, s32);
    s32 IsCurrentPlayerUnit(s16);
    s32 CanUnitAttackKind(void *, s32);
    s32 IsCaptureTargetAt(void *, s32, s32);
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 IsAllyUnitAtCell(s16, s16);
    s32 func_ov000_02178778(s16, s16);
    s32 func_ov000_02178e84(s16, s16);
    s32 CellMoveScore(s32, s32, s32, s32);
    void ClearUnitMoveTarget(void);
    void SetMapCursor(s32,s32,s32,s32,s32);
    s32 func_ov000_02196430(s16 *);void SelectMapLayer(void *);void FloodFillUnitRange(s16,s16,s32,s32,s32);
    s16 unitPos[2];
    s32 bestX = -1, bestY = -1, bestScore = 0x7fffffff, bestCost = 0x7fff, useTransport = 0;
    u8 *unit;
    s32 y, x;
    void *map;
    s32 score, moveCost;

    if (!AiUnitCanAct()) return;
    if(!func_ov000_02196430(unitPos)){
        unitPos[0]=M2C_FIELD(M2C_FIELD(*gCurrentMap,void **,0x52d0),u8 *,1);
        unitPos[1]=M2C_FIELD(M2C_FIELD(*gCurrentMap,void **,0x52d0),u8 *,2);
    }
    SelectMapLayer((u8 *)*gCurrentMap+0x2338);
    FloodFillUnitRange(unitPos[0],unitPos[1],(u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,void **,0x52d0),u8 *,0)<<26)>>26,110,0);
    SelectMapLayer((u8 *)*gCurrentMap+0x1e30);
    BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, s32 *, 0x52d0));
    y = 0;
    map = *gCurrentMap;
    while (y < M2C_FIELD(map, u16 *, 0x5146)) {
        x = 0;
        if (x < M2C_FIELD(map, u16 *, 0x5144)) {
            do {
                s8 *costRow = M2C_FIELD((u8 *)map + y * 4, s8 **, 0x52e8);
                if (costRow[x] < 0) goto nextTile;
                if (CanKindCarryKind(21, (u32)(M2C_FIELD(M2C_FIELD(map, void **, 0x52d0), u8 *, 0) << 26) >> 26)) {
                    map = *gCurrentMap;
                    unit = (u8 *)map + 0x59a4 + (s16)M2C_FIELD((u8 *)map + x + M2C_FIELD((u8 *)map + y * 2, u16 *, 0x3758), u8 *, 0) * 14;
                    if (unit && IsCurrentPlayerUnit((s16)(unit ? ((s32)(unit - ((u8 *)map + 0x59a4))) / 14 : 0)) && ((u32)(unit[0] << 26) >> 26) == 21 && CanUnitAttackKind(unit, (u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0) << 26) >> 26)) {
                        if (useTransport && M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, 0x52e8)[x] > bestCost) goto nextTile;
                        bestX = x;
                        bestY = y;
                        bestCost = M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, 0x52e8)[x];
                        bestScore = 0;
                        useTransport = 1;
                        goto nextTile;
                    }
                }
                if (!IsCaptureTargetAt(M2C_FIELD(*gCurrentMap, void **, 0x52d0), x, y) && !IsCaptureTargetAtAlt(M2C_FIELD(*gCurrentMap, void **, 0x52d0), x, y)) goto nextTile;
                if (IsAllyUnitAtCell((s16)x, (s16)y)) goto nextTile;
                if (func_ov000_02178778((s16)x, (s16)y) == 1) goto nextTile;
                if (!func_ov000_02178e84((s16)x, (s16)y)) goto nextTile;
                map = *gCurrentMap;
                if (M2C_FIELD((u8 *)map + x + M2C_FIELD((u8 *)map + y * 2, u16 *, 0x3758), u8 *, 0x2d48) >= gAiUnitTypeTuning[2]) goto nextTile;
                score = CellMoveScore(x, y, 1, 2);
                moveCost=M2C_FIELD((u8 *)*gCurrentMap+x+M2C_FIELD((u8 *)*gCurrentMap+y*2,u16 *,0x3758),s8 *,0x2338);
                if(moveCost<0)moveCost=110;
                if (score > bestScore) goto nextTile;
                if (score == bestScore && moveCost > bestCost) goto nextTile;
                bestScore = score;
                bestCost = moveCost;
                bestX = x;
                bestY = y;
                useTransport = 0;
nextTile:
                x++;
                map = *gCurrentMap;
            } while (x < M2C_FIELD(map, u16 *, 0x5144));
        }
        y++;
    }
    if (bestX == -1) return;
    ClearUnitMoveTarget();
    if (useTransport) SetMapCursor((s16)bestX, (s16)bestY, 7, 0, 0);
    else SetMapCursor((s16)bestX, (s16)bestY, 2, 0, 0);
}
#pragma opt_strength_reduction reset
