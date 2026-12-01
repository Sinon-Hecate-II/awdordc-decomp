/* Split from ov000_02192D88.c; original range 0x02193A40–0x02193D6C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
#include "ov000_unit_entry.h"

#pragma opt_strength_reduction off
#pragma opt_if-conversion off
int func_ov000_02192d88(void);
#pragma opt_strength_reduction off
void func_ov000_021935c4(void *arg0);
#pragma opt_strength_reduction reset
/* Per-unit AI action for a kind-13 unit (the Rig) that is partway through
 * building a temporary airfield or port: the Rig must still have ammo and the
 * map must still be saveable, and its build command (24) is only issued while
 * the build is at most two turns from finishing; anything else is returned. */
u32 RunAiKind13BuildAction(void);

s32 func_ov000_02193a40(s32 inputX, s32 inputY, s32 shoalMode) {
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(s32, s32);
    u8 IsPropertyTerrain(s32);
    s32 ManhattanDistance(s32, s32, s32, s32);
    u8 SelectEnemyHqDestination(s16 *);
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s32 i, offset, player, best = 0x7fff;
    u8 *map = *gCurrentMap;
    u8 *property;
    s16 coords[2];
    volatile s32 x = inputX, y = inputY;
    s16 tileX, tileY;

    i = gPlayerUnitIdBase[M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)] + 1;
    if (i < gPlayerUnitIdBase[M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)] + 0x33) {
        offset = i * MAP_UNIT_STRIDE;
        tileX = (s16)x; tileY = (s16)y;
        do {
        BattleMapUnitHead *unit = (BattleMapUnitHead *)(map + MAP_UNIT_RECORDS + offset);
        u32 kind = unit->kind;
        u16 row;
        u32 terrain;
        s32 distance;
        if (kind == 0 || kind != UNIT_KIND_RIG)
            continue;
        if (unit->facing == 0)
            continue;
        row = M2C_FIELD(map + y * 2,u16 *,MAP_ROW_OFFSETS);
        terrain = M2C_FIELD(map + x + row,u8 *,MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
        if ((terrain == 1 && shoalMode == 0) || (terrain == 9 && shoalMode != 0))
            continue;
        distance = ManhattanDistance(tileX, tileY, unit->x, unit->y);
        if (best > distance)
            best = distance;
        } while (++i, offset += MAP_UNIT_STRIDE, map = *gCurrentMap,
                 i < gPlayerUnitIdBase[M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER)] + 0x33);
    }

    property = map + MAP_PROPERTY_CELLS;
    if (property[0] != 0xff) {
      tileX = (s16)x; tileY = (s16)y;
      do {
        u16 row;
        s32 distance;
        map = *gCurrentMap;
        row = M2C_FIELD(map + property[2] * 2,u16 *,MAP_ROW_OFFSETS);
        if (IsPropertyTerrain(M2C_FIELD(map + property[1] + row,u8 *,MAP_CELL_TERRAIN)))
            continue;
        if ((shoalMode != 0 && (property[0] == 0x12 || property[0] == 0x14)) ||
            (shoalMode == 0 && (property[0] == 0x13 || property[0] == 0x15))) {
            distance = ManhattanDistance(tileX, tileY, property[1], property[2]);
            if (best > distance)
                best = distance;
        }
      } while ((property += 6)[0] != 0xff);
    }

    if (best == 0x7fff) {
        if (SelectEnemyHqDestination(coords)) {
            best = 0x7fff - ManhattanDistance((s16)x, (s16)y, coords[0], coords[1]);
        } else {
            for (player = 1; player < 5; player++) {
                if (!IsPlayerActive(player) || IsSameTeam(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER), player))
                    continue;
                tileX = (s16)x; tileY = (s16)y;
                for (i = gPlayerUnitIdBase[player] + 1, offset = i * MAP_UNIT_STRIDE;
                     i < gPlayerUnitIdBase[player] + 0x33; i++, offset += MAP_UNIT_STRIDE) {
                    BattleMapUnitHead *unit = (BattleMapUnitHead *)((u8 *)*gCurrentMap + offset + MAP_UNIT_RECORDS);
                    if (unit->kind != 0) {
                        s32 distance = ManhattanDistance((s16)x, (s16)y, property[1], property[2]);
                        if (best > distance)
                            best = distance;
                    }
                }
            }
        }
    }
    return best;
}

