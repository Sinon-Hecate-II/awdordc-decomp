/* Split from main_020B8078.c; original range 0x020B8078–0x020B84A0. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "map_effect.h"
#include "menu_list.h"

extern M2C_UNK gMenuListRowSlotDef;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineMain;
extern u8 data_02129114[12];
extern u8 data_02129120[16];
extern u8 data_02129130[16];
extern u8 data_02129140[16];

/* Spawns the end-of-battle "map clear" transition for the relevant side: picks the
 * winning, losing or drawn variant, positions the sprite and wires its fade
 * callbacks, then loads the army-specific mapclear0..3 sprite file. */
void SpawnMapClearEffect(void *arg0){
extern void **gCurrentMap;
M2C_UNK SetFileDirectory(M2C_UNK *);
M2C_UNK LoadFileToSpriteBuffer(M2C_UNK *, M2C_UNK, M2C_UNK);
s32 GetScreenFlag(M2C_UNK);
void *CreateMapClearWinObject(M2C_UNK);
void *CreateMapClearLoseObject(M2C_UNK);
void *CreateMapClearDrawObject(M2C_UNK);
s32 DidPlayerWin(void);
s32 DidPlayerLose(void);
s32 IsBattleDraw(void);
s32 GetWinningPlayer(void);
s32 GetLosingPlayer(void);
extern M2C_UNK data_0212906c;
extern M2C_UNK data_02129074;
extern M2C_UNK data_02129084;
extern M2C_UNK data_02129094;
extern M2C_UNK data_021290a4;
extern M2C_UNK PlayMapClearTransitionSound;
extern M2C_UNK func_020b7c5c;
extern M2C_UNK Reset3DSpriteBankSplit;
register void *effect asm("r4");
register u8 player asm("r5");
u8 armyIndex;
effect=NULL;
player=(u8)M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER);
if(GetScreenFlag(3)==1)return;
if(DidPlayerWin()!=0){
effect=CreateMapClearWinObject(arg0);
player=(u8)GetWinningPlayer();
}else if(DidPlayerLose()!=0){
effect=CreateMapClearLoseObject(arg0);
player=(u8)GetLosingPlayer();
}else if(IsBattleDraw()!=0){
effect=CreateMapClearDrawObject(arg0);
}
if(effect==NULL)return;
M2C_FIELD(effect,s32 *,0x34)=0x80;
M2C_FIELD(effect,s32 *,0x38)=0x60;
M2C_FIELD(effect,s32 *,0x3C)=0;
M2C_FIELD(effect,s32 *,0x44)=(s32)(M2C_FIELD(effect,s32 *,0x44)|0x300000);
M2C_FIELD(effect,M2C_UNK **,0x68)=&PlayMapClearTransitionSound;
M2C_FIELD(effect,M2C_UNK **,0x6C)=&func_020b7c5c;
M2C_FIELD(effect,M2C_UNK **,0x70)=&Reset3DSpriteBankSplit;
SetFileDirectory(&data_0212906c);
armyIndex=M2C_FIELD((u8 *)*gCurrentMap+player*MAP_PLAYER_STRIDE,u8 *,PLAYER_ARMY_INDEX_OFF);
switch(armyIndex){
case 1:
LoadFileToSpriteBuffer(&data_02129074,0x360,0x20);
return;
case 2:
LoadFileToSpriteBuffer(&data_02129084,0x360,0x20);
return;
case 3:
LoadFileToSpriteBuffer(&data_02129094,0x360,0x20);
return;
case 4:
LoadFileToSpriteBuffer(&data_021290a4,0x360,0x20);
return;
}
return;
}

/* Initialise the map-clear banner's fade-in: restart its frame counter and run
 * the fade for four frames. */
void InitMapClearFadeIn(void *effect) {
    s16 *p = (s16 *)effect;
    p[MAP_CLEAR_FADE_COUNTER / 2] = 0;
    p[MAP_CLEAR_FADE_DURATION / 2] = 4;
}

/* Per-frame callback of the map-clear effect that ramps its blend the other way
   from UpdateMapClearFade: it steps the frame counter, sets the 3D sprite bank's
   blend level along the 0 -> 4 easing curve with priority 3 and the attribute
   mode bits cleared, then removes the effect once the duration is over. */
void UpdateMapClearFadeIn(void *effect) {
    M2C_UNK DeleteSpriteObject(void *);
    s8 EaseInterpolate(M2C_UNK, M2C_UNK, M2C_UNK, s16, s32);
    M2C_UNK Reset3DSpriteBankState();
    extern void *g3DSpriteBankMain;
    s8 blend;

    M2C_FIELD(effect, s16 *, 0x54) = (s16) (M2C_FIELD(effect, s16 *, 0x54) + 1);
    blend = EaseInterpolate(0, 0, 4, M2C_FIELD(effect, s16 *, 0x54), (s32) M2C_FIELD(effect, s16 *, 0x52));
    Reset3DSpriteBankState();
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) ((M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0xC0) | 0xC0);
    M2C_FIELD(g3DSpriteBankMain, s8 *, DS3D_BANK_BLEND) = blend;
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) ((M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~1) | 1);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~2);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~4);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~8);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x10);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x100);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x200);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x400);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x800);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x1000);
    if ((s32) M2C_FIELD(effect, s16 *, 0x54) < (s32) M2C_FIELD(effect, s16 *, 0x52)) {
        return;
    }
    DeleteSpriteObject(effect);
}

