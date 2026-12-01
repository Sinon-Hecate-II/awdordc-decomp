/* Split from main_020B25B8.c; original range 0x020B25B8–0x020B3038. */
#include "common.h"
#include "sprite_slot.h"
#include "ds3dsprite.h"
#include "sprite_grid.h"

/* Draw the touchable sprite slots of the screen named in the slot manager (the
   main or the sub engine, or whichever engine is current when it says either):
   for each screen point gCur3DSpriteEngine at its engine, emit every active
   slot's sprite, then let the engine draw.  The previous engine is restored at
   the end, and nothing is drawn while the slot manager is paused. */
void DrawSpriteSlots(void){
u8 IsSpriteDrawPaused(void);void DrawSpriteSlotSprite(void*);
extern u16 **gCur3DSpriteEngine;extern void *g3DSpriteEngineMain,*g3DSpriteEngineSub,*gSpriteSlotManager;extern u8 gSpriteSlots[];
void *old,*p;u8 mode;s32 j,i;u8 *q;
if(IsSpriteDrawPaused())return;
old=gCur3DSpriteEngine;
i=0;do{
if(i==0)p=g3DSpriteEngineMain;else p=g3DSpriteEngineSub;
gCur3DSpriteEngine=p;
mode=M2C_FIELD(gSpriteSlotManager,u8*,SPRITE_SLOT_MGR_SCREEN);
if((mode!=DS3D_TARGET_MAIN||p==g3DSpriteEngineMain)&&(mode!=DS3D_TARGET_SUB||p==g3DSpriteEngineSub)&&(mode!=DS3D_TARGET_ACTIVE||p==old)){
j=0;q=gSpriteSlots;
do{if(q[SPRITE_SLOT_VISIBLE])DrawSpriteSlotSprite(q);j++;q+=SPRITE_SLOT_STRIDE;}while(j<SPRITE_SLOT_COUNT);
func_020b1d84();
}
i++;}while(i<2);
gCur3DSpriteEngine=old;
}

/* Suspend the sprite-slot manager's per-frame update: bump its update-pause
 * nesting depth (ResumeSpriteUpdate drops it again). */
void PauseSpriteUpdate(void) {
    extern void *gSpriteSlotManager;
    M2C_FIELD(gSpriteSlotManager, u8 *, SPRITE_SLOT_MGR_UPDATE_PAUSE_DEPTH) = (u8) (M2C_FIELD(gSpriteSlotManager, u8 *, SPRITE_SLOT_MGR_UPDATE_PAUSE_DEPTH) + 1);
}

/* Whether the sprite-slot update pass is paused: the update-pause nesting
 * counter is nonzero. Drawing still runs unless it is separately paused. */
u8 IsSpriteUpdatePaused(void) {
extern void *gSpriteSlotManager;
return M2C_FIELD(gSpriteSlotManager,u8 *,SPRITE_SLOT_MGR_UPDATE_PAUSE_DEPTH)!=0;
}

/* Resume the sprite-slot manager's per-frame update: drop the update-pause
 * nesting depth that PauseSpriteUpdate raised. */
void ResumeSpriteUpdate(void) {
    extern void *gSpriteSlotManager;

    M2C_FIELD(gSpriteSlotManager, u8 *, SPRITE_SLOT_MGR_UPDATE_PAUSE_DEPTH) -= 1;
}

/* Pause sprite-slot drawing and updating: raise the draw-pause nesting depth
 * that ResumeSpriteDraw drops again. */
void PauseSpriteDraw(void) {
    extern void *gSpriteSlotManager;

    M2C_FIELD(gSpriteSlotManager, u8 *, SPRITE_SLOT_MGR_DRAW_PAUSE_DEPTH) += 1;
}

/* Whether sprite-slot drawing (and updating) is paused: the pause nesting
 * counter is nonzero. */
