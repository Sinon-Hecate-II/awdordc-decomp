/* Split from ov000_0216ECC8.c; original range 0x0216F8C4–0x0216FC60. */
#include "common.h"
#include "battle_map.h"
#include "ov000_unit_entry.h"
#include "sound.h"
typedef struct {u16 hp:7;u16 ammo:4;u16 flags:5;} DisplayHealth;
typedef struct {u8 fuel:7;u8 flag:1;} DisplayFuel;
extern void **gCurrentMap;
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
extern s32 gUnitListRows;
extern u32 gUnitKindStats[];
extern u8 gUnitKindMaxFuel[],gUnitKindMaxAmmo[],gUnitKindInfiniteAmmo[];
int GetUnitListStatusGlyph(void);int GetUnitRelationMarkers2(void);int GetUnitRelationMarkers3(void);int GetUnitRelationMarkers4(void);int GetValueSeparatorText(void);int GetInfiniteAmmoText(void);
void DrawTilemapNumber(s16,s16,void *,int,int,int);
void DrawTextToTilemap(s16,s16,void *,int,int,int);
void WriteUnitKindTileQuad(void *,u16,u16,int,u16,u8,u8);
void DrawLocalizedTextLine(s16,s16,int,u32,int,int,u16);
int Divide(int,int);int GetLocalizedText(u32);int MeasureStringWidth(int);
void DrawLocalizedTextToTilemap(s16,s16,void *,u32,int,int);

/* Switch gCur3DSpriteEngine to g3DSpriteEngineMain and rebuild its display lists; bit 0 of mode selects one of two layouts. */
void ScrollListRebuild(s32 mode,s32 reverse);

#pragma push
#pragma opt_strength_reduction off
s32 func_ov000_0216f1b4(s32 arg0);
#pragma pop
void func_ov000_0216f3d0(s32 row,s32 index);
/* Redraw the main-engine scroll list. Mode bit 0 selects a partially scrolled seven-row layout; otherwise draw six complete rows. Restore the previously selected graphics engine. */
void ScrollListDrawRows(s32 mode) {
    M2C_UNK ClearTileRect(s32, M2C_UNK, M2C_UNK);
    void func_ov000_0216f3d0(s32, s32);
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    s32 var_r5;
    s32 var_r5_2;
    s32 var_r6;
    s32 var_r6_2;
    s32 var_r7;
    s32 var_r7_2;
    void *savedPtr;

    savedPtr = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    ClearTileRect(M2C_FIELD(g3DSpriteEngineMain, s32 *, 0x24) + 0x140, 0x20, 0xC);
    if (mode & 1) {
        var_r6 = 0;
        var_r5 = mode >> 1;
        var_r7 = -1;
        do {
            func_ov000_0216f3d0(var_r7, var_r5);
            var_r6 += 1;
            var_r5 += 1;
            var_r7 += 2;
        } while (var_r6 < 7);
        ClearTileRect(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24) + 0x100, 0x20, 1);
        ClearTileRect(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24) + 0x440, 0x20, 1);
    } else {
        var_r7_2 = 0;
        var_r6_2 = 0;
        var_r5_2 = mode >> 1;
        do {
            func_ov000_0216f3d0(var_r6_2, var_r5_2);
            var_r7_2 += 1;
            var_r5_2 += 1;
            var_r6_2 += 2;
        } while (var_r7_2 < 6);
    }
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
    gCur3DSpriteEngine = savedPtr;
}

/* Load the sprite sheet of the unit list's selected sort tab: open the
 * unitlist.narc archive under /info/unitlist, load that tab's .sc screen data
 * into the main 3D sprite engine and mark its graphics dirty. */
void ScrollListDrawTabs(ScrollList *list) {
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineMain;
    extern M2C_UNK sUnitListDir, sUnitListNarcFile, sUnitListUnitScFile, sUnitListHpScFile, sUnitListFuelScFile, sUnitListBulletScFile;
    s32 GetLocalizedFileName(void *);
    void LoadNarcFileDecompressed(s32, s32);
    void AddTileRectPalette(s32, s32, s32, s32);
    void *saved = gCur3DSpriteEngine;

    gCur3DSpriteEngine = g3DSpriteEngineMain;
    SetFileDirectory(&sUnitListDir);
    GetLocalizedFileName(&sUnitListNarcFile);
    OpenNarcArchive();
    switch (list->tab) {
    case 0: LoadNarcFileDecompressed(GetLocalizedFileName(&sUnitListUnitScFile), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28)); break;
    case 1: LoadNarcFileDecompressed(GetLocalizedFileName(&sUnitListHpScFile), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28)); break;
    case 2: LoadNarcFileDecompressed(GetLocalizedFileName(&sUnitListFuelScFile), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28)); break;
    case 3: LoadNarcFileDecompressed(GetLocalizedFileName(&sUnitListBulletScFile), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28)); break;
    }
    CloseNarcArchive();
    AddTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28), 32, 24, 6);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 4;
    gCur3DSpriteEngine = saved;
}

