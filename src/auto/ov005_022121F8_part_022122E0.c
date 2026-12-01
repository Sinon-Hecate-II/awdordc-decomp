/* Split from ov005_022121F8.c; original range 0x022122E0–0x02212944. */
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
