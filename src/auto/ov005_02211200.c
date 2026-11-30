/* 19 functions from 0x02211200 to 0x022121F8 (ov005), found by ds-decomp. */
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
    extern s32 gCur3DSpriteEngine, data_027e00c4, data_027e00c8;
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
    void func_020aad18(void *);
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
        gCur3DSpriteEngine = (i == 0) ? data_027e00c8 : data_027e00c4;
        Apply3DSpriteDisplayConfig();
        { u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 16; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 32; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 64; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 128; }
{ u16 *volatile reg=*(u16 **)(void *)gCur3DSpriteEngine; *reg = *reg | 256; }
        Reset3DSpriteBankState(); i++;
    }while(i<2);
    gCur3DSpriteEngine = data_027e00c8;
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
    func_020aad18(sprite);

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
    func_020aad18(sprite2);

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
            func_020aad18(M2C_FIELD((u8 *)(void *)arg0+r9*4,void**,0x38));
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
    gCur3DSpriteEngine = data_027e00c4;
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
s32 Ov005_CloseHistoryScene(void) {
    s32 FreeUiGraphicsBank(s32);
    s32 DeleteWallpaperSpritesOnAllEngines();
    s32 Ov003_ResumeMapPanelAnimation();
    s32 UnloadUnitGraphics();
    FreeUiGraphicsBank(4);
    DeleteWallpaperSpritesOnAllEngines();
    Ov003_ResumeMapPanelAnimation();
    UnloadUnitGraphics();
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Input/update handler of a five-tab menu: move the selection with left/right,
   animate the five tab sprites and highlight the selected one, move the cursor
   sprite, and play the move sound plus the confirm or back animation. */
void UpdateTabMenu(void *menu) {
    void MenuSpriteUpdate(void *);
    void PlaySoundEffect(s32);
    void GotoSpriteAnimationLabel(void *, s32);
    extern KeyState *gKeyState;
    s32 confirm;
    s32 cancel;
    s32 previous;
    s32 i;
    s32 j;
    s32 selection;
    void *sprite;
    void *owner;
    u8 enabled;
    u8 isSelected;
    u16 keys;

    previous = M2C_FIELD(menu, s32 *, 0x34);
    confirm = 0;
    cancel = 0;
    if (gKeyState->repeat & KEY_LEFT) {
        if (previous > 0) {
            M2C_FIELD(menu, s32 *, 0x34) = previous - 1;
        } else if (gKeyState->pressed & KEY_LEFT) {
            M2C_FIELD(menu, s32 *, 0x34) = 4;
        }
    }
    if (gKeyState->repeat & KEY_RIGHT) {
        selection = M2C_FIELD(menu, s32 *, 0x34);
        if (selection < 4) {
            M2C_FIELD(menu, s32 *, 0x34) = selection + 1;
        } else if (gKeyState->pressed & KEY_RIGHT) {
            M2C_FIELD(menu, s32 *, 0x34) = 0;
        }
    }
    keys = gKeyState->pressed;
    if (keys & KEY_A) {
        confirm = 1;
    }
    if (keys & KEY_B) {
        cancel = 1;
    }
    for (i = 0; i < 5; i++) {
        MenuSpriteUpdate(M2C_FIELD((u8 *) menu + i * 4, void **, 0x38));
        sprite = M2C_FIELD((u8 *) menu + i * 4, void **, 0x38);
        isSelected = (M2C_FIELD(M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER), s8 *, 0xC) == 1);
        if (isSelected) {
            M2C_FIELD(menu, s32 *, 0x34) = i;
        }
        enabled = 1;
        sprite = M2C_FIELD((u8 *) menu + i * 4, void **, 0x38);
        owner = M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER);
        if (M2C_FIELD(owner, s8 *, 0xB) != 1
            && !((((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1B) >> 0x1F) != 0) && M2C_FIELD(owner, s8 *, 0xC) == 1)) {
            enabled = 0;
        }
        if (enabled & 0xFF) {
            confirm = 1;
        }
    }
    for (j = 0; j < 5; j++) {
        if (M2C_FIELD(menu, s32 *, 0x34) == j) {
            sprite = M2C_FIELD((u8 *) menu + j * 4, void **, 0x38);
            M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~0x03FC0000)
                | ((u32) ((u16) (((u32) (*(volatile u8 *) ((u8 *) sprite + MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
        } else {
            sprite = M2C_FIELD((u8 *) menu + j * 4, void **, 0x38);
            M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~0x03FC0000)
                | ((u32) ((u16) ((u32) (*(volatile u8 *) ((u8 *) sprite + MENU_SPRITE_BASE) << 0x1C) >> 0x1C) << 0x18) >> 6));
        }
    }
    if (M2C_FIELD(menu, s32 *, 0x34) != previous) {
        PlaySoundEffect(0x10019);
        sprite = M2C_FIELD(menu, void **, 0x4C);
        M2C_FIELD(sprite, u16 *, 0x34) = M2C_FIELD(menu, s32 *, 0x34) * 0x28 + 0x20;
        M2C_FIELD(sprite, u16 *, 0x36) = 0x58;
    }
    if (confirm) {
        PlaySoundEffect(0x1000D);
        GotoSpriteAnimationLabel(menu, 1);
    } else if (cancel) {
        PlaySoundEffect(0x1000F);
        GotoSpriteAnimationLabel(menu, 2);
    }
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Confirm the map-rating screen's selection for the current campaign map: the
 * selected star (0..4, created at 2) is stored as the map's 1..5 rating. */
s32 ConfirmMapRating(void *menu) {
    s32 SetCampaignMapRating(s32, s32);
    extern void **gCurrentMap;
    return SetCampaignMapRating(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID), M2C_FIELD(menu, s32 *, 0x34) + 1);
}

/* Class-script action thunk: build the map-rating screen for the menu object. */
void Ov005_SetupMapRatingSceneEntry(M2C_UNK menu) {
    M2C_UNK Ov005_SetupMapRatingScene(M2C_UNK);
    Ov005_SetupMapRatingScene(menu);
}

/* Class-script action thunk: close the ov005 history map-preview scene. */
void Ov005_CloseHistorySceneEntry(void) {
    Ov005_CloseHistoryScene();
}

/* Class-script action thunk: run the five-tab menu's per-frame update/input. */
void UpdateTabMenuEntry(void *menu) {
    UpdateTabMenu(menu);
}

/* Class-script action thunk: confirm the map rating chosen on the menu object. */
void Ov005_ConfirmMapRatingEntry(M2C_UNK menu) {
    s32 ConfirmMapRating(void *);
    ConfirmMapRating((void *)menu);
}

/* Spawns the ov005 records/history menu page under `parent` while the battle
 * is still running and the current map is a campaign map received from another
 * player; other battles get no records page. */
void CreateHistoryMenuPanel(M2C_UNK parent) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    s32 IsReceivedCampaignMap(u16);
    extern u8 gBattleEndState;
    extern void **gCurrentMap;
    extern M2C_UNK gHistoryMenuPanelClass;

    if (gBattleEndState != 0) {
        return;
    }
    if (IsReceivedCampaignMap(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID)) == 0) {
        return;
    }
    CreateSpriteObject(&gHistoryMenuPanelClass, parent);
}

