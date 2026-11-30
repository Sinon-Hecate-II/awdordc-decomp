/* 13 functions from 0x022121F8 to 0x022131F8 (ov005), found by ds-decomp. */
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
void HistoryMenu_DrawPage0Row(s32 arg0, s32 arg1) {
    void *GetRecordDefinition(M2C_UNK);
    u32 GetRecordValue(M2C_UNK, M2C_UNK);
    s32 GetRecordTier(M2C_UNK, M2C_UNK);
    s32 IsRecordValueUnset(M2C_UNK, M2C_UNK);
    M2C_UNK DrawLocalizedText(M2C_UNK, s16, M2C_UNK, s32, s32, s32);
    M2C_UNK DrawLocalizedTextLine(M2C_UNK, s16, M2C_UNK, M2C_UNK, s32, s32, s32);
    M2C_UNK DrawNumber(M2C_UNK, s16, M2C_UNK, u32, s32, s32);
    void DrawTextLine(s32, s16, s32, const u8 *, s32, s32);
    void HistoryMenu_DrawTier(s32, s32);
    void StringFormat(u8 *, const u8 *, ...);
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    extern void *gHistoryMenu;
    extern const u8 data_ov005_02220274[];
    extern const u8 data_ov005_02220278[];
    extern const u8 data_ov005_02220280[];
    extern const u8 data_ov005_02220284[];
    void *p;
    u32 money;
    s32 status;
    s32 y;
    void *saved;
    u8 buf[24];
    u8 first[2], second[2];

    p = GetRecordDefinition(0);
    money = GetRecordValue(0, arg1);
    status = GetRecordTier(0, arg1);
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    y = 0x144 + (arg0 + 1) * 0x2E;
    if (IsRecordValueUnset(0, arg1) == 0) {
        DrawLocalizedText(2, (s16)(arg0 + 5), 1, M2C_FIELD(p, s32 *, 0), 0x1000, (u16)y);
        if (M2C_FIELD(p, u16 *, 0x4) == 0) {
            DrawNumber(0x10, (s16)(arg0 + 5), 1, M2C_FIELD(gHistoryMenu, s32 *, 0x4), 0x1000, (u16)(y + 0x1E));
            DrawTextLine(0x11, (s16)(arg0 + 5), 1, data_ov005_02220274, 0x1000, (u16)(y + 0x24));
            StringFormat(buf, data_ov005_02220278, M2C_FIELD(gHistoryMenu, s32 *, 0x8));
            {
                u8 a = buf[0], b = buf[1];
                first[1] = 0;
                first[0] = a;
                second[1] = 0;
                second[0] = b;
            }
            DrawTextLine(0x12, (s16)(arg0 + 5), 1, first, 0x1000, (u16)(y + 0x26));
            DrawTextLine(0x13, (s16)(arg0 + 5), 1, second, 0x1000, (u16)(y + 0x28));
            DrawTextLine(0x14, (s16)(arg0 + 5), 1, data_ov005_02220280, 0x1000, (u16)(y + 0x2A));
            StringFormat(buf, data_ov005_02220284, M2C_FIELD(gHistoryMenu, s32 *, 0xC));
            {
                u8 a = buf[0], b = buf[1];
                first[0] = a;
                second[0] = b;
                second[1] = first[1] = 0;
            }
            DrawTextLine(0x15, (s16)(arg0 + 5), 1, first, 0x1000, (u16)(y + 0x2C));
            DrawTextLine(0x16, (s16)(arg0 + 5), 1, second, 0x1000, (u16)(y + 0x2E));
        } else {
            if (money > 0x5F5E0FFU) money = 0x5F5E0FF;
            DrawNumber(0x16, (s16)(arg0 + 5), 1, money, 0x1000, (u16)(y + 0x1E));
        }
    } else {
        DrawLocalizedTextLine(2, (s16)(arg0 + 5), 1, 0x45000000, 0x1000, 3, (u16)y);
    }
    HistoryMenu_DrawTier(arg0 + 5, status);
    gCur3DSpriteEngine = saved;
}

