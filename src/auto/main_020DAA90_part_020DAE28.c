/* Split from main_020DAA90.c; original range 0x020DAE28–0x020DB1A0. */
#include "common.h"
typedef void DAACC_RET;
typedef void DAE_RET;
static inline u32 DisableUnitListIme(void) { u32 old=*(volatile u16 *)0x04000208; *(volatile u16 *)0x04000208=0; return old; }
static inline u32 RestoreUnitListIme(u32 old) { u16 previous; volatile u16 *reg=(volatile u16 *)0x04000208; previous=*reg; *reg=old; return previous; }

/* Entry thunk: run the scroll effect held in the incoming argument on the main
 * sprite engine, forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollEntry(void);

/* Veneer: run the scroll effect on the main sprite engine, forwarding it
 * unchanged to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollVeneer(void *scrollEffect);

/* UI-mode dispatch thunk: run the scroll effect on the main sprite engine,
 * forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollThunkAlt(void *scrollEffect);

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk5(void);

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk4(void);

#pragma opt_strength_reduction off
DAACC_RET DrawLinkUnitSlotList(void *arg0);
M2C_UNK UpdateSpriteAnimation(s32);
/* Advance the unit-list menu sprite's animation (the sprite animation held at
 * menu+0x68) by one step. */
M2C_UNK UpdateUnitListAnimation(void *menu) {
    return UpdateSpriteAnimation(M2C_FIELD(menu, s32 *, 0x68));
}

#pragma opt_strength_reduction off
/* Draws the unit menu's four unit slots: walks the 60 candidate units, keeps those
 * matching the menu's variant (+0x38) and draws each one's portrait and two-glyph
 * name, then fills the unused rows with the empty-slot name. */
DAE_RET DrawUnitSlotList(void *menu) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    M2C_UNK ClearTileRect(u16 *, s32, s32);
    M2C_UNK DrawGlyphString(u16 *, u32, u32, u32, u16, u16, u32);
    M2C_UNK StringFormat(void *, const char *, ...);
    M2C_UNK DrawTextLine(s32, s32, s32, void *, s32, s32);
    s32 GetBattleSlotSummary(s32);
    s32 GetBattleSlotPlayerType(s32);
    s32 GetMatchPlayerRecordInfo(s32, s32);
    void InitOnlinePlayerRecord(void *);
    s32 GetMatchPlayerName(s32, u8 *, u8 *, void *, s32 *);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    extern s32 gUnitSlotIds[];
    extern s8 data_0212d278[];
    extern s8 data_0212d27c[];
    extern char gUnitListNameFormat[];
    extern u16 data_0212d28c[];
    extern char gUnitListEmptyName[];
    void *savedEngine;
    s32 unit, animValue;
    u16 scroll;
    u8 glyphA, glyphB;
    s32 code;
    s32 x, y, i, z, j;
    s8 nameBuf[16], emptyBuf[16];
    u8 info[108];

    UpdateSpriteAnimation(M2C_FIELD(menu, s32 *, 0x68));
    animValue = GetSpriteAnimValue(M2C_FIELD(menu, s32 *, 0x68));
    SetSpriteSlotScroll(animValue, 0);
    savedEngine = gCur3DSpriteEngine;
    scroll = -animValue;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, 0x3a) = scroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x38) = scroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x40) = 0;
    if (!(M2C_FIELD(menu, u16 *, 0x48) & 2)) {
        M2C_FIELD(menu, s8 *, 0x42) = 0;
        x = (*(s32 *)0x027ffc3c & 1) * 0x180 + 0x124;
        y = 2;
        z = 0x40;
        for (i = 0; i < 60; i++) {
            unit = GetBattleSlotSummary(i);
            if (!unit) continue;
            if (GetBattleSlotPlayerType(unit) != 3) continue;
            if (GetMatchPlayerRecordInfo(unit, 0) != 6) continue;
            InitOnlinePlayerRecord(info);
            if (GetMatchPlayerName(unit, &glyphA, &glyphB, info, &code) != 6) continue;
            if (!(info[0x1a] & 2) || glyphA == glyphB) continue;
            if (M2C_FIELD(menu, s32 *, 0x38) != M2C_FIELD(info, s8 *, 0x28)) continue;
            gUnitSlotIds[M2C_FIELD(menu, s8 *, 0x42)] = i;
            ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 6 + (z << 1)), 20, 2);
            DrawGlyphString((u16 *)info, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(nameBuf, gUnitListNameFormat, data_0212d27c[0], data_0212d278[1] + glyphB, data_0212d27c[0], data_0212d278[1] + glyphA);
            DrawTextLine(26, (s16)y, 1, nameBuf, 0x9000, (u16)(x + 0x28));
            M2C_FIELD(menu, s8 *, 0x42)++;
            x += 0x34;
            z += 0xa0;
            y += 5;
            if (M2C_FIELD(menu, s8 *, 0x42) == 4) break;
        }
        for (j = M2C_FIELD(menu, s8 *, 0x42); j < 4; j++) {
            gUnitSlotIds[j] = -1;
            DrawGlyphString(data_0212d28c, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(emptyBuf, gUnitListEmptyName);
            DrawTextLine(26, (s16)y, 1, emptyBuf, 0x9000, (u16)(x + 0x28));
            x += 0x34;
            y += 5;
        }
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    gCur3DSpriteEngine = savedEngine;
}
/* Veneer: draw the unit-list menu's four unit slots, forwarded unchanged to
 * DrawUnitSlotList. */
void DrawUnitSlotListVeneer(void) {
    ((void (*)())DrawUnitSlotList)();
}

/* Entry thunk: draw the connected players' unit slots for `menu`, forwarded to
 * DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListEntry(void *menu) {
    DAACC_RET DrawLinkUnitSlotList();
    DrawLinkUnitSlotList(menu);
}

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded to DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListThunk2(void *menu) {
    DAACC_RET DrawLinkUnitSlotList();
    DrawLinkUnitSlotList(menu);
}

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationThunk(void *menu) {
    M2C_UNK UpdateUnitListAnimation();
    UpdateUnitListAnimation(menu);
}

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationEntry(void *menu) {
    UpdateUnitListAnimation(menu);
}

/* Thunk: draw the unit-slot list for `menu`, forwarded to DrawUnitSlotList. */
void DrawUnitSlotListThunk(void *menu) {
    DrawUnitSlotList(menu);
}

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer2(void) {
    DrawUnitSlotListVeneer();
}

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * to DrawUnitSlotList. */
void DrawUnitSlotListVeneer5(void) {
    ((void (*)())DrawUnitSlotList)();
}

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer6(void) {
    DrawUnitSlotListVeneer();
}

#pragma opt_propagation off
void DrawLinkPlayerListPanel(void *arg0);
#pragma opt_propagation reset
M2C_UNK DrawOnlinePlayerListPanel(void *arg0);
/* Thunk: draw the online-mode player-list panel, forwarded to
 * DrawOnlinePlayerListPanel. */
void DrawOnlinePlayerListPanelThunkAlt(void);

