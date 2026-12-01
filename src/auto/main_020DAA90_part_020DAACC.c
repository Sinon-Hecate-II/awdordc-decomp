/* Split from main_020DAA90.c; original range 0x020DAACC–0x020DAE28. */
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
DAACC_RET DrawLinkUnitSlotList(void *arg0) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    M2C_UNK ClearTileRect(u16 *, s32, s32);
    M2C_UNK DrawGlyphString(u16 *, u32, u32, u32, u16, u16, u32);
    M2C_UNK StringFormat(void *, const char *, ...);
    M2C_UNK DrawTextLine(s32, s32, s32, void *, s32, s32);
    s32 GetLinkPlayerUnit(s32);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    extern s32 gUnitSlotIds[];
    extern s8 data_0212d244[];
    extern s8 data_0212d248[];
    extern char data_0212d24c[];
    extern u16 data_0212d258[];
    extern char data_0212d270[];
    void *saved;
    void *unit;
    s32 temp_r0;
    u16 temp_r3;
    volatile u32 ime;
    u8 v6b;
    u8 v6c;
    s32 x;
    s32 y;
    s32 i;
    s32 z;
    s32 j;
    s8 buf2[16];
    s8 buf[16];

    UpdateSpriteAnimation(M2C_FIELD(arg0, s32 *, 0x68));
    temp_r0 = GetSpriteAnimValue(M2C_FIELD(arg0, s32 *, 0x68));
    SetSpriteSlotScroll(temp_r0, 0);
    saved = gCur3DSpriteEngine;
    temp_r3 = 0 - temp_r0;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, 0x3A) = temp_r3;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x42) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, 0x38) = temp_r3;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, 0x40) = 0;

    if (!(M2C_FIELD(arg0, u16 *, 0x48) & 2)) {
        M2C_FIELD(arg0, s8 *, 0x42) = 0;
        x = (*(s32 *)0x027ffc3c & 1) * 0x180 + 0x124;
        y = 2;
        z = 0x40;
        for (i = 0; i < 4; i++) {
            ime = *(volatile u16 *)0x04000208;
            *(volatile u16 *)0x04000208 = 0;
            unit = (void *)GetLinkPlayerUnit(i);
            if (unit == NULL) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (M2C_FIELD(unit, u8 *, 0x4A) != 0x60) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (!(M2C_FIELD(unit, u8 *, 0x4B) & 1)) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (!(M2C_FIELD(unit, u8 *, 0x66) & 2)) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            if (M2C_FIELD(arg0, s32 *, 0x38) != (s8)M2C_FIELD(unit, s8 *, 0x6D)) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                continue;
            }
            gUnitSlotIds[(s8)M2C_FIELD(arg0, s8 *, 0x42)] = i;
            v6b = M2C_FIELD(unit, u8 *, 0x6B);
            v6c = M2C_FIELD(unit, u8 *, 0x6C);
            ClearTileRect((u16 *)(M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24) + 6 + (z << 1)), 0x14, 2);
            DrawGlyphString((u16 *)((u8 *)unit + 0x50), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(buf2, data_0212d24c, data_0212d248[0], data_0212d244[1] + v6b, data_0212d248[0], data_0212d244[1] + v6c);
            DrawTextLine(0x1A, (s16)y, 1, buf2, 0x9000, (u16)(x + 0x28));
            M2C_FIELD(arg0, s8 *, 0x42)++;
            x += 0x34;
            z += 0xA0;
            y += 5;
            if (M2C_FIELD(arg0, s8 *, 0x42) == 4) {
                (void)*(volatile u16 *)0x04000208;
                *(volatile u16 *)0x04000208 = ime;
                break;
            }
            (void)*(volatile u16 *)0x04000208;
            *(volatile u16 *)0x04000208 = ime;
        }
        for (j = M2C_FIELD(arg0, s8 *, 0x42); j < 4; j++) {
            gUnitSlotIds[j] = -1;
            DrawGlyphString(data_0212d258, M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x10), M2C_FIELD(gCur3DSpriteEngine, u32 *, 0x24), 9, 3, (u16)y, x);
            StringFormat(buf, data_0212d270);
            DrawTextLine(0x1A, (s16)y, 1, buf, 0x9000, (u16)(x + 0x28));
            x += 0x34;
            y += 5;
        }
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    gCur3DSpriteEngine = saved;
    return;
}
M2C_UNK UpdateSpriteAnimation(s32);
/* Advance the unit-list menu sprite's animation (the sprite animation held at
 * menu+0x68) by one step. */
M2C_UNK UpdateUnitListAnimation(void *menu);

#pragma opt_strength_reduction off
/* Draws the unit menu's four unit slots: walks the 60 candidate units, keeps those
 * matching the menu's variant (+0x38) and draws each one's portrait and two-glyph
 * name, then fills the unused rows with the empty-slot name. */
DAE_RET DrawUnitSlotList(void *menu);
/* Veneer: draw the unit-list menu's four unit slots, forwarded unchanged to
 * DrawUnitSlotList. */
void DrawUnitSlotListVeneer(void);

/* Entry thunk: draw the connected players' unit slots for `menu`, forwarded to
 * DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListEntry(void *menu);

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded to DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListThunk2(void *menu);

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationThunk(void *menu);

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationEntry(void *menu);

/* Thunk: draw the unit-slot list for `menu`, forwarded to DrawUnitSlotList. */
void DrawUnitSlotListThunk(void *menu);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer2(void);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * to DrawUnitSlotList. */
void DrawUnitSlotListVeneer5(void);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer6(void);

#pragma opt_propagation off
void DrawLinkPlayerListPanel(void *arg0);
#pragma opt_propagation reset
M2C_UNK DrawOnlinePlayerListPanel(void *arg0);
/* Thunk: draw the online-mode player-list panel, forwarded to
 * DrawOnlinePlayerListPanel. */
void DrawOnlinePlayerListPanelThunkAlt(void);