u8 IsSpriteDrawPaused(void) {
extern void *gSpriteSlotManager;
return M2C_FIELD(gSpriteSlotManager,u8 *,SPRITE_SLOT_MGR_DRAW_PAUSE_DEPTH)!=0;
}

/* Resume sprite-slot drawing and updating: drop the draw-pause nesting depth
 * that PauseSpriteDraw raised. */
void ResumeSpriteDraw(void) {
    extern void *gSpriteSlotManager;

    M2C_FIELD(gSpriteSlotManager, u8 *, SPRITE_SLOT_MGR_DRAW_PAUSE_DEPTH) -= 1;
}

/* Is screen point (x, y) inside a sprite slot?  A slot flagged always-hit
 * matches any point; otherwise the point must lie in the slot's rectangle. */
s32 SpriteSlotHitTest(void *slot, s32 x, s32 y) {
    s32 SpriteSlotHasFlags(void *, M2C_UNK);
    s16 left;
    s16 top;

    if (SpriteSlotHasFlags(slot, SPRITE_SLOT_FLAG_ALWAYS_HIT) != 0) {
        return 1;
    }
    left = M2C_FIELD(slot, s16 *, SPRITE_SLOT_X);
    if ((x < (s32) left) || ((s32) ((left + M2C_FIELD(slot, s16 *, SPRITE_SLOT_W)) - 1) < x)) {
        return 0;
    }
    top = M2C_FIELD(slot, s16 *, SPRITE_SLOT_Y);
    if ((y < (s32) top) || ((s32) ((top + M2C_FIELD(slot, s16 *, SPRITE_SLOT_H)) - 1) < y)) {
        return 0;
    }
    return 1;
}

/* Give keyboard focus to the touchable sprite slot under the current touch, if
 * the slot may take it: no dialog is up, the touch is down, and the slot is
 * enabled, hit by the touch, not already focused and not disabled.  Returns 1
 * when the slot was focused. */
s32 TryFocusSpriteSlot(void *slot) {
    extern void *gTouchState, *gSpriteSlotManager;
    s32 IsDialogActive(void);
    s32 SpriteSlotHasFlags(void *, M2C_UNK);
    void FocusSpriteSlot(void *);
    u16 touchX = M2C_FIELD(gTouchState, u16 *, TOUCH_CUR_X);
    u16 touchY = M2C_FIELD(gTouchState, u16 *, TOUCH_CUR_Y);

    if (IsDialogActive()) return 0;
    if (!M2C_FIELD(gTouchState, u8 *, TOUCH_ACTIVE)) return 0;
    if (!SpriteSlotHasFlags(slot, SPRITE_SLOT_FLAG_ENABLED)) return 0;
    if (!SpriteSlotHitTest(slot, touchX, touchY)) return 0;
    if (M2C_FIELD(gSpriteSlotManager, void **, SPRITE_SLOT_MGR_FOCUS) == slot) return 0;
    if (SpriteSlotHasFlags(slot, SPRITE_SLOT_FLAG_DISABLED)) return 0;
    FocusSpriteSlot(slot);
    return 1;
}

/* Touch handler for one sprite-button slot.  Its state machine reaches
 * SPRITE_SLOT_PRESSED on a touch that starts inside the slot, becomes
 * SPRITE_SLOT_DRAGGED once the touch is held past TOUCH_DRAG_FRAMES, and returns
 * to idle whenever the finger leaves or lifts.  A release inside the slot that
 * did not drag (and with no dialog up) fires the slot's callback and returns 1. */
