/* Split from main_020B8CCC.c; original range 0x020B99AC–0x020B9BAC. */
#include "common.h"
#include "sound.h"
#include "battle_map.h"
#include "ds3dsprite.h"
typedef struct { u8 value; u8 flag; } Unk020BChoice;
typedef struct UiB8ccc {u8 pad[0x40];u32 a:18;u32 tile:8;u32 b:6;u8 pad44[0x15];u8 mode:4;u8 active:1;u8 c:3;u8 reset;u8 pad5b[9];s8 *state;} UiB8ccc;

static inline s32 MulUiB8ccc(s32 a,s32 b){return ((s64)a*b+0x800)>>12;}
static inline u8 IsUiB8ccc(UiB8ccc *p){return p->state[11]==1 || (p->active && p->state[12]==1);}

#pragma optimization_level 2
void func_020b8ccc(void *a);
#pragma optimization_level 4
/* Close the current sub-screen and return to the map: switch to the main 3D
 * sprite engine, clear its two overlay layers, mark them dirty, redraw the map
 * view and release the map's overlay, then restore the previous engine. */
void ReturnToMapView(void);

/* Create the scrollable menu list (gMenuListClass) owned by `owner`; owner 0
 * asks for the default owner, 7 (the screen the menus are created under). */
void CreateMenuList(s32 owner);

#pragma optimization_level 2
#pragma opt_common_subs off
void DrawFundsCostRow(s32 x,s32 y,s32 a,s32 b,s32 c);
#pragma opt_common_subs reset
#pragma optimization_level 4
/* Start the production row's funds count-up: reset its elapsed-frame counter, set
 * the count-up to run for 8 frames, play the unit-arrival sound at the map cursor's
 * target tile, and in fast-animation mode remove the row straight away instead of
 * animating the count-up. */
void ProductionMenu_StartCountUp(void *row);

/* Advance the production menu's funds count-up by one frame: ease the displayed
 * funds from the player's current funds down to what is left after the row's
 * unit cost, redraw the funds line with it, tick a sound every fourth frame, and
 * once the count-up is over hand the row object on to the sprite state. */
void UpdateProductionFundsRow(void *row);

/* Confirm a row of the unit-production menu: build the row's kind on the tile
 * the cursor is aimed at, move the cursor onto it, record the build command for
 * the link peer, run the map's unit-built event (14) and hand the map back to
 * normal cursor input. */
void ProductionMenu_ConfirmBuild(void *row);

/* Create the production menu's row object for unit kind `kind` (the row then
 * counts the kind's cost up on the funds line).  `screen` is not used here. */
void CreateProductionMenuRow(s32 kind, s32 screen);

/* Draws the selected unit's cost and projected balance, then updates the unit info panel. */
void DrawProductionUnitPreview(u8 unitKind);

void ProductionMenu_HandleInput(u8 *selection);

/* Confirms the selected row of the unit-production menu: a kind the player cannot
 * afford only plays the error sound, and otherwise the per-kind cost row is opened
 * on the menu screen while a unit record is free; either refusal shows a message
 * instead. The sprite slots are cleared and the screen finished afterwards. */
void ProductionMenu_ConfirmSelection(u8 *selection);

/* Cancel out of the unit-production menu: play the back sound, hide the menu's
 * sprite slots and resume the production menu screen's animation. */
void ProductionMenu_Cancel(void);

/* The production menu's row-change handler: draw the preview of the selected
 * entry's unit kind and play the menu's cursor-move sound. */
void ProductionMenu_PreviewSelection(u8 *selection);

/* Open the unit-production menu on the property tile at (x, y): pick the build
 * mask from the tile's terrain kind (the ground facilities offer the ground
 * kinds, an airport the air kinds and a port the naval kinds), rebuild the
 * menu's entry list from that mask and create the production menu screen. */
void OpenProductionMenu(s32 x, s32 y);

