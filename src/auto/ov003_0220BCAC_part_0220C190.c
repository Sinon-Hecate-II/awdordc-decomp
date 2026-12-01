/* Split from ov003_0220BCAC.c; original range 0x0220C190–0x0220C6C8. */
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

void func_ov003_0220bf98(void *a);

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
void Ov003_ActivateUnitListEntry(void *arg, s32 index){
extern void *g3DSpriteEngineSub;
s32 IsUnitAvailable(s32);
u8 *menu=arg,*selection,*desc; s32 type,value,isModeOne;void *unit;u32 unitId;
menu[MENU_FLAGS]|=MENU_FLAG_PENDING;
desc=*(u8**)((u8*)M2C_FIELD(menu,void**,MENU_ROWS)+index*MENU_ROW_STRIDE);
selection=M2C_FIELD(menu,u8**,MENU_SELECTION);
type=desc[MENU_DESC_TYPE];value=desc[MENU_DESC_VALUE];selection[selection[MENU_SELECTION_MODE]]=index;
selection=M2C_FIELD(menu,u8**,MENU_SELECTION);isModeOne=selection[MENU_SELECTION_MODE]==1;
if((u8)isModeOne){
unit=*M2C_FIELD(menu,void***,MENU_SELECTED_UNIT);
unitId=unit?M2C_FIELD(unit,u16*,8):-1;
if((u8)(unitId-11)==1 && !IsUnitAvailable(8)){type=MENU_ENTRY_INFO;value=5;}
}
switch(type){
case MENU_ENTRY_UNIT:menu[MENU_ACTION]=49;Ov003_SetRowAnimation(menu,value);Ov003_RefreshListRowAnimations(menu,0,(u8)index);Clear3DSpriteLayerSub(1);M2C_FIELD(g3DSpriteEngineSub,u8*,0x46)|=2;PlaySoundEffect(0x1000d);break;
case MENU_ENTRY_INFO:EnableMapConfirm();SetMapCategory(value);Ov003_RefreshListRowAnimations(menu,0,(u8)index);Sprite_ResumeAnimation(menu);PlaySoundEffect(0x1000e);break;
case MENU_ENTRY_SUBMENU:switch(desc[MENU_DESC_VALUE]){case 0:case 1:case 2:PlaySoundEffect(0x1000d);RequestMenuMode(menu,1);CreateCampaignSavePanel(value,menu);break;case 3:PlaySoundEffect(0x1000d);RequestMenuMode(menu,3);CreateEraseAllSaveDataAction(menu);break;}break;
}
}

/* Confirm the menu's current row with the given value: for the modes that confirm the
 * menu, leave it; otherwise store the value as the row's current value and, when the
 * row is not the idle row, play its select animation and queue the screen update. */
void Ov003_ConfirmRowValue(void *arg0, int arg1) {
 extern void *g3DSpriteEngineSub;
 u8 *menu=arg0; u8 *row; int rowValue;
 menu[MENU_FLAGS]&=~MENU_FLAG_PENDING;
 row=*(u8 **)(menu+MENU_SELECTION); rowValue=row[MENU_ROW_VALUE];
 PlaySoundEffect(0x1000f);   /* SOUND_MENU_CANCEL */
 if((u8)((((unsigned int)menu[MENU_MODE]<<24)>>28)==MENU_MODE_FIRST) || (u8)((((unsigned int)menu[MENU_MODE]<<24)>>28)==MENU_MODE_SECOND)){menu[MENU_SELECT_MODE]=1;DisableMapConfirm();Sprite_ResumeAnimation(menu);}
 menu[MENU_FLAGS]&=~MENU_FLAG_ANIM;
 row=*(u8 **)(menu+MENU_SELECTION);row[row[MENU_ROW_COUNT]]=arg1;
 if(rowValue!=16){menu[MENU_ACTION]=30;Ov003_SetRowAnimation(menu,rowValue);Ov003_RefreshListRowAnimations(menu,5,MENU_MODE_IDLE);Clear3DSpriteLayerSub(1);M2C_FIELD(g3DSpriteEngineSub,u8 *,0x46)|=2;}
 else {DisableMapConfirm();Sprite_ResumeAnimation(menu);}
}

/* Queue a mode switch for the menu: mark the mode byte as pending
 * (MENU_FLAGS) and store the low nibble of `mode` in the menu's MENU_MODE byte. */
