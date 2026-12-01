/* Split from ov000_0219C7EC.c; original range 0x0219CD0C–0x0219CE90. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Bubble-sort the AI unit list and its parallel score array best-first: for each
 * starting index, make a right-to-left pass over the entries after it, swapping
 * adjacent entries whose earlier score is lower, so the best unit ends up first.
 * count is the number of units to sort; the list's 0 terminator is left alone. */
void SortAiUnitsBestFirst(s32 count);

/* Bubble-sort the AI unit list and its parallel score array worst-first: for each
 * starting index, make a right-to-left pass over the entries after it, swapping
 * adjacent entries whose earlier score is higher, so the worst unit ends up first.
 * count is the number of units to sort; the list's 0 terminator is left alone. */
void SortAiUnitsWorstFirst(s32 count);

/* Scores each AI unit in gAiUnitList by twice its health, plus one when it has a
 * move target assigned, then sorts the list best-first. */
void ScoreAiUnitsByHpAndTarget(void);
#pragma opt_common_subs reset
/* Score each AI unit in gAiUnitList by its current HP (0..100, read from its
 * map record's MAP_UNIT_HEALTH field) into the parallel score array, then sort
 * the list best-first. */
void ScoreAiUnitsByHp(void);

void ScoreAiUnitsByMoveRange(s32 arg0);

/* Score the current player's AI units by movement type: a kind-17 unit moves as a
 * kind-14 unit plus one, a kind-15 unit as a kind-14 unit plus two, everything else
 * as its own kind; sea and air kinds not loaded on a transport lose ten points more.
 * The scored unit-id list is then sorted best-first. */
void ScoreAiUnitsByMoveType(void);

/* Score every unit in gAiUnitList by the maximum attack range of its kind, into the
 * parallel score array, then order the list worst-first. */
void ScoreAiUnitsByAttackRange(void);

/* Score every unit in gAiUnitList by the weather-aware move score of its own
 * tile, then order the list best-first when bestFirst is set (fog or snow),
 * otherwise worst-first. */
void ScoreAiUnitsByPosition(s32 bestFirst);

/* Score the AI unit list by each unit's weather-aware move score at its own
 * tile, add ten to every unit that is not riding a transport, then order the
 * list worst-first. */
void ScoreAiUnitsByWeatherMove(void);

/* Prioritise units on production terrain, then units without a first carried unit, then units with a nonzero next-carried link. The six scores are ordered 5..0; sort the parallel ID and score arrays best-first. */
void ScoreAiUnitsByProperty(void) {
    void SortAiUnitsBestFirst(s32);
    s32 IsUnitProductionTerrain(u8);
    extern void **gCurrentMap;
    extern u8 gAiUnitList[];
    extern s8 gAiUnitScores[];
    s32 count = 0;
    u8 *slot = gAiUnitList;
    s8 *score = gAiUnitScores;
    while (*slot) {
        u8 *map = (u8 *)*gCurrentMap;
        BattleMapUnit *unit = (BattleMapUnit *)(map + MAP_UNIT_RECORDS + *slot * MAP_UNIT_STRIDE);
        u16 rowOffset = M2C_FIELD(map + unit->y * 2, u16 *, MAP_ROW_OFFSETS);
        u8 terrain = map[MAP_CELL_TERRAIN + rowOffset + unit->x];
        if (IsUnitProductionTerrain(terrain)) {
            if (!unit->firstCarried) *score = 5;
            else if (unit->nextCarried) *score = 4;
            else *score = 3;
        } else {
            if (!unit->firstCarried) *score = 2;
            else if (unit->nextCarried) *score = 1;
            else *score = 0;
        }
        ++slot;
        ++score;
        ++count;
    }
    SortAiUnitsBestFirst(count);
}

/* Moves the current player's selected unit to the end of the AI's unit list,
 * closing the gap it leaves so the AI acts with the other units first. */
void MoveSelectedAiUnitLast(void); /* Matching implementation in ov000_0219C7EC_part_0219CDF4.c. */

/* Collects the current player's role-1 units that are placed on the map, have not
   acted yet and carry no flag 0, stores their unit ids in gAiUnitList (0-terminated),
   then starts the matching AI action handler and moves the command to phase 2. */
void BuildAiRole1UnitList(void);

/* Collects the current player's role-1 units that are holding an AI step
   (MAP_UNIT_AI_STATE low nibble nonzero) and have not acted yet, stores their ids
   in gAiUnitList (0-terminated), scores and sorts that list, then installs the
   role-1 continuation callback and moves the AI command to phase 2.
   BuildScoredAiRole1UnitList is the same scan for units whose step is still 0. */
void BuildScoredAiRole1UnitListWithAiStep(void);

/* Collects the current player's role-1 units that have not acted yet (AI step 0) and
   carry no bit-1 flag, stores their ids in gAiUnitList (0-terminated), scores and sorts
   that list, then installs the role-1 action callback and moves the AI command to phase 2.
   Unlike BuildAiRole1UnitList it does not require the unit to be placed (no facing gate). */
void BuildScoredAiRole1UnitList(void);

#pragma scheduling off
/* Collect the current player's role-1 units that have not acted yet and are
 * either waiting (AI step 0) or mid-action (attack or capture), store their ids
 * in gAiUnitList (0-terminated), score and sort that list, then install the
 * general AI unit action and move the command to phase 2. */
void BuildScoredAiRole1ResumeList(void);
#pragma scheduling on
/* Collect the player's ready units whose kind has AI role 4, order them (by HP,
   then by position in fog or snow, by movement range in clear weather), put the
   chosen unit first and install the role-4 action callback for the AI turn. */
void SelectAiRole4Unit(void);

/* AI turn phase starter for role-4 units: collect the current player's ready
   ones into gAiUnitList, order them by their weather-aware move score (or by
   movement type in clear weather), put the chosen unit last and install the
   role-4/6 action callback. */
void SelectAiRole4UnitByWeather(void);

/* AI turn phase starter for role-3 units: collect the current player's ready
   ones into gAiUnitList, order them by HP and then by their kind's maximum attack
   range, install the role-3 action callback and move the AI command to phase 2. */
void SelectAiRole3UnitByRange(void);

