/* 3 functions from 0x0218A9AC to 0x0218B0D8 (ov000), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind0218;
extern void **gCurrentMap;
extern void *gAiCommandState;
extern void (*gAiUnitAction)(void);
void ClearUnitMoveTarget(void);
void ChooseAiUnitMoveDestination(int);
void func_ov000_0218d908(void);
void ClearAiInfluenceMaps(void);
void SetMapCursor(int, int, int, int, int);


#pragma opt_strength_reduction off
/* AI step: for the unit under the cursor, flood-fill its movement range, score
 * every reachable cell and pick the best one to attack from, then plan the move
 * to it. */
void SelectAttackMoveDestination(void) {
    s32 GetUnitMaxWeaponDamagePercent(void *, s32);
    void FloodFillUnitRange(s32, s32, u8, s32, s32);
    void MarkAdjacentCells(s8);
    s32 FindDestructibleFeatureAtTile(s32, s32);
    s32 MapOrder_IsEnemyOwned(void);
    s32 func_ov000_0217aa2c(s32, s32);
    s32 FindAttackPosition(void *);
    s32 IsMoveDestinationAllowed(s32, s32);
    void PlanMoveDestination(s32, s32);

    extern void **gCurrentMap;
    extern void *gAiCommandState;

    register s32 bestScore asm("r7") = 0x7fff;
    s16 bestTile[2];
    s32 x;
    s32 y;

    {
        void *unit;
        unit = *(void **)(((u8 *)*gCurrentMap) + MAP_CURSOR_UNIT);
        if (GetUnitMaxWeaponDamagePercent(unit, 1) < 10) return;

        unit = *(void **)(((u8 *)*gCurrentMap) + MAP_CURSOR_UNIT);
        FloodFillUnitRange(
            ((u8 *)unit)[1],
            ((u8 *)unit)[2],
            ((UnitKind0218 *)unit)->kind,
            0x6e,
            1);
        MarkAdjacentCells(0x6f);
    }

    for (y = 0; y < *(u16 *)((u8 *)*gCurrentMap + MAP_HEIGHT); y++) {
        for (x = 0; x < *(u16 *)((u8 *)*gCurrentMap + MAP_WIDTH); x++) {
            s8 *row;
            s8 cell;
            u16 rowOffset;
            u8 cellFlags;

            row = *(s8 **)(((u8 *)*gCurrentMap) + MAP_GRID + y * 4);
            cell = row[x];
            if (cell < 0) continue;

            rowOffset = *(u16 *)((u8 *)*gCurrentMap + MAP_ROW_OFFSETS + y * 2);
            cellFlags = *(u8 *)((u8 *)*gCurrentMap + x + rowOffset + 0x539c);

            if ((cellFlags & 0x7f) != 0) {
                if ((((u32)((u8 *)gAiCommandState)[7]) << 29 >> 31)) goto evaluate;
                goto next;
            }
            if (!FindDestructibleFeatureAtTile(x, y)) goto next;
            if (!MapOrder_IsEnemyOwned()) goto next;
evaluate:
            {
                s32 score = func_ov000_0217aa2c(x, y);
                if (score < bestScore) {
                    bestScore = score;
                    bestTile[0] = (s16)x;
                    bestTile[1] = (s16)y;
                }
            }
next:;
        }
    }

    if (bestScore == 0x7fff) return;

    if (!FindAttackPosition(bestTile)) return;
    if (!IsMoveDestinationAllowed(bestTile[0], bestTile[1])) return;
    PlanMoveDestination(bestTile[0], bestTile[1]);
    return;
}
