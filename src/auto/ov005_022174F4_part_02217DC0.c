/* Split from ov005_022174F4.c; original range 0x02217DC0–0x02218008. */
#include "common.h"
#include "ov005_menu.h"
#include "sound.h"
#include "sound.h"
extern void *gOv005MenuState, *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
extern u8 gSpriteDesc64x8[];
#define STATE gOv005MenuState
#define ENGINE M2C_FIELD(gCur3DSpriteEngine,void**,0)
#define SIZE ((u32)(M2C_FIELD(ENGINE,u16*,0)<<17)>>30)
#define ATTR(tile,pal) ((u16)(((tile)>>SIZE & 0x3ff)|(pal)))

/* Draws the face graphic of the CO the detail list is currently on (BASE_INDEX) into
 * the sub screen's 3D sprite layer: the face texture and palette are loaded and its
 * tile map filled in, or the face tile is cleared when that CO is still locked. */
void Ov005RefreshEntryFace(void);

/* Refreshes the entry label of the detail list's CO (BASE_INDEX) in the main
 * screen's 3D sprite layer: the CO's face graphics and palette are loaded, or
 * the label's graphics are cleared while that CO is still locked. */
void Ov005RefreshEntryLabel(void);

#pragma opt_strength_reduction off
void func_ov005_022176a0(void);
#pragma opt_strength_reduction reset
/* D-pad input on the page-0 CO grid (twelve COs in rows of four): move the
 * selection kept in *selection up/down a whole row or left/right one slot,
 * wrapping at both ends, focus the newly selected slot and record it as the
 * menu's index, with the detail list based on the CO after it. */
void Ov005MoveCoListSelection(u8 *selection) {
extern void *gKeyState,*gOv005MenuState;
u32 old=*selection; u16 keys=M2C_FIELD(gKeyState,u16 *,2*KEY_PRESSED);s32 value=old;
if(keys&KEY_UP)value=old-OV005_MENU_CO_COLUMNS;
else if(keys&KEY_DOWN)value=old+OV005_MENU_CO_COLUMNS;
else if(keys&KEY_LEFT)value=old-1;
else if(keys&KEY_RIGHT)value=old+1;
if(value<0)value+=OV005_MENU_CO_COUNT;
if(value>OV005_MENU_CO_COUNT-1)value-=OV005_MENU_CO_COUNT;
if(value!=old)FocusSpriteSlotById(value);
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_INDEX)=value;
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX)=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_INDEX)+1;
}

/* Select the page-0 CO grid slot that `selection` records: set the menu's list
 * index to it and the detail list's base index to the CO after it, then play the
 * menu-select sound. */
void Ov005SelectCoSlot(u8 *selection) {
    M2C_UNK PlaySoundEffect(s32);
    extern void *gOv005MenuState;
    M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_INDEX) = (s16) *selection;
    M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX) = (s16) (M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_INDEX) + 1);
    PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Left/right input on the detail row's four entries: step the selection kept in
 * *selection by one, wrapping at either end (the wrap also happens while the
 * key stays held at the edge), then focus the entry's sprite slot and update
 * the entries' highlight frames. */
void Ov005MoveDetailSelection(u8 *selection) {
extern void *gKeyState;
u16 pressed;s32 old; s32 value;
old=*selection;pressed=M2C_FIELD(gKeyState,u16 *,2);value=old;
if(pressed&KEY_LEFT) {if(old<=0) {if(M2C_FIELD(gKeyState,u16 *,KEY_HELD)&KEY_LEFT)value=old-1;}else value=old-1;}
else if(pressed&KEY_RIGHT) {if(old>=OV005_MENU_DETAIL_COUNT-1) {if(M2C_FIELD(gKeyState,u16 *,KEY_HELD)&KEY_RIGHT)value=old+1;}else value=old+1;}
if(value<0)value=OV005_MENU_DETAIL_COUNT-1;
if(value>OV005_MENU_DETAIL_COUNT-1)value=0;
if(value!=old)FocusSpriteSlotById(value);
Ov005SetDetailSelection(value);
}

/* Apply a newly highlighted entry of the detail row: store it as the menu's
 * selection, highlight its sprite, remember the CO's mode with it, reload the
 * CO's face palettes and play the menu-select sound. */
void Ov005ApplyDetailSelection(u8 *selection) {
extern void *gOv005MenuState;
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SELECTION)=*selection;
Ov005SetDetailSelection(*selection);
SetCoSavedMode(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX),M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SELECTION));
Ov005LoadEntryFacePalettes(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX));
PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Creates the twelve page-0 CO grid slot sprites, one per CO: four slots to a
   row, the grid starting at (X0, Y0) with each slot a STEP_X/STEP_Y step apart. */
void Ov005AddCoGridSprites(void) {
    M2C_UNK AddSpriteSlot(s32, s32, M2C_UNK *, s32);
    extern M2C_UNK gOv005CoGridSlotDef;
    s32 i = 0;
    do {
        AddSpriteSlot((i % OV005_MENU_CO_COLUMNS) * OV005_CO_GRID_STEP_X + OV005_CO_GRID_X0,
                      (i / OV005_MENU_CO_COLUMNS) * OV005_CO_GRID_STEP_Y + OV005_CO_GRID_Y0,
                      &gOv005CoGridSlotDef, i);
        i++;
    } while (i < OV005_MENU_CO_COUNT);
}

/* Create the four slot sprites of the detail row, one per entry, laid out left to
 * right at the row's position. */
void Ov005AddDetailSprites(void) {
    M2C_UNK AddSpriteSlot(s32, s32, M2C_UNK *, s32);
    extern M2C_UNK gOv005DetailRowSlotDef;
    s32 entry;
    s32 x;

    entry = 0;
    x = OV005_DETAIL_ROW_X0;
    do {
        AddSpriteSlot(x, OV005_DETAIL_ROW_Y, &gOv005DetailRowSlotDef, entry);
        entry += 1;
        x += OV005_DETAIL_ROW_STEP;
    } while (entry < OV005_MENU_DETAIL_COUNT);
}

