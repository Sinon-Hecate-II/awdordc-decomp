/* 12 functions from 0x022131F8 to 0x022141CC (ov005), found by ds-decomp. */
#include "common.h"
#include "sound.h"
typedef struct {u16 a,b,c,d,e,f;} MenuInit;
#define RECORDS_SCREEN ((RecordsScreen *)M2C_FIELD(&gRecordsMenuState, void **, 8))
extern u8 data_ov005_022203dc[];
extern u8 data_ov005_022203ec[];
extern u8 data_ov005_022203fc[];
extern u8 data_ov005_02220408[];
extern u8 data_ov005_02220418[];
extern u8 data_ov005_02220424[];
extern u8 data_ov005_02220434[];
extern u8 data_ov005_02220444[];
extern u8 data_ov005_02220454[];
extern u8 data_ov005_02220464[];
extern u8 data_ov005_02220474[];
extern void *gHistoryMenu;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineMain;
extern void *g3DSpriteEngineSub;
extern const u16 data_ov005_02220018[];
extern u8 data_ov005_02220348[];
extern u8 data_ov005_02220358[];
extern u8 data_ov005_02220368[];
extern u8 data_ov005_02220374[];
extern u8 data_ov005_02220388[];
extern u8 data_ov005_02220394[];
extern u8 data_ov005_022203a4[];
extern u8 data_ov005_022203b8[];
extern u8 data_ov005_022203cc[];

typedef struct {
u8 pad00[0x40];
u32 low:18, frame:8, high:6;
u8 pad44[0x15];
u8 base:4, repeat:1, flags:3;
u8 phase;
u8 pad5b[9];
void *input;
} MenuAnimSprite;
static inline u8 MenuSpritePressed(MenuAnimSprite *obj) {if(M2C_FIELD(obj->input,s8 *,11)==1)return 1;if(obj->repeat && M2C_FIELD(obj->input,s8 *,12)==1)return 1;return 0;}
static inline u16 GetMenuAnimBase(MenuAnimSprite *obj) {return obj->base;}
static inline void SetMenuAnimFrame(MenuAnimSprite *obj,u32 frame) {
obj->frame=(u16)frame;obj->phase=0;
}

/* Handle d-pad input for the selected history-menu tab: move the row cursor
 * (wrapping at the ends, paging with left/right) and store it back. `selected`
 * points at the menu's current row index. */
void HistoryMenu_HandleDPad(u8 *selected){
    extern void *gHistoryMenu;extern u16 *gKeyState;
    void *HistoryTabAt(s32);s32 HistoryScrollUp(void);s32 HistoryScrollDown(void);s32 HistoryPageUp(void);s32 HistoryPageDown(void);
    s32 FindSpriteSlotById(s32);void FocusSpriteSlotById(s32);M2C_UNK PlaySoundEffect(s32);M2C_UNK HistoryMenu_SetRecordText();
    s32 row = *selected;
    HistoryMenuTab *tab = (HistoryMenuTab *)HistoryTabAt(M2C_FIELD(gHistoryMenu, s8 *, 1));
    s32 lastRow = tab->count - 7;
    s32 cursor = tab->cursor;
    s32 delta;
    if (lastRow < 0) lastRow = 0;
    if (cursor == 0 && row == 0) {
        if (gKeyState[0] & KEY_UP) { tab->cursor = lastRow; row = 6; goto done; }
    } else if (gKeyState[1] & KEY_UP) {
        if (row >= 2) row--;
        else if (!HistoryScrollUp() && row != 0) row--;
        goto done;
    }
    if (cursor == lastRow && row == 6) {
        if (gKeyState[0] & KEY_DOWN) { row = 0; tab->cursor = row; goto done; }
    } else if (gKeyState[1] & KEY_DOWN) {
        if (row < 5) {
            if (FindSpriteSlotById(row + 1)) row++;
        } else if (!HistoryScrollDown()) {
            if (FindSpriteSlotById(row + 1)) row++;
        }
        goto done;
    }
    if (gKeyState[1] & KEY_LEFT) {
        delta = HistoryPageUp();
        row -= delta + 7;
        if (row < 0) row = 0;
        if (delta && row == *selected) PlaySoundEffect(0x10019);
    } else if (gKeyState[1] & KEY_RIGHT) {
        delta = HistoryPageDown();
        row += 7 - delta;
        if (row >= 7) row = 6;
        if (delta && row == *selected) PlaySoundEffect(0x10019);
    } else return;
done:
    if (row != *selected) FocusSpriteSlotById(row);
    M2C_FIELD(gHistoryMenu, u8 *, 2) = row;
    HistoryMenu_SetRecordText();
}

