/* Split from ov003_02207A54.c; original range 0x02207A54–0x02207C7C. */
#include "common.h"
#include "ds3dsprite.h"
#include "ov003_menu.h"
static inline void ResetSlot(void *p, u16 value) {
M2C_FIELD(p,s32 *,8)=M2C_FIELD(p,s32 *,4);
M2C_FIELD(p,u16 *,12)=value;
SpriteAnim_SetupFrame(p);
M2C_FIELD(p,u8 *,14)=value;
M2C_FIELD(p,u8 *,15)=M2C_FIELD(p,u8 *,14);
}

/* Point both animation slots of a sprite at anim, clear its timer and flags. */
static inline void SetSlotAnim(void *p, s32 anim) {
M2C_FIELD(p,s32 *,4)=anim;
M2C_FIELD(p,s32 *,8)=anim;
M2C_FIELD(p,u16 *,12)=0;
SpriteAnim_SetupFrame(p);
M2C_FIELD(p,u8 *,14)=0;
M2C_FIELD(p,u8 *,15)=M2C_FIELD(p,u8 *,14);
}

extern u8 data_ov003_02210ac4[];
extern u8 data_ov003_02210c44[];

/* Whether the unit-list menu is at its root mode: the low nibble of the pending
 * mode word in MENU_MODE is 0, so no submenu is open and back/close may act. */
u8 IsMenuAtRootMode(void *menu) {
    u8 atRoot;

    if (((u32) (M2C_FIELD(menu, u8 *, MENU_MODE) << 0x18) >> 0x1C) == 0) {
        atRoot = 1;
    } else {
        atRoot = 0;
    }
    return atRoot;
}

/* Whether the ov003 menu's selection context is in the split-row unit-list mode,
 * whose rows 2..4 are the three split option rows. */
u8 Ov003_IsSplitRowMode(void *menu) {
    u8 isSplit;

    if (M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), u8 *, MENU_SELECTION_MODE) == MENU_SELECT_MODE_SPLIT_ROWS) {
        isSplit = 1;
    } else {
        isSplit = 0;
    }
    return isSplit;
}

/* Reset the 6 child slots of the given structure to their initial state. */
void func_ov003_02207a8c(void *arg0) {
    s32 slotOff;
    u8 i;
    void *cfg;
    void *slot;
    void *slot2;
    void *slot3;

    cfg = M2C_FIELD(arg0, void **, 0x50);
    i = 0;
    M2C_FIELD(cfg, u16 *, 2) = (u16) M2C_FIELD(cfg, u16 *, 4);
    do {
        slotOff = i * 0x24;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 4) = 1;
        i += 1;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s16 *, 6) = 0;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s16 *, 8) = 0;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 0xA) = 0;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 0xB) = 0;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s16 *, 0xE) = 0xCD;
        slot = M2C_FIELD(arg0, s32 *, 0x48) + slotOff;
        M2C_FIELD(slot, u16 *, 0xC) = (u16) M2C_FIELD(slot, u16 *, 0xE);
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 0x10) = 8;
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 0x12) = 0;
        slot2 = M2C_FIELD(arg0, s32 *, 0x48) + slotOff;
        M2C_FIELD(slot2, u8 *, 0x11) = (u8) M2C_FIELD(slot2, u8 *, 0x12);
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 0x14) = 5;
        slot3 = M2C_FIELD(arg0, s32 *, 0x48) + slotOff;
        M2C_FIELD(slot3, s8 *, 0x13) = (s8) M2C_FIELD(slot3, s8 *, 0x14);
        M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x48) + slotOff), s8 *, 0x15) = 1;
    } while ((u32) i < 6U);
    M2C_FIELD(arg0, u8 *, 0x38) = (u8) (M2C_FIELD(arg0, u8 *, 0x38) | 0x20);
}

