/* 11 functions from 0x0208C830 to 0x0208D408 (main), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"

/* Starts a 3D sprite object's palette fade to its `to` palette over `duration`
 * frames; a zero duration applies the target palette at once instead. */
void StartPaletteFade(void *arg0, s8 duration) {
    extern void *gCur3DSpriteEngine;
    DS3DSpritePaletteFade *fade = (DS3DSpritePaletteFade *)arg0;
    s32 i;
    u16 *dest;
    if (duration == 0) {
        dest = (u16 *)(M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_PALETTES) + ((fade->palette << 5) & ~1));
        for (i = 0; i < 15; i++) {
            dest[i + 1] = fade->to[i];
        }
        M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_PALETTE;
        return;
    }
    fade->timer = 0;
    fade->duration = duration;
    fade->flags = DS3D_FADE_ACTIVE;
}

/* Init of the palette-fade sprite class: clear the object's palette slot, timer,
 * duration and flags. */
M2C_UNK InitPaletteFadeSprite(void *arg0) {
    DS3DSpritePaletteFade *fade = (DS3DSpritePaletteFade *)arg0;

    fade->palette = 0;
    fade->timer = 0;
    fade->duration = 0;
    fade->flags = 0;
}

/* Advance a 3D sprite object's palette fade: ease the blend value over
 * `duration` frames and write the 15 blended colours into the palette slot of
 * the current engine's OBJ palette shadow, then flip direction, stop or delete
 * the object according to its flags. */
void UpdatePaletteFade(void *arg0) {
    extern void *gCur3DSpriteEngine;
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    s32 BlendRgb555_32(s32, s32, u8, u8);
    void DeleteSpriteObject(void *);
    DS3DSpritePaletteFade *fade = (DS3DSpritePaletteFade *)arg0;
    u16 *dest;
    s32 i;
    u8 a;
    if (!(fade->flags & DS3D_FADE_ACTIVE)) return;
    dest = (u16 *)(M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_PALETTES) + ((fade->palette << 5) & ~1));
    fade->timer++;
    if (fade->flags & DS3D_FADE_FORWARD)
        a = EaseInterpolate(0, 32, 0, fade->timer, fade->duration);
    else
        a = EaseInterpolate(0, 0, 32, fade->timer, fade->duration);
    for (i = 0; i < 15; i++) {
        dest[i + 1] = BlendRgb555_32(fade->from[i], fade->to[i], (u8)(32 - a), a);
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_PALETTE;
    if (fade->timer < fade->duration) return;
    fade->timer = 0;
    if (fade->flags & DS3D_FADE_PINGPONG) fade->flags ^= DS3D_FADE_FORWARD;
    else fade->flags = 0;
    if (fade->flags & DS3D_FADE_DELETE) DeleteSpriteObject(arg0);
}

/* Destructor of the palette-fade sprite class: the sprite owns no resources, so
 * there is nothing to delete. */
void DeletePaletteFadeSprite(void) {

}

/* Vtable init handler of the palette-fade sprite: initialise the object's fade fields. */
void InitPaletteFadeSpriteHandler(void *self) {
    InitPaletteFadeSprite(self);
}

/* Class-script delete handler of the palette-fade sprite: the sprite owns no
 * resources, so the delete action is a no-op. */
void DeletePaletteFadeSpriteHandler(void *sprite) {
    DeletePaletteFadeSprite();
}

/* Update handler of the palette-fade sprite class: advance the object's fade by
 * one frame. */
void UpdatePaletteFadeSpriteHandler(void *sprite) {
    UpdatePaletteFade(sprite);
}

/* Create a palette-fade sprite owned by `owner`; the class's init clears its fade
 * fields, so the caller sets the fade up afterwards with StartPaletteFade. */
void CreatePaletteFadeSprite(M2C_UNK owner) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gPaletteFadeSpriteClass;
    CreateSpriteFromClass(&gPaletteFadeSpriteClass, owner);
}

/* Sets up one of the two built-in patterns a 3D sprite panel is drawn with:
 * loads block `block` (1 or 2) into the current engine's texture VRAM at
 * vramOffset, then gives palette `palette` (slot 16 + palette of the OBJ palette
 * shadow) `color` and a darker blend of it as its first two colours and marks
 * the palette shadow dirty. */