/* Address of the shared records menu's tab `tab` (the HistoryMenu.tabs array). */
s32 HistoryTabAt(s32 tab) {
    extern s32 gHistoryMenu;

    return (s32)&((HistoryMenu *)gHistoryMenu)->tabs[tab];
}

/* Whether the records menu shows record (group, index) as blank: true when the
 * menu is displaying values and the record's accumulated value is 0.  While the
 * menu's value-suppression flag is set every record instead reads as unset. */
u8 IsRecordValueUnset(s32 group, s32 index) {
    s32 GetRecordValue(s32, s32);
    extern s32 gHistoryMenu;
    u8 unset;

    if (((HistoryMenu *)gHistoryMenu)->unk00 != 0) return 0;
    if (GetRecordValue(group, index) == 0) unset = 1; else unset = 0;
    return unset;
}

void HistoryMenu_SetRecordText(void) {
extern s32 gHistoryMenu, g3DSpriteEngineSub;
extern s32 gCur3DSpriteEngine;
extern M2C_UNK data_ov005_02220270;
s32 GetRecordDefinition(s32,s32); s32 GetRecordTier(s32,s32);
void SetTextById(s32,s32); void SetSpriteText(s32,void *);
s32 q, index, old;
s32 p=gHistoryMenu;
s32 table = HistoryTabAt(M2C_FIELD(p,s8 *,1));
s32 a = M2C_FIELD(table,s16 *,2);
s8 b = M2C_FIELD(p,s8 *,2);
q = GetRecordDefinition(M2C_FIELD(p,s8 *,1), a+b);
index = GetRecordTier(M2C_FIELD(gHistoryMenu,s8 *,1), a+b);
old = gCur3DSpriteEngine;
gCur3DSpriteEngine = g3DSpriteEngineSub;
if (IsRecordValueUnset(M2C_FIELD(gHistoryMenu,s8 *,1),a+b)==0)
SetTextById(M2C_FIELD(gHistoryMenu,s32 *,0x48),M2C_FIELD(q+index*4,s32 *,0x1c));
else SetSpriteText(M2C_FIELD(gHistoryMenu,s32 *,0x48),&data_ov005_02220270);
gCur3DSpriteEngine = old;
}

