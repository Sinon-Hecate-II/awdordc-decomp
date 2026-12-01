/* Split from ov000_021A58C8.c; original range 0x021A58C8–0x021A5BD4. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 pad[3]; u8 used:1; u8 rest:7; } Candidate1F14;
typedef struct { u8 x,y; u8 unk[10]; } UnkA66Entry;

#pragma opt_strength_reduction off
/* Folds the reachable cells of every type-22 indirect unit of `player` into the
 * map's score layer, keeping the lowest distance per cell; a unit is skipped when
 * one of the acting player's healthy type-23 units already stands in its reach. */
void MarkPlayerIndirectThreat(u8 player) {
    void FloodFillUnitRange(s32, s32, s32, s32, s32);
    s32 IsCurrentPlayerUnit(u8);
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s32 id, x, y, v, unitOffset;
    s32 x2, y2;
    u8 *tile;
    s32 oldValue;
    void *base;
    u8 *unit;

    M2C_FIELD(*gCurrentMap, u16 *, MAP_ACTIVE_PLAYER) = player;
    id = gPlayerUnitIdBase[player] + 1;
    if (id >= gPlayerUnitIdBase[player] + 51) return;
    unitOffset = id * MAP_UNIT_STRIDE;
    do {
        base = *gCurrentMap;
        unit = (u8 *)(base + MAP_UNIT_RECORDS) + unitOffset;
        if (((u32)(unit[0] << 26) >> 26) == 0) goto next;
        if (((u32)(unit[0] << 26) >> 26) != 22) goto next;
        if (((u32)(M2C_FIELD(unit, u16 *, 6) << 25) >> 25) <= 20) goto next;
        FloodFillUnitRange(unit[1], unit[2], 23, 110, 32);
        base = *gCurrentMap;
        for (y = 0; y < M2C_FIELD(base, u16 *, MAP_HEIGHT); y++) {
            for (x = 0; x < M2C_FIELD(base, u16 *, MAP_WIDTH); x++, base = *gCurrentMap) {
                if (M2C_FIELD(base + y * 4, s8 **, MAP_GRID)[x] < 0) continue;
                if (!IsCurrentPlayerUnit(M2C_FIELD(M2C_FIELD(base + y * 2, u16 *, MAP_ROW_OFFSETS) + (base + x), u8 *, MAP_CELL_UNIT_ID))) continue;
                base = *gCurrentMap;
                unit = (u8 *)(base + MAP_UNIT_RECORDS) + M2C_FIELD(M2C_FIELD(base + y * 2, u16 *, MAP_ROW_OFFSETS) + (base + x), u8 *, 0) * MAP_UNIT_STRIDE;
                if (((u32)(unit[0] << 26) >> 26) != 23) continue;
                if (((u32)(M2C_FIELD(unit, u16 *, 6) << 25) >> 25) >= 40) goto next;
            }
        }
        for (y2 = 0; y2 < M2C_FIELD(base, u16 *, MAP_HEIGHT); y2++) {
            for (x2 = 0; x2 < M2C_FIELD(base, u16 *, MAP_WIDTH); x2++, base = *gCurrentMap) {
                v = M2C_FIELD(base + y2 * 4, s8 **, MAP_GRID)[x2];
                if (v < 0) continue;
                tile = (u8 *)(base + x2 + M2C_FIELD(base + y2 * 2, u16 *, MAP_ROW_OFFSETS));
                oldValue = M2C_FIELD(tile, s8 *, MAP_CELL_SCORE);
                if (v <= oldValue) M2C_FIELD(tile + 0x2000, s8 *, 0x338) = v;
            }
        }
    next:;
        id++;
        unitOffset += MAP_UNIT_STRIDE;
    } while (id < gPlayerUnitIdBase[player] + 51);
}
#pragma opt_strength_reduction reset
/* Rebuilds the map's indirect-threat score layer: clear the score layer, select
 * the layer the range fills work in, mark the indirect-attack threat of every
 * other player, then restore the player whose units are being processed. */
void BuildIndirectThreatMap(void) {
    void FillMapLayer(s32);
    void SelectMapLayer(void *);
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(u16, s32);
    void MarkPlayerIndirectThreat(u8);
    extern void **gCurrentMap;
    u16 savedPlayer;
    s32 player;
    void *map;
    map = *gCurrentMap;
    savedPlayer = M2C_FIELD(map, u16 *, MAP_ACTIVE_PLAYER);
    SelectMapLayer(map + MAP_CELL_SCORE);
    FillMapLayer(MAP_CELL_UNSET);
    SelectMapLayer(*gCurrentMap + MAP_CELL_ORDER);
    for (player = 1; player < 5; player++) {
        if (IsPlayerActive(player) != 0 && IsSameTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), player) == 0)
            MarkPlayerIndirectThreat(player);
    }
    M2C_FIELD(*gCurrentMap, u16 *, MAP_ACTIVE_PLAYER) = savedPlayer;
}

