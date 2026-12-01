/* Split from ov000_0219C7EC.c; original range 0x0219C7EC–0x0219CD0C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Bubble-sort the AI unit list and its parallel score array best-first: for each
 * starting index, make a right-to-left pass over the entries after it, swapping
 * adjacent entries whose earlier score is lower, so the best unit ends up first.
 * count is the number of units to sort; the list's 0 terminator is left alone. */
void SortAiUnitsBestFirst(s32 count) {
    extern u8 gAiUnitList;
    extern s8 gAiUnitScores;
    s32 n, i, j;
    u8 *scores, *units;
    u8 left, right, unit;
    if (count < 2) return;
    n = count - 2;
    i = 0;
    if (n < 0) return;
    do {
        j = n;
        if (n >= i) {
            scores = (u8 *)&gAiUnitScores + n;
            units = &gAiUnitList + n;
            do {
                right = scores[1];
                left = scores[0];
                if ((u32)left < (u32)right) {
                    scores[0] = right;
                    scores[1] = left;
                    unit = units[0];
                    units[0] = units[1];
                    units[1] = unit;
                }
                j--;
                scores--;
                units--;
            } while (j >= i);
        }
        i++;
    } while (i <= n);
}

/* Bubble-sort the AI unit list and its parallel score array worst-first: for each
 * starting index, make a right-to-left pass over the entries after it, swapping
 * adjacent entries whose earlier score is higher, so the worst unit ends up first.
 * count is the number of units to sort; the list's 0 terminator is left alone. */
void SortAiUnitsWorstFirst(s32 count) {
    extern u8 gAiUnitList;
    extern s8 gAiUnitScores;
    s32 n, i, j;
    u8 *scores, *units;
    u8 left, right, unit;
    if (count < 2) return;
    n = count - 2;
    i = 0;
    if (n < 0) return;
    do {
        j = n;
        if (n >= i) {
            scores = (u8 *)&gAiUnitScores + n;
            units = &gAiUnitList + n;
            do {
                right = scores[1];
                left = scores[0];
                if ((u32)left > (u32)right) {
                    scores[0] = right;
                    scores[1] = left;
                    unit = units[0];
                    units[0] = units[1];
                    units[1] = unit;
                }
                j--;
                scores--;
                units--;
            } while (j >= i);
        }
        i++;
    } while (i <= n);
}

/* Scores each AI unit in gAiUnitList by twice its health, plus one when it has a
 * move target assigned, then sorts the list best-first. */
void ScoreAiUnitsByHpAndTarget(void){
void SortAiUnitsBestFirst(s32);extern s32 *gCurrentMap;extern u8 gAiUnitList;extern s8 gAiUnitScores;
u8 *listCursor=&gAiUnitList;s8 *scoreCursor=&gAiUnitScores;s32 *mapSlot=gCurrentMap;s32 count=0;u8 unitId;
loop:unitId=*listCursor;if(unitId!=0){s32 unit=unitId*MAP_UNIT_STRIDE+(*mapSlot+MAP_UNIT_RECORDS);listCursor++;*scoreCursor=(u32)(M2C_FIELD(unit,u16 *,MAP_UNIT_HEALTH)<<25)>>24;if(((u32)(M2C_FIELD(unit,u16 *,MAP_UNIT_TARGET)<<26)>>26)!=MAP_UNIT_TARGET_NONE)*scoreCursor=*(volatile u8 *)scoreCursor+1;scoreCursor++;count++;goto loop;}
SortAiUnitsBestFirst(count);
}
#pragma opt_common_subs reset
/* Score each AI unit in gAiUnitList by its current HP (0..100, read from its
 * map record's MAP_UNIT_HEALTH field) into the parallel score array, then sort
 * the list best-first. */
void ScoreAiUnitsByHp(void){
void SortAiUnitsBestFirst(s32);extern s32 *gCurrentMap;extern u8 gAiUnitList;extern s8 gAiUnitScores;
u8 *units; s8 *scores; s32 *map; s32 count;u8 unitId;
map=gCurrentMap;units=&gAiUnitList;scores=&gAiUnitScores;count=0;
loop:unitId=*units;if(unitId!=0){units++;(*scores)=(u8)((u32)(M2C_FIELD(*map+unitId*MAP_UNIT_STRIDE,u16 *,MAP_UNIT_RECORDS+MAP_UNIT_HEALTH)<<25)>>25);scores++;count++;goto loop;}SortAiUnitsBestFirst(count);
}

/* Score every listed unit by its kind movement range, with special priority adjustments for kinds 17 and 15 relative to kind 14. Sort ascending when the argument is zero, descending otherwise. */
void ScoreAiUnitsByMoveRange(s32 arg0) {
    u8 GetUnitKindMoveRange(s32);
    void SortAiUnitsWorstFirst(s32);
    void SortAiUnitsBestFirst(s32);
    extern s32 *gCurrentMap;
    extern u8 gAiUnitList;
    extern s8 gAiUnitScores;
    s32 var_r8;
    u8 *var_r9;
    u8 var_r1;
    s8 *var_r10;

    var_r9 = &gAiUnitList;
    var_r10 = &gAiUnitScores;
    var_r8 = 0;
loop:
    var_r1 = *var_r9;
    if (!var_r1) goto done;
    if (((u32)(M2C_FIELD(var_r1 * 14 + *gCurrentMap, u8 *, 0x59A4) << 0x1A) >> 0x1A) == 0x11) {
        *var_r10 = (s8)(GetUnitKindMoveRange(14) + 1);
    } else if (((u32)(M2C_FIELD(var_r1 * 14 + *gCurrentMap, u8 *, 0x59A4) << 0x1A) >> 0x1A) == 0x0F) {
        *var_r10 = (s8)(GetUnitKindMoveRange(14) + 2);
    } else {
        *var_r10 = (s8)GetUnitKindMoveRange(((u32)(M2C_FIELD(var_r1 * 14 + *gCurrentMap, u8 *, 0x59A4) << 0x1A) >> 0x1A));
    }
    var_r9 += 1;
    var_r10++;
    var_r8 += 1;
    goto loop;
done:
    if (arg0 == 0) {
        SortAiUnitsWorstFirst(var_r8);
    } else {
        SortAiUnitsBestFirst(var_r8);
    }
}