void func_ov005_02211b4c(void) {
    s32 Divide(s32, s32);
    extern M2C_UNK gOptionBits;
    extern s32 gHistoryMenu;
    s32 timeVal;

    timeVal = M2C_FIELD(&gOptionBits, s32 *, 0x74);
    M2C_FIELD(gHistoryMenu, s32 *, 4) = Divide(timeVal, 0x34BC0);
    if (M2C_FIELD(gHistoryMenu, s32 *, 4) > 0x3E7) {
        M2C_FIELD(gHistoryMenu, s32 *, 4) = 0x3E7;
        M2C_FIELD(gHistoryMenu, s32 *, 8) = 0x3B;
        M2C_FIELD(gHistoryMenu, s32 *, 12) = 0x3B;
        return;
    }
    M2C_FIELD(gHistoryMenu, s32 *, 8) = Divide(timeVal, 0xE10) % 60;
    M2C_FIELD(gHistoryMenu, s32 *, 12) = Divide(timeVal, 0x3C) % 60;
}

/* Fills in a history tab's row counts: the number of rows in `count` and how
 * many of them are selectable in `selectable` (a row is selectable once its
 * record value is set, or while value display is disabled). */
void CountTabRecords(s32 tabId) {
    s32 p = HistoryTabAt(tabId);
    s32 q = GetRecordDefinition(tabId, 0);
    ((HistoryMenuTab *)p)->count = 0;
    ((HistoryMenuTab *)p)->selectable = 0;
    while (M2C_FIELD(q, s32 *, 0)) {
        if (!IsRecordValueUnset(tabId, ((HistoryMenuTab *)p)->count)) ((HistoryMenuTab *)p)->selectable++;
        ((HistoryMenuTab *)p)->count++;
        q += 0x30;
    }
}

/* Fill the records menu's summary: the localized names of the player's favourite
   record group and best record, and the rank icon/text the earned tier total
   reaches. */
