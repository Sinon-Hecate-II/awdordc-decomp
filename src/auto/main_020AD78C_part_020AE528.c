/* Split from main_020AD78C.c; original range 0x020AE528–0x020AE768. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "gx.h"
#pragma push
#pragma optimization_level 0
static inline void DisplaySetBits(u16 *reg,u16 bits) { *reg |= bits; }
static inline void DisplayClearBits(u16 *reg,u16 bits) { *reg &= ~bits; }
#pragma pop

#pragma opt_common_subs off
/* Loads the assets of the current screen-transition variant: builds the
 * variant's .narc name, opens it, then loads the .cl palette, .cg graphic and
 * .sc screen data into the sub engine and marks the active side's engine flag. */
void DrawScreenTransition(void);
#pragma opt_common_subs reset
/* Apply the screen-transition 3D sprite layout preset to the current engine. */
void SetScreenTransitionSpriteLayout(void);

#pragma push
#pragma opt_common_subs on
/* Initialise the screen-change transition: configure the sub 3D sprite
 * engine's layers and corner sprites, load the x_change textures, and start
 * the 12-byte animation state from the variant in screenInfo+0x5C. */
void InitScreenTransition(M2C_UNK a0);
#pragma pop
/* Release the screen-transition state InitScreenTransition allocated. */
void FreeScreenTransition(void);
#pragma opt_common_subs reset
/* Whether the local human player's map cursor is live: nothing holds the map
   view and map input is in cursor mode (no menu up, no dialog blocking it). */
u8 IsMapCursorInputActive(void);

/* Swaps in the primary display list, emits four corner sprites whose tile depends on the
   current list's mode bits, then restores the previous display list. */
void func_020adc78(void);

#pragma opt_common_subs off
/* Advances the screen-change split transition by one frame: switches the
   sliding half on the first frames, moves the two halves apart with an eased
   offset, and marks the transition done when the last frame is reached. */
void UpdateScreenTransition(void);
#pragma opt_common_subs reset
/* Whether the screen-change transition object (gScreenChangeClass) is currently
 * on screen. */
s32 HasScreenTransitionSprite(void);

/* Whether the screen-change split transition is enabled: it has a sprite and a
 * state block, and the block's TRANSITION_ENABLED flag is set. */
s32 IsScreenTransitionEnabled(void);

/* Enable or disable the screen-change split transition: while its sprite and state
 * block exist, set or clear the transition's TRANSITION_ENABLED flag. */
void SetScreenTransitionEnabled(s32 enabled);

/* Cancel the running split screen-change transition: set its TRANSITION_CANCEL
 * flag.  Returns 1 when a transition was cancelled, 0 when its sprite or its
 * state block is missing. */
s32 CancelScreenTransition(void);

/* The active screen-change transition's variant (an index into
 * gScreenTransitionNames), or -1 when there is no transition running. */
s32 GetScreenTransitionType(void);

/* Start the split screen-change transition of `type` over `length` frames:
 * clear its done flag, reset the frame counter, store the type and length, hand
 * the type to the UI mode and play the transition sound. */
void BeginScreenTransition(s32 type, s32 length);

/* Start the split screen-change transition of the given variant for the
 * standard 20 frames, but only if its sprite exists and the old one is done. */
void StartScreenTransition(s32 type);

/* Start the split screen-change transition of `type` over a short 14 frames,
 * but only while its sprite exists and the previous transition has finished. */
void StartShortScreenTransition(s32 type);

/* Whether a screen-change transition may be started: its sprite must exist, the
 * transition state block must be allocated, and no transition may be running. */
u8 CanStartScreenTransition(void);

/* Create the screen-change (split transition) sprite and store its variant,
 * which InitScreenTransition later animates. */
void CreateScreenChangeSprite(s32 variant);

/* Delete the screen-change transition sprite, if it is currently on screen. */
void DeleteScreenChangeSprite(void);

/* Look up a UI colour id in the game's fixed 15-bit BGR555 theme palette:
 * 0 is transparent, 1..7 are white and the six primary/secondary colours,
 * and 8..18 are the extra shades used by the menus, text and map effects. */