#pragma opt_strength_reduction off
void MarkPlayerRangeThreat(u8 arg0);
#pragma opt_strength_reduction reset
/* Rebuilds the map's score layer from the range fills of every other player's
 * units, folding each into gAiRangeLayer: clear the score layer, select the
 * layer the fills work in, mark each other player, then restore the player whose
 * units are being processed.  The counterpart of BuildIndirectThreatMap. */
void BuildRangeThreatMap(void);

/* Return the index of the first usable AI target candidate of `type`
 * (AI_CANDIDATE_TYPE_ANY matches every type), or -1 when there is none. */
s32 FindAiTargetOfType(s32 type);

/* Return the index of the usable target candidate of the given type with the most
 * enemy units that can reach it (type AI_CANDIDATE_TYPE_ANY matches every type),
 * or -1 when there is none. */
s32 FindTargetCandidateByEnemyCount(s32 type);

/* Picks the AI target candidate of targetType (AI_CANDIDATE_TYPE_ANY for any
 * type) that is nearest to a capturable property (AI_CANDIDATE_PROPERTY_DISTANCE),
 * the first candidate winning a tie.  A candidate whose status is
 * AI_CANDIDATE_REJECTED or beyond has been given up on and is skipped.
 * Returns the candidate index, or -1 when there is none. */
s32 FindAiTargetByPropertyDistance(s32 targetType);

/* Picks the AI target candidate of targetType (AI_CANDIDATE_TYPE_ANY for any
 * type) whose AI_CANDIDATE_CAPTURE_DISTANCE is smallest, the first candidate
 * winning a tie.  A candidate whose status is AI_CANDIDATE_REJECTED or beyond
 * has been given up on and is skipped.  Returns the candidate index, or -1 when
 * there is none. */
s32 FindAiTargetByCaptureDistance(s32 targetType);

/* Picks the AI target candidate of `type` (4 = any type) in the group the AI
 * can capture soonest: the smallest AI_CANDIDATE_CAPTURE_DISTANCE (distance from
 * the candidate tile to the closest capture unit of the acting player), looking
 * only at candidates whose target group still holds properties.  The first
 * candidate wins a tie.  Returns the candidate index, or -1 when there is none. */
s32 FindBestCaptureTargetCandidate(s32 type);

/* Picks the build target for `player` (4 = any player) from the AI's candidate
 * records: the one with the smallest combat distance whose capture distance is
 * not above the best score, preferring the earlier record on an equal combat
 * distance when that record's combat target was not nearer than its capture
 * target. Returns the record index, -1 when there is none. */
s32 FindAiBuildTargetCandidate(s32 player);

/* Picks the AI target candidate of `type` (4 = any type) whose closest enemy is
 * nearest (AI_PROPERTY_CANDIDATE_ENEMY_DISTANCE), the first one on a tie.  A base
 * candidate (type 1) that sits in a target group flagged AI_GROUP_FLAG_PROPERTY
 * has 255 added to its distance, so it is only used as a last resort. */
s32 FindNearestTargetCandidateOfType(s32 type);

/* Select the active candidate in a target group whose tile is nearest to its closest enemy. */
s32 FindAiTargetCandidateByEnemyDistanceAndGroup(s32 targetType, s32 targetGroup);

/* Pick the eligible target in this group with the most counted enemies, or return -1 if none has any. */
s32 FindBestCandidateInGroup(s32 targetType, s32 targetGroup);

/* Return the index of the usable AI target candidate with the highest
   AI_CANDIDATE_UNIT_BALANCE (friendly minus enemy units that can reach its tile),
   or -1 when no candidate has a positive balance. */
s32 FindTargetCandidateByUnitBalance(void);

#pragma opt_lifetimes off
/* Pick a target candidate of `type` (4 = any type) from the AI's best-scoring
 * unclaimed target group: take the highest-scoring group, ask
 * FindBestCandidateInGroup for its best candidate, and claim the group when it
 * has none.  Returns the candidate index, or -1 when no group is left. */
s32 FindTargetInBestGroup(s32 type);
#pragma opt_lifetimes reset
/* Index of the nearest (smallest AI_CANDIDATE_PROPERTY_DISTANCE) target
 * candidate of `targetType` (4 = any type) in `targetGroup`; -1 when the group
 * has none.  The counterpart of FindAiTargetCandidateByEnemyDistanceAndGroup,
 * which ranks candidates by their distance to the closest enemy. */
s32 FindNearestPropertyCandidateInGroup(s32 targetType, s32 targetGroup);

/* Picks the AI's build target for a basic unit: the nearest property (type 1)
 * candidate inside the first target group that no build has claimed yet. Groups
 * without such a candidate are marked claimed and skipped. Returns the candidate
 * index, or -1 when no group is left. */
s32 FindBasicUnitTargetCandidate(void);

#pragma optimization_level 3
s32 FindNavalThreatBuildCandidate(void);
#pragma optimization_level 4
/* Picks the AI's target candidate of `targetType` (AI_CANDIDATE_TYPE_ANY for any
 * type) for one of its units: from the best-scoring target group when the AI has
 * more than one, otherwise the candidate with the most reachable enemies, then the
 * nearest candidate of the type, then the first one of the type.  Returns the
 * candidate index, or -1 when there is none. */
s32 FindAiTargetCandidate(s32 targetType);

