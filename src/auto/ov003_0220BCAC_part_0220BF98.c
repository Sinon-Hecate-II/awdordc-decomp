/* Split from ov003_0220BCAC.c; original range 0x0220BF98–0x0220C0E8. */
#include "common.h"
#include "ds3dsprite.h"
#include "ov003_menu.h"
#include "sprite_grid.h"

#pragma push
#pragma opt_propagation off
static inline void SetSliderPosition(void *p,s16 value) {
M2C_FIELD(p,s16 *,18)=value;
if(M2C_FIELD(p,s16 *,22)>=value) {
s16 low=M2C_FIELD(p,s16 *,20);
M2C_FIELD(p,s16 *,18)=value>=low?value:low;
}
}
#pragma pop

typedef struct {
    u8 mode : 4;
    u8 unk_4 : 4;
} Ov003ModeByte;

void RequestMenuMode(void *, s32);
#pragma opt_propagation off
void Ov003_ResetUnitListOptions(void *arg0);
#pragma opt_propagation reset
/* The tile id of the cell the player last tapped in the selected unit's cell list
 * (SPRITE_CELL_LIST_CLICK_ID), -1 when none was tapped; the unit-list rows encode
 * their row index as tile id row + 11. */
s8 Ov003_GetSelectedUnitClickedTile(void *unitList);

/* Clear sprite layer 1 of the top-screen 3D sprite engine and mark that layer
 * dirty so the engine re-uploads it; used when a unit-list row is selected. */
void Ov003_ClearSubSpriteLayer1(void);

void func_ov003_0220bf98(void *a) {
M2C_UNK UpdateSpriteAnimation(s32);M2C_UNK StepMapSelectAnimations(void *);
s32 offset,flag,i;
UpdateSpriteAnimation(M2C_FIELD(a,s32 *,0x54));
flag=M2C_FIELD(a,u8 *,0x34)!=0;
if((u8)flag){StepMapSelectAnimations(a);return;}
UpdateSpriteAnimation(M2C_FIELD(a,s32 *,0x50));
i=0;if((s32)*M2C_FIELD(a,u8 **,0x44)<=0)return;
offset=0;do {
u32 x,y;
s32 value,limit,delta,v;
u32 address = (u32)M2C_FIELD(a,void **,0x48);
void *p = (void *)(offset + address);
x=M2C_FIELD(p,u8 *,0x11);y=M2C_FIELD(p,u8 *,0x12);
if(x==y){
 value=M2C_FIELD(p,s8 *,0x13);delta=M2C_FIELD(p,s8 *,0x15);
 limit=M2C_FIELD(p,s8 *,0x14);v=value+delta;
 if(v<=limit){if(v<0)v=0;limit=v;}
 M2C_FIELD(p,s8 *,0x13)=limit;
}else{
 value=M2C_FIELD(p,s8 *,0x13);delta=M2C_FIELD(p,s8 *,0x15);
 limit=M2C_FIELD(p,s8 *,0x14);v=value-delta;
 if(v<=limit){if(v<0)v=0;limit=v;}
 M2C_FIELD(p,s8 *,0x13)=limit;
}
y=M2C_FIELD(p,u8 *,0x12);
if(M2C_FIELD(p,u8 *,0x11)!=y&&M2C_FIELD(p,s8 *,0x13)==0)M2C_FIELD(p,u8 *,0x11)=y;
limit=M2C_FIELD(p,u16 *,14);x=M2C_FIELD(p,u16 *,12);delta=M2C_FIELD(p,u8 *,16);
if(x<(u32)limit){
 v=x+delta;if(v<=limit){if(v<205)v=205;limit=v;}
 M2C_FIELD(p,u16 *,12)=limit;
}else{
 v=x-delta;if(v>256)limit=256;else if(v>=limit)limit=v;
 M2C_FIELD(p,u16 *,12)=limit;
}
i++;offset+=36;
}while(i<(s32)*M2C_FIELD(a,u8 **,0x44));
}

/* Apply the options menu's music and sound-effect volume sliders to the game
 * settings: the two scroll bars at +0x60 (music) and +0x64 (sound effects) of the
 * options object hold the values. */
void ApplySoundVolumeSliders(void *options);

#pragma opt_propagation off
void func_ov003_0220c10c(void *arg0);
#pragma opt_propagation reset

/* Activates the unit-list row under the cursor: records the row index in the
 * current selection slot, then runs the row's action (select the unit, show its
 * information, or open its submenu), with the row's descriptor deciding which. */
void Ov003_ActivateUnitListEntry(void *arg, s32 index);

/* Confirm the menu's current row with the given value: for the modes that confirm the
 * menu, leave it; otherwise store the value as the row's current value and, when the
 * row is not the idle row, play its select animation and queue the screen update. */
void Ov003_ConfirmRowValue(void *arg0, int arg1);

/* Queue a mode switch for the menu: mark the mode byte as pending
 * (MENU_FLAGS) and store the low nibble of `mode` in the menu's MENU_MODE byte. */
void RequestMenuMode(void *menu, s32 mode);

/* Apply the menu action deferred on this UI object: clear its pending bit and set the
   display engine's plane bits, then run the mode - 1 confirms the highlighted unit
   selection, 2 redraws the unit label, 3 resets the selection buffer. */
void RunPendingMenuAction(void *arg0);

/* Tail-call thunk to the unit-list menu's scene setup: build the menu's sprites,
 * palettes and buttons (func_ov003_022066d8), forwarding the menu object in r0. */
void Ov003_SetupUnitListMenuEntry(void);

/* Tail-call thunk to the unit-list menu's scene draw/update (func_ov003_02209310),
 * forwarding the menu object already in r0. */
void Ov003_DrawUnitListMenuEntry(void);

/* Tail-call thunk to the unit-list menu's per-frame logic update (Ov003_UpdateMenu),
 * forwarding the menu object already in r0. */
void Ov003_UpdateUnitListMenuEntry(void);