s32 HandleSpriteSlotTouch(void *slot) {
extern void *gTouchState;
s32 IsDialogActive(void);s32 SpriteSlotHasFlags(void *,M2C_UNK);
void SetSpriteSlotState(void *,M2C_UNK);void FocusSpriteSlot(void *);
s32 GetSpriteSlotState(void *);s32 SpriteSlotHitTest(void *,s32,s32);
s32 touchX=M2C_FIELD(gTouchState,u16 *,TOUCH_CUR_X),touchY=M2C_FIELD(gTouchState,u16 *,TOUCH_CUR_Y);
s32 touchStartX=M2C_FIELD(gTouchState,u16 *,TOUCH_START_X),touchStartY=M2C_FIELD(gTouchState,u16 *,TOUCH_START_Y);
s32 drag;void (*callback)(void *);
switch(GetSpriteSlotState(slot)){
case SPRITE_SLOT_DRAGGED:
if(!SpriteSlotHitTest(slot,touchX,touchY)){SetSpriteSlotState(slot,SPRITE_SLOT_IDLE);break;}
if(M2C_FIELD(gTouchState,u8 *,TOUCH_RELEASED))SetSpriteSlotState(slot,SPRITE_SLOT_IDLE);
break;
case SPRITE_SLOT_IDLE:
if(M2C_FIELD(gTouchState,u8 *,TOUCH_STARTED)&&SpriteSlotHitTest(slot,touchX,touchY)==1)SetSpriteSlotState(slot,SPRITE_SLOT_PRESSED);
break;
case SPRITE_SLOT_PRESSED:
if(!SpriteSlotHitTest(slot,touchX,touchY)){SetSpriteSlotState(slot,SPRITE_SLOT_IDLE);break;}
if(M2C_FIELD(gTouchState,u8 *,TOUCH_RELEASED)){
SetSpriteSlotState(slot,SPRITE_SLOT_IDLE);
if(SpriteSlotHasFlags(slot,0x400))return 0;
if(IsDialogActive())return 0;
if(SpriteSlotHasFlags(slot,1))FocusSpriteSlot(slot);
if((drag=touchX-touchStartX,drag<0?-drag:drag)>0x10||(drag=touchY-touchStartY,drag<0?-drag:drag)>0x10)return 0;
callback=M2C_FIELD(slot,void (**)(void *),0x2c);
if(callback)callback(slot);
return 1;
}
if(M2C_FIELD(gTouchState,u8 *,TOUCH_ACTIVE)&&M2C_FIELD(gTouchState,u8 *,TOUCH_HOLD_FRAMES)==TOUCH_DRAG_FRAMES)SetSpriteSlotState(slot,SPRITE_SLOT_DRAGGED);
break;
}
return 0;
}