void RequestMenuMode(void *menu, s32 mode) {
    u8 modeValue = mode;

    M2C_FIELD(menu, u8 *, MENU_FLAGS) |= MENU_FLAG_MODE;
    ((Ov003ModeByte *)((u8 *)menu + MENU_MODE))->mode = modeValue;
}

/* Apply the menu action deferred on this UI object: clear its pending bit and set the
   display engine's plane bits, then run the mode - 1 confirms the highlighted unit
   selection, 2 redraws the unit label, 3 resets the selection buffer. */
void RunPendingMenuAction(void *arg0) {
    s32 IsMapConfirmEnabled(void);
    void DrawMapSelectLabel(void *);
    void Ov003_ConfirmRowValue(void *, s32);
    void ClearTextChars(void);
    extern void **gCur3DSpriteEngine;

    u8 *obj = (u8 *)arg0;
    u32 state = obj[0x38];

    if (!(((u32)state << 27) >> 31)) {
        return;
    }
    obj[0x38] &= ~0x10;

    {
        u16 * volatile disp0;
        disp0 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp0 = (u16)((*disp0 & ~0x1) | 0x1);
    }
    {
        u16 * volatile disp1;
        disp1 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp1 = (u16)(*disp1 & ~0x2);
    }
    {
        u16 * volatile disp2;
        disp2 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp2 = (u16)(*disp2 & ~0x4);
    }
    {
        u16 * volatile disp3;
        disp3 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp3 = (u16)(*disp3 & ~0x8);
    }
    {
        u16 * volatile disp4;
        disp4 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp4 = (u16)(*disp4 & ~0x10);
    }
    {
        u16 * volatile disp5;
        disp5 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp5 = (u16)(*disp5 & ~0x20);
    }
    {
        u16 * volatile disp6;
        disp6 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp6 = (u16)(*disp6 & ~0x100);
    }
    {
        u16 * volatile disp7;
        disp7 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp7 = (u16)(*disp7 & ~0x200);
    }
    {
        u16 * volatile disp8;
        disp8 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp8 = (u16)(*disp8 & ~0x400);
    }
    {
        u16 * volatile disp9;
        disp9 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp9 = (u16)(*disp9 | 0x800);
    }
    {
        u16 * volatile disp10;
        disp10 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp10 = (u16)(*disp10 & ~0x1000);
    }
    {
        u16 * volatile disp11;
        disp11 = (u16 *)(*(u8 **)gCur3DSpriteEngine + 0x12);
        *disp11 = (u16)(*disp11 | 0x2000);
    }

    {
        u32 mode = ((Ov003ModeByte *)(obj + 0x36))->mode;

        switch (mode) {
        case 0:
            break;
        case 1: {
            s32 canConfirm = IsMapConfirmEnabled();
            if (canConfirm == 0) {
                return;
            }
            DrawMapSelectLabel(obj);
            {
                u16 *unit = **(u16 ***)(obj + 0x5c);
                s32 sel;
                if (unit != 0) {
                    sel = (s32)unit[4];
                } else {
                    sel = -1;
                }
                sel = sel - 0xb;
                Ov003_ConfirmRowValue(obj, (s32)(u8)sel);
            }
            return;
        }
        case 2: {
            DrawMapSelectLabel(obj);
            return;
        }
        case 3: {
            ClearTextChars();
            return;
        }
        }
    }
    return;
}

/* Tail-call thunk to the unit-list menu's scene setup: build the menu's sprites,
 * palettes and buttons (func_ov003_022066d8), forwarding the menu object in r0. */
void Ov003_SetupUnitListMenuEntry(void) {
    M2C_UNK func_ov003_022066d8();
    func_ov003_022066d8();
}

/* Tail-call thunk to the unit-list menu's scene draw/update (func_ov003_02209310),
 * forwarding the menu object already in r0. */
void Ov003_DrawUnitListMenuEntry(void) {
    M2C_UNK func_ov003_02209310();
    func_ov003_02209310();
}

/* Tail-call thunk to the unit-list menu's per-frame logic update (Ov003_UpdateMenu),
 * forwarding the menu object already in r0. */
void Ov003_UpdateUnitListMenuEntry(void) {
    M2C_UNK Ov003_UpdateMenu();
    Ov003_UpdateMenu();
}