void Load3DSpritePattern(s32 vramOffset, s32 palette, s16 color, s32 block) {
    M2C_UNK LoadGraphicsBlock(M2C_UNK *, s32);
    s16 BlendRgb555_16(s16, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK g3DSpritePattern1;
    extern M2C_UNK g3DSpritePattern2;
    extern void *gCur3DSpriteEngine;
    s16 darker;
    void *entry;

    switch (block) {                                /* irregular */
    case 1:
        LoadGraphicsBlock(&g3DSpritePattern1, M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_TEXTURE) + vramOffset);
        break;
    case 2:
        LoadGraphicsBlock(&g3DSpritePattern2, M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_TEXTURE) + vramOffset);
        break;
    }
    darker = BlendRgb555_16(color, 0, 8, 8);
    entry = M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_PALETTES) + (((palette + 0x10) << 5) & ~1);
    M2C_FIELD(entry, s16 *, 2) = color;
    M2C_FIELD(entry, s16 *, 4) = darker;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) | DS3D_DIRTY_PALETTE);
}

#pragma opt_strength_reduction off
/* Draws a horizontal strip of `length` pixels at (x,y), filling it with tiles of
 * decreasing width (128 down to 1). The first 128/64-pixel chunk is drawn as a
 * rotated quad using the sin/cos table, giving the slanted look of UI frames. */
void DrawHorizontalBar(s16 x, s16 y, s16 length, s32 tile, s32 priority) {
    extern s16 gSinCosTable[];
    extern u8 data_020f35ba[];
    extern u8 gSpriteDesc32x8[];
    extern u8 gSpriteDesc16x8[];
    extern u8 gSpriteDesc8x8[];
    extern void *gCur3DSpriteEngine;
    s32 Divide(s32, s32);
    void SetSpriteQuad(s32, s16, s16, s16, s16);
    void AddSprite(u16, u16, u16, void *, s32);

    s16 y0 = y;
    s16 px = x;
    s16 len = length;
    s32 t = tile;
    s32 pri = priority;

    if (y0 < 0) return;
    if (y0 > 0xc0) return;
    if (px < 0) {
        len = (s16)(len + px);
        px = 0;
    }
    if (px > 0x100) {
        len = (s16)(len + (px - 0x100));
        px = 0x100;
    }
    {
        s32 sum = px + len;
        if (sum > 0x100) len = (s16)(0x100 - px);
        sum = px + len;
        if (sum < 0) len = (s16)(0 - px);
    }
    if (len >= 0x40) {
        {
            s16 t0 = gSinCosTable[0];
            s16 t1 = gSinCosTable[1];
            SetSpriteQuad(0x1c,
                (s16)Divide((s32)t1 << 4, 0x200),
                (s16)Divide((-(s32)t0) << 4, 0x100),
                (s16)Divide((s32)t0 << 4, 0x200),
                (s16)Divide((s32)t1 << 4, 0x100));
        }
        while (len >= 0x80) {
            AddSprite((u16)((px & 0x1FF) | 0x3800),
                          (u16)(((y0 - 4) & 0xFF) | 0x300),
                          (u16)t,
                          (void *)data_020f35ba,
                          pri);
            px=(s16)(px+0x80); len=(s16)(len-0x80);
        }
        while (len >= 0x40) {
            AddSprite((u16)((px & 0x1FF) | 0x3800),
                          (u16)(((y0 - 4) & 0xFF) | 0x300),
                          (u16)t,
                          (void *)gSpriteDesc32x8,
                          pri);
            px=(s16)(px+0x40); len=(s16)(len-0x40);
        }
    }
    while (len >= 0x20) {
        AddSprite((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)t,
                      (void *)gSpriteDesc32x8,
                      pri);
        px=(s16)(px+0x20); len=(s16)(len-0x20);
    }
    while (len >= 0x10) {
        AddSprite((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)t,
                      (void *)gSpriteDesc16x8,
                      pri);
        px=(s16)(px+0x10); len=(s16)(len-0x10);
    }
    while (len >= 0x8) {
        AddSprite((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)t,
                      (void *)gSpriteDesc8x8,
                      pri);
        px=(s16)(px+0x8); len=(s16)(len-0x8);
    }
    while (len >= 0x4) {
        u32 mode = ((u32)(**(u16 **)gCur3DSpriteEngine << 17)) >> 30;
        AddSprite((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)(t + (0x3FF & (4 >> (s32)mode))),
                      (void *)gSpriteDesc8x8,
                      pri);
        px=(s16)(px+0x4); len=(s16)(len-0x4);
    }
    while (len >= 0x2) {
        u32 mode = ((u32)(**(u16 **)gCur3DSpriteEngine << 17)) >> 30;
        AddSprite((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)(t + (0x3FF & (6 >> (s32)mode))),
                      (void *)gSpriteDesc8x8,
                      pri);
        px=(s16)(px+0x2); len=(s16)(len-0x2);
    }
    while (len >= 0x1) {
        u32 mode = ((u32)(**(u16 **)gCur3DSpriteEngine << 17)) >> 30;
        AddSprite((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)(t + (0x3FF & (8 >> (s32)mode))),
                      (void *)gSpriteDesc8x8,
                      pri);
        px=(s16)(px+0x1); len=(s16)(len-0x1);
    }
}
/* Draws a vertical strip of `length` pixels at (x,y), filling it with tiles of
 * decreasing height (128 down to 1). The first 128/64-pixel chunk is drawn as a
 * rotated quad using the sin/cos table, for the slanted look of UI frames. */