/* Updates animated scrolling/panning state and interpolates position using easing */
void AnimateSpriteSlot(void *context) {
    s32 SpriteSlotHasFlags(void *, s32);
    s16 EaseInterpolate(s32, s16, s16, s32, s32);
    void (*callback)(void *);
    s16 timer;
    u16 duration;

    switch (M2C_FIELD(context, u8 *, 4)) {
    case 0:
        M2C_FIELD(context, u8 *, 4) = 1;
        M2C_FIELD(context, u16 *, 0xE) = 0;
        if (SpriteSlotHasFlags(context, 4) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 6) = (s16)(0 - M2C_FIELD(context, s16 *, 0x18));
        }
        if (SpriteSlotHasFlags(context, 8) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 6) = 0x100;
        }
        if (SpriteSlotHasFlags(context, 0x10) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 8) = (s16)(0 - M2C_FIELD(context, s16 *, 0x1A));
        }
        if (SpriteSlotHasFlags(context, 0x20) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 8) = 0xC0;
        }
        if ((s16)M2C_FIELD(context, u16 *, 0xE) == 0) {
            return;
        }
        break;
    case 3:
        M2C_FIELD(context, u8 *, 4) = 4;
        M2C_FIELD(context, u16 *, 0xE) = 0;
        if (SpriteSlotHasFlags(context, 0x40) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 6) = M2C_FIELD(context, s16 *, 0x14);
            M2C_FIELD(context, s16 *, 8) = M2C_FIELD(context, s16 *, 0x16);
            M2C_FIELD(context, s16 *, 0xA) = (s16)(0 - M2C_FIELD(context, s16 *, 0x18));
            M2C_FIELD(context, s16 *, 0xC) = M2C_FIELD(context, s16 *, 0x16);
        }
        if (SpriteSlotHasFlags(context, 0x80) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 6) = M2C_FIELD(context, s16 *, 0x14);
            M2C_FIELD(context, s16 *, 8) = M2C_FIELD(context, s16 *, 0x16);
            M2C_FIELD(context, s16 *, 0xA) = 0x100;
            M2C_FIELD(context, s16 *, 0xC) = M2C_FIELD(context, s16 *, 0x16);
        }
        if (SpriteSlotHasFlags(context, 0x100) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 6) = M2C_FIELD(context, s16 *, 0x14);
            M2C_FIELD(context, s16 *, 8) = M2C_FIELD(context, s16 *, 0x16);
            M2C_FIELD(context, s16 *, 0xA) = M2C_FIELD(context, s16 *, 0x14);
            M2C_FIELD(context, s16 *, 0xC) = (s16)(0 - M2C_FIELD(context, s16 *, 0x1A));
        }
        if (SpriteSlotHasFlags(context, 0x200) != 0) {
            M2C_FIELD(context, u16 *, 0xE) = M2C_FIELD(context, u16 *, 0x1E);
            M2C_FIELD(context, s16 *, 6) = M2C_FIELD(context, s16 *, 0x14);
            M2C_FIELD(context, s16 *, 8) = M2C_FIELD(context, s16 *, 0x16);
            M2C_FIELD(context, s16 *, 0xA) = M2C_FIELD(context, s16 *, 0x14);
            M2C_FIELD(context, s16 *, 0xC) = 0xC0;
        }
        if ((s16)M2C_FIELD(context, u16 *, 0xE) == 0) {
            return;
        }
        break;
    default:
        break;
    }

    switch (M2C_FIELD(context, u8 *, 4)) {
    case 1:
        timer = (s16)M2C_FIELD(context, u16 *, 0xE);
        if (timer > 0) {
            M2C_FIELD(context, u16 *, 0xE) = (u16)(timer - 1);
        } else {
            M2C_FIELD(context, u16 *, 0xE) = 0;
            M2C_FIELD(context, u8 *, 4) = 2;
        }
        duration = M2C_FIELD(context, u16 *, 0x1E);
        M2C_FIELD(context, s16 *, 0x14) = EaseInterpolate(5, M2C_FIELD(context, s16 *, 6),
            M2C_FIELD(context, s16 *, 0xA), duration - (s16)M2C_FIELD(context, u16 *, 0xE), (s32)duration);
        duration = M2C_FIELD(context, u16 *, 0x1E);
        M2C_FIELD(context, s16 *, 0x16) = EaseInterpolate(5, M2C_FIELD(context, s16 *, 8),
            M2C_FIELD(context, s16 *, 0xC), duration - (s16)M2C_FIELD(context, u16 *, 0xE), (s32)duration);
        return;
    case 4:
        timer = (s16)M2C_FIELD(context, u16 *, 0xE);
        if (timer <= 0) {
            M2C_FIELD(context, u16 *, 0xE) = 0;
            M2C_FIELD(context, u8 *, 4) = 5;
            callback = M2C_FIELD(context, void (**)(void *), 0x38);
            if (callback != NULL) {
                callback(context);
            }
        } else {
            M2C_FIELD(context, u16 *, 0xE) = (u16)(timer - 1);
        }
        duration = M2C_FIELD(context, u16 *, 0x1E);
        M2C_FIELD(context, s16 *, 0x14) = EaseInterpolate(2, M2C_FIELD(context, s16 *, 6),
            M2C_FIELD(context, s16 *, 0xA), duration - (s16)M2C_FIELD(context, u16 *, 0xE), (s32)duration);
        duration = M2C_FIELD(context, u16 *, 0x1E);
        M2C_FIELD(context, s16 *, 0x16) = EaseInterpolate(2, M2C_FIELD(context, s16 *, 8),
            M2C_FIELD(context, s16 *, 0xC), duration - (s16)M2C_FIELD(context, u16 *, 0xE), (s32)duration);
        return;
    }
}

