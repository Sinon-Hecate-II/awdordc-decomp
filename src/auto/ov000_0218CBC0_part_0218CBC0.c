/* Split from ov000_0218CBC0.c; original range 0x0218CBC0–0x0218CFEC. */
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
void SelectUnitAttackTarget(void);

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
