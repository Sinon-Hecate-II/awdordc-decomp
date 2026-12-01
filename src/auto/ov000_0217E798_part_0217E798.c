/* Split from ov000_0217E798.c; original range 0x0217E798–0x0217E8C4. */
#include "common.h"
static inline s32 mapWidth(void) { extern void **gCurrentMap; return M2C_FIELD(*gCurrentMap,u16*,0x5144); }
static inline s32 mapHeight(void) { extern void **gCurrentMap; return M2C_FIELD(*gCurrentMap,u16*,0x5146); }
static inline s32 tileMin(s32 a,s32 b) { if(b<a)a=b;return a; }
static inline s32 tileMax(s32 a,s32 b) { if(a<b)a=b;return a; }
static inline s32 tileDistance(s32 x,s32 y,s32 xx,s32 yy) { s32 sum=0; if(x-xx>0)sum+=x-xx;else sum+=xx-x; if(y-yy>0)sum+=y-yy;else sum+=yy-y; return sum; }

/* Ticks a unit state: handles 0x40 pending-swap, early-outs on 0x80/0x100 flags, dispatches cases 2/9. */
void func_ov000_0217e798(M2C_UNK arg0, M2C_UNK arg1, u8 *arg2, u8 *arg3, u8 *arg4) {
    void func_ov000_0217e8c4(M2C_UNK, M2C_UNK, u8 *, u8 *, u8 *);
    M2C_UNK func_ov000_0217f754(M2C_UNK, M2C_UNK, u8 *, u8 *);
    M2C_UNK func_ov000_02180268(M2C_UNK, M2C_UNK);
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    u16 temp_r1_2;
    u8 temp_r0;
    u8 temp_r1;
    u8 temp_r2;
    void *temp_r3;

    if (M2C_FIELD(gAiCommandState, u16 *, 8) & 0x40) {
        temp_r3 = M2C_FIELD(*gCurrentMap, void **, 0x52D0);
        temp_r2 = M2C_FIELD(temp_r3, u8 *, 0xC);
        M2C_FIELD(temp_r3, u8 *, 0xC) = (u8) M2C_FIELD(temp_r3, u8 *, 0xD);
        M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52D0), u8 *, 0xD) = temp_r2;
        if (*arg2 == 8) {
            temp_r1 = *arg3;
            *arg3 = *arg4;
            *arg4 = temp_r1;
        }
        M2C_FIELD(gAiCommandState, u16 *, 8) = (u16) (M2C_FIELD(gAiCommandState, u16 *, 8) & ~0x40);
    }
    temp_r1_2 = M2C_FIELD(gAiCommandState, u16 *, 8);
    if (temp_r1_2 & 0x80) {
        return;
    }
    if (temp_r1_2 & 0x100) {
        *arg2 = 0xE;
        return;
    }
    temp_r0 = *arg2;
    switch (temp_r0) {                              /* irregular */
    case 2:
        if (!(temp_r1_2 & 1)) {
            func_ov000_0217f754(arg0, arg1, arg2, arg3);
        }
        break;
    case 9:
        func_ov000_02180268(arg0, arg1);
        break;
    }
    func_ov000_0217e8c4(arg0, arg1, arg2, arg3, arg4);
}

#pragma opt_strength_reduction off
void func_ov000_0217e8c4(s32 x, s32 y, u8 *state, u8 *dir1, u8 *dir2);
#pragma opt_strength_reduction reset
s32 func_ov000_0217f318(s16 x,s16 y);

#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
s32 func_ov000_0217f494(s16 x,s16 y);
