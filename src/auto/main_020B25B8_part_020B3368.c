/* Split from main_020B25B8.c; original range 0x020B3368–0x020B34F8. */
#include "common.h"
#include "sprite_slot.h"
#include "ds3dsprite.h"
#include "sprite_grid.h"

/* Draw the touchable sprite slots of the screen named in the slot manager (the
   main or the sub engine, or whichever engine is current when it says either):
   for each screen point gCur3DSpriteEngine at its engine, emit every active
   slot's sprite, then let the engine draw.  The previous engine is restored at
   the end, and nothing is drawn while the slot manager is paused. */
void DrawSpriteSlots(void);

/* Suspend the sprite-slot manager's per-frame update: bump its update-pause
 * nesting depth (ResumeSpriteUpdate drops it again). */
void PauseSpriteUpdate(void);

/* Whether the sprite-slot update pass is paused: the update-pause nesting
 * counter is nonzero. Drawing still runs unless it is separately paused. */
u8 IsSpriteUpdatePaused(void);

/* Resume the sprite-slot manager's per-frame update: drop the update-pause
 * nesting depth that PauseSpriteUpdate raised. */
void ResumeSpriteUpdate(void);

/* Pause sprite-slot drawing and updating: raise the draw-pause nesting depth
 * that ResumeSpriteDraw drops again. */
void PauseSpriteDraw(void);

/* Whether sprite-slot drawing (and updating) is paused: the pause nesting
 * counter is nonzero. */
u8 IsSpriteDrawPaused(void);

/* Resume sprite-slot drawing and updating: drop the draw-pause nesting depth
 * that PauseSpriteDraw raised. */
void ResumeSpriteDraw(void);

/* Is screen point (x, y) inside a sprite slot?  A slot flagged always-hit
 * matches any point; otherwise the point must lie in the slot's rectangle. */
s32 SpriteSlotHitTest(void *slot, s32 x, s32 y);

/* Give keyboard focus to the touchable sprite slot under the current touch, if
 * the slot may take it: no dialog is up, the touch is down, and the slot is
 * enabled, hit by the touch, not already focused and not disabled.  Returns 1
 * when the slot was focused. */
s32 TryFocusSpriteSlot(void *slot);

/* Touch handler for one sprite-button slot.  Its state machine reaches
 * SPRITE_SLOT_PRESSED on a touch that starts inside the slot, becomes
 * SPRITE_SLOT_DRAGGED once the touch is held past TOUCH_DRAG_FRAMES, and returns
 * to idle whenever the finger leaves or lifts.  A release inside the slot that
 * did not drag (and with no dialog up) fires the slot's callback and returns 1. */
s32 HandleSpriteSlotTouch(void *slot);

/* Updates animated scrolling/panning state and interpolates position using easing */
void AnimateSpriteSlot(void *context);

/* Emit the OAM sprite of a touchable slot: its position (clipped to the OAM
   field widths) with the disabled flag, and its tile from the slot's 3D-sprite
   bank plus its priority, into the current 3D sprite engine. */
void DrawSpriteSlotSprite(void *slot);

/* Run the click (A button) callback of the sprite slot `slot`, if it has one. */
void InvokeConfirmCallback(void *slot);

/* Run the focused sprite slot's cancel (B button) callback: the UI's generic
 * "back" action.  Nothing happens while no interactive slot has focus or when
 * the slot set no cancel callback. */
void InvokeCancelCallback(void);

/* Run the focus handler of the sprite slot `slot`, if it has one. */
void InvokeSpriteSlotFocusCallback(void *slot);

/* Whether the point (x, y) lies inside the rectangle at `rect`: its upper-left
 * corner plus its width (at +0x04) and height (at +0x06).  The right and bottom
 * edges are included. */
s32 RectContainsPoint(s32 x, s32 y, void *rect);

/* Builds the scrolling sprite grid widget in `grid`: a rows x columns raster of
 * cells, each cellWidth x cellHeight pixels, the first at (baseX, baseY), with
 * the cell's tile index running down the columns.  The cell block is allocated
 * and cleared here; the caller sets the item count and fills the cells. */
void *CreateSpriteGrid(void *grid, u8 rows, u8 columns, u8 cellWidth, u8 cellHeight, u8 baseX, u8 baseY);

