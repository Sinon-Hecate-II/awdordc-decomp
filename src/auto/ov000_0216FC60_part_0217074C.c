/* Split from ov000_0216FC60.c; original range 0x0217074C–0x021707D8. */
#include "common.h"
#include "sound.h"
#include "ds3dsprite.h"

extern u8 gScrollListTabDesc0[40];
extern u8 gScrollListTabDesc1[40];
extern u8 gScrollListTabDesc2[40];
extern u8 gScrollListTabDesc3[40];
extern u8 gScrollListRowDesc[40];

/* Handle a click on one of the unit list's four tab buttons: the button's slot
 * id (SCROLL_LIST_TAB_ID) selects the tab, then the list is rebuilt for it and
 * its tabs and rows are redrawn. */
void ScrollListSelectTab(u8 *selectedButton);

void ScrollListNavigate(u8 *selection);

/* Menu callback: play the sound for a changed or chosen list entry. */
void PlayMenuSelectSound(void);

/* Create the unit list's four tab buttons and a highlight button for every visible
 * row (at most six), then select the first row. */
void ScrollListCreateButtons(void);

/* The unit-list menu object the game keeps (singleton of gScrollListClass), or
 * NULL when that menu is not open. */
void *GetScrollList(void);

#pragma push
#pragma opt_propagation off
#pragma opt_scheduling off
void func_ov000_02170110(void *arg0);
#pragma pop
void func_ov000_021703e8(void *arg0);

#pragma opt_common_subs off
/* Close the unit-list menu: free its sorted row buffer, clear the two 3D sprite
 * layers it used, mark them dirty and redraw the map view. */
void ScrollListClose(void) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK RefreshMapView();
    M2C_UNK HeapFreeBlock(s32);
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK gUnitListRows;
    void *savedEngine;
    void *mainEngine;
    s32 rowsBuffer;

    savedEngine = gCur3DSpriteEngine;
    mainEngine = *(void *volatile *)&g3DSpriteEngineMain;
    rowsBuffer = M2C_FIELD(&gUnitListRows, s32 *, UNIT_LIST_ROWS_PTR);
    gCur3DSpriteEngine = mainEngine;
    HeapFreeBlock(rowsBuffer);
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(2);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER1;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_LAYER2;
    RefreshMapView();
    gCur3DSpriteEngine = savedEngine;
}
#pragma opt_common_subs reset
/* Open the unit-list menu: its class takes a hold on the map view, builds and
 * draws the list, scrolls it while open, and on close releases the hold and steps
 * the cursor to the selected unit. */
void ScrollListOpen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gScrollListClass;
    CreateSpriteFromClass(&gScrollListClass, DS3D_SPRITE_DEFAULT_LAYER);
}