void HistoryMenu_InitSummary(void) {
extern s32 gHistoryMenu;
((HistoryMenu *)gHistoryMenu)->favouriteGroupTextId=GetFavouriteGroupTextId(GetFavouriteRecordGroup());
((HistoryMenu *)gHistoryMenu)->favouriteRecordTextId=GetFavouriteRecordTextId(GetFavouriteRecordIndex());
((HistoryMenu *)gHistoryMenu)->rankIcon=(u8)GetRecordRank(GetEarnedRecordTierTotal());
((HistoryMenu *)gHistoryMenu)->rankTextId=GetRecordRankTextId(GetRecordRank(GetEarnedRecordTierTotal()));
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Recomputes the eight "medal earned" flags of the records menu from the
 * player's record values: single records reaching their top tier, whole-tab
 * tier sums, and combined tiers of specific unit records. */
void UpdateMedalFlags(void) {
 s32 GetRecordDefinition();
 s32 GetRecordTier();
 s32 HistoryTabAt();
 extern s32 gHistoryMenu;
 s32 total, i, k, j;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=0;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[0]=1; else ((HistoryMenu *)gHistoryMenu)->medals[0]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=2;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[1]=1; else ((HistoryMenu *)gHistoryMenu)->medals[1]=0;
total=0; for(j=0;j<M2C_FIELD(HistoryTabAt(1),s16 *,8);j++) total+=GetRecordTier(1,j);
if(total>=50) ((HistoryMenu *)gHistoryMenu)->medals[2]=1; else ((HistoryMenu *)gHistoryMenu)->medals[2]=0;
j=0; for(total=0;total<M2C_FIELD(HistoryTabAt(2),s16 *,8);total++) j+=GetRecordTier(2,total);
if(j>=50) ((HistoryMenu *)gHistoryMenu)->medals[3]=1; else ((HistoryMenu *)gHistoryMenu)->medals[3]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=32;i++);
for(j=0;M2C_FIELD(GetRecordDefinition(0,j),u16 *,4)!=33;j++);
if(GetRecordTier(0,i)+GetRecordTier(0,j)>=4) ((HistoryMenu *)gHistoryMenu)->medals[4]=1; else ((HistoryMenu *)gHistoryMenu)->medals[4]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=25;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[5]=1; else ((HistoryMenu *)gHistoryMenu)->medals[5]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=26;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[6]=1; else ((HistoryMenu *)gHistoryMenu)->medals[6]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=29;i++);
for(j=0;M2C_FIELD(GetRecordDefinition(0,j),u16 *,4)!=30;j++);
for(k=0;M2C_FIELD(GetRecordDefinition(0,k),u16 *,4)!=31;k++);
if(GetRecordTier(0,k)+(GetRecordTier(0,i)+GetRecordTier(0,j))>=5) ((HistoryMenu *)gHistoryMenu)->medals[7]=1; else ((HistoryMenu *)gHistoryMenu)->medals[7]=0;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Scroll the active records-menu tab up by one row, stopping at the top: play the
 * list sound and refresh the record the cursor now shows. */
s32 HistoryScrollUp(void) {
    extern s32 gHistoryMenu;
    void PlaySoundEffect(s32);
    HistoryMenuTab *tab = (HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
    s32 cursor = tab->cursor;
    if (!cursor) return 0;
    tab->cursor = cursor - 1;
    PlaySoundEffect(SOUND_MENU_SELECT);
    HistoryMenu_SetRecordText();
    return 1;
}

/* Scroll the active records-menu tab up one page (HISTORY_MENU_PAGE_ROWS rows),
 * stopping at the top, and return how many rows the view moved. */
s16 HistoryPageUp(void) {
extern s32 gHistoryMenu;
HistoryMenuTab *tab;
s16 old;
tab=(HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
old=tab->cursor;
tab->cursor=old-HISTORY_MENU_PAGE_ROWS;
if(tab->cursor<0)tab->cursor=0;
return tab->cursor-old;
}

/* Scroll the active records-menu tab down one row, if a row remains below the
 * seven-row window: play the list sound and refresh the record text. */
s32 HistoryScrollDown(void) {
extern s32 gHistoryMenu;
void PlaySoundEffect(s32);
HistoryMenuTab *tab=(HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
s16 cursor=tab->cursor;
s32 nextRow=cursor+HISTORY_MENU_PAGE_ROWS;
if(nextRow>=tab->count)return 0;
tab->cursor++;
PlaySoundEffect(SOUND_MENU_SELECT);
HistoryMenu_SetRecordText();
return 1;
}