/* Emit the OAM sprite of a touchable slot: its position (clipped to the OAM
   field widths) with the disabled flag, and its tile from the slot's 3D-sprite
   bank plus its priority, into the current 3D sprite engine. */
void DrawSpriteSlotSprite(void *slot) {
M2C_UNK AppendSpriteDescToOam(u16,u16,u16,s32);
s32 GetSpriteDescForSize(s16,s16);
extern u16 **gCur3DSpriteEngine;
u32 tile,prio; s16 w,h; s32 flag;
tile=M2C_FIELD(slot,u16 *,SPRITE_SLOT_TILE); prio=M2C_FIELD(slot,u16 *,SPRITE_SLOT_PRIORITY);
w=M2C_FIELD(slot,s16 *,SPRITE_SLOT_W); h=M2C_FIELD(slot,s16 *,SPRITE_SLOT_H); flag=0;
if(!SpriteSlotHasFlags(slot,2))return;
if(SpriteSlotHasFlags(slot,0x800))flag=0x400;
AppendSpriteDescToOam((u16)(M2C_FIELD(slot,s16 *,SPRITE_SLOT_X)&0x1ff),(u16)((M2C_FIELD(slot,s16 *,SPRITE_SLOT_Y)&0xff)|flag),(u16)((0x3ff&(tile>>((u32)(**gCur3DSpriteEngine<<17)>>30)))|((prio<<28)>>16)),GetSpriteDescForSize(w,h));
}

/* Run the click (A button) callback of the sprite slot `slot`, if it has one. */
void InvokeConfirmCallback(void *slot) {
void (*callback)(void *)=M2C_FIELD(slot,void (**)(void *),SPRITE_SLOT_CLICK_CB);
if(!callback)return;callback(slot);
}

/* Run the focused sprite slot's cancel (B button) callback: the UI's generic
 * "back" action.  Nothing happens while no interactive slot has focus or when
 * the slot set no cancel callback. */
void InvokeCancelCallback(void) {
    s32 IsFocusedSpriteSlotInteractive(void);
    extern void *gSpriteSlotManager;
    void *focusedSlot;
    void (*callback)(void *);

    if (!IsFocusedSpriteSlotInteractive()) return;
    focusedSlot = M2C_FIELD(gSpriteSlotManager, void **, SPRITE_SLOT_MGR_FOCUS);
    callback = M2C_FIELD(focusedSlot, void (**)(void *), SPRITE_SLOT_CANCEL_CB);
    if (!callback) return;
    callback(focusedSlot);
}

/* Run the focus handler of the sprite slot `slot`, if it has one. */
void InvokeSpriteSlotFocusCallback(void *slot) {
void (*callback)(void *)=M2C_FIELD(slot,void (**)(void *),SPRITE_SLOT_FOCUS_CB);
if(!callback)return;callback(slot);
}

/* Whether the point (x, y) lies inside the rectangle at `rect`: its upper-left
 * corner plus its width (at +0x04) and height (at +0x06).  The right and bottom
 * edges are included. */
s32 RectContainsPoint(s32 x, s32 y, void *rect) {
    s16 rectX = M2C_FIELD(rect, s16 *, 0), rectY;

    if (rectX <= x && (rectY = M2C_FIELD(rect, s16 *, 2)) <= y) {
        if (rectX + M2C_FIELD(rect, s16 *, 4) >= x && rectY + M2C_FIELD(rect, s16 *, 6) >= y) return 1;
    }
    return 0;
}

/* Builds the scrolling sprite grid widget in `grid`: a rows x columns raster of
 * cells, each cellWidth x cellHeight pixels, the first at (baseX, baseY), with
 * the cell's tile index running down the columns.  The cell block is allocated
 * and cleared here; the caller sets the item count and fills the cells. */
