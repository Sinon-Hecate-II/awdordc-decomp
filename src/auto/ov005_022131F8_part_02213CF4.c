/* Split from ov005_022131F8.c; original range 0x02213CF4–0x022141CC. */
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
void HistoryMenu_HandleDPad(u8 *selected);

/* Select the history menu's row named by `row`: store it as the selected row,
 * refresh the record text that describes it and play the select sound. */
void HistoryMenu_SelectRow(u8 *row);

#pragma opt_strength_reduction on
#pragma opt_common_subs on
#pragma opt_instruction_scheduling on
void func_ov005_022133c8(void *arg0);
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

