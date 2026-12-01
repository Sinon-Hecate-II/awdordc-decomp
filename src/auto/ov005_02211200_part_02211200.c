/* Split from ov005_02211200.c; original range 0x02211200–0x0221174C. */
#include "common.h"
#include "battle_map.h"
#include "sound.h"
typedef struct { u32 x:9; u32 y:9; u32 layer:8; u32 rest:6; } Menu005Flags;

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
M2C_UNK Ov005_SetupMapRatingScene(M2C_UNK arg0) {
    M2C_UNK savedEngine;
    u32 tile;
    s32 i;
    s16 pos;
    extern s32 gCur3DSpriteEngine, g3DSpriteEngineSub, g3DSpriteEngineMain;
    extern void **gCurrentMap;
    extern u8 data_ov005_02220198[];
    extern u8 data_ov005_022201a0[];
    extern u8 data_ov005_022201b0[];
    extern u8 data_ov005_022201c0[];
    extern u8 data_ov005_022201d0[];
    void LoadUnitGraphics(void);
    void Set3DSpriteVramBanks(void);
    void Apply3DSpriteDisplayConfig(void);
    void Reset3DSpriteBankState(void);
    void *CreateFrameBorderSprite(void *);
    void LoadFrameBorderSpriteDefaultPattern(void);
    void *CreateUnitSprite(void *);
    void InitUnitSprite(void *, s32, s32, s32, s32);
    void Set3DSpriteSlideTargetAndStart(void *, s16, s16, s16, s32);
    s32 GetUnitSpriteWidth(void *);
    s32 GetUnitSpriteHeight(void *);
    void CreateUnitSpriteButtonTask(void *, s32);
    void Show3DSpriteSlide(void *);
    void RefreshUnitSpriteCell(void *);
    void SpriteCellListSetCellRect(void *, s32, s32, s32, s32, s32);
    void CreateWallpaperSprite(s32, s32, s32, s32);
    void SetFileDirectory(void *);
    s32 GetLocalizedFileName(void *);
    void OpenNarcArchive(void);
    void LoadNarcFileDecompressed(s32,s32);
    void LoadNarcFileToSpriteBuffer(s32,s32,s32);
    void CloseNarcArchive(void);
    void LoadBattleMap(u16);
    void Ov003_CreateMapPanelScene(void *);
    void Sync3DSpriteToTarget(void *);
    void LoadUiGraphicsBank(s32);

    LoadUnitGraphics();
    Set3DSpriteVramBanks();
    savedEngine = gCur3DSpriteEngine;
    i=0;do {
        gCur3DSpriteEngine = (i == 0) ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        Apply3DSpriteDisplayConfig();
        { u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 16; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 32; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 64; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 128; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 256; }
        Reset3DSpriteBankState(); i++;
    }while(i<2);
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD((void *)arg0, void **, 0x4C) = CreateFrameBorderSprite((void *)arg0);
    LoadFrameBorderSpriteDefaultPattern();
    {
        void *p = M2C_FIELD((void *)arg0, void **, 0x4C);
        M2C_FIELD(p,Menu005Flags*,0x40).x=32;
        M2C_FIELD(p,Menu005Flags*,0x40).y=32;
    }
    tile=0x140;
    { void *sprite; sprite = CreateUnitSprite((void *)arg0);
    InitUnitSprite(sprite, 0, tile, 3, 1);
    Set3DSpriteSlideTargetAndStart(sprite, 0xC0, 0xA0, 0xE0, 0xC0);
    if ((u8)(M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12)!=0)) {
        s16 a = M2C_FIELD(sprite, s16 *, 0x52);
        s16 b = M2C_FIELD(sprite, s16 *, 0x50);
        s32 w=GetUnitSpriteWidth(sprite);
        SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64),1,b,a,(u16)w,(u16)GetUnitSpriteHeight(sprite));
    }
    CreateUnitSpriteButtonTask(sprite, 1);
    Show3DSpriteSlide(sprite);
    RefreshUnitSpriteCell(sprite);

    }
    { void *sprite2; sprite2 = CreateUnitSprite((void *)arg0);
    InitUnitSprite(sprite2, 3, 0x150, 3, 1);
    Set3DSpriteSlideTargetAndStart(sprite2, 0xE0, 0xA0, 0xC0, 0xC0);
    if ((u8)(M2C_FIELD(M2C_FIELD(sprite2, void **, 0x64), u8 *, 0x12)!=0)) {
        s16 a = M2C_FIELD(sprite2, s16 *, 0x52);
        s16 b = M2C_FIELD(sprite2, s16 *, 0x50);
        s32 w=GetUnitSpriteWidth(sprite2);
        SpriteCellListSetCellRect(M2C_FIELD(sprite2, void **, 0x64),1,b,a,(u16)w,(u16)GetUnitSpriteHeight(sprite2));
    }
    CreateUnitSpriteButtonTask(sprite2, 2);
    Show3DSpriteSlide(sprite2);
    RefreshUnitSpriteCell(sprite2);

    }
    {
        s32 neg = -1;
        
        s32 r9 = 0;
        s32 r8 = 0x20;
        tile+=0x20;
        do {
            void *spSprite;
            M2C_FIELD((u8 *)(void *)arg0 + r9 * 4, void **, 0x38) = CreateUnitSprite((void *)arg0);
            InitUnitSprite(M2C_FIELD((u8 *)(void *)arg0+r9*4,void**,0x38), (r9 + 0x3F) & 0xFF, tile, 3, 0);
            spSprite=M2C_FIELD((u8 *)(void *)arg0+r9*4,void**,0x38);
            pos = (s16)r8;
            Set3DSpriteSlideTargetAndStart(spSprite, pos, 0x58, pos, 0x58);
            if ((u8)(M2C_FIELD(M2C_FIELD(spSprite, void **, 0x64), u8 *, 0x12)!=0)) {
                s16 a = M2C_FIELD(spSprite, s16 *, 0x52);
                s16 b = M2C_FIELD(spSprite, s16 *, 0x50);
                s32 w=GetUnitSpriteWidth(spSprite);
        SpriteCellListSetCellRect(M2C_FIELD(spSprite, void **, 0x64),1,b,a,(u16)w,(u16)GetUnitSpriteHeight(spSprite));
                }
            M2C_FIELD(spSprite, s16 *, 0x34) = pos;
            M2C_FIELD(spSprite, s16 *, 0x36) = 0x58;
            if ((u8)(M2C_FIELD(M2C_FIELD(spSprite, void **, 0x64), u8 *, 0x12)!=0)) {
                s16 a = M2C_FIELD(spSprite, s16 *, 0x52);
                s16 b = M2C_FIELD(spSprite, s16 *, 0x50);
                s32 w=GetUnitSpriteWidth(spSprite);
        SpriteCellListSetCellRect(M2C_FIELD(spSprite, void **, 0x64),1,b,a,(u16)w,(u16)GetUnitSpriteHeight(spSprite));
            }
            M2C_FIELD(M2C_FIELD((u8 *)(void *)arg0+r9*4,void**,0x38),u8*,0x5a)=neg;
            RefreshUnitSpriteCell(M2C_FIELD((u8 *)(void *)arg0+r9*4,void**,0x38));
            tile += 0x10;
            r8 += 0x28; r9++;
        }while(r9<5);
    }

    SetFileDirectory(data_ov005_02220198);
    GetLocalizedFileName(data_ov005_022201a0);
    OpenNarcArchive();
    LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_022201b0),M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x14));
    LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_022201c0),M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28));
    LoadNarcFileToSpriteBuffer(GetLocalizedFileName(data_ov005_022201d0),0,0x20);
    CloseNarcArchive();
    {
        void *cur = (void *)gCur3DSpriteEngine;
        u8 val = M2C_FIELD(cur, u8 *, 0x46);
        val |= 0x04;
        M2C_FIELD(cur, u8 *, 0x46) = val;
        CreateWallpaperSprite(3, 0x0F, 0x06, val);
    }
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    {
        void *map = *gCurrentMap;
        LoadBattleMap(M2C_FIELD(map, u16 *, 0x5142));
    }
    Ov003_CreateMapPanelScene((void *)arg0);
    gCur3DSpriteEngine = savedEngine;
    M2C_FIELD((void *)arg0, s32 *, 0x34) = 2;
    {
        void *p = M2C_FIELD((void *)arg0, void **, 0x4C);
        M2C_FIELD(p, s16 *, 0x34) = (s16)M2C_FIELD((void*)arg0,s32*,0x34)*(s16)0x28+0x20;
        M2C_FIELD(p, s16 *, 0x36) = 0x58;
    }
    Sync3DSpriteToTarget(M2C_FIELD((void *)arg0, void **, 0x4C));
    LoadUiGraphicsBank(4);
}
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Close the history menu's map-preview scene: free the UI graphics bank, delete
 * the wallpaper sprites, resume the map panel animation and unload the unit
 * graphics the scene loaded. */