void *CreateSpriteGrid(void *grid, u8 rows, u8 columns, u8 cellWidth, u8 cellHeight, u8 baseX, u8 baseY) {
void MI_CpuFill8(void *,s32,u32);
void AddSpriteCell(void *,s16,s16,u32,u32,u32,u32);
void *HeapAllocBlock(u32);
extern u32 gSpriteGridVTable[];
s32 cellsSize,cellCount; u8 row; u8 col; u32 rasterRows=rows,leftX=baseX,topY; void *cells;
M2C_FIELD(grid,void **,SPRITE_GRID_VTABLE)=gSpriteGridVTable;
M2C_FIELD(grid,u8 *,SPRITE_GRID_ROWS)=rasterRows;
M2C_FIELD(grid,u8 *,SPRITE_GRID_COLUMNS)=columns;
M2C_FIELD(grid,u8 *,SPRITE_GRID_CELL_WIDTH)=cellWidth;
M2C_FIELD(grid,u8 *,SPRITE_GRID_CELL_HEIGHT)=cellHeight;
M2C_FIELD(grid,s16 *,SPRITE_GRID_SELECTED)=0;
M2C_FIELD(grid,s16 *,SPRITE_GRID_ITEM_COUNT)=0;
M2C_FIELD(grid,s16 *,SPRITE_GRID_SCROLL)=0;
M2C_FIELD(grid,s16 *,14)=-32768;
M2C_FIELD(grid,s16 *,16)=-32768;
cellCount=rasterRows*columns;cellsSize=cellCount*12;
M2C_FIELD(grid,s16 *,SPRITE_GRID_PIXEL_OFFSET)=0;
M2C_FIELD(grid,s16 *,SPRITE_GRID_BASE_X)=leftX;
M2C_FIELD(grid,s16 *,SPRITE_GRID_BASE_Y)=baseY;
M2C_FIELD(grid,u16 *,SPRITE_GRID_CELLS+SPRITE_CELL_LIST_CAPACITY)=cellCount;
M2C_FIELD(grid,u8 *,SPRITE_GRID_CELLS+SPRITE_CELL_LIST_USED)=0;
M2C_FIELD(grid,u32 *,24)=0;
topY=baseY;
M2C_FIELD(grid,u32 *,28)=0;
M2C_FIELD(grid,s8 *,32)=-1;
M2C_FIELD(grid,s8 *,33)=-1;
M2C_FIELD(grid,s8 *,34)=-1;
M2C_FIELD(grid,s8 *,35)=-1;
M2C_FIELD(grid,u8 *,37)=255;
M2C_FIELD(grid,s8 *,36)=-1;
M2C_FIELD(grid,u8 *,38)=0;
M2C_FIELD(grid,u8 *,39)=255;
cells=HeapAllocBlock(cellsSize);M2C_FIELD(grid,void **,SPRITE_GRID_CELLS+SPRITE_CELL_LIST_CELLS)=cells;
MI_CpuFill8(M2C_FIELD(grid,void **,SPRITE_GRID_CELLS+SPRITE_CELL_LIST_CELLS),0,cellsSize);
for(row=0;row<rasterRows;row=(u8)(row+1))for(col=0;col<columns;col++)AddSpriteCell((u8*)grid+SPRITE_GRID_CELLS,(s16)(col*cellWidth+leftX),(s16)(row*cellHeight+topY),cellWidth,cellHeight,(u16)(col+row*columns),14);
return grid;
}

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
u8 ScrollSpriteGridUp(void *grid);

/* Moves one single-column sprite grid one item forward (next column): as many
 * items as fit one page, sliding the item window down a row.  Each step plays
 * the cursor sound; the pixel offset is set to the row delta times the row
 * height.  Returns 1 when the grid moved. */
u8 ScrollSpriteGridPageDown(void *grid);

