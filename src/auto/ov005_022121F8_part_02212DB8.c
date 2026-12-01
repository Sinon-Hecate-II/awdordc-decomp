/* Split from ov005_022121F8.c; original range 0x02212DB8–0x02212F54. */
#include "common.h"
static inline void MarkSpriteEngine(void *engine, u32 mask) {
    M2C_FIELD(engine, u8 *, 0x46) |= mask;
}

/* Page the active history list down by a page: move its first visible row
 * HISTORY_MENU_PAGE_ROWS rows down, stopping at the last full page, and return
 * how far the row moved. */
s16 HistoryPageDown(void);

#pragma opt_strength_reduction off
/* Draw one history-list record's rank: three 2x2 cells at the given column,
 * the first `tier` of them filled (tile 0xC4) and the rest empty (0xC8). */
void HistoryMenu_DrawTier(s32 column, s32 tier);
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
void LoadHistoryMenuPage0Bg(void) {
 M2C_UNK SetFileDirectory(M2C_UNK *);
 M2C_UNK OpenNarcArchive();
 M2C_UNK CloseNarcArchive();
 M2C_UNK LoadNarcFileDecompressedAndDrawTilemapBlock(s32,s32,s32,s32);
 s32 GetLocalizedFileName(M2C_UNK *);
 extern void *g3DSpriteEngineMain;
 extern void *gCur3DSpriteEngine;
 extern M2C_UNK gHistoryMenuDir, gHistoryMenuArchive, gHistoryMenuPage0Sc;
 SetFileDirectory(&gHistoryMenuDir);
 GetLocalizedFileName(&gHistoryMenuArchive);
 OpenNarcArchive();
 LoadNarcFileDecompressedAndDrawTilemapBlock(GetLocalizedFileName(&gHistoryMenuPage0Sc),M2C_FIELD(g3DSpriteEngineMain,s32 *,0x28),0,0);
 CloseNarcArchive();
 M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46) |= 4;
}

/* Load the history menu's page-1 background: point the file system at
 * /record/history, open historyBG.narc, copy history_main02.sc into the main
 * sprite engine's layer-2 tile buffer and mark that layer dirty. */
void LoadHistoryMenuPage1Bg(void) {
 M2C_UNK SetFileDirectory(M2C_UNK *);
 M2C_UNK OpenNarcArchive();
 M2C_UNK CloseNarcArchive();
 M2C_UNK LoadNarcFileDecompressedAndDrawTilemapBlock(s32,s32,s32,s32);
 s32 GetLocalizedFileName(M2C_UNK *);
 extern void *g3DSpriteEngineMain;
 extern void *gCur3DSpriteEngine;
 extern M2C_UNK gHistoryMenuPage1Dir, gHistoryMenuPage1Archive, gHistoryMenuPage1Sc;
 SetFileDirectory(&gHistoryMenuPage1Dir);
 GetLocalizedFileName(&gHistoryMenuPage1Archive);
 OpenNarcArchive();
 LoadNarcFileDecompressedAndDrawTilemapBlock(GetLocalizedFileName(&gHistoryMenuPage1Sc),M2C_FIELD(g3DSpriteEngineMain,s32 *,0x28),0,0);
 CloseNarcArchive();
 M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46) |= 4;
}

/* Load the history menu's page-2 background: point the file system at
 * /record/history, open historyBG.narc, copy history_main03.sc into the main
 * sprite engine's layer-2 tile buffer and mark that layer dirty. */
void LoadHistoryMenuPage2Bg(void) {
 M2C_UNK SetFileDirectory(M2C_UNK *);
 M2C_UNK OpenNarcArchive();
 M2C_UNK CloseNarcArchive();
 M2C_UNK LoadNarcFileDecompressedAndDrawTilemapBlock(s32,s32,s32,s32);
 s32 GetLocalizedFileName(M2C_UNK *);
 extern void *g3DSpriteEngineMain;
 extern void *gCur3DSpriteEngine;
 extern M2C_UNK gHistoryMenuPage2Dir, gHistoryMenuPage2Archive, gHistoryMenuPage2Sc;
 SetFileDirectory(&gHistoryMenuPage2Dir);
 GetLocalizedFileName(&gHistoryMenuPage2Archive);
 OpenNarcArchive();
 LoadNarcFileDecompressedAndDrawTilemapBlock(GetLocalizedFileName(&gHistoryMenuPage2Sc),M2C_FIELD(g3DSpriteEngineMain,s32 *,0x28),0,0);
 CloseNarcArchive();
 M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46) |= 4;
}

/* Reload the history menu for its current tab (gHistoryMenu +1): load that tab's
 * background page, redraw the list at the tab's scroll position, and refresh the
 * selected record's text. */
void HistoryMenu_RefreshTab(void) {
    s16 *HistoryTabAt(s8);
    M2C_UNK HistoryMenu_SetRecordText();

    void LoadHistoryMenuPage0Bg();
    void LoadHistoryMenuPage1Bg();
    void LoadHistoryMenuPage2Bg();
    extern void *gHistoryMenu;
    s8 tabIndex;

    tabIndex = M2C_FIELD(gHistoryMenu, s8 *, 1);
    switch (tabIndex) {                             /* irregular */
    case 0:
        LoadHistoryMenuPage0Bg();
        break;
    case 1:
        LoadHistoryMenuPage1Bg();
        break;
    case 2:
        LoadHistoryMenuPage2Bg();
        break;
    }
    HistoryMenu_DrawList(*HistoryTabAt(M2C_FIELD(gHistoryMenu, s8 *, 1)));
    HistoryMenu_SetRecordText();
}

#pragma opt_common_subs off
void func_ov005_02212f54(void);
#pragma opt_common_subs reset
