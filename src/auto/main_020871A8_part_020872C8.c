/* Split from main_020871A8.c; original range 0x020872C8–0x020878C4. */
#include "common.h"
#include "gx.h"
#include "sprite_grid.h"

/* Draws the axis-aligned quad at (x, y) of size width x height, at depth z,
 * filled with one GX colour, and leaves the current vertex colour white. */
void DrawSolidQuad(s32 x, s32 y, s32 z, s32 width, s32 height, u16 color);

/* Writes into *x and *y the offset of the point `dist` away from the centre of
 * a circle at `angle` (0 points straight up), rounded from the sine/cosine
 * table's 12-bit values. */
void GetCirclePointOffset(s32 *x, s32 *y, s32 angle, s32 dist);

s32 _s32_div_f(s32,s32);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
void DrawGxCircleFan(s32 x,s32 y,s32 z,s32 r,s32 n,u16 color){s32 px,qx,py,qy,i;*(volatile u32*)0x4000500=0;*(volatile u32*)0x4000480=color;if(n&1) {GetCirclePointOffset(&px,&py,0,(s16)r);for(i=1;i<=n;i++){GetCirclePointOffset(&qx,&qy,(u16)_s32_div_f(i<<16,n),(s16)r);*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+qx) | ((u32)(u16)(s16)(y+qy)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+px) | ((u32)(u16)(s16)(y+py)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
px=qx;py=qy;}}else if(n&2) {GetCirclePointOffset(&px,&py,0,(s16)r);for(i=1;i<=(n>>1);i++){GetCirclePointOffset(&qx,&qy,(u16)_s32_div_f(i<<16,n),(s16)r);*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+qx) | ((u32)(u16)(s16)(y+qy)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+px) | ((u32)(u16)(s16)(y+py)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x-qx) | ((u32)(u16)(s16)(y-qy)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x-px) | ((u32)(u16)(s16)(y-py)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
px=qx;py=qy;}}else {GetCirclePointOffset(&px,&py,0,(s16)r);for(i=1;i<=(n>>2);i++){GetCirclePointOffset(&qx,&qy,(u16)_s32_div_f(i<<16,n),(s16)r);*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+qx) | ((u32)(u16)(s16)(y+qy)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+px) | ((u32)(u16)(s16)(y+py)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x-qx) | ((u32)(u16)(s16)(y-qy)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x-px) | ((u32)(u16)(s16)(y-py)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x-qy) | ((u32)(u16)(s16)(y+qx)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x-py) | ((u32)(u16)(s16)(y+px)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=((u32)(u16)(s16)(y)<<16) + (u32)(u16)(s16)(x);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+qy) | ((u32)(u16)(s16)(y-qx)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
*(volatile u32*)0x400048c=(u32)(u16)(s16)(x+py) | ((u32)(u16)(s16)(y-px)<<16);
*(volatile u32*)0x400048c=(u32)(u16)(s16)z;
px=qx;py=qy;}}*(volatile u32*)0x4000504=0;*(volatile u32*)0x4000480=0x7fff;}
#pragma pop
/* Draws one textured quad spanning (x, y) to (x + width, y + height) at depth z,
 * sampling the texture rectangle (u0, v0) to (u1, v1): the texel coordinates are
 * rounded into GX's 1/16-texel fixed-point texture coordinates. */
void DrawTexturedQuadUV(s32 x, s32 y, s32 z, s32 width, s32 height, s32 u0, s32 v0, s32 u1, s32 v1);

#pragma push
#pragma optimization_level 4
/* Draws one textured quad from four explicit corners: (x0, y0) and (x1, y1)
 * form the top edge, (x2, y2) and (x3, y3) the bottom edge, at depth z, sampling
 * the texture rectangle (u0, v0) to (u1, v1); the texel coordinates are rounded
 * into GX's 1/16-texel fixed-point texture coordinates. */
void DrawTexturedQuadCorners(s32 x0, s32 y0, s32 x1, s32 y1, s32 x2, s32 y2, s32 x3, s32 y3,
                             s32 z, s32 u0, s32 v0, s32 u1, s32 v1);
#pragma pop
void DrawTexturedQuadUV(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8);
/* Draws a textured quad (position x,y, depth z, size w x h) sampling texels
 * (u0,v0)..(u1,v1), mirroring the texture on the S axis, the T axis or both when
 * the matching flip flag is set; the -1 on a mirrored edge skips the last texel
 * so the mirrored span stays inside the source rectangle. */
void DrawTexturedQuadUVFlip(s32 x, s32 y, s32 z, s32 w, s32 h, s32 u0, s32 v0, s32 u1, s32 v1, s32 hFlip, s32 vFlip);

/* Draws a 1-pixel line from (x0, y0) to (x1, y1) at depth z in one GX colour.
 * The DS has no line primitive, so it is sent as the degenerate triangle
 * (start, end, start); the current vertex colour is left white afterwards. */
void DrawGxLine(s32 x0,s32 y0,s32 x1,s32 y1,s32 z,u16 color);

#pragma opt_strength_reduction off
/* Adds one cell to a sprite-cell block: it fills the first free cell (attr 0)
 * with the given rectangle and graphic, bumps the block's used-cell count, and
 * does nothing when every cell is taken. */
void AddSpriteCell(void *list, s32 x, s32 y, s32 width, u16 height, u16 tile, u16 attr);
#pragma opt_strength_reduction reset
/* Move the cell of a sprite-cell list whose graphic is `tile` onto the screen
 * rectangle (`x`, `y`) of size `width` x `height`. */
void SpriteCellListSetCellRect(void *list, s32 tile, s32 x, s32 y, u16 width, u16 height);

/* Take the cell showing tile `tile` out of a cell list: clear it, decrement the
 * list's used-cell count and, when the list was on that cell, forget it. */
void RemoveSpriteCell(void *list, s32 tile);

#pragma optimization_level 2
/* Empty a sprite-cell list: forget its current and previous cells, wipe every
 * cell of the block and reset the used-cell count, ready for the cells to be
 * filled in again. */
void SpriteCellListClear(void *list);
#pragma optimization_level reset
/* Find the cell of a sprite-cell list whose graphic is `tile`; NULL when the
 * list holds no such cell. */
void *SpriteCellListFindCell(void *list, s32 tile);

#pragma optimize_for_size off
/* Make `cell` the list's current cell when it is selectable: the list's old
 * current cell becomes its previous cell, and the sync counter restarts so the
 * owner copies the cells' tile ids. */
void SpriteCellListSelectCell(void *list, void *cell);
#pragma push
#pragma opt_propagation off
/* Point a sprite cell list's current cell at the cell showing `tile`, provided
 * that cell is selectable; tile -1 clears the current and previous cells and
 * stops the selection sync. */
void SpriteCellListSelectTile(void *list, s32 tile);
#pragma pop
/* Point a sprite-cell list at the cell showing `tile` and settle the change at
 * once: that cell becomes both the list's current and its previous cell and the
 * selection sync is marked done, so the owner does not animate the change. */
void SpriteCellListSelectTileImmediate(void *list, s32 tile);

/* Return whether the point (pointX, pointY) lies inside the widget's half-open rectangle. */
s32 WidgetRectContainsPoint(s32 unused, void *rect, s32 pointX, s32 pointY);

/* Tests whether a point falls on a sprite cell list's background: it must lie
 * inside the list's bounding box and on none of its active cells (each cell's
 * rectangle expanded by the list's hit tolerance).  Returns 1 on a background
 * hit, 0 when the point is outside the box or on a cell. */
s32 SpriteCellListBackgroundHit(void *list, s32 x, s32 y);

