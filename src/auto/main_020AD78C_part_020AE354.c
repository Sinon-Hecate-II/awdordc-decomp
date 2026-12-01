/* Split from main_020AD78C.c; original range 0x020AE354–0x020AE46C. */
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

u16 BlendRgb555_16(u32 arg0,u32 arg1,u32 arg2,u32 arg3) {
u32 g1=(arg1&0x3e0)>>5;
u32 r1=arg1&31;
u32 b1=(arg1&0x7c00)>>10;
u32 g0=(arg0&0x3e0)>>5;
u32 r0=arg0&31;
u32 b0=(arg0&0x7c00)>>10;
u16 g=(g0*arg2+g1*arg3)>>4;
u16 r=(r0*arg2+r1*arg3)>>4;
u16 b=(b0*arg2+b1*arg3)>>4;
return (r&31)|((g&31)<<5)|((b&31)<<10);
}

u16 BlendRgb555_32(s32 a,s32 b,s32 x,s32 y) {
u32 bg=(b&0x3e0)>>5;
u32 br=b&31;
u32 bb=(b&0x7c00)>>10;
u32 ag=(a&0x3e0)>>5;
u32 ar=a&31;
u32 ab=(a&0x7c00)>>10;
u16 g=(ag*x+bg*y)>>5;
u16 r=(ar*x+br*y)>>5;
u16 bl=(ab*x+bb*y)>>5;
return (r&31)|((g&31)<<5)|((bl&31)<<10);
}

/* Blend a 16-colour (32-byte) palette in place towards `blend`, using `keep` and
 * `mix` sixteenths of the entry's and the blend's channels. */
void FadePaletteTowardsBlack(u16 *palette, s32 blend, s32 keep, s32 mix);

void func_020ae480(u16 *p,s32 a,s32 b,s32 c);

/* Halve the brightness of a 16-colour (32-byte) palette in place: blend every
 * entry with black using equal weights (8/8 out of 16). */
void DimPalette(void *palette);

/* Blend every RGB555 entry of the `length`-byte palette at `palette` towards
 * `blend`: each output channel is (own channel * keep + blend channel * mix) >> 4.
 * Callers pass the palette as a plain address (the game's prototype). */
void BlendPalette(s32 palette, s32 blend, s32 keep, s32 mix, s32 length);

/* Convert a palette colour to a warm sepia tint using weighted luminance. */
u16 ConvertRgb555ToSepia(u16 color);

/* Replace each colour of `length` bytes of palette (two bytes per colour) with
 * the sepia version of its RGB555 value. */
void ApplySepiaToPalette(u16 *palette, s32 length);

/* Convert an RGB555 palette colour to its weighted luminance and replicate that
 * grey level over the three channels. */
u16 ConvertRgb555ToGrayscale(u16 color);

/* Convert every RGB555 colour of the `length`-byte palette at `palette` to
 * grayscale in place. */
void ApplyGrayscaleToPalette(u16 *palette, s32 length);