/* Select the history menu's row named by `row`: store it as the selected row,
 * refresh the record text that describes it and play the select sound. */
void HistoryMenu_SelectRow(u8 *row) {
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK HistoryMenu_SetRecordText();
    extern void *gHistoryMenu;
    M2C_FIELD(gHistoryMenu, u8 *, 2) = (u8) *row;
    HistoryMenu_SetRecordText();
    PlaySoundEffect(SOUND_MENU_SELECT);
}

#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_instruction_scheduling on
void func_ov005_022133c8(void *arg0) {
void HistoryMenu_RefreshTab(void);void LoadScenePanelGraphicsOnBothEngines(void);void *Create3DSprite(void *);void *CreateScrollingTextSprite(void *);s32 GetSceneSpriteQuadTemplate(void *);void *HeapAllocBlock(s32);void *HistoryTabAt(s32);void *GetLocalizedFileName(void *);void *GetUnitIconTileTable(void);void *Main_GetArmyPalette(s32);s32 GetUnitIconTileCount(void);s32 GetUiColor(s32);
MenuInit a={0,1,0x1c0,0x9d0,0x11e5,0x19f6};
MenuInit b={0,1,1,0x813,0x1024,0x1836};
void *dst; s32 n; s32 i,j;void *p,*save;
gHistoryMenu=HeapAllocBlock(100);
GX_ReleaseBankGrants();GX_SetBankForBG(1);GX_SetBankForOBJ(2);GX_SetBankForSubBG(4);GX_SetBankForSubOBJ(8);
M2C_FIELD(gHistoryMenu,u8 *,0)=0;M2C_FIELD(gHistoryMenu,u8 *,1)=0;M2C_FIELD(gHistoryMenu,u8 *,2)=0;
for(i=0;i<3;i++){p=HistoryTabAt(i);M2C_FIELD(p,s16 *,2)=0;M2C_FIELD(p,s16 *,0)=M2C_FIELD(p,s16 *,2);M2C_FIELD(p,s16 *,4)=0;}
for(j=0;j<3;j++)CountTabRecords(j);
func_ov005_02211b4c();GetRecordTierTotals((u8 *)gHistoryMenu+0x2e,(u8 *)gHistoryMenu+0x30);
HistoryMenu_InitSummary();UpdateMedalFlags();
save=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;Apply3DSpriteLayout(&a);
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q & ~16;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 32;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 64;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 128;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 256;}
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,6)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,6)&~3)|0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,8)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,8)&~3)|1;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,10)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,10)&~3)|2;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,12)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,12)&~3)|3;
{u16 *volatile q=(u16 *)((u8 *)*(void **)gCur3DSpriteEngine+0x12);*q=*q&~0xc0;}
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,81)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,82)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,83)=0;
InitTextTiles(1,0,0);