s32 GetUiColor(u32 colorId);

u16 BlendRgb555_16(u32 arg0,u32 arg1,u32 arg2,u32 arg3);

u16 BlendRgb555_32(s32 a,s32 b,s32 x,s32 y);

/* Blend a 16-colour (32-byte) palette in place towards `blend`, using `keep` and
 * `mix` sixteenths of the entry's and the blend's channels. */
void FadePaletteTowardsBlack(u16 *palette, s32 blend, s32 keep, s32 mix);

void func_020ae480(u16 *p,s32 a,s32 b,s32 c);

/* Halve the brightness of a 16-colour (32-byte) palette in place: blend every
 * entry with black using equal weights (8/8 out of 16). */
void DimPalette(void *palette) {
    void BlendPalette(s32, s32, s32, s32, s32);
    BlendPalette((s32)palette, 0, 8, 8, 0x20);
}

/* Blend every RGB555 entry of the `length`-byte palette at `palette` towards
 * `blend`: each output channel is (own channel * keep + blend channel * mix) >> 4.
 * Callers pass the palette as a plain address (the game's prototype). */
void BlendPalette(s32 palette, s32 blend, s32 keep, s32 mix, s32 length) {
    s32 i;
    u16 *p;

    length /= 2;
    p = (u16 *)palette;
    i = 0;
    if (length > 0) {
        for (; i < length; i++) {
            *p = BlendRgb555_16(*p, blend, keep, mix);
            p++;
        }
    }
}

/* Convert a palette colour to a warm sepia tint using weighted luminance. */
u16 ConvertRgb555ToSepia(u16 color) {
    u16 red = color & GX_RGB_CHANNEL_MASK, green = (color & GX_RGB_GREEN_MASK) >> GX_RGB_GREEN_SHIFT, blue = (color & GX_RGB_BLUE_MASK) >> GX_RGB_BLUE_SHIFT;
    u16 luminance = (red * 299 + green * 587 + blue * 114) / 1000;
    red = luminance * 255 / 255;
    green = luminance * 200 / 255;
    blue = luminance * 150 / 255;
    return (red & GX_RGB_CHANNEL_MASK) | ((green & GX_RGB_CHANNEL_MASK) << GX_RGB_GREEN_SHIFT) | ((blue & GX_RGB_CHANNEL_MASK) << GX_RGB_BLUE_SHIFT);
}

/* Replace each colour of `length` bytes of palette (two bytes per colour) with
 * the sepia version of its RGB555 value. */
void ApplySepiaToPalette(u16 *palette, s32 length) {
    u16 ConvertRgb555ToSepia(u16);
    s32 i;
    u16 *ptr;

    length /= 2;
    ptr = palette;
    i = 0;
    if (length > 0) {
        for (; i < length; i++) {
            *ptr = ConvertRgb555ToSepia(*ptr);
            ptr++;
        }
    }
}

/* Convert an RGB555 palette colour to its weighted luminance and replicate that
 * grey level over the three channels. */
u16 ConvertRgb555ToGrayscale(u16 color) {
u16 red=color&GX_RGB_CHANNEL_MASK,green=(color&GX_RGB_GREEN_MASK)>>GX_RGB_GREEN_SHIFT,blue=(color&GX_RGB_BLUE_MASK)>>GX_RGB_BLUE_SHIFT;
u16 luminance=(red*299+green*587+blue*114)/1000;
s32 gray=luminance&GX_RGB_CHANNEL_MASK;
return gray|(gray<<GX_RGB_GREEN_SHIFT)|(gray<<GX_RGB_BLUE_SHIFT);
}

/* Convert every RGB555 colour of the `length`-byte palette at `palette` to
 * grayscale in place. */
void ApplyGrayscaleToPalette(u16 *palette, s32 length) {
    u16 ConvertRgb555ToGrayscale(u16);
    s32 i;
    u16 *ptr;
    length /= 2;
    ptr = palette;
    i = 0;
    if (length > 0) {
        for (; i < length; i++) {
            *ptr = ConvertRgb555ToGrayscale(*ptr);
            ptr++;
        }
    }
}

