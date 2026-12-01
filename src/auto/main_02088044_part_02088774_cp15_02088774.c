#include "common.h"
#pragma thumb off

/* Copy one 32-byte palette block from the current 3D sprite engine. */
void CopySpritePaletteBlock(s32 index) {
    void CopyU16(void *, s32, s32);
    extern u8 data_021577c0[];
    extern void *gCur3DSpriteEngine;
    s32 base = M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x30);
    s32 offset = (index << 5) & ~1;

    CopyU16(data_021577c0, base + offset, 32);
}