#pragma thumb off
void Ov003_ApplyRowSelectionAnimations(void *arg0) {
void func_ov003_02207c7c(void *); void DrawMapSelectLabel(void *);
s32 selStep,selLevel,selId,selMode,selValue,selAux; void *row; s32 rowIndex,rowOffset; void *sprite,*pager;
sprite=M2C_FIELD(arg0,void **,0x50);rowIndex=0;
M2C_FIELD(sprite,u16 *,2)=M2C_FIELD(sprite,u16 *,4);
if((s32)*M2C_FIELD(arg0,u8 **,0x44)>0){
rowOffset=0;
do{
row=M2C_FIELD(arg0,u8 **,0x48)+rowOffset;
pager=*M2C_FIELD(arg0,void ***,0x5c);
if(pager!=NULL)selId=M2C_FIELD(pager,u16 *,MAP_SELECT_ENTRY_ID);else selId=-1U;
if(rowIndex==(u8)(selId-MAP_SELECT_ROW_ID_BASE)){selValue=256;selAux=16;selStep=1;selLevel=2;selMode=3;}
else{selValue=205;selAux=8;selStep=0;selLevel=5;selMode=1;}
M2C_FIELD(row,s8 *,MAP_SELECT_ROW_ANIM_STEP)=selStep;
M2C_FIELD(row,s8 *,MAP_SELECT_ROW_ANIM_LEVEL)=selLevel;
M2C_FIELD(row,s8 *,MAP_SELECT_ROW_ANIM_MODE)=selMode;
M2C_FIELD(row,s16 *,MAP_SELECT_ROW_ANIM_VALUE)=selValue;
M2C_FIELD(row,s8 *,MAP_SELECT_ROW_ANIM_AUX)=selAux;
rowOffset+=MAP_SELECT_ROW_STRIDE;rowIndex++;
}while(rowIndex<(s32)*M2C_FIELD(arg0,u8 **,0x44));
}
DrawMapSelectLabel(arg0);func_ov003_02207c7c(arg0);
}
/* Index of the row selected in the map-select list: the pager's current entry id
 * minus MAP_SELECT_ROW_ID_BASE, or 0xFF when no pager is open. */
u8 Ov003_GetSelectedRowIndex(void *state) {
    s32 rowId;
    void *pager;

    pager = *M2C_FIELD(state, void ***, 0x5C);
    if (pager != NULL) {
        rowId = M2C_FIELD(pager, u16 *, MAP_SELECT_ENTRY_ID);
    } else {
        rowId = -1;
    }
    return (u8) (rowId - MAP_SELECT_ROW_ID_BASE);
}

void func_ov003_02207c7c(void *arg0);

/* True when the menu's current selection is in the split-row layout (mode 8) and
 * rowIndex names one of its split rows (2..4). */
u8 Ov003_IsSplitRow(void *menu, s32 rowIndex);

/* Redraw the label of the ov003 map-select screen once its transition timer has
 * run out: clear 3D-sprite layer 1 on the top-screen engine, format the name of
 * the selected row and draw it, then flip the label's blink bit. */
void DrawMapSelectLabel(void *arg0);

/* Whether the menu's action timer (MENU_ACTION) is still running, i.e. a row
 * animation is playing, so the menu should not play touch-move sounds yet. */
u8 IsMenuActionRunning(void *menu);

/* Builds the map-select label's 3D-sprite transform on the sub-screen engine:
 * reads the two label tween channels (1.0 when the label is idle), shows or
 * hides its layer from whether both are non-zero, and writes the scale transform
 * into the bank's second matrix. */
void UpdateMapSelectLabelTransform(void *arg0);

/* Reset the three animation slots of every map-select preview row, and the two
   slots of the label's shared animation pair, ready for the new selection. */
void Ov003_ResetListRowAnimations(void *screen);

#pragma push
#pragma scheduling off
void Ov003_RefreshListRowAnimations(void *arg0, s32 arg1, s32 arg2);
#pragma pop
/* Step the tween of each preview row's three animations, then the screen's own
 * two animations, and refresh the label transforms. */
void StepMapSelectAnimations(void *screen);

