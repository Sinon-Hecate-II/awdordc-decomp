/* Split from ov005_022121F8.c; original range 0x022121F8–0x022122E0. */
#include "common.h"
static inline void MarkSpriteEngine(void *engine, u32 mask) {
    M2C_FIELD(engine, u8 *, 0x46) |= mask;
}

/* Page the active history list down by a page: move its first visible row
 * HISTORY_MENU_PAGE_ROWS rows down, stopping at the last full page, and return
 * how far the row moved. */
s16 HistoryPageDown(void) {
    s16 *HistoryTabAt(s8);
    extern void *gHistoryMenu;
    HistoryMenuTab *tab;
    s16 old;
    s32 limit;

    tab = (HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
    old = tab->cursor;
    tab->cursor = old + HISTORY_MENU_PAGE_ROWS;
    limit = tab->count - HISTORY_MENU_PAGE_ROWS;
    if (tab->cursor > limit) tab->cursor = limit;
    return tab->cursor - old;
}

#pragma opt_strength_reduction off
/* Draw one history-list record's rank: three 2x2 cells at the given column,
 * the first `tier` of them filled (tile 0xC4) and the rest empty (0xC8). */
void HistoryMenu_DrawTier(s32 column, s32 tier) {
 M2C_UNK FillTileRect(s32,s32,s32,u16,s32);
 extern void *g3DSpriteEngineMain;
 extern void *gCur3DSpriteEngine;
 void *saved;
 s32 i, x;
 s32 tile;
 saved = gCur3DSpriteEngine;
 gCur3DSpriteEngine = g3DSpriteEngineMain;
 i = 0;
 x = 0x18;
 do {
  if (i < tier) tile = 0xC4; else tile = 0xC8;
  FillTileRect(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24) + x*2 + ((column<<5)*2), 2, 2, (u16)tile, 2);
  i++;
  x += 2;
 } while (i < 3);
 gCur3DSpriteEngine = saved;
}
#pragma opt_strength_reduction reset
void HistoryMenu_DrawPage0Row(s32 arg0, s32 arg1);

void HistoryMenu_DrawPage1Row(s32 arg0,M2C_UNK arg1);

#pragma opt_common_subs on
void HistoryMenu_DrawPage2Row(s32 arg0,s32 arg1);
/* Draw one row of the history list: hand its slot and record index to the row
 * renderer of the active tab (page 0 records, pages 1 and 2 unit lists). */
void HistoryMenu_DrawRow(s32 row, s32 record);

#pragma optimization_level 2
void HistoryMenu_DrawList(s16 arg0);
#pragma push
#pragma opt_strength_reduction off
#pragma opt_dead_code off
void func_ov005_02212b40(void);
#pragma pop
/* Load the history menu's page-0 background: point the file system at
 * /record/history, open historyBG.narc, copy history_main01.sc into the main
 * sprite engine's layer-2 tile buffer and mark that layer dirty. */
void LoadHistoryMenuPage0Bg(void);

/* Load the history menu's page-1 background: point the file system at
 * /record/history, open historyBG.narc, copy history_main02.sc into the main
 * sprite engine's layer-2 tile buffer and mark that layer dirty. */
void LoadHistoryMenuPage1Bg(void);

/* Load the history menu's page-2 background: point the file system at
 * /record/history, open historyBG.narc, copy history_main03.sc into the main
 * sprite engine's layer-2 tile buffer and mark that layer dirty. */
void LoadHistoryMenuPage2Bg(void);

/* Reload the history menu for its current tab (gHistoryMenu +1): load that tab's
 * background page, redraw the list at the tab's scroll position, and refresh the
 * selected record's text. */
void HistoryMenu_RefreshTab(void);

#pragma opt_common_subs off
void func_ov005_02212f54(void);
#pragma opt_common_subs reset
