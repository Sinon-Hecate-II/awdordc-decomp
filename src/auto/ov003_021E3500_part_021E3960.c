/* Split from ov003_021E3500.c; original range 0x021E3960–0x021E3AEC. */
#include "common.h"
#include "ov003_scene.h"

typedef struct { u32 low:8; u32 middle:6; u32 high:6; u32 rest:12; } PreviewItemFields;
typedef struct { u32 enabled:1; u32 rest:31; } PreviewItemStatus;

typedef struct PreviewBits { u8 low:2; u8 bank:2; u8 high:4; } PreviewBits;

typedef struct MenuBits3ff8 { u8 bank:2; u8 other:6; } MenuBits3ff8;
typedef struct EngineBits3ff8 { u16 low:13; u16 shift:2; u16 high:1; } EngineBits3ff8;

void func_ov003_021e3500(void *arg0);

/* Leave the link map-select screen without starting a battle: keep map
 * confirming enabled, hide the view's sprite if it is on screen, reset the
 * scene phase and the view state, then show the view's sprites again. */
void Ov003SceneView_CancelMapSelect(Ov003SceneView *view);

/* Tail-call thunk: resume the animation of the sprite already in r0
 * (Sprite_ResumeAnimation). */
void Sprite_ResumeAnimationEntry(void *sprite);

#pragma push
#pragma opt_common_subs off
void func_ov003_021e3714(void *arg0);
#pragma pop
/* Draws the map-preview panel's unit-category grid: eight cells in a
 * three-column layout, each showing a category icon and, when that category has
 * units on the map, how many.  `originX`/`originY` slide the panel into place. */
void Ov003_DrawPreviewUnitCategoryGrid(void *panel, s16 originX, s16 originY) {
    s32 Divide(s32, s32);
    s32 Modulo(s32, s32);
    void SetTextSpriteValue(void *, s32);
    void DrawTextSprite(void *);
    s32 GetUnitCategoryCount(void *, s32, s32);
    s32 GetPropertyGridCountIndex(u8);
    void AddSprite(u16, u8, u16, void *, s32);
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineSub;
    extern u8 gSpriteDesc16x32[];
    s32 xMask, tileMask, allBands, baseY, baseX;
    s16 cellX, cellY, count;
    void *ptr;
    s32 cell, palette, tile;
    u16 **savedEngine;

    baseX = originX;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x3A) = (s16)(0 - originX);
    cell = 0;
    tile = 0x210;
    baseY = originY;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    allBands = -1;
    xMask = 0x1FF;
    tileMask = 0x3FF;
    do {
        cellX = (s16)(Modulo(cell, 3) * 0x16 + baseX);
        cellY = (s16)(Divide(cell, 3) * 0x1C + baseY);
        ptr = M2C_FIELD(panel, void **, OV003_PREVIEW_UNIT_GRID);
        count = (s16)GetUnitCategoryCount((void *)((char *)ptr + 0x1C), GetPropertyGridCountIndex((u8)cell), allBands);
        if (count != 0) {
            savedEngine = gCur3DSpriteEngine;
            gCur3DSpriteEngine = g3DSpriteEngineSub;
            SetTextSpriteValue(M2C_FIELD(panel, void **, OV003_PREVIEW_UNIT_TEXT), count);
            ptr = M2C_FIELD(panel, void **, OV003_PREVIEW_UNIT_TEXT);
            M2C_FIELD(ptr, s16 *, 6) = (s16)(cellX + 0x14);
            M2C_FIELD(ptr, s16 *, 8) = (s16)(cellY + 0x66);
            DrawTextSprite(M2C_FIELD(panel, void **, OV003_PREVIEW_UNIT_TEXT));
            gCur3DSpriteEngine = savedEngine;
        }
        palette = (count != 0) ? 7 : 8;
        AddSprite((u16)((cellX + 4) & xMask),
                      (u8)(cellY + 0x4E),
                      (u16)(((tileMask & (tile >> ((u32)(**gCur3DSpriteEngine << 0x11) >> 0x1E))) |
                             (u16)(palette << 0xC)) | 0x400),
                      gSpriteDesc16x32,
                      0x11);
        tile += 8;
        cell++;
    } while (cell < 8);
}

#pragma opt_common_subs off
#pragma opt_propagation on
#pragma opt_strength_reduction on
void func_ov003_021e3aec(void *arg0, s32 arg1);

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
void func_ov003_021e3ff8(void *arg0,s32 arg1,s32 arg2);
#pragma pop
