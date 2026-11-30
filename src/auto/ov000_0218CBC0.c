/* 5 functions from 0x0218CBC0 to 0x0218D908 (ov000), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

typedef struct { u8 kind:6; u8 flags:2; u8 pad[5]; u16 health:7; u16 flags2:4; u16 value:5; u8 tail[6]; } Unit0218C4;

#pragma opt_strength_reduction off
M2C_UNK SelectDirectAttackTarget(void) {
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    u8 *FindDestructibleFeatureAtTile(s32, s32);
    s32 MapOrder_IsEnemyOwned(void);
    s32 GetUnitMaxWeaponDamagePercent(void *, s32);
    s32 Divide(s32, s32);
    s32 func_020d1690(s32, s32, s16 *);
    s32 IsCellVisibleToCurrentTeam(s16, s16);
    s32 GetAiTargetScore(s32, s16 *);
    s32 AreUnitIdsOnSameTeam(s32, s32);
    void ClearUnitMoveTarget(void);
    void SetMapCursor(s32, s32, s32, s32, s32);
    s16 position[2];
    s32 bestX = -1, bestY = -1, bestScore = 0, bestId = 0, bestX2 = -1, bestY2 = -1;
    s16 savedX, savedY;
    s32 xmin, xmax, ymin, ymax;
    s32 bestHealth = 0xff;
    u8 *unit;
    u8 *other;
    s32 x, y, kind, health, damage, score, d;

    position[0] = M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 1);
    position[1] = M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 2);
    {
        u8 *map = *gCurrentMap;
        u8 *sel = M2C_FIELD(map, u8 **, 0x52d0);
        s32 sx = sel[1];
        s32 sy = sel[2];
        xmin = sx - 1;
        if (xmin < 0) xmin = 0;
        ymin = sy - 1;
        if (ymin < 0) ymin = 0;
        xmax = M2C_FIELD(map, u16 *, 0x5144) - 1;
        if (sx + 1 < xmax) xmax = sx + 1;
        ymax = M2C_FIELD(map, u16 *, 0x5146) - 1;
        if (sy + 1 < ymax) ymax = sy + 1;
    }

    for (y = ymin; y <= ymax; y++) {
        for (x = xmin; x <= xmax; x++) {
            s32 dx = M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 1) - x;
            if (dx <= 0) dx = x - M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 1);
            d = 0;
            d = d + dx;
            {
                s32 dy = M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 2) - y;
                if (dy <= 0) dy = y - M2C_FIELD(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), u8 *, 2);
                d = d + dy;
            }
            if (d < 1) continue;
            if (d > 1) continue;

            unit = FindDestructibleFeatureAtTile(x, y);
            if (unit != 0 && MapOrder_IsEnemyOwned() != 0) {
                health = unit[4];
                kind = ((u32)M2C_FIELD(unit, u16 *, 2) << 0x16) >> 0x1c;
            } else if ((((u32)M2C_FIELD(gAiCommandState, u8 *, 7) << 0x1d) >> 0x1f) != 0) {
                kind = 1;
                health = M2C_FIELD((u8 *)*gCurrentMap + x + M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758), u8 *, 0x539c) & 0x7f;
                if (health == 0) goto c20;
                if (M2C_FIELD((u8 *)*gCurrentMap + x + M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758), u8 *, 0) != 0) goto c20;
            } else {
                goto c20;
            }

            damage = Divide(((Unit0218C4 *)M2C_FIELD(*gCurrentMap, u8 **, 0x52d0))->health * GetUnitMaxWeaponDamagePercent(M2C_FIELD(*gCurrentMap, u8 **, 0x52d0), kind), 100);
            func_020d1690(M2C_FIELD(*gCurrentMap, u8 *, 0x52d4), kind, position);
            if (M2C_FIELD(*gCurrentMap, s16 *, 0x6ed6) == 0) continue;
            if (damage >= bestHealth) {
                if (damage < health) continue;
                if (bestHealth > health) continue;
            } else {
                if (bestHealth < health) continue;
            }
            bestX2 = position[0];
            bestHealth = health;
            bestY2 = position[1];
            savedX = (s16)x;
            savedY = (s16)y;
            continue;

        c20:
            {
                u8 *base = (u8 *)*gCurrentMap + 0x59a4;
                u8 *tile = (u8 *)*gCurrentMap + x + M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758);
                s32 id = tile[0];
                other = base + id * 14;
                if (((Unit0218C4 *)other)->kind == 0) continue;
                if (AreUnitIdsOnSameTeam(M2C_FIELD(*gCurrentMap, u8 *, 0x52d4), other ? (s32)((other - base) / 14) : 0) == 1) continue;
                if (IsCellVisibleToCurrentTeam((s16)x, (s16)y) == 0) continue;
                score = GetAiTargetScore(((u8 *)*gCurrentMap)[x + M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758)], position);
                if (score == 0) continue;
                if (score < bestScore) continue;
                bestScore = score;
                bestX = position[0];
                bestY = position[1];
                bestId = ((u8 *)*gCurrentMap)[x + M2C_FIELD((u8 *)*gCurrentMap + y * 2, u16 *, 0x3758)];
            }
        }
    }

    if (bestScore != 0) {
        ClearUnitMoveTarget();
        SetMapCursor(bestX, bestY, 4, (u8)bestId, 0);
    }
    if (bestHealth != 0xff) {
        ClearUnitMoveTarget();
        SetMapCursor(bestX2, bestY2, 5, (u8)savedX, (u8)savedY);
    }
}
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
void ChooseAiUnitMoveDestination(void *allowCurrentCell) {
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    extern u8 *gAiUnitTypeTuning;
    extern u8 gUnitKindFlags[];
    void func_ov000_0218d908(void);
    M2C_UNK BuildUnitMoveRange(s32);
    s32 IsAllyUnitAtCell(s16, s16);
    s32 func_ov000_02178778(s16, s16);
    s32 func_ov000_02178e84(s16, s16);
    s32 CellMoveScore(s32, s32, s32, s32);
    s32 GetTerrainDefenseFromStars(s32, s32, s32);
    s32 GetUnitAttackClass(u32);
    void ClearUnitMoveTarget(void);
    void SetMapCursor(s32, s32, s32, s32, s32);
#define CMD_FLAGS M2C_FIELD(gAiCommandState, u16 *, AI_COMMAND_STATE_ACTION_FLAGS)
#define MOVE_ROW(map, y) M2C_FIELD((map) + (y)*4, s8 **, MAP_GRID)
#define ROW_OFFSET(map, y) M2C_FIELD((map) + (y)*2, u16 *, MAP_ROW_OFFSETS)
#define CURSOR_UNIT(map) M2C_FIELD((map), u8 **, MAP_CURSOR_UNIT)
#define UNIT_KIND(unit) ((u32)((unit)[MAP_UNIT_KIND] << 26) >> 26)
    u8 *map, *unit, *cell;
    s8 *row;
    s32 x, y, score, terrainCost, rangeCost;
    s32 bestX = -1, bestY = bestX;
    s32 bestTerrainCost = bestX, bestScore = 0x7fffffff, bestRangeCost = bestX + 0x8000;
    u16 flags;

    if (!(CMD_FLAGS & AI_ACTION_DESTINATION_CHOSEN))
        func_ov000_0218d908();
    flags = CMD_FLAGS;
    if ((flags & 1) && (flags & 2))
        return;

    BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, s32 *, MAP_CURSOR_UNIT));
    map = *gCurrentMap;
    y = 0;
    while (y < M2C_FIELD(map, u16 *, MAP_HEIGHT)) {
        x = 0;
        if (x < M2C_FIELD(map, u16 *, MAP_WIDTH)) {
            s16 rowY = (s16)y;
            do {
                row = MOVE_ROW(map, y);
                if (row[x] < 0)
                    goto nextCell;
                if (CMD_FLAGS & 1) {
                    cell = ROW_OFFSET(map, y) + (map + x);
                    if (M2C_FIELD(cell, s8 *, MAP_CELL_SCORE) < 0) {
                        row[x] = -1;
                        goto nextCell;
                    }
                }
                if (!allowCurrentCell) {
                    unit = CURSOR_UNIT(map);
                    if (x == unit[MAP_UNIT_X] && y == unit[MAP_UNIT_Y])
                        goto nextCell;
                }
                if (IsAllyUnitAtCell((s16)x, rowY))
                    goto nextCell;
                if (func_ov000_02178778((s16)x, rowY) == 1)
                    goto nextCell;
                if (!func_ov000_02178e84((s16)x, rowY))
                    goto nextCell;
                score = CellMoveScore(x, y, 1, 2);
                map = *gCurrentMap;
                cell = ROW_OFFSET(map, y) + (map + x);
                terrainCost = GetTerrainDefenseFromStars(M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER), UNIT_KIND(CURSOR_UNIT(map)), M2C_FIELD(cell, u8 *, MAP_CELL_TERRAIN) & 31);
                map = *gCurrentMap;
                rangeCost = MOVE_ROW(map, y)[x];
                if (score > bestScore)
                    goto nextCell;
                if (CMD_FLAGS & AI_ACTION_DESTINATION_CHOSEN) {
                    if (bestScore == score && rangeCost > bestRangeCost)
                        goto nextCell;
                    if (!(bestScore != score || rangeCost != bestRangeCost)) {
                        if (terrainCost >= bestTerrainCost)
                            goto chooseCell;
                        goto nextCell;
                    }
                    goto chooseCell;
                } else {
                    if (bestScore == score && terrainCost < bestTerrainCost)
                        goto nextCell;
                    if (bestScore == score && terrainCost == bestTerrainCost && rangeCost > bestRangeCost)
                        goto nextCell;
                }
            chooseCell:
                bestX = x;
                bestY = y;
                bestRangeCost = rangeCost;
                bestTerrainCost = terrainCost;
                bestScore = score;
            nextCell:
                x++;
                map = *gCurrentMap;
            } while (x < M2C_FIELD(map, u16 *, MAP_WIDTH));
        }
        y++;
    }
    if (bestX == -1)
        return;
    flags = CMD_FLAGS;
    if (flags & 1) {
        unit = CURSOR_UNIT(map);
        if (bestX == unit[MAP_UNIT_X] && bestY == unit[MAP_UNIT_Y])
            return;
    }
    if (flags & AI_ACTION_DESTINATION_CHOSEN) {
        cell = map + (bestX + ROW_OFFSET(map, bestY));
        if (M2C_FIELD(cell, u8 *, MAP_CELL_THREAT_DIRECT) >= gAiUnitTypeTuning[1] ||
            M2C_FIELD(cell, u8 *, MAP_CELL_THREAT_INDIRECT) >= gAiUnitTypeTuning[2]) {
            u32 kind = UNIT_KIND(CURSOR_UNIT(map));
            if (!(gUnitKindFlags[kind * UNIT_KIND_STATS_SIZE] & 7))
                return;
            if (GetUnitAttackClass(kind) != 1)
                return;
        }
    }

    ClearUnitMoveTarget();
    SetMapCursor((s16)bestX, (s16)bestY, 2, 0, 0);
#undef UNIT_KIND
#undef CURSOR_UNIT
#undef ROW_OFFSET
#undef MOVE_ROW
#undef CMD_FLAGS
}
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
