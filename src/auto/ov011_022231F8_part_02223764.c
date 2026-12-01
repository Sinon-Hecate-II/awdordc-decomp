/* Split from ov011_022231F8.c; original range 0x02223764–0x02223B70. */
#include "common.h"
#include "ds3dsprite.h"
extern u16 gIntroRevealedTiles[];
extern u16 gIntroStateDurations[];
extern u8 data_02101f5c[],gSpriteDesc64x8[];
extern DS3DSpriteTransform data_ov011_02227f28;
extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;

/* Reveals the intro tile strip one tile at a time, fading the current tile in and
 * sliding it vertically toward y=48, then submits both halves of every revealed
 * tile to the sprite engine. `tileCount` bit 0x80 means "highlight all revealed
 * tiles" with the total in the low bits; `position` bit 0x8000 means a fixed y. */
s32 G3_UpdateIntroTiles(u8 *entry,u8 tileCount,s32 duration,u16 position,u8 *tileOffsets);

void func_ov011_02223764(u8 *entry, s32 duration, s32 tileCount, u8 *tileOffsets)
{
    extern u16 gIntroAnimState[];
    s32 EaseInterpolate(s32, s32, s32, u16, s32);
    u16 *volatile flags0;
    u16 *volatile flags1;
    u16 *volatile flags2;
    u16 *volatile flags3;
    u16 *volatile flags4;
    u16 *volatile flags5;
    u16 *volatile flags6;
    u16 *volatile flags7;
    u16 *volatile flags8;
    u16 *volatile flags9;
    u16 *volatile flags10;
    u16 *volatile flags11;
    u16 *volatile flags12;
    u16 *volatile flags13;
    u16 *volatile flags14;
    u16 *volatile flags15;
    u16 *volatile flags16;
    s32 alpha;
    if (duration == 0) {
        void *savedEngine = gCur3DSpriteEngine;
        s32 screen = 0;
        do {
            gCur3DSpriteEngine = screen == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
            flags0 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags0 = *flags0 & ~0xC0;
            (*(DS3DSpriteBank **)gCur3DSpriteEngine)->rowsAbove = 0;
            (*(DS3DSpriteBank **)gCur3DSpriteEngine)->rowsBelow = 0;
            (*(DS3DSpriteBank **)gCur3DSpriteEngine)->filler_53 = 0;
        } while (++screen < 2);
        *(void *volatile *)&gCur3DSpriteEngine = savedEngine;
        ((volatile u16 *)gIntroAnimState)[2] = 0;
        return;
    }
    if (duration > 0)
        alpha = EaseInterpolate(0, 16, 0, ((volatile u16 *)gIntroAnimState)[2], duration);
    else {
        u16 time = ((volatile u16 *)gIntroAnimState)[2];
        alpha = EaseInterpolate(0, 0, 16, time, -duration);
    }
    if ((u8)alpha < 16) {
        void *savedEngine = gCur3DSpriteEngine;
        s32 screen = 0;
        do {
            gCur3DSpriteEngine = screen == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
            flags1 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags1 = (*flags1 & ~1) | 1;
            flags2 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags2 = *flags2 | 2;
            flags3 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags3 = *flags3 | 4;
            flags4 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags4 = *flags4 | 8;
            flags5 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags5 = *flags5 & ~0x10;
            flags6 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags6 = *flags6 & ~0x100;
            flags7 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags7 = *flags7 & ~0x200;
            flags8 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags8 = *flags8 & ~0x400;
            flags9 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags9 = *flags9 & ~0x800;
            flags10 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags10 = *flags10 & ~0x1000;
            flags11 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->oamAttr;
            *flags11 = (*flags11 & ~0xC0) | 0xC0;
            (*(DS3DSpriteBank **)gCur3DSpriteEngine)->rowsAbove = 0;
            (*(DS3DSpriteBank **)gCur3DSpriteEngine)->rowsBelow = 0;
            (*(DS3DSpriteBank **)gCur3DSpriteEngine)->filler_53 = alpha;
        } while (++screen < 2);
        gCur3DSpriteEngine = savedEngine;
    } else {
        void *savedEngine = gCur3DSpriteEngine;
        s32 screen = 0;
        do {
            gCur3DSpriteEngine = screen == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
            flags12 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->flags;
            *flags12 = *flags12 & ~0x10;
            flags13 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->flags;
            *flags13 = *flags13 & ~0x20;
            flags14 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->flags;
            *flags14 = *flags14 & ~0x40;
            flags15 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->flags;
            *flags15 = *flags15 & ~0x80;
            flags16 = &(*(DS3DSpriteBank **)gCur3DSpriteEngine)->flags;
            *flags16 = *flags16 | 0x100;
        } while (++screen < 2);
        gCur3DSpriteEngine = savedEngine;
    }
    tileCount |= 0x80;
    gIntroAnimState[2]++;
    G3_UpdateIntroTiles(entry, tileCount, 0x7FFF, (u16)0x80, tileOffsets);
}

/* Build the layer transform for bank matrix `matrix` (DS3D_MATRIX_A or
 * DS3D_MATRIX_B) on both 3D sprite engines from the shared default transform; a
 * nonzero `scale` (8.8 fixed point) replaces both axis scales. */
void G3_SetSpriteTransformScale(s32 unused,s32 scale,u32 matrix);