/* Score the current player's AI units by movement type: a kind-17 unit moves as a
 * kind-14 unit plus one, a kind-15 unit as a kind-14 unit plus two, everything else
 * as its own kind; sea and air kinds not loaded on a transport lose ten points more.
 * The scored unit-id list is then sorted best-first. */
void ScoreAiUnitsByMoveType(void) {
u8 GetUnitKindMoveRange(s32);void SortAiUnitsWorstFirst(s32);
extern u8 gAiUnitList;extern s8 gAiUnitScores;extern s32 *gCurrentMap;extern u8 gUnitKindStats[];
s32 count;u8 *entry;u8 *p;u8 *q;u8 unit;u32 kind;
p=&gAiUnitList;q=(u8 *)&gAiUnitScores;count=0;
while(1){
unit=*p;if(!unit)break;
entry=(u8 *)(*gCurrentMap+MAP_UNIT_RECORDS+unit*MAP_UNIT_STRIDE);
kind=(u32)(*entry<<26)>>26;
if(kind==17)*q=GetUnitKindMoveRange(14)+1;
else if(kind==15)*q=GetUnitKindMoveRange(14)+2;
else *q=GetUnitKindMoveRange(kind);
kind=(u32)(*entry<<26)>>26;
if(gUnitKindStats[kind*UNIT_KIND_STATS_SIZE+UNIT_KIND_STATS_FLAGS]&UNIT_KIND_FLAGS_SEA)
if(!(*(u16 *)(entry+MAP_UNIT_FLAGS)&UNIT_FLAG_LOADED))*q=*(volatile u8 *)q+10;
p++;q++;count++;
}
SortAiUnitsWorstFirst(count);
}

/* Score every unit in gAiUnitList by the maximum attack range of its kind, into the
 * parallel score array, then order the list worst-first. */
void ScoreAiUnitsByAttackRange(void) {
    void SortAiUnitsWorstFirst(s32);
    s8 GetUnitKindMaxAttackRange(u32);
    extern s32 *gCurrentMap;
    extern u8 gAiUnitList;
    extern s8 gAiUnitScores;
    s32 count;
    u8 *units;
    s8 *scores;
    u8 unit;

    units = &gAiUnitList;
    scores = &gAiUnitScores;
    count = 0;
loop_1:
    unit = *units;
    if (unit != 0) {
        *scores = GetUnitKindMaxAttackRange((u32) (M2C_FIELD((unit * MAP_UNIT_STRIDE) + *gCurrentMap, u8 *, MAP_UNIT_RECORDS) << 0x1A) >> 0x1A);
        scores += 1;
        ++units;
        ++count;
        goto loop_1;
    }
    SortAiUnitsWorstFirst(count);
}

/* Score every unit in gAiUnitList by the weather-aware move score of its own
 * tile, then order the list best-first when bestFirst is set (fog or snow),
 * otherwise worst-first. */
void ScoreAiUnitsByPosition(s32 bestFirst) {
s8 GetUnitMoveScoreWeather(s32,u8,u8);
extern s32 *gCurrentMap;extern u8 gAiUnitList;extern s8 gAiUnitScores;
s32 count;u8 *units;s8 *scores;u8 unit;s32 record;
units=&gAiUnitList;scores=&gAiUnitScores;count=0;
loop: unit=*units;if(unit){record=unit*MAP_UNIT_STRIDE+(*gCurrentMap+MAP_UNIT_RECORDS);*scores=GetUnitMoveScoreWeather(record,M2C_FIELD(record,u8 *,MAP_UNIT_X),M2C_FIELD(record,u8 *,MAP_UNIT_Y));scores++;units++;count++;goto loop;}
if(bestFirst==0){SortAiUnitsWorstFirst(count);return;}SortAiUnitsBestFirst(count);
}

/* Score the AI unit list by each unit's weather-aware move score at its own
 * tile, add ten to every unit that is not riding a transport, then order the
 * list worst-first. */
void ScoreAiUnitsByWeatherMove(void) {
s8 GetUnitMoveScoreWeather(s32,u8,u8);
extern s32 *gCurrentMap;extern u8 gAiUnitList;extern s8 gAiUnitScores;
s32 count;u8 *units;s8 *scores;u8 unit;s32 record;
units=&gAiUnitList;scores=&gAiUnitScores;count=0;
loop: unit=*units;if(unit){record=unit*MAP_UNIT_STRIDE+(*gCurrentMap+MAP_UNIT_RECORDS);*scores=GetUnitMoveScoreWeather(record,M2C_FIELD(record,u8 *,MAP_UNIT_X),M2C_FIELD(record,u8 *,MAP_UNIT_Y));units++;count++;if(!(M2C_FIELD(record,u16 *,MAP_UNIT_FLAGS)&UNIT_FLAG_LOADED))*scores=*(volatile u8*)scores+10;scores++;goto loop;}
SortAiUnitsWorstFirst(count);
}

void ScoreAiUnitsByProperty(void);

/* Moves the current player's selected unit to the end of the AI's unit list,
 * closing the gap it leaves so the AI acts with the other units first. */
void MoveSelectedAiUnitLast(void);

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