SetFileDirectory(&data_ov005_02220348);
OpenNarcArchive(GetLocalizedFileName(&data_ov005_02220358));
LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov005_02220368),M2C_FIELD(g3DSpriteEngineMain,void **,0x14));
LoadNarcFileDecompressedAndDrawTilemapBlock(GetLocalizedFileName(&data_ov005_02220374),M2C_FIELD(g3DSpriteEngineMain,void **,0x28),0,0);
CloseNarcArchive();LoadFileToSpriteBuffer(&data_ov005_02220388,0,0x20);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
Load3DSpritePattern(0x1000,1,GetUiColor(9),2);
n=GetUnitIconTileCount()<<5;dst=M2C_FIELD(g3DSpriteEngineMain,void **,0x10);p=GetUnitIconTileTable();MI_CpuCopy32(p,(u8 *)dst+0x1980,n);
CopyToObjPaletteShadow(Main_GetArmyPalette(1),0x60,0x80);
OpenNarcArchive(&data_ov005_02220394);
LoadNarcFileDecompressed(&data_ov005_022203a4,(u8 *)M2C_FIELD(g3DSpriteEngineMain,void **,0x10)+0x1880);
LoadNarcFileDecompressed(&data_ov005_022203b8,(u8 *)M2C_FIELD(g3DSpriteEngineMain,void **,0x10)+0x1900);
LoadNarcFileToSpriteBuffer(&data_ov005_022203cc,0x40,0x20);CloseNarcArchive();LoadScenePanelPalette(1);
Load3DSpritePattern(0x2800,6,GetUiColor(12),2);CreateMainWallpaperSprite(3,15,6);
CreateMenuTextSprite((u8 *)gHistoryMenu+0x50,0xe0,0,15,0x180,3,0x100,arg0,1);
CreateMenuTextSprite((u8 *)gHistoryMenu+0x54,0xa0,0,14,0x188,3,0x200,arg0,0);
CreateMenuTextSprite((u8 *)gHistoryMenu+0x58,0x5e,0x9b,10,0x190,3,-1,arg0,0);
CreateMenuTextSprite((u8 *)gHistoryMenu+0x5c,0x82,0x9b,11,0x198,3,-1,arg0,0);
CreateMenuTextSprite((u8 *)gHistoryMenu+0x60,0xe0,0xa0,2,0x1a0,3,2,arg0,0);
p=M2C_FIELD(gHistoryMenu,void **,0x58);SetMenuAnimFrame(p,((MenuAnimSprite *)p)->base+2);
gCur3DSpriteEngine=g3DSpriteEngineSub;Apply3DSpriteLayout(&b);
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 16;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 32;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 64;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 128;}
{u16 *volatile q=(u16 *)*(void **)gCur3DSpriteEngine;*q=*q | 256;}
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,6)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,6)&~3)|1;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,8)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,8)&~3)|0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,10)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,10)&~3)|2;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,12)=(M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,12)&~3)|3;
{u16 *volatile q=(u16 *)((u8 *)*(void **)gCur3DSpriteEngine+0x12);*q=*q&~0xc0;}
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,81)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,82)=0;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,83)=0;
InitTextTiles(1,0,0);

