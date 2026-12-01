/* Split from ov000_021A4A98.c; original range 0x021A4A98–0x021A4E08. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
extern void **gCurrentMap;
extern u8 gUnitKindFlags[],gUnitKindStats[];
#define MAP (*gCurrentMap)
#define KIND(p) ((u32)((p)[0]<<26)>>26)
#define ROW(y) M2C_FIELD(MAP+(y)*2,u16*,0x3758)
#define CELL(x,y,off) M2C_FIELD(MAP+(x)+ROW(y),u8*,off)
static inline s32 UnitIndexA4e08(u8 *p){return p?((s32)(p-(u8*)(MAP+0x59a4)))/14:0;}
static inline s32 UnitOwnerA4e08(u8 *p){return p?(UnitIndexA4e08(p)>>6)+1:0;}

#pragma push
#pragma opt_strength_reduction off
/* Evaluate whether the target group reached from candidate tile (candidateX,
 * candidateY) is worth capturing: flood its tank movement range and the ring
 * around it, reject impact terrain, bases of another team and enemy foot
 * defenders, then return the current player's foot units there plus one, with
 * bit 8 set when the group also holds a kind-24/25 production site. */
s32 EvaluateAiTargetGroupForCapture(u8 candidateX, u8 candidateY) {
    void FloodFillUnitRange(s32, s32, s32, s32, s32);
    void MarkAdjacentCells(s8);
    s32 IsUnitOnCurrentTeam(s32);
    s32 GetTerrainPropertyFlagsAt(s32, s32);
    s32 HasAiOptionalUnitBuildFlag(void);
    s32 CountPlayerUnitsOfKindTotal(s32);
    s32 IsCurrentPlayerUnit(s16);
    u8 IsUnitProductionTerrain(u8);
    s32 IsCellOwnedByOtherArmy(s16, s16, s16);
    u8 IsFootUnitKind(s32);
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    extern u8 gUnitKindStats[];

    s32 enemyProperty = 0;
    s32 footUnits = 0;
    s32 productionSite = 0;
    s32 y, x;
    u32 unitId;
    void *map;
    u16 rowOffset;
    u8 terrainKind;
    u32 unitKind;
    s32 result;

    FloodFillUnitRange(candidateX, candidateY, 7, MAP_GRID_NO_UNIT_MAX, 0);
    MarkAdjacentCells(AI_THREAT_RING_FIRST);

    map = *gCurrentMap;
    for (y = 0; y < M2C_FIELD(map,u16*,MAP_HEIGHT); y++) {
        for (x = 0; x < M2C_FIELD(map,u16*,MAP_WIDTH); x++, map = MAP) {
            void *grid = *(void **)((u8 *)map + y * 4 + MAP_GRID);
            s8 rangeValue = ((s8 *)grid)[x];
            if (rangeValue < 0) continue;
            rowOffset = *(u16 *)((u8 *)map + y * 2 + MAP_ROW_OFFSETS);
            terrainKind = ((u8 *)map + x + rowOffset)[MAP_CELL_TERRAIN] & MAP_TERRAIN_KIND_MASK;
            if (terrainKind == MAP_TERRAIN_IMPACT) return 0;
            if (rangeValue > MAP_GRID_NO_UNIT_MAX) {
                unitId = ((u8 *)map + x + rowOffset)[MAP_CELL_VISIBLE_UNIT];
                if (unitId != 0) IsUnitOnCurrentTeam(unitId);
                continue;
            }
            if (terrainKind == MAP_TERRAIN_BASE) {
                s16 groupBase = *(s16 *)((u8 *)map + MAP_UNIT_GROUP_BASE);
                if (IsCellOwnedByOtherArmy(groupBase, x, y) == 1) return 0;
            }
            if (productionSite == 0) {
                terrainKind = CELL(x, y, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
                if (terrainKind == MAP_TERRAIN_PORT) {
                    if (CountPlayerUnitsOfKindTotal(0x18) != 0) productionSite = 1;
                    else if (HasAiOptionalUnitBuildFlag() == 1) productionSite = 1;
                }
                if (productionSite == 0 && IsUnitProductionTerrain(CELL(x, y, MAP_CELL_TERRAIN)) != 0 &&
                    (CELL(x, y, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK) != MAP_TERRAIN_PORT) {
                    if (CountPlayerUnitsOfKindTotal(0x18) != 0) productionSite = 1;
                    else if ((((u32)M2C_FIELD(gAiCommandState, u16 *, AI_COMMAND_STATE_MODE) << 20 >> 29) & 4) &&
                             HasAiOptionalUnitBuildFlag() == 1) productionSite = 1;
                }
            }
            unitId = CELL(x, y, MAP_CELL_VISIBLE_UNIT);
            if (unitId == 0) continue;
            if (GetTerrainPropertyFlagsAt(x, y) == 1) enemyProperty = 1;
            if (IsUnitOnCurrentTeam(unitId) == 0) {
                unitKind = KIND((u8 *)MAP + MAP_UNIT_RECORDS + unitId * MAP_UNIT_STRIDE);
                {
                    u8 *kindStats = gUnitKindStats + unitKind * UNIT_KIND_STATS_SIZE;
                    if ((kindStats[UNIT_KIND_STATS_FLAGS] & 7) != 0 && IsFootUnitKind(unitKind) != 0) return 0;
                }
            } else {
                if (IsCurrentPlayerUnit(unitId) == 1) {
                    unitKind = KIND((u8 *)MAP + MAP_UNIT_RECORDS + unitId * MAP_UNIT_STRIDE);
                    if (IsFootUnitKind(unitKind) != 0) footUnits++;
                }
            }
        }
    }

    if (enemyProperty != 0) {
        if (productionSite != 0) return AI_CAPTURE_EVAL_PRODUCTION_SITE | 1;
        return 1;
    }
    result = footUnits + 1;
    if (productionSite != 0) result |= AI_CAPTURE_EVAL_PRODUCTION_SITE;
    return result;
}
#pragma pop

/* Score the capture target the AI would pick: find a city target candidate (type 1)
 * and evaluate the target group that capturing its tile would take.  Returns 0 when
 * there is no such candidate. */
s32 EvaluateCaptureTargetCandidate(void) {
    s32 EvaluateAiTargetGroupForCapture(u8, u8);
    s32 FindAiTargetCandidate(s32);
    extern u8 gAiTargetCandidates;
    extern u8 gAiTargetCandidateYs;
    s32 index = FindAiTargetCandidate(1);
    s32 offset;

    if (index == -1) return 0;
    offset = index * AI_CANDIDATE_STRIDE;
    return EvaluateAiTargetGroupForCapture((&gAiTargetCandidates)[offset], (&gAiTargetCandidateYs)[offset]);
}

#pragma push
#pragma opt_strength_reduction off
s32 func_ov000_021a4e08(s32 cx,s32 cy,s32 kind);
#pragma pop
#pragma push
#pragma opt_strength_reduction off
/* For one player, marks each of the player's type-22 units with a type-23 marker
 * and outlines its neighbours in the overlay grid, then adds one to the per-cell
 * influence layer across every valid cell unless the acting player already has a
 * type-23 marker on the map. */
void MarkPlayerInfluence(u8 player);
#pragma pop
/* Rebuilds the map's influence score layer: clear the score layer to zero,
 * select the layer the range fills work in, add one point to every cell each
 * other player's kind-22 unit can reach, then restore the player being
 * processed. */
void BuildInfluenceMap(void);