/* Restart the map-clear effect's fade: its frame counter returns to 0 and the
 * fade runs for 2 frames. */
void InitMapClearFade(void *arg0) {
    s16 *p = (s16 *)arg0;
    p[MAP_CLEAR_FADE_COUNTER / 2] = 0;
    p[MAP_CLEAR_FADE_DURATION / 2] = 2;
}

/* Per-frame callback of the map-clear effect: step its frame counter, set the 3D
   sprite bank's blend level along the 4 -> 0 easing curve with priority 3 and the
   attribute mode bits cleared, then remove the effect once the duration is over. */
void UpdateMapClearFade(void *effect) {
    M2C_UNK DeleteSpriteObject(void *);
    s8 EaseInterpolate(M2C_UNK, M2C_UNK, M2C_UNK, s16, s32);
    M2C_UNK Reset3DSpriteBankState();
    extern void *g3DSpriteBankMain;
    s8 blend;

    M2C_FIELD(effect, s16 *, 0x54) = (s16) (M2C_FIELD(effect, s16 *, 0x54) + 1);
    blend = EaseInterpolate(0, 4, 0, M2C_FIELD(effect, s16 *, 0x54), (s32) M2C_FIELD(effect, s16 *, 0x52));
    Reset3DSpriteBankState();
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) ((M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0xC0) | 0xC0);
    M2C_FIELD(g3DSpriteBankMain, s8 *, DS3D_BANK_BLEND) = blend;
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) ((M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~1) | 1);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~2);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~4);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~8);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x10);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x100);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x200);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x400);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x800);
    M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) = (u16) (M2C_FIELD(g3DSpriteBankMain, u16 *, DS3D_BANK_OAMATTR) & ~0x1000);
    if ((s32) M2C_FIELD(effect, s16 *, 0x54) < (s32) M2C_FIELD(effect, s16 *, 0x52)) {
        return;
    }
    Reset3DSpriteBankState();
    DeleteSpriteObject(effect);
}

/* True when the menu list's row `row` cannot be picked: either its per-row flag
 * is set or the whole list carries the unavailable mark (both draw it greyed). */
u8 IsListRowUnavailable(M2C_UNK row) {
    void *GetMenuList(void);
    s32 IsListRowFlagSet(M2C_UNK);
    void *list;
    list = GetMenuList();
    return (IsListRowFlagSet(row) != 0) || (M2C_FIELD(list, u8 *, MENU_LIST_ROW_MARK) != 0);
}

void DrawListRowsAtOffset(s32 arg0, s32 arg1);

/* Redraw the six visible menu-list rows at pixel `offset` of the scroll: clear
 * the row block, draw the rows (seven of them, two rows apart, for an odd
 * offset), then clear the two scroll strips an odd offset leaves empty. */
void RedrawListRows(s32 offset);

/* Move the menu list's window up one row (its first visible row back by one),
 * reporting 1 when it moved and 0 when already at the first row. */
s32 ScrollListUp(void *list);
#pragma optimization_level 4
/* Scroll the menu list up one page: move the first visible row back by a page,
 * clamped at the first row, and return how far it moved (0 when already at the top). */
s16 PageListUp(void *list);

/* Scroll the menu list's window down one row while a row still follows it:
 * advance the first visible row and report 1, or report 0 at the end of the
 * list (the window's last row, firstRow + MENU_LIST_VISIBLE_ROWS - 1, is the
 * list's last row). */
s32 ScrollListDown(void *list);

/* Page the list down: move the window's first visible row down by
 * MENU_LIST_VISIBLE_ROWS, clamped so the window still holds a full page, and
 * return by how many rows the window actually moved. */
s16 PageListDown(void *list);

/* Dismiss the scrollable menu list: play the menu back sound, resume the list's
 * sprite animation, hide the sprite slots it had enabled and close them. */
M2C_UNK CloseMenuList(void);

/* Tail-call thunk: dismiss the scrollable menu list by forwarding to
 * CloseMenuList. */
M2C_UNK CloseMenuListThunk(void);

/* Cancel any active screen transition, then close the menu list. */
void CancelAndCloseMenuList(void);

/* Key handler for the scrollable menu list: up/down move the selected row and
 * scroll the window, a held up/down at either end wraps to the other end, and
 * left/right page the list by six rows.  The focused row is written back to the
 * list and its sprite slot is focused. */
void HandleListCursorInput(u8 *selection);

/* Set the scrollable menu list's selected row from the byte `rowPtr` points at. */
void SetMenuListRow(u8 *rowPtr);

/* Creates the six row sprite slots of the scrollable menu list, stacked
 * MENU_LIST_ROW_SLOT_STEP pixels apart from y MENU_LIST_ROW_SLOT_Y, and focuses
 * the first row. */
void CreateMenuListRowSlots(void);

#pragma optimization_level 2
/* Returns the active instance registered under gMenuListClass. */
void *GetMenuList(void);

/* Initializes the shop menu and its UI elements */
void func_020b8970(void *arg0);

#pragma optimization_level 4