SetFileDirectory(&data_ov005_022203dc);
OpenNarcArchive(GetLocalizedFileName(&data_ov005_022203ec));
LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov005_022203fc),M2C_FIELD(g3DSpriteEngineSub,void **,0x14));
LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov005_02220408),M2C_FIELD(g3DSpriteEngineSub,void **,0x28));
CloseNarcArchive();LoadFileToSpriteBuffer(&data_ov005_02220418,0,0x20);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;LoadScenePanelPalette(9);
OpenNarcArchive(&data_ov005_02220424);
LoadNarcFileDecompressed(&data_ov005_02220434,(u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0x1c)+0x1400);
LoadNarcFileToSpriteBuffer(&data_ov005_02220444,0x300,0x20);CloseNarcArchive();
MI_CpuFill32(0,M2C_FIELD(gCur3DSpriteEngine,void **,0xc),0x20);
OpenNarcArchive(&data_ov005_02220454);
LoadNarcFileDecompressed(&data_ov005_02220464,(u8 *)M2C_FIELD(g3DSpriteEngineSub,void **,0xc)+0x20);
LoadNarcFileToSpriteBuffer(&data_ov005_02220474,0x20,0x100);CloseNarcArchive();
func_ov005_02212b40();
M2C_FIELD(gHistoryMenu,void **,0x4c)=Create3DSprite(arg0);
p=M2C_FIELD(gHistoryMenu,void **,0x4c);
M2C_FIELD(p,u8 *,0x58)=10;
dst=(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x1c)+0x2780;LoadSpriteResource(2,0,10,dst);
LoadSpriteResource(2,2,10,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0x30)+0x2c0);
M2C_FIELD(p,s32 *,0x44)=GetSceneSpriteQuadTemplate(p);
M2C_FIELD(p,u16 *,0x3e)=0x13c;
((MenuAnimSprite *)p)->frame=22;
M2C_FIELD(p,u16 *,0x3c)=0xc00;
M2C_FIELD(gHistoryMenu,void **,0x48)=CreateScrollingTextSprite(arg0);
M2C_FIELD(M2C_FIELD(gHistoryMenu,void **,0x48),u16 *,0x3e)=0xdc;
((MenuAnimSprite *)M2C_FIELD(gHistoryMenu,void **,0x48))->frame=7;
Show3DSpriteSlide(M2C_FIELD(gHistoryMenu,void **,0x48));
CreateSubWallpaperSprite(3,15,6);gCur3DSpriteEngine=save;LoadScenePanelGraphicsOnBothEngines();HistoryMenu_RefreshTab();
}
#pragma opt_instruction_scheduling reset
#pragma opt_strength_reduction reset
#pragma opt_common_subs reset
/* Rebuilds the history menu's list rows: unlocks the slots of the other screens,
 * frames the list, then creates one sprite slot per row of the tab with the most
 * rows, up to a full page.  (maxRows is read before it is first set, as in the
 * original, so the first tab's count only wins when it beats the old register.) */
void HistoryMenu_CreateRowSlots(void) {
    M2C_UNK UnlockInactiveSpriteSlots();
    M2C_UNK SetSpriteSlotFrameRect(s32, s32, s32, s32);
    M2C_UNK SelectSpriteSlot(s32);
    M2C_UNK AddSpriteSlot(s32, s32, M2C_UNK *, s32);
    void *HistoryTabAt(s32);
    extern M2C_UNK sHistoryRowSlotDef;
    s32 tab;
    s32 maxRows;
    s32 y;
    s32 row;

    UnlockInactiveSpriteSlots();
    SetSpriteSlotFrameRect(0, -0x10, 0x100, -0x10);
    tab = 0;
    do {
        if (((HistoryMenuTab *)HistoryTabAt(tab))->count > maxRows) {
            maxRows = ((HistoryMenuTab *)HistoryTabAt(tab))->count;
        }
        tab++;
    } while (tab < 3);
    row = 0;
    if (maxRows > 0) {
        y = 0x28;
loop:
        if (row != HISTORY_MENU_PAGE_ROWS) {
            AddSpriteSlot(4, y, &sHistoryRowSlotDef, row);
            row++;
            y += 0x10;
            if (row < maxRows) goto loop;
        }
    }
    SelectSpriteSlot(0);
}

#pragma opt_propagation off
/* Per-frame update of the ov005 record/history menu: animates the active
 * tab's list, updates its arrow sprites, runs the two list confirm actions,
 * then handles confirm and tab-switch input. */
