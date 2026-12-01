/* Split from ov000_0219694C.c; original range 0x0219694C–0x02196BD8. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct MapScan96 { u8 pad[0x24]; u16 width, height; } MapScan96;
typedef struct KindScan96 { u8 pad[12]; u8 minRange; u8 rest[99]; } KindScan96;
/* A unit record's combat fields: the low four bits of the word at +6 (= the
   `status` member, actually the ammo count) follow the health points. */
typedef struct UnitScan96 { u8 kind:6; u8 owner:2; u8 x,y,pad; u16 flags; u16 health:7; u16 status:4; u16 rest:5; } UnitScan96;

typedef struct Map972e0 { u8 pad[0x5144]; volatile u16 width; u16 height; } Map972e0;

#pragma opt_strength_reduction off
#pragma opt_strength_reduction off
u32 ScoreMapCellNear(s32 xOrig, s32 yOrig) {
    extern void **gCurrentMap;
    extern u8 gAiRangeBitmap[];
    s32 IsTerrainExcludedForPlayer(s32, s32);

    u32 result = 0;
    u8 hasFlag = 0;

    s32 yMax, xMin, yMin, xMax;
    s32 col, row;
    s32 dist, dy, dx;
    u16 rowOffset;
    s32 vIndex;
    s8 *rowPtr;
    s8 terrainVal;
    u8 prop;
    s32 funcRes;
    u32 linear;
    u16 rowOffsetOrig;
    u32 finalIdx;
    s8 *rowPtr0;
    s8 terrain0;

    xMin = xOrig - 2;
    xMin = xMin >= 0 ? xMin : 0;
    yMin = yOrig - 2;
    yMin = yMin >= 0 ? yMin : 0;
    xMax = M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH) - 1;
    if (xOrig + 2 < xMax) xMax = xOrig + 2;
    yMax = M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT) - 1;
    if (yOrig + 2 < yMax) yMax = yOrig + 2;

    for (row = yMin; row <= yMax; row++) {
        col = xMin;
        if (col > xMax) continue;
        do {
            dx = xOrig - col;
            if (dx <= 0) dx = col - xOrig;
            dist = 0;
            dist += dx;
            dy = yOrig - row;
            if (dy > 0) dist += dy; else dist += row - yOrig;
            if (dist < 0 || dist > 2) goto next;

            rowOffset = M2C_FIELD((u8 *)*gCurrentMap + row * 2, u16 *, 0x3758);
            vIndex = rowOffset + col;
                    if ((u8)(M2C_FIELD(((u8 *)*gCurrentMap) + ((u32)vIndex >> 3), u8 *, MAP_CELL_BITMAP_TEAM_A) & (1 << (vIndex & 7)))) goto next;

            rowPtr = M2C_FIELD(((u8 *)*gCurrentMap) + row * 4, s8 **, 0x52e8);
            terrainVal = rowPtr[col];


            if (terrainVal != 0) {
                prop = M2C_FIELD((u8 *)*gCurrentMap + col + rowOffset, u8 *, 0x1420);
                if (prop & 0xe0) hasFlag = 1;
                funcRes = IsTerrainExcludedForPlayer((s32)(M2C_FIELD(((u8 *)*gCurrentMap), u16 *, 0x52a4) & 0xff), prop);
                if (funcRes != 0) result += 0x1000000; else result += 0x100000;
                linear = row * M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH) + col;
                if ((u8)(gAiRangeBitmap[linear >> 3] & (1 << (linear & 7)))) result += 0x10000;
            } else {
                prop = M2C_FIELD((u8 *)*gCurrentMap + col + rowOffset, u8 *, 0x1420);
                if (prop & 0xe0) result += 0x100; else result += 0x10;
                linear = row * M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH) + col;
                if ((u8)(gAiRangeBitmap[linear >> 3] & (1 << (linear & 7)))) result += 1;
            }
        next:
            col++;
        } while (col <= xMax);
    }

    if (!hasFlag) return 0;

    rowOffsetOrig = M2C_FIELD((u8 *)((u8 *)*gCurrentMap) + yOrig * 2, u16 *, 0x3758);
    finalIdx = xOrig + rowOffsetOrig;
    result <<= 2;
    if (!(u8)(M2C_FIELD(((u8 *)*gCurrentMap) + (finalIdx >> 3), u8 *, MAP_CELL_BITMAP_TEAM_A) & (1 << (finalIdx & 7)))) {
        funcRes = IsTerrainExcludedForPlayer((s32)(M2C_FIELD(((u8 *)*gCurrentMap), u16 *, 0x52a4) & 0xff), M2C_FIELD(((u8 *)*gCurrentMap) + finalIdx, u8 *, 0x1420));
        if (funcRes != 0) {
            rowPtr0 = M2C_FIELD((u8 *)*gCurrentMap + yOrig * 4, s8 **, 0x52e8);
            terrain0 = rowPtr0[xOrig];
            if (terrain0 != 0) result += 3; else result += 2;
        } else { result += 1; }
    }
    return result;
}
#pragma opt_strength_reduction reset

/* Mark the cells the current player's healthy indirect units can hit enemy
 * tanks (kind 7), and the enemy-owned airports they can hit, in the map grid.
 * Then aim the kind-5 unit under the cursor at the best-scored cell within
 * AI_FLARE_TARGET_RADIUS tiles of it: give that unit AI command 21 there. */
void TagAiKind5TargetCells(void);
#pragma opt_strength_reduction reset
/* Flood-fill the cursor unit's movement range, then plan a move: prefer the
 * reachable tile (0,4) when it is reachable, otherwise the lowest-cost tile of
 * the leftmost reachable column. */
void PlanAiUnitMove(void);

/* Whether the map's current player is AI-controlled: nonzero when that player's
 * PLAYER_REC_AI_MODE byte is set.  (Callers pass a unit kind to it; the function
 * itself takes no argument.) */
u8 IsCurrentPlayerAiControlled(void);

/* Return the percent damage attacker kind `attackerKind` deals to defender kind
 * `defenderKind`, with the AI's extra matchup multipliers on top of the weapon
 * damage table: the counter unit kind (0xE) against itself (x1.5) and against
 * kind 6 (x2), and kind 15 against kind 6 (x0.5). */
s32 GetModifiedDamagePercent(s32 attackerKind, s32 defenderKind);

/* Scale attack damage by (100 + the attacker's owner-group attack bonus) over
 * (100 + the defender's owner-group defense bonus); leave it unchanged when both
 * bonuses are zero. */
s32 ApplyAttackBonus(s32 damage, M2C_UNK defenderOwner, M2C_UNK attackerOwner);

/* Scales a base value by percentage modifiers derived from up to two optional unit pointers; returns the base unchanged when neither modifier applies. */
s32 ApplyCoZoneBonus(s32 base, void *firstUnit, void *secondUnit);

/* Scale `value` by a unit's health percentage `healthPercent`, with a bonus for
 * a unit standing on a property it can capture; the percentage is capped at 100
 * and the result at 255.  Returns the scaled value. */
s32 ApplyHealthBonus(s32 value, void *unit, s32 healthPercent);

/* Returns the terrain damage rating for tile (x, y); for most unit kinds it blends the unit's stats through ApplyCoZoneBonus and clamps to the existing tile rating. */
s32 GetTileDamageRating(s32 x, s32 y, void *unit, u32 hp);