#pragma push
#pragma opt_common_subs off
void BuildProductionMenuEntries(s8 mask);
#pragma pop
/* Wipe the current 3D-sprite engine's terrain layer (layer 1) tile buffer and
 * mark that layer dirty so the engine uploads it again.  The layer's buffer
 * pointer is passed along as well; Clear3DSpriteLayer only uses the layer
 * number and looks the buffer up itself. */
void ClearTerrainLayerTiles(void);

#pragma opt_common_subs off
void DrawProductionMenuColumnEntries(s32 arg0,s32 arg1,s32 arg2) {
M2C_UNK DrawLocalizedTextToTilemap(M2C_UNK,M2C_UNK,M2C_UNK,M2C_UNK,u16,u16);
void DrawTilemapNumber(M2C_UNK,M2C_UNK,M2C_UNK,M2C_UNK,u16,u16);
M2C_UNK WriteUnitKindTileQuad(M2C_UNK,M2C_UNK,M2C_UNK,M2C_UNK,u16,u8,u8);
M2C_UNK GetUnitBuildCostTimes10(M2C_UNK,M2C_UNK);
extern u8 gProductionChoices[],gUnitKindStats[];
extern void *gCur3DSpriteEngine; extern void **gCurrentMap;
s32 left; s32 right; s32 x;
s32 y=arg1+1;
u8 *ptr=gProductionChoices+arg2*2;
u16 mode, color; s32 row; u16 i;

s32 value; u32 kind;
right=(s16)(arg0+14); left=(u16)(arg0+1); x=(s16)(arg0+3);
i=0; do {
kind=ptr[i*2]; if(!kind)break;
if(*(i*2+ptr+1)){mode=3;color=256;}else{mode=0;color=M2C_FIELD(*gCurrentMap,u16*,0x52a8);}
row=y+i*2;
DrawLocalizedTextToTilemap(x,(s16)row,M2C_FIELD(gCur3DSpriteEngine,s32*,0x24),M2C_FIELD(gUnitKindStats,s32*,kind*112),0,mode);
value=GetUnitBuildCostTimes10(M2C_FIELD(*gCurrentMap,u16*,0x52a4),ptr[i*2]);
DrawTilemapNumber(right,(s16)row,M2C_FIELD(gCur3DSpriteEngine,s32*,0x24),value,0,mode);
WriteUnitKindTileQuad(M2C_FIELD(gCur3DSpriteEngine,s32*,0x24),left,(u16)row,ptr[i*2],color,0,0);
i++; } while(i<7);
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,0x3a)=0;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,0x42)=0;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,0x3c)=0;
M2C_FIELD(*(void**)gCur3DSpriteEngine,u16*,0x44)=0;
M2C_FIELD(gCur3DSpriteEngine,u8*,0x46)|=2;
}
#pragma opt_instruction_scheduling off
void AddProductionMenuColumnSprites(s32 a, s32 b, s32 c) {
M2C_UNK AddSpriteSlot(s32, s32, M2C_UNK *, s32);
extern u8 gProductionChoices[];
extern M2C_UNK data_02129150;
s32 i;
s32 y;
s32 x;
Unk020BChoice *p;

x = a + 1;
x <<= 3;
y = (b + 1) << 3;
i = 0;
p = (Unk020BChoice *)gProductionChoices;
do {
    if (p[c + i].value == 0) return;
    AddSpriteSlot(x, y, &data_02129150, c + i);
    i++;
    y += 16;
} while (i < 7);
}
#pragma opt_instruction_scheduling reset
/* Draw one column of the unit-production menu: the bordered window at (x, y)
 * and then the column's rows, starting at entry `first`. */
void DrawProductionMenuColumn(s32 x, s32 y, s32 first);

/* Lay out the sprite slots for the unit-production menu's entries: one column of
   7 when the list fits on a single page, otherwise two columns split across the
   page, then focus the first slot. */
void CreateProductionMenuSprites(void);

/* Draw the unit-production menu's windowed columns: a single column when the
 * list fits on one page, otherwise two columns split across the page. */
void DrawProductionMenuColumns(void);