/* Scroll the unit list up one row, unless it is already showing the first row;
 * the move plays the menu-selection sound. */
s32 ScrollListScrollUp(void *arg0) {
    ScrollList *list = arg0;
    s16 scrollPos;

    scrollPos = list->scrollPos;
    if (scrollPos == 0) {
        return 0;
    }
    list->scrollPos = (s16) (scrollPos - 1);
    PlaySoundEffect(SOUND_MENU_SELECT);
    return 1;
}

/* Page the unit list up one screenful, stopping at the first row; returns how
 * many rows it moved (negative). */
s16 ScrollListPageUp(ScrollList *list) {
    s16 old = list->scrollPos;
    list->scrollPos = old - SCROLL_LIST_VISIBLE_ROWS;
    if (list->scrollPos < 0) list->scrollPos = 0;
    return list->scrollPos - old;
}

/* Scroll the unit list down one row, unless the last row is already on screen;
 * the move plays the selection sound. */
s32 ScrollListScrollDown(ScrollList *list) {
    s16 scrollPos = list->scrollPos;
    s32 next = scrollPos + SCROLL_LIST_VISIBLE_ROWS;

    if (next >= list->count) {
        return 0;
    }
    list->scrollPos++;
    PlaySoundEffect(SOUND_MENU_SELECT);
    return 1;
}

/* Page the unit list down one screenful, stopping at the last page; returns how
 * many rows it moved. */
s16 ScrollListPageDown(ScrollList *list) {
    s16 old = list->scrollPos;
    s32 max;

    list->scrollPos = old + SCROLL_LIST_VISIBLE_ROWS;
    max = list->count - SCROLL_LIST_VISIBLE_ROWS;
    if (list->scrollPos > max) list->scrollPos = (s16)max;
    return list->scrollPos - old;
}

/* Step the map view to the tile of the unit the list's info panel shows (nothing
 * to do while no unit is selected). */
void ScrollListStepToSelectedUnit(ScrollList *list) {
    M2C_UNK StepMapViewToTile(u8, u8);
    extern void **gCurrentMap;
    s16 selectedId;
    s32 record;
    void *map;

    selectedId = list->selectedId;
    if (selectedId == 0) {
        return;
    }
    map = *gCurrentMap;
    record = ((M2C_FIELD(map, u16 *, MAP_UNIT_GROUP_BASE) + selectedId) * MAP_UNIT_STRIDE) + (s32) (map + MAP_UNIT_RECORDS);
    StepMapViewToTile(M2C_FIELD(record, u8 *, MAP_UNIT_X), M2C_FIELD(record, u8 *, MAP_UNIT_Y));
}

/* Confirm the unit list's highlighted row: store the unit id of that row's slot as
 * the list's info-panel selection, play the confirm sound and resume the list. */
void ScrollListConfirm(u8 *selectedRow) {
    extern M2C_UNK gUnitListRows;
    ScrollList *list;

    list = (ScrollList *)GetScrollList();
    list->selectedId = M2C_FIELD(&gUnitListRows, u8 **, UNIT_LIST_ROWS_PTR)[list->scrollPos + *selectedRow];
    PlaySoundEffect(0x10016);
    Sprite_ResumeAnimation(list);
    HideEnabledSpriteSlots();
    CloseAllActiveSpriteSlots();
}

/* Cancel out of the unit list: play the back sound, resume the list's sprite
 * animation and hide the sprite slots the list had enabled. */
void ScrollListCancel(void) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK HideEnabledSpriteSlots();
    M2C_UNK CloseAllActiveSpriteSlots();
    ScrollList *list;

    list = (ScrollList *)GetScrollList();
    PlaySoundEffect(SOUND_MENU_BACK);
    Sprite_ResumeAnimation(list);
    HideEnabledSpriteSlots();
    CloseAllActiveSpriteSlots();
}
