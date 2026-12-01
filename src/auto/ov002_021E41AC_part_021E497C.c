/* Split from ov002_021E41AC.c; original range 0x021E497C–0x021E4B68. */
#include "common.h"
#include "gx.h"
#include "ov002_panel.h"


/* Compares two entries (index temp_r0 vs its counterpart) and returns 0/1/2. */
s32 CompareUnitViewGauges(void *entry, s32 flag);

/* Set the vertical offset (UNIT_VIEW_Y) of a versus-screen battle unit view. */
void Ov002_SetUnitViewY(void *view, s8 y);

/* Start the view's HP-gauge fill animation, keeping its player index. */
void Ov002_StartUnitViewGauge(void *view);

/* One frame of a versus screen unit view: advance its HP-gauge fill animation a
 * step and, when the fill settles, play the defeat sound if the player is out of
 * HP; then decay the view's screenshake counter while the gauges are moving. */
void StepUnitViewGauge(u8 *view);

/* Draws a flat single-colour quad from its four corners at depth z, submitting
   the vertices in perimeter order tl, bl, br, tr. */
void DrawFlatQuad(s32 tlX,s32 tlY,s32 trX,s32 trY,s32 blX,s32 blY,s32 brX,s32 brY,s32 z,s32 color);

/* Draws a horizontal-gradient quad from the four corners (tl, tr, bl, br):
 * the left vertices get color and the right vertices white, or the reverse
 * when flip is set (mirrored panels). */
void DrawGradientQuad(s32 tlX,s32 tlY,s32 trX,s32 trY,s32 blX,s32 blY,s32 brX,s32 brY,s32 z,s32 color,s32 flip);

/* Draw the left (player 0) versus-screen panel's background art mirrored about x:
 * two rows of nine 8x32 tiles, the columns running right to left, each tile using
 * its own 8x32 block of the panel's texture tile list. */
void DrawVersusPanelArtFlipped(s32 x,u32 y,s32 unused,s32 tiles,s32 pal);

#pragma opt_strength_reduction off
void DrawVersusPanelArt(s32 x,u32 y,s32 unused,s32 tiles,s32 pal);
#pragma opt_strength_reduction reset
/* Draw the versus-screen player panel's smaller artwork mirrored about x: three
 * 16x16 tiles from the panel's tile list, drawn right to left. */
void DrawVersusPanelArtSmallFlipped(s32 x,s32 y,s32 unused,s32 tiles,s32 pal);

/* Draw the versus-screen player panel's smaller artwork: three 16x16 tiles of
 * the panel's tile list, drawn left to right from (x, y). */
void DrawVersusPanelArtSmall(s32 x, s32 y, s32 unused, s32 tiles, s32 palette);

/* Draw a versus-screen player panel's gauge fill, anchored at its right edge:
 * a 16-pixel-high textured body whose right edge stays at x+128 and whose left
 * edge moves left with `fill` (0..116), then five one-pixel strips that taper
 * the fill's left end.  y is the top edge, z the depth. */
void DrawGaugeFillAnchoredRight(s32 x,s32 y,s32 z,s32 fill);

/* Draw a versus-screen player panel's gauge fill, anchored at its left edge: a
 * 16-pixel-high textured body starting at x, then five one-pixel strips that
 * taper the fill's right end.  y is the top edge, z the depth. */
void DrawGaugeFillAnchoredLeft(u8 *x, s32 y, s32 z, s32 fill);

#pragma scheduling off
void func_ov002_021e497c(s32 x,s32 y,s32 flip,s32 tile) {
void AddSprite(u16,u16,u16,void *,s32);
void AddAffineSprite(u16,u16,u16,void *,s32);
extern u16 **gCur3DSpriteEngine;
extern u8 data_ov002_021f2d2a[],data_ov002_021f2d1c[];
u16 attr,px,py;
if(!flip) {
attr=(u16)((0x3ff&(0x11e>>((u32)(**gCur3DSpriteEngine<<17)>>30))) | (u16)((flip==0?1:2)<<12));
px=(u16)(x&511);py=(u16)(y&255);
AddSprite(px,py,attr,data_ov002_021f2d2a,1);
AddSprite((u16)((x+16)&511),(u16)((y+8)&255),(u16)((0x3ff&((0x150+(tile<<4))>>((u32)(**gCur3DSpriteEngine<<17)>>30))) | (u16)((flip==0?1:2)<<12)),data_ov002_021f2d1c,0);
} else {
attr=(u16)((0x3ff&(0x11e>>((u32)(**gCur3DSpriteEngine<<17)>>30))) | (u16)((flip==0?1:2)<<12));
px=(u16)((x+80)&511);py=(u16)(y&255);
AddAffineSprite(px,py,attr,data_ov002_021f2d2a,1);
AddSprite((u16)((x+8)&511),(u16)((y+8)&255),(u16)((0x3ff&((0x150+(tile<<4))>>((u32)(**gCur3DSpriteEngine<<17)>>30))) | (u16)((flip==0?1:2)<<12)),data_ov002_021f2d1c,0);
}
}
#pragma scheduling reset
/* True once both players' versus-screen HP gauges have finished filling: each
 * view's gauge frame has reached its fill length. */
s32 AreUnitViewGaugesDone(void);