s32 Ov005_CloseHistoryScene(void);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Input/update handler of a five-tab menu: move the selection with left/right,
   animate the five tab sprites and highlight the selected one, move the cursor
   sprite, and play the move sound plus the confirm or back animation. */
void UpdateTabMenu(void *menu);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Confirm the map-rating screen's selection for the current campaign map: the
 * selected star (0..4, created at 2) is stored as the map's 1..5 rating. */
s32 ConfirmMapRating(void *menu);

/* Class-script action thunk: build the map-rating screen for the menu object. */
void Ov005_SetupMapRatingSceneEntry(M2C_UNK menu);

/* Class-script action thunk: close the ov005 history map-preview scene. */
void Ov005_CloseHistorySceneEntry(void);

/* Class-script action thunk: run the five-tab menu's per-frame update/input. */
void UpdateTabMenuEntry(void *menu);

/* Class-script action thunk: confirm the map rating chosen on the menu object. */
void Ov005_ConfirmMapRatingEntry(M2C_UNK menu);

/* Spawns the ov005 records/history menu page under `parent` while the battle
 * is still running and the current map is a campaign map received from another
 * player; other battles get no records page. */
void CreateHistoryMenuPanel(M2C_UNK parent);

/* Address of the shared records menu's tab `tab` (the HistoryMenu.tabs array). */
s32 HistoryTabAt(s32 tab);