void DrawVerticalBar(s16 x, s16 y, s16 length, s32 tile, s32 priority) {
    extern s16 gSinCosTable[];
    extern u8 data_020f359e[];
    extern u8 gSpriteDesc8x32[];
    extern u8 gSpriteDesc8x16[];
    extern u8 gSpriteDesc8x8[];
    extern void *gCur3DSpriteEngine;
    s32 Divide(s32, s32);
    void SetSpriteQuad(s32, s16, s16, s16, s16);
    void AddSprite(u16, u16, u16, void *, s32);
#define AACC ((void (*)(u16, u16, s32, void *, s32))AddSprite)

    s16 y0 = y;
    s16 px = x;
    s16 len = length;
    s32 t = tile;
    s32 pri = priority;

    if (px < 0) return;
    if (px > 0x100) return;
    if (y0 < 0) {
        len = (s16)(len + y0);
        y0 = 0;
    }
    if (y0 > 0xc0) {
        len = (s16)(len + (y0 - 0xc0));
        y0 = 0xc0;
    }
    {
        s32 sum = y0 + len;
        if (sum > 0xc0) len = (s16)(0xc0 - y0);
        sum = y0 + len;
        if (sum < 0) len = (s16)(0 - y0);
    }
    if (len >= 0x40) {
        {
            s16 t0 = gSinCosTable[0];
            s16 t1 = gSinCosTable[1];
            SetSpriteQuad(0x1b,
                (s16)Divide((s32)t1 << 4, 0x100),
                (s16)Divide((-(s32)t0) << 4, 0x200),
                (s16)Divide((s32)t0 << 4, 0x100),
                (s16)Divide((s32)t1 << 4, 0x200));
        }
        while (len >= 0x80) {
            AACC((u16)((((px - 4) & 0x1FF)) | 0x3600),
                          (u16)((y0 & 0xFF) | 0x300),
                          t,
                          (void *)data_020f359e,
                          pri);
            y0=(s16)(y0+0x80); len=(s16)(len-0x80);
        }
        while (len >= 0x40) {
            AACC((u16)((((px - 4) & 0x1FF)) | 0x3600),
                          (u16)((y0 & 0xFF) | 0x300),
                          t,
                          (void *)gSpriteDesc8x32,
                          pri);
            y0=(s16)(y0+0x40); len=(s16)(len-0x40);
        }
    }
    while (len >= 0x20) {
        AACC((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      t,
                      (void *)gSpriteDesc8x32,
                      pri);
        y0=(s16)(y0+0x20); len=(s16)(len-0x20);
    }
    while (len >= 0x10) {
        AACC((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      t,
                      (void *)gSpriteDesc8x16,
                      pri);
        y0=(s16)(y0+0x10); len=(s16)(len-0x10);
    }
    while (len >= 0x8) {
        AACC((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      t,
                      (void *)gSpriteDesc8x8,
                      pri);
        y0=(s16)(y0+0x8); len=(s16)(len-0x8);
    }
    while (len >= 0x4) {
        u32 mode = ((u32)(**(u16 **)gCur3DSpriteEngine << 17)) >> 30;
        AACC((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)(t + (0x3FF & (4 >> (s32)mode))),
                      (void *)gSpriteDesc8x8,
                      pri);
        y0=(s16)(y0+0x4); len=(s16)(len-0x4);
    }
    while (len >= 0x2) {
        u32 mode = ((u32)(**(u16 **)gCur3DSpriteEngine << 17)) >> 30;
        AACC((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)(t + (0x3FF & (6 >> (s32)mode))),
                      (void *)gSpriteDesc8x8,
                      pri);
        y0=(s16)(y0+0x2); len=(s16)(len-0x2);
    }
    while (len >= 0x1) {
        u32 mode = ((u32)(**(u16 **)gCur3DSpriteEngine << 17)) >> 30;
        AACC((u16)(px & 0x1FF),
                      (u16)(y0 & 0xFF),
                      (u16)(t + (0x3FF & (8 >> (s32)mode))),
                      (void *)gSpriteDesc8x8,
                      pri);
        y0=(s16)(y0+0x1); len=(s16)(len-0x1);
    }
#undef AACC
}

