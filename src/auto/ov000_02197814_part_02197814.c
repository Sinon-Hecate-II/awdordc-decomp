/* Split from ov000_02197814.c; original range 0x02197814–0x02197990. */
#include "common.h"

/* Returns 1 if the grid distance between two units is within range, adjusted by speed and terrain bonuses. */
s32 func_ov000_02197814(void *unitA, void *unitB, s32 bonus) {
    extern void **gCurrentMap;
    s32 Abs(s32);
    s32 GetAiUnitMoveRange(void *);
    s32 GetUnitMoveRange(s32, u32);
    s32 GetUnitMaxAttackRange(s32, u32);
    s32 GetUnitAttackClass(u32);
    s32 dist, n, idx, v, limit;
    if (M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52d0), u8 *, 0xc)) bonus++;
    dist = Abs(M2C_FIELD(unitA, u8 *, 1) - M2C_FIELD(unitB, u8 *, 1));
    dist += Abs(M2C_FIELD(unitA, u8 *, 2) - M2C_FIELD(unitB, u8 *, 2));
    if (GetUnitAttackClass((u32)(M2C_FIELD(unitB, u8 *, 0) << 26) >> 26) == 0) {
        if (unitB) { if (!unitB) n = 0; else n = ((s32)((u8 *)unitB - ((u8 *)*gCurrentMap + 0x59a4))) / 14; idx = (n >> 6) + 1; } else idx = 0;
        v = GetAiUnitMoveRange(unitA);
        limit = bonus + (v + GetUnitMoveRange(idx, (u32)(M2C_FIELD(unitB, u8 *, 0) << 26) >> 26) + 1);
    } else {
        if (unitB) { if (!unitB) n = 0; else n = ((s32)((u8 *)unitB - ((u8 *)*gCurrentMap + 0x59a4))) / 14; idx = (n >> 6) + 1; } else idx = 0;
        v = GetAiUnitMoveRange(unitA);
        limit = bonus + (v + GetUnitMaxAttackRange(idx, (u32)(M2C_FIELD(unitB, u8 *, 0) << 26) >> 26));
    }
    if (dist > limit) return 0;
    return 1;
}

/* Intentionally empty step run by BuildAiInfluenceMaps and
 * BuildPlayerInfluenceMaps right after func_ov000_02197990; does nothing in this build. */
void BuildInfluenceMapsNoOp(void) {

}

void func_ov000_02197990(void);