/* Whether the records menu shows record (group, index) as blank: true when the
 * menu is displaying values and the record's accumulated value is 0.  While the
 * menu's value-suppression flag is set every record instead reads as unset. */
u8 IsRecordValueUnset(s32 group, s32 index);

void HistoryMenu_SetRecordText(void);

void func_ov005_02211b4c(void);

/* Fills in a history tab's row counts: the number of rows in `count` and how
 * many of them are selectable in `selectable` (a row is selectable once its
 * record value is set, or while value display is disabled). */
void CountTabRecords(s32 tabId);

/* Fill the records menu's summary: the localized names of the player's favourite
   record group and best record, and the rank icon/text the earned tier total
   reaches. */
void HistoryMenu_InitSummary(void);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Recomputes the eight "medal earned" flags of the records menu from the
 * player's record values: single records reaching their top tier, whole-tab
 * tier sums, and combined tiers of specific unit records. */
void UpdateMedalFlags(void);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Scroll the active records-menu tab up by one row, stopping at the top: play the
 * list sound and refresh the record the cursor now shows. */
s32 HistoryScrollUp(void);

/* Scroll the active records-menu tab up one page (HISTORY_MENU_PAGE_ROWS rows),
 * stopping at the top, and return how many rows the view moved. */
s16 HistoryPageUp(void);

/* Scroll the active records-menu tab down one row, if a row remains below the
 * seven-row window: play the list sound and refresh the record text. */
s32 HistoryScrollDown(void);

