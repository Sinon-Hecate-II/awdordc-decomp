/* Split from ov000_02178E84.c; original range 0x02179CE4–0x02179E48. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
#include "ov000_unit_entry.h"
extern void **gCurrentMap;
extern s8 gTerrainIsProperty[],data_ov000_021b5480[];
extern u8 gUnitKindFlags[];
extern u32 gUnitKindStats[];
extern void *gAiCommandState;
static inline s32 ov000_visibility_radius(void){
s32 GetPlayerArmyVariant(u16);s32 ComputeUnitMoveRange(s32,u8,u16,s32,s32);
s32 bonus=GetPlayerArmyVariant(M2C_FIELD(*gCurrentMap,u16 *,0x52a4));
return ComputeUnitMoveRange(24,M2C_FIELD(gAiCommandState,u8 *,12),M2C_FIELD(*gCurrentMap,u16 *,0x52a4),bonus,0);
}
static inline s32 ov000_scan_distance(s32 x,s32 y,s32 cx,s32 cy){
s32 d=0,dx=cx-x,dy=cy-y;
if(dx>0)d+=dx;else d+=x-cx;
if(dy>0)d+=dy;else d+=y-cy;
return d;
}


#pragma opt_strength_reduction off
s32 func_ov000_02178e84(s32 arg0,s32 arg1);
#pragma opt_propagation off
s32 func_ov000_02179b08(void *arg0);
#pragma optimization_level 3
s32 GetAiUnitRange(u8 *arg0,void *arg1,u32 arg2);
#pragma optimization_level reset
/* Returns the search range the AI uses for `unit`: three quarters of the unit's
 * movement-based range (GetAiUnitRange), evaluated with the unit standing in as
 * the map's cursor unit; the previous cursor unit is put back afterwards.  A unit
 * with no kind has no range and gets AI_UNIT_RANGE_MAX. */
s32 GetAiUnitSearchRange(u8 *unit) {
    s32 GetAiUnitRange(u8 *, void *, u32);
    extern void **gCurrentMap;
    s32 range;
    u32 kind;
    u8 *savedUnit;
    u8 *base; /* the map biased by 0x5000: MAP_CURSOR_UNIT sits at +0x2D0 in it */

    base = (u8 *)*gCurrentMap + 0x5000;
    savedUnit = M2C_FIELD(base, u8 **, 0x2D0);
    kind = (u32)(*unit << 26) >> 26;
    if (kind == 0) return AI_UNIT_RANGE_MAX;
    M2C_FIELD(base, u8 **, 0x2D0) = unit;
    range = (GetAiUnitRange(unit, base, kind) * 3) >> 2;
    M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT) = savedUnit;
    return range;
}

/* Flood the selected unit's movement range, then add its attack-distance rings. */
void BuildAiUnitThreatRange(M2C_UNK moveBudget) {
    M2C_UNK FloodFillUnitRange(u8, u8, u32, M2C_UNK, s32);
    M2C_UNK MarkAdjacentCells(s8);
    s32 GetUnitAttackRangeMax(void *);
    s32 GetUnitMoveRange(u16, s32);
    s32 GetUnitAttackClass(void);
    extern void **gCurrentMap;
    extern u8 gUnitMinAttackRange[];
    s32 ring, attackRange;
    void *unit, *map;

    unit = M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT);
    FloodFillUnitRange(M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y),
        (u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26, moveBudget, 0);
    map = *gCurrentMap;
    if (((u32)(M2C_FIELD(M2C_FIELD(map, void **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_KIND) << 26) >> 26) == UNIT_KIND_CARRIER)
        attackRange = GetUnitMoveRange(M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER), 17) + 1;
    else if (GetUnitAttackClass() == UNIT_ATTACK_INDIRECT)
        attackRange = GetUnitAttackRangeMax(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT));
    else
        attackRange = gUnitMinAttackRange[((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), u8 *, MAP_UNIT_KIND) << 26) >> 26) * UNIT_KIND_STATS_SIZE];
    ring = 0;
    if (attackRange <= 0) return;
    do {
        MarkAdjacentCells((s8)(ring + AI_THREAT_RING_FIRST));
        ring++;
    } while (ring < attackRange);
}