#pragma opt_common_subs off
void ScrollSpriteGridToItem(void *arg0, s32 arg1);
#pragma opt_common_subs reset
/* Eases the sprite grid's animated pixel offset back to zero: a whole cell
 * height per frame while it is at least that far from zero, a quarter of one
 * once closer, without crossing zero.  Returns the remaining offset. */
s16 UpdateSpriteGridPixelOffset(void *grid);

/* True when the grid can scroll one row further down: the first visible row plus
 * the rows the raster shows is still below the grid's page count. */
u8 CanScrollSpriteGridDown(void *grid);

/* True when the grid can scroll one row back up: it works out the grid's page
 * count (items over the column count, rounded up) and reports whether the grid
 * is scrolled down at all. */
u8 CanScrollSpriteGridUp(void *grid);

u8 ScrollSpriteGridDown(void *arg0);

/* Scroll a sprite grid up one row: do nothing while the previous scroll's pixel
 * offset is still animating or the grid is already at its top row; otherwise move
 * the top row and the cursor back a row, play the scroll sound when the top row
 * changed and set the pixel offset the animation eases back to zero.  Returns 1
 * when the offset changed. */
u8 ScrollSpriteGridUp(void *grid) {
M2C_UNK Divide();
M2C_UNK PlaySoundEffect(s32);
s16 scroll; s32 columns; s32 active; s32 oldScroll; u8 result; s32 cellHeight, delta;
if(M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)!=0)active=1;else active=0;
if(active&255)return 0;
columns=M2C_FIELD(grid,u8 *,SPRITE_GRID_COLUMNS);
Divide(M2C_FIELD(grid,s16 *,SPRITE_GRID_ITEM_COUNT)+columns-1,columns);
scroll=M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL);oldScroll=M2C_FIELD(grid,volatile s16 *,SPRITE_GRID_SCROLL);
if(scroll==0)return 0;
M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL)=scroll-1;
M2C_FIELD(grid,s16 *,SPRITE_GRID_SELECTED)-=columns;
if(oldScroll!=M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL))PlaySoundEffect(0x10019);
delta=M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL); cellHeight=M2C_FIELD(grid,volatile u8 *,SPRITE_GRID_CELL_HEIGHT); delta-=oldScroll;
M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)=delta*cellHeight;
if(M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)!=0)result=1;else result=0;
return result;
}

/* Moves one single-column sprite grid one item forward (next column): as many
 * items as fit one page, sliding the item window down a row.  Each step plays
 * the cursor sound; the pixel offset is set to the row delta times the row
 * height.  Returns 1 when the grid moved. */
u8 ScrollSpriteGridPageDown(void *grid){
s32 Divide(); M2C_UNK PlaySoundEffect(s32);
s32 active,i,factor,delta; s16 total,count,pages; u8 cols,result; s32 itemsPerPage,oldScroll;
if(M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)!=0)active=1;else active=0;
if(active&255)return 0;
cols=M2C_FIELD(grid,u8 *,SPRITE_GRID_COLUMNS);total=M2C_FIELD(grid,s16 *,SPRITE_GRID_ITEM_COUNT);itemsPerPage=M2C_FIELD(grid,u8 *,SPRITE_GRID_ROWS);
pages=Divide(total+cols-1,cols);
count=(oldScroll=M2C_FIELD(grid,volatile s16 *,SPRITE_GRID_SCROLL),itemsPerPage>=pages?pages:itemsPerPage);
for(i=0;i<count;i++){
if(pages!=M2C_FIELD(grid,volatile s16 *,SPRITE_GRID_SCROLL)+count)M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL)=M2C_FIELD(grid,volatile s16 *,SPRITE_GRID_SCROLL)+1;
if(M2C_FIELD(grid,volatile s16 *,SPRITE_GRID_SELECTED)+cols<total)M2C_FIELD(grid,s16 *,SPRITE_GRID_SELECTED)=M2C_FIELD(grid,volatile s16 *,SPRITE_GRID_SELECTED)+cols;
}
if(oldScroll!=M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL))PlaySoundEffect(0x10019);
delta=M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL);factor=M2C_FIELD(grid,u8 *,SPRITE_GRID_CELL_HEIGHT);delta-=oldScroll;
M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)=delta*factor;
if(M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)!=0)result=1;else result=0;
return result;
}

