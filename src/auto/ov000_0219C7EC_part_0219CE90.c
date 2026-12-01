/* Split from ov000_0219C7EC.c; original range 0x0219CE90–0x0219D724. */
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

void ScoreAiUnitsByProperty(void);

/* Moves the current player's selected unit to the end of the AI's unit list,
 * closing the gap it leaves so the AI acts with the other units first. */
void MoveSelectedAiUnitLast(void);

/* Collects the current player's role-1 units that are placed on the map, have not
   acted yet and carry no flag 0, stores their unit ids in gAiUnitList (0-terminated),
   then starts the matching AI action handler and moves the command to phase 2. */
void BuildAiRole1UnitList(void) {
    extern s32 *gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    extern s8 *gAiCommandState;
    extern M2C_UNK *gAiUnitAction;
    extern s8 *gAiUnitListCursor;
    extern u8 gAiUnitList;
    extern M2C_UNK RunAiRole1CaptureAction;
    s32 index;
    s32 stride;
    s8 *out;
    u16 baseIndex;
    u32 type;
    void *table;
    void *obj;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    obj = *gCurrentMap;
    baseIndex = gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)];
    index = baseIndex + 1;
    if (index < baseIndex + MAP_UNIT_GROUP_SCAN) {
        stride = index * MAP_UNIT_STRIDE;
        do {
            table = (u8 *)obj + MAP_UNIT_RECORDS;
            type = (u32)(M2C_FIELD(table, u8 *, stride + MAP_UNIT_KIND) << 26) >> 26;
            if (type != 0) {
                if (!(M2C_FIELD((u8 *)table + stride, u16 *, MAP_UNIT_FLAGS) & 1)
                    && gUnitKindStats[type * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 1
                    && ((u32)(M2C_FIELD((u8 *)table + stride, u16 *, MAP_UNIT_CAPTURE) << 0x10) >> 0x1B) != 0
                    && ((u32)(M2C_FIELD((u8 *)table + stride, u8 *, MAP_UNIT_AI_STATE) << 0x1C) >> 0x1C) == 0) {
                    out = gAiUnitListCursor;
                    gAiUnitListCursor = out + 1;
                    *out = index;
                }
            }
            index++;
            obj = *gCurrentMap;
            stride += MAP_UNIT_STRIDE;
        } while (index < gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
    }
    *gAiUnitListCursor = 0;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    gAiUnitAction = &RunAiRole1CaptureAction;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = 2;
}

/* Collects the current player's role-1 units that are holding an AI step
   (MAP_UNIT_AI_STATE low nibble nonzero) and have not acted yet, stores their ids
   in gAiUnitList (0-terminated), scores and sorts that list, then installs the
   role-1 continuation callback and moves the AI command to phase 2.
   BuildScoredAiRole1UnitList is the same scan for units whose step is still 0. */
void BuildScoredAiRole1UnitListWithAiStep(void) {
    extern s32 *gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    extern s8 *gAiCommandState;
    extern M2C_UNK *gAiUnitAction;
    extern s8 *gAiUnitListCursor;
    extern u8 gAiUnitList;
    extern M2C_UNK RunAiRole1StepAction;
    void ScoreAiUnitsByHpAndTarget(void);
    s32 index;
    s32 stride;
    s8 *out;
    u16 baseIndex;
    u32 type;
    void *table;
    void *obj;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    obj = *gCurrentMap;
    baseIndex = gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)];
    index = baseIndex + 1;
    if (index < baseIndex + MAP_UNIT_GROUP_SCAN) {
        stride = index * MAP_UNIT_STRIDE;
        do {
            table = (u8 *)obj + MAP_UNIT_RECORDS;
            type = (u32)(M2C_FIELD(table, u8 *, stride) << 26) >> 26;
            if (type != 0) {
                if (!(M2C_FIELD((u8 *)table + stride, u16 *, MAP_UNIT_FLAGS) & 1)
                    && gUnitKindStats[type * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 1
                    && ((u32)(M2C_FIELD((u8 *)table + stride, u8 *, MAP_UNIT_AI_STATE) << 0x1C) >> 0x1C) != 0) {
                    out = gAiUnitListCursor;
                    gAiUnitListCursor = out + 1;
                    *out = index;
                }
            }
            index++;
            obj = *gCurrentMap;
            stride += MAP_UNIT_STRIDE;
        } while (index < gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
    }
    *gAiUnitListCursor = 0;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    ScoreAiUnitsByHpAndTarget();
    gAiUnitAction = &RunAiRole1StepAction;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = 2;
}

/* Collects the current player's role-1 units that have not acted yet (AI step 0) and
   carry no bit-1 flag, stores their ids in gAiUnitList (0-terminated), scores and sorts
   that list, then installs the role-1 action callback and moves the AI command to phase 2.
   Unlike BuildAiRole1UnitList it does not require the unit to be placed (no facing gate). */
void BuildScoredAiRole1UnitList(void) {
    extern s32 *gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    extern s8 *gAiCommandState;
    extern M2C_UNK *gAiUnitAction;
    extern s8 *gAiUnitListCursor;
    extern u8 gAiUnitList;
    extern M2C_UNK PlanAiAdvanceDestination;
    void ScoreAiUnitsByHpAndTarget(void);
    s32 index;
    s32 stride;
    s8 *out;
    u16 baseIndex;
    u32 type;
    void *table;
    void *obj;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    obj = *gCurrentMap;
    baseIndex = gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)];
    index = baseIndex + 1;
    if (index < baseIndex + MAP_UNIT_GROUP_SCAN) {
        stride = index * MAP_UNIT_STRIDE;
        do {
            table = (u8 *)obj + MAP_UNIT_RECORDS;
            type = (u32)(M2C_FIELD(table, u8 *, stride) << 26) >> 26;
            if (type != 0) {
                if (!(M2C_FIELD((u8 *)table + stride, u16 *, MAP_UNIT_FLAGS) & 1)
                    && gUnitKindStats[type * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 1
                    && ((u32)(M2C_FIELD((u8 *)table + stride, u8 *, MAP_UNIT_AI_STATE) << 0x1C) >> 0x1C) == 0) {
                    out = gAiUnitListCursor;
                    gAiUnitListCursor = out + 1;
                    *out = index;
                }
            }
            index++;
            obj = *gCurrentMap;
            stride += MAP_UNIT_STRIDE;
        } while (index < gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
    }
    *gAiUnitListCursor = 0;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    ScoreAiUnitsByHpAndTarget();
    gAiUnitAction = &PlanAiAdvanceDestination;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = 2;
}

#pragma scheduling off
/* Collect the current player's role-1 units that have not acted yet and are
 * either waiting (AI step 0) or mid-action (attack or capture), store their ids
 * in gAiUnitList (0-terminated), score and sort that list, then install the
 * general AI unit action and move the command to phase 2. */
void BuildScoredAiRole1ResumeList(void) {
    extern s32 *gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    extern s8 *gAiCommandState;
    extern M2C_UNK *gAiUnitAction;
    extern s8 *gAiUnitListCursor;
    extern u8 gAiUnitList;
    u8 IsMidActionStep(s32);
    void ScoreAiUnitsByHpAndTarget(void);
    extern M2C_UNK RunAIUnitAction;
    s32 index;
    s32 stride;
    s8 *out;
    u16 baseIndex;
    u32 type;
    void *table;
    void *obj;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    obj = *gCurrentMap;
    baseIndex = gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)];
    index = baseIndex + 1;
    if (index < baseIndex + MAP_UNIT_GROUP_SCAN) {
        stride = index * MAP_UNIT_STRIDE;
        do {
            table = (u8 *)obj + MAP_UNIT_RECORDS;
            type = (u32)(M2C_FIELD(table, u8 *, stride) << 26) >> 26;
            if (type != 0) {
                if (!(M2C_FIELD((u8 *)table + stride, u16 *, MAP_UNIT_FLAGS) & 1)
                    && gUnitKindStats[type * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 1) {
                    u32 aiStep = (u32)(M2C_FIELD((u8 *)table + stride, u8 *, MAP_UNIT_AI_STATE) << 0x1C) >> 0x1C;
                    if (aiStep == 0 || IsMidActionStep((s32)aiStep) != 0) {
                        out = gAiUnitListCursor;
                        gAiUnitListCursor = out + 1;
                        *out = index;
                    }
                }
            }
            index++;
            obj = *gCurrentMap;
            stride += MAP_UNIT_STRIDE;
        } while (index < gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
    }
    *gAiUnitListCursor = 0;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    ScoreAiUnitsByHpAndTarget();
    gAiUnitAction = &RunAIUnitAction;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = 2;
}
#pragma scheduling on
/* Collect the player's ready units whose kind has AI role 4, order them (by HP,
   then by position in fog or snow, by movement range in clear weather), put the
   chosen unit first and install the role-4 action callback for the AI turn. */
void SelectAiRole4Unit(void) {
extern s32 *gCurrentMap;
extern u16 gPlayerUnitIdBase[];
extern u8 gUnitKindStats[];
extern s8 *gAiCommandState;
extern M2C_UNK *gAiUnitAction;
extern s8 *gAiUnitListCursor;
extern u8 gAiUnitList;
extern M2C_UNK RunAiRole4Or6Action;
void ScoreAiUnitsByHp(void);
void ScoreAiUnitsByPosition(s32);
void ScoreAiUnitsByMoveRange(s32);
void MoveSelectedAiUnitLast(void);
s32 index; s32 stride; s8 *out; u16 baseIndex; u32 type; void *table; void *obj;
gAiUnitListCursor = &gAiUnitList;
obj = *gCurrentMap;
baseIndex = gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)];
index = baseIndex + 1;
if (index < baseIndex + 0x33) {
stride = index * MAP_UNIT_STRIDE;
do {
table = (u8 *)obj + MAP_UNIT_RECORDS;
type = (u32)(M2C_FIELD(table, u8 *, stride) << 26) >> 26;
if (type != 0) {
if (!(M2C_FIELD((u8 *)table + stride, u16 *, 4) & 1) && gUnitKindStats[type * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 4) {
out = gAiUnitListCursor;
gAiUnitListCursor = out + 1;
*out = index;
}
}
index++;
obj = *gCurrentMap;
stride += MAP_UNIT_STRIDE;
} while (index < gPlayerUnitIdBase[M2C_FIELD(obj, u16 *, MAP_CURRENT_PLAYER)] + 0x33);
}
*gAiUnitListCursor = 0;
gAiUnitListCursor = &gAiUnitList;
ScoreAiUnitsByHp();
if (M2C_FIELD(*gCurrentMap, u8 *, MAP_FOG) != 0 || M2C_FIELD(*gCurrentMap, u8 *, MAP_WEATHER) == 2) {
    ScoreAiUnitsByPosition(1);
} else {
    ScoreAiUnitsByMoveRange(0);
}
MoveSelectedAiUnitLast();
gAiUnitAction = &RunAiRole4Or6Action;
*gAiCommandState = 2;
}

