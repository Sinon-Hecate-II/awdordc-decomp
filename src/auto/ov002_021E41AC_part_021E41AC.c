/* Split from ov002_021E41AC.c; original range 0x021E41AC–0x021E4674. */
#include "common.h"
#include "gx.h"
#include "ov002_panel.h"


/* Compares two entries (index temp_r0 vs its counterpart) and returns 0/1/2. */
s32 CompareUnitViewGauges(void *entry, s32 flag) {
    extern u8 gVersusPlayerCoIndex[];
    extern u8 gVersusGaugeHp[];
    extern u8 gVersusPlayerStates[];
    u32 idx;
    u8 val0, val1;
    s32 alt;

    idx = (u32)(((u8 *)entry)[3] << 0x1C) >> 0x1C;
    if (gVersusPlayerCoIndex[idx * 0x18] == 0) {
        return 0;
    }
    val0 = gVersusGaugeHp[idx * 0x18];
    if (val0 == 0) {
        return 2;
    }
    alt = (idx == 0) ? 1 : 0;
    if (gVersusGaugeHp[alt * 0x18] == 0) {
        return 1;
    }
    if (flag != 0) {
        alt = (idx == 0) ? 1 : 0;
        if (gVersusPlayerStates[alt * 0x18] == 0) {
            return 0;
        }
    }
    alt = (idx == 0) ? 1 : 0;
    val1 = gVersusGaugeHp[alt * 0x18];
    if (((val0 + 9) / 10) + 4 <= ((val1 + 9) / 10)) {
        return 2;
    }
    return 0;
}

/* Set the vertical offset (UNIT_VIEW_Y) of a versus-screen battle unit view. */
void Ov002_SetUnitViewY(void *view, s8 y) {
    M2C_FIELD(view, s8 *, UNIT_VIEW_Y) = y;
}

/* Start the view's HP-gauge fill animation, keeping its player index. */
void Ov002_StartUnitViewGauge(void *view) {
    M2C_FIELD(view, u8 *, UNIT_VIEW_FLAGS) =
        (u8) ((M2C_FIELD(view, u8 *, UNIT_VIEW_FLAGS) & ~UNIT_VIEW_GAUGE_FLAGS) | UNIT_VIEW_GAUGE_RUNNING);
}

/* One frame of a versus screen unit view: advance its HP-gauge fill animation a
 * step and, when the fill settles, play the defeat sound if the player is out of
 * HP; then decay the view's screenshake counter while the gauges are moving. */
void StepUnitViewGauge(u8 *view) {
 u32 StopEffectSlotSound(u32,s32,s32);
 extern u8 gVersusGaugeHp[];
 if((u32)(view[UNIT_VIEW_FLAGS]<<24)>>28) {
 if((u32)view[UNIT_VIEW_GAUGE_FRAME]<(u32)view[UNIT_VIEW_GAUGE_LENGTH]) {
 if(++view[UNIT_VIEW_GAUGE_FRAME]==(u32)view[UNIT_VIEW_GAUGE_LENGTH]) {
 u32 player=(u32)(view[UNIT_VIEW_FLAGS]<<28)>>28;
 if(((s32)gVersusGaugeHp[player*VERSUS_DATA_STRIDE]+9)/10==0) StopEffectSlotSound(player,32,0);
 }}}
 if(AreUnitViewGaugesDone() && view[UNIT_VIEW_SHAKE]) --view[UNIT_VIEW_SHAKE];
}

/* Draws a flat single-colour quad from its four corners at depth z, submitting
   the vertices in perimeter order tl, bl, br, tr. */
