/* Split from ov005_022121F8.c; original range 0x02212F54–0x022131F8. */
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
void func_ov005_02212f54(void) {
s16 *HistoryTabAt(s8);s32 FX_Div(s32,s32);
void DrawFrameBorder(s16,s16,s16,s16,s32,s32,s32);
void AddSprite(u16,u16,u16,void *,s32);
void *GetLocalizedText(s32);s32 MeasureStringWidth(void *);
void DrawTileRow(u16,s16,s32,u16,s32);
void AddSprite32x16(u16,u16,u16,s32);
extern void *gHistoryMenu,*gCur3DSpriteEngine,*g3DSpriteEngineMain,*g3DSpriteEngineSub;
extern u8 gSpriteDesc16x16[];
s16 *p;void *saved;s32 total,amount,ratio,left,height,width;u16 attr; s32 text;
p=HistoryTabAt(M2C_FIELD(gHistoryMenu,s8 *,1));
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
total=p[4]<<12;amount=p[1]<<12;
ratio=FX_Div(0x73000,total);
left=(s32)(((s64)ratio*(u64)0x7000+0x800)>>12);
height=FX_Div(0x73000-left,total-0x7000);
height=(s32)(((s64)height*amount+0x800)>>12);
width=left>>12;if(width>115)width=115;else if(width<1)width=1;
attr=(u16)(((0x140 >> ((u32)(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&0x3ff)|0x6000);
DrawFrameBorder(248,(s16)((height>>12)+40),2,(s16)width,attr,0,2);
gCur3DSpriteEngine=g3DSpriteEngineSub;
AddSprite(174,9,(u16)(((0xa0 >> ((u32)(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&0x3ff)|0x8000),gSpriteDesc16x16,0);
text=MeasureStringWidth(GetLocalizedText(M2C_FIELD(gHistoryMenu,s32 *,0x34)));
DrawTileRow((u16)((252-text)&511),30,96,(u16)(((0xa4 >> ((u32)(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&0x3ff)|0x2000),0);
text=MeasureStringWidth(GetLocalizedText(M2C_FIELD(gHistoryMenu,s32 *,0x38)));
DrawTileRow((u16)((252-text)&511),54,96,(u16)(((0xbc >> ((u32)(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&0x3ff)|0x2000),0);
AddSprite32x16(220,78,(u16)(((0xd4 >> ((u32)(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0)<<17)>>30))&0x3ff)|0x9000),0);
gCur3DSpriteEngine=saved;
}
#pragma opt_common_subs reset