/* AI turn phase starter for role-4 units: collect the current player's ready
   ones into gAiUnitList, order them by their weather-aware move score (or by
   movement type in clear weather), put the chosen unit last and install the
   role-4/6 action callback. */
void SelectAiRole4UnitByWeather(void) {
extern s32 *gCurrentMap;
extern u16 gPlayerUnitIdBase[];
extern u8 gUnitKindStats[];
extern s8 *gAiCommandState;
extern M2C_UNK *gAiUnitAction;
extern s8 *gAiUnitListCursor;
extern u8 gAiUnitList;
extern M2C_UNK RunAiRole4Or6ActionByStep;
void ScoreAiUnitsByWeatherMove(void);
void ScoreAiUnitsByMoveType(void);
void MoveSelectedAiUnitLast(void);
s32 unitId; s32 unitOffset; s8 *listOut; u16 firstUnitId; u32 kind; void *unitTable; void *map;
gAiUnitListCursor = &gAiUnitList;
map = *gCurrentMap;
firstUnitId = gPlayerUnitIdBase[M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)];
unitId = firstUnitId + 1;
if (unitId < firstUnitId + MAP_UNIT_GROUP_SCAN) {
unitOffset = unitId * MAP_UNIT_STRIDE;
do {
unitTable = (u8 *)map + MAP_UNIT_RECORDS;
kind = (u32)(M2C_FIELD(unitTable, u8 *, unitOffset) << 26) >> 26;
if (kind != 0) {
if (!(M2C_FIELD((u8 *)unitTable + unitOffset, u16 *, MAP_UNIT_FLAGS) & 1) && gUnitKindStats[kind * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 4) {
listOut = gAiUnitListCursor;
gAiUnitListCursor = listOut + 1;
*listOut = unitId;
}}
unitId++;
map = *gCurrentMap;
unitOffset += MAP_UNIT_STRIDE;
} while (unitId < gPlayerUnitIdBase[M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
}
*gAiUnitListCursor = 0;
gAiUnitListCursor = &gAiUnitList;
if (M2C_FIELD(*gCurrentMap, u8 *, MAP_FOG) != 0 ||
    M2C_FIELD(*gCurrentMap, u8 *, MAP_WEATHER) == MAP_WEATHER_SNOW) {
    ScoreAiUnitsByWeatherMove();
} else {
    ScoreAiUnitsByMoveType();
}
MoveSelectedAiUnitLast();
gAiUnitAction = &RunAiRole4Or6ActionByStep;
*gAiCommandState = 2;
}

/* AI turn phase starter for role-3 units: collect the current player's ready
   ones into gAiUnitList, order them by HP and then by their kind's maximum attack
   range, install the role-3 action callback and move the AI command to phase 2. */
void SelectAiRole3UnitByRange(void) {
    extern s32 *gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    extern s8 *gAiCommandState;
    extern M2C_UNK *gAiUnitAction;
    extern s8 *gAiUnitListCursor;
    extern u8 gAiUnitList;
    extern M2C_UNK RunAiRole3ActionByRange;
    void ScoreAiUnitsByHp(void);
    void ScoreAiUnitsByAttackRange(void);
    s32 index;
    s32 stride;
    s8 *out;
    u16 baseIndex;
    u32 type;
    void *units;
    void *map;

    gAiUnitListCursor = (s8 *)&gAiUnitList;
    map = *gCurrentMap;
    baseIndex = gPlayerUnitIdBase[M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)];
    index = baseIndex + 1;
    if (index < baseIndex + MAP_UNIT_GROUP_SCAN) {
        stride = index * MAP_UNIT_STRIDE;
        do {
            units = (u8 *)map + MAP_UNIT_RECORDS;
            type = (u32)(M2C_FIELD(units, u8 *, stride + MAP_UNIT_KIND) << 26) >> 26;
            if (type != 0) {
                if (!(M2C_FIELD((u8 *)units + stride, u16 *, MAP_UNIT_FLAGS) & 1)
                    && gUnitKindStats[type * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_AI_ROLE] == 3) {
                    out = gAiUnitListCursor;
                    gAiUnitListCursor = out + 1;
                    *out = index;
                }
            }
            index++;
            map = *gCurrentMap;
            stride += MAP_UNIT_STRIDE;
        } while (index < gPlayerUnitIdBase[M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
    }
    *gAiUnitListCursor = 0;
    gAiUnitListCursor = (s8 *)&gAiUnitList;
    ScoreAiUnitsByHp();
    ScoreAiUnitsByAttackRange();
    gAiUnitAction = &RunAiRole3ActionByRange;
    gAiCommandState[AI_COMMAND_STATE_PHASE] = 2;
}

