/* Split from ov003_021F9B30.c; original range 0x021F9B30–0x021F9E50. */
#include "common.h"

/* Refresh the map-selection view: clear temporary selection data and the sprite layer, update list position according to the map category, and refresh the preview.
 * Unlinked C draft: canonical global addresses confirmed by original relocations;
 * exact instruction generation is still under review. */
void func_ov003_021f9b30(void *arg0) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK MI_CpuFill8(s32, M2C_UNK, M2C_UNK);
    M2C_UNK ScrollListTo(void *, u8, M2C_UNK);
    M2C_UNK func_020ab3b0(void *, u8, M2C_UNK);
    u32 GetMapCategory();
    M2C_UNK Ov003_RefreshMapPreview(void *, M2C_UNK);
    extern u16 **gCur3DSpriteEngine;
    s32 temp_r1;
    s32 temp_r1_2;
    s32 var_r1;
    s32 var_r2;
    s32 var_r2_2;
    s32 var_r2_3;
    s32 ptr_2;
    s32 ptr_3;
    u32 temp_r0_2;
    u32 temp_r0_3;
    void *temp_r0;

    MI_CpuFill8(M2C_FIELD(arg0, s32 *, 0x44) + 0x186C, 0, 0xD);
    Clear3DSpriteLayer(0);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 1);
    temp_r0 = M2C_FIELD(arg0, void **, 0x4C);
    M2C_FIELD(temp_r0, s32 *, 0x18) = (s32) (M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x44) + ((u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s32 *, 4) << 9)), u8 *, 0x22D) - 1);
    if (M2C_FIELD(temp_r0, u8 *, 0x24) != 0) {
        var_r1 = M2C_FIELD(temp_r0, s32 *, 0x14);
        if (var_r1 > M2C_FIELD(temp_r0, s32 *, 0x18)) {
            do {
                var_r1 = M2C_FIELD(temp_r0, s32 *, 0x14) - ((M2C_FIELD(temp_r0, s32 *, 0x18) - M2C_FIELD(temp_r0, s32 *, 0x1C)) + 1);
                M2C_FIELD(temp_r0, s32 *, 0x14) = var_r1;
            } while (var_r1 > (s32) M2C_FIELD(temp_r0, s32 *, 0x18));
        }
        if (var_r1 < (s32) M2C_FIELD(temp_r0, s32 *, 0x1C)) {
            do {
                temp_r1 = M2C_FIELD(temp_r0, s32 *, 0x14) + ((M2C_FIELD(temp_r0, s32 *, 0x18) - M2C_FIELD(temp_r0, s32 *, 0x1C)) + 1);
                M2C_FIELD(temp_r0, s32 *, 0x14) = temp_r1;
            } while (temp_r1 < (s32) M2C_FIELD(temp_r0, s32 *, 0x1C));
        }
    } else {
        var_r2 = M2C_FIELD(temp_r0, s32 *, 0x18);
        temp_r1_2 = M2C_FIELD(temp_r0, s32 *, 0x14);
        if (temp_r1_2 <= var_r2) {
            var_r2 = M2C_FIELD(temp_r0, s32 *, 0x1C);
            if (temp_r1_2 >= var_r2) {
                var_r2 = temp_r1_2;
            }
        }
        M2C_FIELD(temp_r0, s32 *, 0x14) = var_r2;
    }
    temp_r0_2 = GetMapCategory();
    switch (temp_r0_2) {
    case 28: var_r2_2 = 7; break;
    case 6: var_r2_2 = 1; break;
    case 22: case 23: var_r2_2 = 3; break;
    case 12: var_r2_2 = 5; break;
    case 5: case 7: var_r2_2 = 0; break;
    case 24: var_r2_2 = 2; break;
    case 8: var_r2_2 = 6; break;
    case 14: var_r2_2 = 9; break;
    case 15: var_r2_2 = 0xA; break;
    case 16: var_r2_2 = 0xB; break;
    case 17: var_r2_2 = 0xC; break;
    default:
    case 0: case 1: case 2: case 3: case 4: case 9: case 10: case 11: case 13: case 18: case 19: case 20: case 21: case 25: case 26: case 27:
        var_r2_2 = 4; break;
    }
    ptr_2 = (var_r2_2 * 0xC) + M2C_FIELD(arg0, s32 *, 0x48) + (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s32 *, 4);
    func_020ab3b0(M2C_FIELD(arg0, void **, 0x4C), M2C_FIELD(ptr_2, u8 *, 0xA9), 1);
    temp_r0_3 = GetMapCategory();
    switch (temp_r0_3) {
    case 28: var_r2_3 = 7; break;
    case 6: var_r2_3 = 1; break;
    case 22: case 23: var_r2_3 = 3; break;
    case 12: var_r2_3 = 5; break;
    case 5: case 7: var_r2_3 = 0; break;
    case 24: var_r2_3 = 2; break;
    case 8: var_r2_3 = 6; break;
    case 14: var_r2_3 = 9; break;
    case 15: var_r2_3 = 0xA; break;
    case 16: var_r2_3 = 0xB; break;
    case 17: var_r2_3 = 0xC; break;
    default:
    case 0: case 1: case 2: case 3: case 4: case 9: case 10: case 11: case 13: case 18: case 19: case 20: case 21: case 25: case 26: case 27:
        var_r2_3 = 4; break;
    }
    ptr_3 = (var_r2_3 * 0xC) + M2C_FIELD(arg0, s32 *, 0x48) + (u8) M2C_FIELD(M2C_FIELD(arg0, void **, 0x5C), s32 *, 4);
    ScrollListTo(M2C_FIELD(arg0, void **, 0x4C), M2C_FIELD(ptr_3, u8 *, 0xD), 1);
    Ov003_RefreshMapPreview(arg0, 0);
}

/* Redraw the 3x3 icon grid at (baseX, baseY): for each of the eight slots look up
 * its count and draw the matching 16x32 tile plus the count in front of it. */
void Ov003_DrawIconGrid(void *arg0,s16 arg1,s16 arg2);