void HistoryMenu_DrawPage1Row(s32 arg0,M2C_UNK arg1) {
M2C_UNK FillTileRect(s32,s32,s32,u16,s32);
M2C_UNK DrawLocalizedText(M2C_UNK,s16,M2C_UNK,s32,s32,s32);
M2C_UNK DrawLocalizedTextLine(M2C_UNK,s16,M2C_UNK,M2C_UNK,s32,s32,s32);
M2C_UNK DrawNumber(M2C_UNK,s16,M2C_UNK,u32,s32,s32);
s32 GetUnitVariantIndex(u16,M2C_UNK);
void *GetRecordDefinition(M2C_UNK);
u32 GetRecordValue(M2C_UNK,M2C_UNK);
s32 GetRecordTier(M2C_UNK,M2C_UNK);
s32 IsRecordValueUnset(M2C_UNK,M2C_UNK);
extern void *g3DSpriteEngineMain,*gCur3DSpriteEngine;
void *p;u32 money;s32 t,last;u32 saved;
p=GetRecordDefinition(1);money=GetRecordValue(1,arg1);t=GetRecordTier(1,arg1);
last=arg1;arg1=(arg0+1)*46+0x144;saved=(u32)gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
if(IsRecordValueUnset(1,last)==0){
FillTileRect(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x24)+4+((arg0+5)<<6),2,2,(u16)(GetUnitVariantIndex(M2C_FIELD(p,u16 *,4),0)*4+0xcc),3);
DrawLocalizedText(4,(s16)(arg0+5),1,M2C_FIELD(p,s32 *,0),0x1000,(u16)arg1);
if(money>0x5f5e0ffU)money=0x5f5e0ff;
DrawNumber(22,(s16)(arg0+5),1,money,0x1000,(u16)(arg1+30));
}else DrawLocalizedTextLine(2,(s16)(arg0+5),1,0x45000000,0x1000,3,(u16)arg1);
HistoryMenu_DrawTier(arg0+5,t);gCur3DSpriteEngine=(void *)saved;
}

#pragma opt_common_subs on
void HistoryMenu_DrawPage2Row(s32 arg0,s32 arg1){
M2C_UNK FillTileRect(s32,s32,s32,u16,s32);
M2C_UNK DrawLocalizedText(s32,s16,s32,s32,s32,s32);
M2C_UNK DrawLocalizedTextLine(s32,s16,s32,s32,s32,s32,s32);
M2C_UNK DrawNumber(s32,s16,s32,u32,s32,s32);
s32 GetUnitVariantIndex(u16,s32);
void *GetRecordDefinition(s32);
u32 GetRecordValue(s32,s32);s32 GetRecordTier(s32,s32);s32 IsRecordValueUnset(s32,s32);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
void *p;u32 value;register s32 status,position;void *saved;
p=GetRecordDefinition(2);value=GetRecordValue(2,arg1);status=GetRecordTier(2,arg1);
{ s32 index=arg1;
position=(arg0+1)*46+0x144;
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
if(!IsRecordValueUnset(2,index)){
FillTileRect(M2C_FIELD(gCur3DSpriteEngine,s32 *,36)+4+((arg0+5)<<6),2,2,(u16)(GetUnitVariantIndex(M2C_FIELD(p,u16 *,4),1)*4+0xcc),6);
DrawLocalizedText(4,(s16)(arg0+5),1,M2C_FIELD(p,s32 *,0),4096,(u16)position);
if(value>99999999U)value=99999999;
DrawNumber(22,(s16)(arg0+5),1,value,4096,(u16)(position+30));
}else DrawLocalizedTextLine(2,(s16)(arg0+5),1,0x45000000,4096,3,(u16)position);
HistoryMenu_DrawTier(arg0+5,status);gCur3DSpriteEngine=saved;
}}
/* Draw one row of the history list: hand its slot and record index to the row
 * renderer of the active tab (page 0 records, pages 1 and 2 unit lists). */
void HistoryMenu_DrawRow(s32 row, s32 record) {
    void HistoryMenu_DrawPage0Row(s32, s32);
    void HistoryMenu_DrawPage1Row(s32, s32);
    void HistoryMenu_DrawPage2Row(s32, s32);
    extern void *gHistoryMenu;
    switch (((HistoryMenu *)gHistoryMenu)->tab) {
    case 0: HistoryMenu_DrawPage0Row(row, record); return;
    case 1: HistoryMenu_DrawPage1Row(row, record); return;
    case 2: HistoryMenu_DrawPage2Row(row, record); return;
    }
}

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
