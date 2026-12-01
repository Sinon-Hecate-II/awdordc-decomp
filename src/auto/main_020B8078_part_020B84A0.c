/* Split from main_020B8078.c; original range 0x020B84A0–0x020B8594. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "map_effect.h"
#include "menu_list.h"

extern M2C_UNK gMenuListRowSlotDef;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineMain;
extern u8 data_02129114[12];
extern u8 data_02129120[16];
extern u8 data_02129130[16];
extern u8 data_02129140[16];

/* Spawns the end-of-battle "map clear" transition for the relevant side: picks the
 * winning, losing or drawn variant, positions the sprite and wires its fade
 * callbacks, then loads the army-specific mapclear0..3 sprite file. */
void SpawnMapClearEffect(void *arg0);

/* Initialise the map-clear banner's fade-in: restart its frame counter and run
 * the fade for four frames. */
void InitMapClearFadeIn(void *effect);

/* Per-frame callback of the map-clear effect that ramps its blend the other way
   from UpdateMapClearFade: it steps the frame counter, sets the 3D sprite bank's
   blend level along the 0 -> 4 easing curve with priority 3 and the attribute
   mode bits cleared, then removes the effect once the duration is over. */
void UpdateMapClearFadeIn(void *effect);

/* Restart the map-clear effect's fade: its frame counter returns to 0 and the
 * fade runs for 2 frames. */
void InitMapClearFade(void *arg0);

/* Per-frame callback of the map-clear effect: step its frame counter, set the 3D
   sprite bank's blend level along the 4 -> 0 easing curve with priority 3 and the
   attribute mode bits cleared, then remove the effect once the duration is over. */
void UpdateMapClearFade(void *effect);

/* True when the menu list's row `row` cannot be picked: either its per-row flag
 * is set or the whole list carries the unavailable mark (both draw it greyed). */
u8 IsListRowUnavailable(M2C_UNK row);

void DrawListRowsAtOffset(s32 arg0, s32 arg1) {
    void DrawTilemapNumber(s32, s32, void *, s32, s32, s32);
    u8 IsListRowUnavailable(s32);
    M2C_UNK DrawLocalizedTextLine(M2C_UNK, s16, M2C_UNK, s32, s32, s32, s32);
    extern M2C_UNK data_02127c0c;
    extern s32 gListRowDrawOffset;
    extern void *g3DSpriteEngineMain;
    extern void *data_027e01d8;
    s32 var_r5;
    u16 var_r4;
    void *temp_r6;

    if (IsListRowUnavailable(arg1) == 0) {
        var_r5 = 0x4100002E;
        var_r4 = 3;
    } else {
        var_r4 = 0;
        var_r5 = *(&data_02127c0c + (arg1 * 8));
    }
    temp_r6 = data_027e01d8;
    data_027e01d8 = g3DSpriteEngineMain;
    DrawTilemapNumber(3, (s16) (arg0 + 5), M2C_FIELD(data_027e01d8, s32 *, 0x24), arg1 + 1, 0, (s32) var_r4);
    DrawLocalizedTextLine(6, (s16) (arg0 + 5), 1, var_r5, 0, (s32) var_r4, (s32) (u16) gListRowDrawOffset);
    data_027e01d8 = temp_r6;
    gListRowDrawOffset += 0x24;
}

/* Redraw the six visible menu-list rows at pixel `offset` of the scroll: clear
 * the row block, draw the rows (seven of them, two rows apart, for an odd
 * offset), then clear the two scroll strips an odd offset leaves empty. */
void RedrawListRows(s32 offset);

/* Move the menu list's window up one row (its first visible row back by one),
 * reporting 1 when it moved and 0 when already at the first row. */
s32 ScrollListUp(void *list);
#pragma optimization_level 4
/* Scroll the menu list up one page: move the first visible row back by a page,
 * clamped at the first row, and return how far it moved (0 when already at the top). */
s16 PageListUp(void *list);

/* Scroll the menu list's window down one row while a row still follows it:
 * advance the first visible row and report 1, or report 0 at the end of the
 * list (the window's last row, firstRow + MENU_LIST_VISIBLE_ROWS - 1, is the
 * list's last row). */
s32 ScrollListDown(void *list);

/* Page the list down: move the window's first visible row down by
 * MENU_LIST_VISIBLE_ROWS, clamped so the window still holds a full page, and
 * return by how many rows the window actually moved. */
s16 PageListDown(void *list);

/* Dismiss the scrollable menu list: play the menu back sound, resume the list's
 * sprite animation, hide the sprite slots it had enabled and close them. */
M2C_UNK CloseMenuList(void);

/* Tail-call thunk: dismiss the scrollable menu list by forwarding to
 * CloseMenuList. */
M2C_UNK CloseMenuListThunk(void);

/* Cancel any active screen transition, then close the menu list. */
void CancelAndCloseMenuList(void);

/* Key handler for the scrollable menu list: up/down move the selected row and
 * scroll the window, a held up/down at either end wraps to the other end, and
 * left/right page the list by six rows.  The focused row is written back to the
 * list and its sprite slot is focused. */
void HandleListCursorInput(u8 *selection);

/* Set the scrollable menu list's selected row from the byte `rowPtr` points at. */
void SetMenuListRow(u8 *rowPtr);

/* Creates the six row sprite slots of the scrollable menu list, stacked
 * MENU_LIST_ROW_SLOT_STEP pixels apart from y MENU_LIST_ROW_SLOT_Y, and focuses
 * the first row. */
void CreateMenuListRowSlots(void);

#pragma optimization_level 2
/* Returns the active instance registered under gMenuListClass. */
void *GetMenuList(void);

/* Initializes the shop menu and its UI elements */
void func_020b8970(void *arg0);

#pragma optimization_level 4