void HistoryMenu_Update(void *widget) {
  void *HistoryTabAt(s32);
  int HistoryMenu_DrawList(s16);
  s32 HistoryScrollUp(void);
  s32 HistoryScrollDown(void);
  M2C_UNK MenuSpriteUpdate(M2C_UNK);
  M2C_UNK PlaySoundEffect(s32);
  void LockInactiveSpriteSlots(void);
  void CloseAllActiveSpriteSlots(void);
  M2C_UNK Sprite_ResumeAnimation(M2C_UNK);
  void HistoryMenu_RefreshTab(void);
  extern void *gHistoryMenu;
  extern u16 *gKeyState;

  void *tab;
  void *menu;
  void *sprite;
  s16 r2, r1; s32 r3, r0v;
  s32 temp;
  u32 base, value;
  s16 a, b;
  s32 pressed;
  s8 v; s32 nextTab;
  u16 buttons;

  tab = HistoryTabAt(M2C_FIELD(gHistoryMenu, s8 *, 1));
  if (M2C_FIELD(tab, s16 *, 4) == 0) {
    r1 = M2C_FIELD(tab, s16 *, 2);
    r3 = M2C_FIELD(tab, s16 *, 0);
    if (r3 == r1*2) goto animation_done;
    {
      temp = (r1 * 2) - r3;
      if (temp < 0) temp = -temp;
      r2 = (s16)(temp >> 1);
      if (r2 == 0) r2 = 1;
      if (r3 > (r1*2)) M2C_FIELD(tab,s16 *,0)-=r2;
      else M2C_FIELD(tab,s16 *,0)+=r2;
    }
    M2C_FIELD(tab, s16 *, 4) = 1;
    HistoryMenu_DrawList(M2C_FIELD(tab, s16 *, 0));
  } else {
    M2C_FIELD(tab, s16 *, 4) = 0;
  }

animation_done:
if(M2C_FIELD(tab,s16 *,2)==0) {
sprite=M2C_FIELD(gHistoryMenu,void **,0x58);
SetMenuAnimFrame(sprite,((MenuAnimSprite *)sprite)->base+2);
}else{
sprite=M2C_FIELD(gHistoryMenu,void **,0x58);
SetMenuAnimFrame(sprite,((MenuAnimSprite *)sprite)->base);
}
if(M2C_FIELD(tab,s16 *,2)==M2C_FIELD(tab,s16 *,8)-7){
sprite=M2C_FIELD(gHistoryMenu,void **,0x5c);SetMenuAnimFrame(sprite,((MenuAnimSprite *)sprite)->base+2);
}else{
sprite=M2C_FIELD(gHistoryMenu,void **,0x5c);SetMenuAnimFrame(sprite,((MenuAnimSprite *)sprite)->base);
}

  menu = gHistoryMenu;
  MenuSpriteUpdate(M2C_FIELD(menu, void **, 0x50));
  MenuSpriteUpdate(M2C_FIELD(gHistoryMenu, void **, 0x54));
  MenuSpriteUpdate(M2C_FIELD(gHistoryMenu, void **, 0x58));
  MenuSpriteUpdate(M2C_FIELD(gHistoryMenu, void **, 0x5c));
  MenuSpriteUpdate(M2C_FIELD(gHistoryMenu, void **, 0x60));

  menu = gHistoryMenu;
  sprite = M2C_FIELD(menu, void **, 0x58);
  sprite = M2C_FIELD(sprite, void **, 0x64);
  pressed = 1;
  v = (s8)M2C_FIELD(sprite, s8 *, 0x0b);
  if(v!=1) {if(!((MenuAnimSprite *)M2C_FIELD(menu,void **,0x58))->repeat || M2C_FIELD(sprite,s8 *,12)!=1)pressed=0;}
  if ((u8)pressed) { ((s32(*)(void *))HistoryScrollUp)(menu); return; }

  sprite = M2C_FIELD(menu, void **, 0x5c);
  sprite = M2C_FIELD(sprite, void **, 0x64);
  pressed = 1;
  v = (s8)M2C_FIELD(sprite, s8 *, 0x0b);
  if(v!=1) {if(!((MenuAnimSprite *)M2C_FIELD(menu,void **,0x5c))->repeat || M2C_FIELD(sprite,s8 *,12)!=1)pressed=0;}
  if ((u8)pressed) { ((s32(*)(void *))HistoryScrollDown)(menu); return; }

  buttons = *gKeyState;
  if (buttons & 0x2) {
    PlaySoundEffect(0x1000f);
    LockInactiveSpriteSlots();
    CloseAllActiveSpriteSlots();
    Sprite_ResumeAnimation(widget);
    return;
  }
  if (buttons & 0x100) {
    nextTab = M2C_FIELD(menu, s8 *, 1);
    if (nextTab == 2) nextTab = 0; else nextTab = nextTab+1;
    M2C_FIELD(menu, s8 *, 1) = nextTab;
    PlaySoundEffect(0x10020);
    HistoryMenu_RefreshTab();
    return;
  }
  if (buttons & 0x200) {
    nextTab = M2C_FIELD(menu, s8 *, 1);
    if (nextTab == 0) nextTab = 2; else nextTab = nextTab-1;
    M2C_FIELD(menu, s8 *, 1) = nextTab;
    PlaySoundEffect(0x10020);
    HistoryMenu_RefreshTab();
    return;
  }
}
/* Close the ov005 history/records menu: tear down the wallpaper sprite class on
 * the sub engine, hide the sprite slots and free the menu object. Does nothing
 * when no menu is open. */
