/* 3 functions from 0x02197814 to 0x02197A8C (ov000), found by ds-decomp. */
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

void func_ov000_02197990(void) {
    M2C_UNK SelectMapLayer(void *);
    M2C_UNK DrawOrderTargetArea(void *, M2C_UNK, M2C_UNK);
    s32 IsSameTeam(u16, u32);
    s32 IsCurrentPlayerAiControlled(u32);
    extern void **data_027e0058;
    u32 temp_r1;
    u8 temp_r0;
    void *var_r6;

    if (IsCurrentPlayerAiControlled((u32) (*M2C_FIELD(*data_027e0058, u8 **, 0x52D0) << 0x1A) >> 0x1A) == 0) {
        return;
    }
    SelectMapLayer(*data_027e0058 + 0x2D48);
    var_r6 = *data_027e0058 + 0x58A4;
    if (((u32) (M2C_FIELD(var_r6, u16 *, 2) << 0x16) >> 0x1C) != 0) {
        do {
            if ((M2C_FIELD(var_r6, s8 *, 6) == 1) && ((temp_r0 = M2C_FIELD(var_r6, u8 *, 5), (((u32) (temp_r0 << 0x1C) >> 0x1F) != 0)) || (temp_r1 = (u32) (temp_r0 << 0x1D) >> 0x1D, (temp_r1 == 0)) || (IsSameTeam(M2C_FIELD(*data_027e0058, u16 *, 0x52A4), temp_r1) == 0))) {
                DrawOrderTargetArea(var_r6, -1, 0);
            }
            var_r6 += 8;
        } while (((u32) (M2C_FIELD(var_r6, u16 *, 2) << 0x16) >> 0x1C) != 0);
    }
    SelectMapLayer(*data_027e0058 + 0x1E30);
}