void DrawFlatQuad(s32 tlX,s32 tlY,s32 trX,s32 trY,s32 blX,s32 blY,s32 brX,s32 brY,s32 z,s32 color) {
s32 x,y,w;
s16 bb=(s16)tlY, aa=(s16)tlX, ff=(s16)blY, ee=(s16)blX, hh=(s16)brY, gg=(s16)brX, dd=(s16)trY, cc=(s16)trX;
REG_GX_BEGIN_VTXS=GX_PRIM_QUADS;
REG_GX_COLOR=(u16)color;
x=(u32)(u16)aa|((u32)(u16)bb<<16);
REG_GX_VTX_16=x;
REG_GX_VTX_16=(u16)(s16)z;
y=(u32)(u16)ee|((u32)(u16)ff<<16);
REG_GX_VTX_16=y;
REG_GX_VTX_16=(u16)(s16)z;
w=(u32)(u16)gg|((u32)(u16)hh<<16);
REG_GX_VTX_16=w;
REG_GX_VTX_16=(u16)(s16)z;
x=(u32)(u16)cc|((u32)(u16)dd<<16);
REG_GX_VTX_16=x;
REG_GX_VTX_16=(u16)(s16)z;
REG_GX_END_VTXS=0;
REG_GX_COLOR=GX_RGB_WHITE;
}

/* Draws a horizontal-gradient quad from the four corners (tl, tr, bl, br):
 * the left vertices get color and the right vertices white, or the reverse
 * when flip is set (mirrored panels). */
void DrawGradientQuad(s32 tlX,s32 tlY,s32 trX,s32 trY,s32 blX,s32 blY,s32 brX,s32 brY,s32 z,s32 color,s32 flip) {
s32 leftColor,rightColor,xy,xy2;
REG_GX_BEGIN_VTXS=GX_PRIM_QUADS;
leftColor=flip?GX_RGB_WHITE:color;
{
s16 bb=(s16)tlY,aa=(s16)tlX,ff=(s16)blY,ee=(s16)blX,zz=(s16)z;
REG_GX_COLOR=(u16)leftColor;
xy=(u32)(u16)aa|((u32)(u16)bb<<16);
REG_GX_VTX_16=xy;
REG_GX_VTX_16=(u16)zz;
xy2=(u32)(u16)ee|((u32)(u16)ff<<16);
REG_GX_VTX_16=xy2;
REG_GX_VTX_16=(u16)zz;
}
rightColor=flip?color:GX_RGB_WHITE;
{
s16 hh=(s16)brY,gg=(s16)brX,dd=(s16)trY,cc=(s16)trX,zz=(s16)z;
REG_GX_COLOR=(u16)rightColor;
xy=(u32)(u16)gg|((u32)(u16)hh<<16);
REG_GX_VTX_16=xy;
REG_GX_VTX_16=(u16)zz;
xy2=(u32)(u16)cc|((u32)(u16)dd<<16);
REG_GX_VTX_16=xy2;
REG_GX_VTX_16=(u16)zz;
}
REG_GX_END_VTXS=0;
REG_GX_COLOR=GX_RGB_WHITE;
}

/* Draw the left (player 0) versus-screen panel's background art mirrored about x:
 * two rows of nine 8x32 tiles, the columns running right to left, each tile using
 * its own 8x32 block of the panel's texture tile list. */
void DrawVersusPanelArtFlipped(s32 x,u32 y,s32 unused,s32 tiles,s32 pal) {
 M2C_UNK SetGxTextureParams(s32,s32,s32,s32,s32);
 M2C_UNK DrawTexturedQuadUVFlip(s32,s32,s32,s32,s32,s32,s32,s32,s32,s32,s32);
 s32 row,i,rowBase,nextRow;
 row=0;rowBase=0;
 do {
 i=0; do {
 SetGxTextureParams(4,8,32,tiles+(i+rowBase)*8,pal);
 DrawTexturedQuadUVFlip(x+(8-i)*8,y,0,8,32,0,0,8,32,1,0);
 i++; } while(i<9);
 rowBase+=9; y+=32; nextRow=row+1; row=nextRow;
 } while(row<2);
}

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
void func_ov002_021e497c(s32 x,s32 y,s32 flip,s32 tile);
#pragma scheduling reset
/* True once both players' versus-screen HP gauges have finished filling: each
 * view's gauge frame has reached its fill length. */
s32 AreUnitViewGaugesDone(void);