void HistoryMenu_Close(void) {
    M2C_UNK DeleteWallpaperSpritesOnAllEngines();
    M2C_UNK DeleteSubScreenSpriteTextClasses();
    M2C_UNK HideAllSpriteSlots();
    M2C_UNK HeapFreeBlock();
    extern void *gHistoryMenu;
    DeleteWallpaperSpritesOnAllEngines();
    DeleteSubScreenSpriteTextClasses();
    HideAllSpriteSlots();
    if (gHistoryMenu == NULL) return;
    HeapFreeBlock();
    gHistoryMenu = NULL;
}

/* Spawn the ov005 history/records menu scene object (a child sprite of `owner`):
 * its script runs the menu's init, HistoryMenu_Update and HistoryMenu_Close. */
void HistoryMenu_CreateObject(M2C_UNK owner) {
    void CreateSpriteObject(void *, s32);
    extern M2C_UNK gHistoryMenuClass;
    CreateSpriteObject(&gHistoryMenuClass, owner);
}

/* Restore the records menu's sound-room asset directory ("/record/soundroom")
 * after the record artwork loader switched the directory to /illust. */
void SetSoundRoomFileDirectory(void) {
    s32 SetFileDirectory(void *);
    extern M2C_UNK gSoundRoomDir;
    SetFileDirectory(&gSoundRoomDir);
}

/* A record counts as available once the records menu is unlocked, or else when
 * its music entry has been heard. */
s32 RecordsMenu_IsRecordAvailable(s32 recordId) {
    s32 IsRecordsMusicEntryHeard(s32);
    extern M2C_UNK gRecordsMenuState;
    if (*M2C_FIELD(&gRecordsMenuState, u16 **, 8) & 2) return 1;
    return IsRecordsMusicEntryHeard(recordId);
}

/* Records menu: a sub record (background) counts as available as soon as the
 * record menu is marked unlocked; otherwise its map's "background seen" flag
 * decides. */
s32 RecordsMenu_IsSubRecordAvailable(s32 recordId) {
    s32 IsMapBackgroundSeen(s32);
    extern M2C_UNK gRecordsMenuState;
    if (*M2C_FIELD(&gRecordsMenuState, u16 **, 8) & 2) return 1;
    return IsMapBackgroundSeen(recordId);
}

/* Move the records list's top visible row up one, stopping at the start of the
 * list; plays the select sound when it moves. */
s32 RecordsMenu_ScrollUp(void) {
    extern M2C_UNK gRecordsMenuState;
    s16 scroll;

    scroll = RECORDS_SCREEN->scroll;
    if (scroll == 0) {
        return 0;
    }
    RECORDS_SCREEN->scroll = (s16) (scroll - 1);
    PlaySoundEffect(SOUND_MENU_SELECT);
    return 1;
}

/* Page the records list up by one screen: move its top visible row up six, stop
 * at the first row, and return how many rows it actually moved. */
s16 RecordsMenu_PageUp(void) {
    extern M2C_UNK gRecordsMenuState;
    s16 oldScroll;

    oldScroll = RECORDS_SCREEN->scroll;
    RECORDS_SCREEN->scroll = (s16) (oldScroll - 6);
    if (RECORDS_SCREEN->scroll < 0) {
        RECORDS_SCREEN->scroll = 0;
    }
    return (s16) (RECORDS_SCREEN->scroll - oldScroll);
}

