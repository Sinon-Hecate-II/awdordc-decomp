/* Split from ov005_022121F8.c; original range 0x0221298C–0x02212DB8. */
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
void HistoryMenu_DrawList(s16 arg0) {
s16 *HistoryTabAt(s8);
void HistoryMenu_DrawRow(s32,s32);
void ClearTileRect(void *,s32,s32);
void DrawTilemapNumber(s32,s16,void *,s32,s32,s32);
void DrawTextToTilemap(s32,s16,void *,s32,s32,s32);
s32 GetValueSeparatorText(void);
extern void *gHistoryMenu;
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
s16 *p;
void *saved;
s32 a,f,b,e,c,d;
s32 value;
p=HistoryTabAt(M2C_FIELD(gHistoryMenu,s8 *,1));
saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
ClearTileRect((u8 *)M2C_FIELD(g3DSpriteEngineMain,void **,0x24)+0x140,0x20,0xe);
if(arg0&1){
a=0;
b=arg0>>1;
c=-1;
do{HistoryMenu_DrawRow(c,b);a++;b++;c+=2;}while(a<8);
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x100,0x20,1);
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0x4c0,0x20,1);
}else{
d=0;
e=0;
f=arg0>>1;
do{HistoryMenu_DrawRow(e,f);d++;f++;e+=2;}while(d<7);
ClearTileRect((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x24)+0xf4,6,2);
}
DrawTilemapNumber(0x1b,3,M2C_FIELD(gCur3DSpriteEngine,void **,0x24),M2C_FIELD(p,s16 *,6),0x1000,0);
value=GetValueSeparatorText();
DrawTextToTilemap(0x1c,3,M2C_FIELD(gCur3DSpriteEngine,void **,0x24),value,0x1000,0);
DrawTilemapNumber(0x1e,3,M2C_FIELD(gCur3DSpriteEngine,void **,0x24),M2C_FIELD(p,s16 *,8),0x1000,0);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
gCur3DSpriteEngine=saved;
}
#pragma push
#pragma opt_strength_reduction off
#pragma opt_dead_code off
void func_ov005_02212b40(void){
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub,*gHistoryMenu;
extern u8 data_ov005_0222028c[],data_ov005_0222029c[];
void *HeapAllocBlock(s32);
void *saved,*buffer;
s32 i,j;
void *tile;
s32 offset,row;
saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineSub;
buffer=HeapAllocBlock(512);
Clear3DSpriteLayerSub(0);
OpenNarcArchive(data_ov005_0222028c);
LoadNarcFileDecompressedAndDrawTilemapBlock(data_ov005_0222029c,buffer,0,0);
CloseNarcArchive();
i=0;offset=0;
do{
if(M2C_FIELD((u8 *)gHistoryMenu+i,u8 *,0x40)){
tile=(u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0x20)+offset*2+0x340;
CopyTileRect(tile,4,8,(u8 *)buffer+offset*2);
j=0;row=0;
do{
OffsetTileIndices((u8 *)tile+row*2,8,1);
row+=32;j++;
}while(j<8);
SetTileRectPalette(tile,4,8,(u16)(i+1));
}
i++;offset+=4;
}while(i<8);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
HeapFreeBlock(buffer);
Clear3DSpriteLayerSub(1);
DrawTilemapNumber(26,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24),M2C_FIELD(gHistoryMenu,u16 *,0x2e),0x9000,0);
DrawTextToTilemap(27,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24),GetValueSeparatorText(),0x9000,0);
DrawTilemapNumber(30,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24),M2C_FIELD(gHistoryMenu,u16 *,0x30),0x9000,0);
ClearTextBitmap((u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0x1c)+0x1480,0x60);
RenderLocalizedTextToTiles((u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0x1c)+0x1480,M2C_FIELD(gHistoryMenu,s32 *,0x34));
ClearTextBitmap((u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0x1c)+0x1780,0x60);
RenderLocalizedTextToTiles((u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0x1c)+0x1780,M2C_FIELD(gHistoryMenu,s32 *,0x38));
LoadRankIconGraphics(M2C_FIELD(gHistoryMenu,s8 *,0x32),0x1a80,9);
M2C_FIELD(g3DSpriteEngineSub,u8 *,0x46)|=2;
gCur3DSpriteEngine=saved;
}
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
