/* Split from ov005_022174F4.c; original range 0x022174F4–0x022176A0. */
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
void Ov005RefreshEntryFace(void) {
extern void *gOv005MenuState, *gCur3DSpriteEngine, *g3DSpriteEngineSub;
s32 coId = M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX);
void *saved = gCur3DSpriteEngine;
gCur3DSpriteEngine = g3DSpriteEngineSub;
if (IsCoUnlocked(M2C_FIELD(gOv005MenuState, s16 *, OV005_MENU_BASE_INDEX))) {
MI_CpuFill32(0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xc), 0x40);
LoadFaceTexture(coId, 8, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xc) + 0x40);
LoadFacePalette(coId, 8, 2, 0, 0);
FillFaceTileMap(8, 12, 0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20), 1, 0, 0);
M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 1;
SetShogunColorFileDirectory();
} else {
ClearTileRect(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20) + 0x18, 0x14, 0x18);
M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 1;
}
gCur3DSpriteEngine = saved;
}

/* Refreshes the entry label of the detail list's CO (BASE_INDEX) in the main
 * screen's 3D sprite layer: the CO's face graphics and palette are loaded, or
 * the label's graphics are cleared while that CO is still locked. */
void Ov005RefreshEntryLabel(void) {
extern void *gOv005MenuState,*gCur3DSpriteEngine,*g3DSpriteEngineMain;
s32 coId=M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX);
void *saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
if(IsCoUnlocked(M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_BASE_INDEX)))
LoadFaceTextureAndPalette(coId,OV005_LABEL_VRAM_OFFSET,OV005_LABEL_PALETTE);
else MI_CpuFill32(0,M2C_FIELD(g3DSpriteEngineMain,s32 *,0x1c)+OV005_LABEL_VRAM_OFFSET,OV005_LABEL_CLEAR_SIZE);
gCur3DSpriteEngine=saved;
M2C_FIELD(gOv005MenuState,s16 *,OV005_MENU_SCROLL_VEL)=-1;
}

#pragma opt_strength_reduction off
void func_ov005_022176a0(void);
#pragma opt_strength_reduction reset
/* D-pad input on the page-0 CO grid (twelve COs in rows of four): move the
 * selection kept in *selection up/down a whole row or left/right one slot,
 * wrapping at both ends, focus the newly selected slot and record it as the
 * menu's index, with the detail list based on the CO after it. */
void Ov005MoveCoListSelection(u8 *selection);

/* Select the page-0 CO grid slot that `selection` records: set the menu's list
 * index to it and the detail list's base index to the CO after it, then play the
 * menu-select sound. */
void Ov005SelectCoSlot(u8 *selection);

/* Left/right input on the detail row's four entries: step the selection kept in
 * *selection by one, wrapping at either end (the wrap also happens while the
 * key stays held at the edge), then focus the entry's sprite slot and update
 * the entries' highlight frames. */
void Ov005MoveDetailSelection(u8 *selection);

/* Apply a newly highlighted entry of the detail row: store it as the menu's
 * selection, highlight its sprite, remember the CO's mode with it, reload the
 * CO's face palettes and play the menu-select sound. */
void Ov005ApplyDetailSelection(u8 *selection);

/* Creates the twelve page-0 CO grid slot sprites, one per CO: four slots to a
   row, the grid starting at (X0, Y0) with each slot a STEP_X/STEP_Y step apart. */
void Ov005AddCoGridSprites(void);

/* Create the four slot sprites of the detail row, one per entry, laid out left to
 * right at the row's position. */
void Ov005AddDetailSprites(void);

