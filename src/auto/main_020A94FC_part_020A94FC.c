/* Split from main_020A94FC.c; original range 0x020A94FC–0x020A9774. */
#include "common.h"

#pragma opt_common_subs off
#pragma opt_propagation off
void DrawTextSprite(void *arg0) {
    extern void *gCur3DSpriteEngine;
    extern u8 gSpriteDesc16x16[], gSpriteDesc8x8[];
    s16 GetTextSpriteGlyphX(void *, s32);
    s32 IsBoxOnScreen(s32, s32, s32, s32);
    M2C_UNK SetTextSpriteValue(void *, s32);
    void AddSprite(s32, s32, s32, s32, s32);
    s32 i;
    u8 *p = arg0;
    s16 y, x;
    s32 descriptor;
    switch (p[TEXT_SPRITE_TYPE]) {
    default: return;
    case 1: return;
    case 0: break;
    }
    if ((u32)(p[0x20] << 31) >> 31) {
        s32 saved = *(s32 *)(p + TEXT_SPRITE_VALUE);
        SetTextSpriteValue(p, 0);
        x = GetTextSpriteGlyphX(p, 0);
        AddSprite((u16)(x & 0x1ff), *(s16 *)(p + TEXT_SPRITE_Y) & 0xff,
            (u16)((0x3ff & (((s32)((u32)(p[0x20]<<27)>>28)*p[0x16]+*(u16 *)(p+0x12)) >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17)>>30))) |
            ((u32)(p[0x21]<<28)>>16) | ((u32)(((u32)(p[0x28]<<24)>>29)<<30)>>20)),
            (s32)gSpriteDesc16x16, (u32)(p[0x28]<<27)>>27);
        SetTextSpriteValue(p, saved);
        return;
    }
    if (p[0x29]) p[TEXT_SPRITE_COUNT] = p[0x29];
    for (i=0; i<p[TEXT_SPRITE_COUNT]; i++) {
        x=GetTextSpriteGlyphX(p,(u8)i);
        y=*(s16 *)(p + TEXT_SPRITE_Y);
        if (IsBoxOnScreen(x,y,p[0x14],p[0x15])) {
            descriptor = *(s32 *)(p + 0x24);
            if (descriptor) {
                AddSprite((u16)(x & 0x1ff), y & 0xff,
                    (u16)((0x3ff & ((s32)(u16)(p[0x16]*p[TEXT_SPRITE_DIGITS + (u8)i]+*(u16 *)(p+0x12)) >> ((u32)(**(u16 **)gCur3DSpriteEngine <<17)>>30))) |
                    ((u32)(p[0x21]<<28)>>16) | ((u32)(((u32)(p[0x28]<<24)>>29)<<30)>>20)),
                    descriptor, (u32)(p[0x28]<<27)>>27);
            } else {
                AddSprite((u16)(x & 0x1ff), y & 0xff,
                    (u16)((0x3ff & ((s32)(u16)(p[0x16]*p[TEXT_SPRITE_DIGITS + (u8)i]+*(u16 *)(p+0x12)) >> ((u32)(**(u16 **)gCur3DSpriteEngine <<17)>>30))) |
                    ((u32)(p[0x21]<<28)>>16) | ((u32)(((u32)(p[0x28]<<24)>>29)<<30)>>20)),
                    (s32)gSpriteDesc8x8, (u32)(p[0x28]<<27)>>27);
            }
        }
    }
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Place a number sprite at (x, y) with glyph palette `palette`, set it to draw
 * `value` and draw it. */
void DrawNumberSprite(void *sprite, s16 x, s16 y, s8 palette, s32 value);

/* Clamp a requested thumb position into the thumb's travel range, store it as the
   thumb's x/y, and store its offsets from the track start. */
M2C_UNK ScrollBar_PlaceThumb(void *thumb, s16 posX, s16 posY);

/* Drag a scrollbar's thumb: when the thumb is enabled and the touch begins on
 * the thumb (its box is centred on the thumb position, touchWidth x touchHeight),
 * grab it; a release lets go; while grabbed, move the thumb under the stylus. */
void ScrollBar_HandleThumbTouch(void *thumb);

/* Touch handling for a scrollbar: first lets the thumb itself be dragged (via
 * ScrollBar_HandleThumbTouch), then, when the thumb is not being dragged and a
 * touch starts inside the track, grabs the thumb, moves it under the stylus and
 * maps its offset back to the scroll value; releases the grab when the touch
 * ends. */
void ScrollBar_HandleTouch(void *bar);

/* Let a scroll bar and its thumb accept touch input (the counterpart of
 * ScrollBar_DisableTouch, which clears the flags). */
void ScrollBar_EnableTouch(void *bar);

/* Turn off touch handling for a scroll bar and for the thumb it owns. */
void ScrollBar_DisableTouch(void *bar);

/* Give a scroll bar the value range [min, max] and cache its span; the volume
 * sliders set 0..127 through this. */
void ScrollBar_SetRange(void *bar, s16 min, s16 max);

