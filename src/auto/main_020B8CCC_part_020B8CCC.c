/* Split from main_020B8CCC.c; original range 0x020B8CCC–0x020B90D8. */
#include "common.h"
#include "sound.h"
#include "battle_map.h"
#include "ds3dsprite.h"
typedef struct { u8 value; u8 flag; } Unk020BChoice;
typedef struct UiB8ccc {u8 pad[0x40];u32 a:18;u32 tile:8;u32 b:6;u8 pad44[0x15];u8 mode:4;u8 active:1;u8 c:3;u8 reset;u8 pad5b[9];s8 *state;} UiB8ccc;

static inline s32 MulUiB8ccc(s32 a,s32 b){return ((s64)a*b+0x800)>>12;}
static inline u8 IsUiB8ccc(UiB8ccc *p){return p->state[11]==1 || (p->active && p->state[12]==1);}

#pragma optimization_level 2
void func_020b8ccc(void *a){
s32 IsListRowUnavailable(s32);void RedrawListRows(s32);s32 GetUiMode(void);s32 GetScreenTransitionType(void);s32 CanStartScreenTransition(void);void StartShortScreenTransition(s32);void SetUiMode(s32,s32);M2C_UNK PlaySoundEffect(s32);void CloseMenuListThunk(void);void CancelAndCloseMenuList(void);void MenuSpriteUpdate(void *);void ScrollListUp(void *);void ScrollListDown(void *);s32 FX_Div(s32,s32);void DrawFrameBorder(s32,s16,s32,s16,u16,s32,s32);
extern u16 *gKeyState;extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
s16 step; void *old;s32 size,h,pos,v,t,pal;UiB8ccc *p;
if(M2C_FIELD(a,s16*,0x3c)==0){
t=M2C_FIELD(a,s16*,0x40)*2;v=M2C_FIELD(a,s16*,0x3e);
if(v!=t){h=t-v;if(h<0)h=-h;step=h>>1;if(step==0)step=1;if(v>t)M2C_FIELD(a,s16*,0x3e)-=step;else M2C_FIELD(a,s16*,0x3e)+=step;M2C_FIELD(a,s16*,0x3c)=1;RedrawListRows(M2C_FIELD(a,s16*,0x3e));}
}else M2C_FIELD(a,s16*,0x3c)=0;
if(M2C_FIELD(a,s16*,0x46)==0){
if(IsListRowUnavailable(M2C_FIELD(a,s16*,0x38))){
if(GetUiMode()==2){
if(M2C_FIELD(a,s16*,0x38)!=GetScreenTransitionType() && CanStartScreenTransition() && IsListRowUnavailable(M2C_FIELD(a,s16*,0x38)))StartShortScreenTransition(M2C_FIELD(a,s16*,0x38));
}else SetUiMode(2,M2C_FIELD(a,s16*,0x38));
}
}else M2C_FIELD(a,s16*,0x46)--;
M2C_FIELD(a,s16*,0x36)=M2C_FIELD(a,s16*,0x38);
M2C_FIELD(a,s16*,0x38)=M2C_FIELD(a,s16*,0x40)+M2C_FIELD(a,s16*,0x3a);
if(M2C_FIELD(a,s16*,0x36)!=M2C_FIELD(a,s16*,0x38)){M2C_FIELD(a,s16*,0x46)=4;PlaySoundEffect(0x10019);}
p=M2C_FIELD(a,UiB8ccc**,0x48);if(M2C_FIELD(a,s16*,0x40)==0)p->tile=(u16)(p->mode+2);else p->tile=(u16)p->mode;p->reset=0;
p=M2C_FIELD(a,UiB8ccc**,0x4c);if(M2C_FIELD(a,s16*,0x40)==M2C_FIELD(a,s16*,0x42)-6)p->tile=(u16)(p->mode+2);else p->tile=(u16)p->mode;p->reset=0;
if(*gKeyState&1){CloseMenuListThunk();return;}if(*gKeyState&2){CancelAndCloseMenuList();return;}
MenuSpriteUpdate(M2C_FIELD(a,void**,0x48));MenuSpriteUpdate(M2C_FIELD(a,void**,0x4c));MenuSpriteUpdate(M2C_FIELD(a,void**,0x50));
if(IsUiB8ccc(M2C_FIELD(a,UiB8ccc**,0x48)))ScrollListUp(a);
if(IsUiB8ccc(M2C_FIELD(a,UiB8ccc**,0x4c)))ScrollListDown(a);
if(IsUiB8ccc(M2C_FIELD(a,UiB8ccc**,0x50))){CloseMenuListThunk();return;}
old=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
h=M2C_FIELD(a,s16*,0x42)<<12;pos=M2C_FIELD(a,s16*,0x40)<<12;
size=((s64)FX_Div(0x62000,h)*0x6000+0x800)>>12;
v=MulUiB8ccc(FX_Div(0x62000-size,h-0x6000),pos);
t=size>>12;if(t>98)t=98;else if(t<1)t=1;
pal=0x35c;
DrawFrameBorder(248,(v>>12)+40,2,t,((pal+0xa3)&(pal>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void**,0),u16*,0)<<17)>>30)))|0xb000,0,2);
gCur3DSpriteEngine=old;
}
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
void DrawProductionMenuColumnEntries(s32 arg0,s32 arg1,s32 arg2);
#pragma opt_instruction_scheduling off
void AddProductionMenuColumnSprites(s32 a, s32 b, s32 c);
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

