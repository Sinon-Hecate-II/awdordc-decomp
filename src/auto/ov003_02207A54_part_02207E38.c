/* Split from ov003_02207A54.c; original range 0x02207E38–0x0220828C. */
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
u8 IsMenuAtRootMode(void *menu);

/* Whether the ov003 menu's selection context is in the split-row unit-list mode,
 * whose rows 2..4 are the three split option rows. */
u8 Ov003_IsSplitRowMode(void *menu);

/* Reset the 6 child slots of the given structure to their initial state. */
void func_ov003_02207a8c(void *arg0);

#pragma thumb off
void Ov003_ApplyRowSelectionAnimations(void *arg0);
/* Index of the row selected in the map-select list: the pager's current entry id
 * minus MAP_SELECT_ROW_ID_BASE, or 0xFF when no pager is open. */
u8 Ov003_GetSelectedRowIndex(void *state);

void func_ov003_02207c7c(void *arg0);

/* True when the menu's current selection is in the split-row layout (mode 8) and
 * rowIndex names one of its split rows (2..4). */
u8 Ov003_IsSplitRow(void *menu, s32 rowIndex) {
    s32 Ov003_IsValueInRange(s32, s32, s32);
    s32 var_r0;

    if (M2C_FIELD(M2C_FIELD(menu, void **, MENU_SELECTION), u8 *, MENU_SELECTION_MODE) == MENU_SELECT_MODE_SPLIT_ROWS) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    if ((var_r0 & 0xFF) && (Ov003_IsValueInRange(rowIndex, 2, 4) != 0)) {
        var_r0 = 1;
    } else {
        var_r0 = 0;
    }
    return (u8) var_r0;
}

/* Redraw the label of the ov003 map-select screen once its transition timer has
 * run out: clear 3D-sprite layer 1 on the top-screen engine, format the name of
 * the selected row and draw it, then flip the label's blink bit. */
void DrawMapSelectLabel(void *arg0) {
    extern u16 **gCur3DSpriteEngine;
    extern u16 **g3DSpriteEngineSub;
    M2C_UNK Clear3DSpriteLayer(s32);
    void *BuildSaveSlotText(s32,u8);
    s32 GetLocalizedText(s32);
    void StringCopy(void *,void *);
    s32 StringFormat(void *,void *,...);
    void DrawTextLine(s32,s32,s32,void *,u16,u16);
    extern char sTextPassThroughFormat[];
    u16 **saved=gCur3DSpriteEngine;
    char text[256];
    s32 scale;
    void *current,*kindDesc;
    u8 flag,kind,rowId,oldFlags,flags;
    u32 bit;
    gCur3DSpriteEngine=g3DSpriteEngineSub;
    Clear3DSpriteLayer(1);
    flag=M2C_FIELD(arg0,u8 *,0x34)!=0;
    if(!flag){
    current=*M2C_FIELD(arg0,void ***,0x5c);
    flags=M2C_FIELD(arg0,u8 *,0x38);
    kindDesc=M2C_FIELD(arg0,void **,0x3c);
    rowId=(u8)((current?M2C_FIELD(current,u16 *,MAP_SELECT_ENTRY_ID):-1)-MAP_SELECT_ROW_ID_BASE);
    bit=((u32)flags<<29)>>31;
    kind=M2C_FIELD(kindDesc,u8 *,MAP_SELECT_KIND);
    scale=(bit<<8)-bit+1;
    switch(kind){
    case 9:StringCopy(text,BuildSaveSlotText(0,rowId));break;
    case 11:StringCopy(text,BuildSaveSlotText(5,rowId));break;
    case 10:StringCopy(text,BuildSaveSlotText(1,rowId));break;
    default:
    rowId=(u8)((current?M2C_FIELD(current,u16 *,MAP_SELECT_ENTRY_ID):-1)-MAP_SELECT_ROW_ID_BASE);
    StringFormat(text,sTextPassThroughFormat,GetLocalizedText(M2C_FIELD(*(void **)((char *)M2C_FIELD(arg0,void **,0x48)+(s16)rowId*(s16)MAP_SELECT_ROW_STRIDE),s32 *,MAP_SELECT_ROW_TEXT_KEY)));
    break;
    }
    DrawTextLine(0,0,1,text,0x3000,(u16)scale);
    }
    M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
    bit=((u32)M2C_FIELD(arg0,volatile u8 *,0x38)<<29)>>31;
    oldFlags=M2C_FIELD(arg0,u8 *,0x38);
    flag=!bit;
    M2C_FIELD(arg0,u8 *,0x38)=(oldFlags&~MAP_SELECT_BLINK)|(((u32)flag<<31)>>29);
    gCur3DSpriteEngine=saved;
}

/* Whether the menu's action timer (MENU_ACTION) is still running, i.e. a row
 * animation is playing, so the menu should not play touch-move sounds yet. */
u8 IsMenuActionRunning(void *menu) {
    u8 running;

    if (M2C_FIELD(menu, u8 *, MENU_ACTION) != 0) {
        running = 1;
    } else {
        running = 0;
    }
    return running;
}

/* Builds the map-select label's 3D-sprite transform on the sub-screen engine:
 * reads the two label tween channels (1.0 when the label is idle), shows or
 * hides its layer from whether both are non-zero, and writes the scale transform
 * into the bank's second matrix. */
void UpdateMapSelectLabelTransform(void *arg0) {
    M2C_UNK Build3DSpriteTransform(s32 *, u16 *);
    s32 GetSpriteAnimValue(s32);
    extern u16 **g3DSpriteEngineSub;
    extern u16 **gCur3DSpriteEngine;
    DS3DSpriteTransform transform;
    u16 * bankClear;
    u16 * bankSet;
    s32 flagA;
    s32 flagB;
    u16 **savedEngine;
    u16 scaleY;
    u16 scaleX;
    s32 valueX;
    s32 valueY;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        flagA = 1;
    } else {
        flagA = 0;
    }
    if (!(flagA & 0xFF)) {
        valueX = 0x100;
    } else {
        valueX = GetSpriteAnimValue(*M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s32 **, 0x18));
    }
    scaleX = valueX;
    if (M2C_FIELD(arg0, u8 *, 0x34) != 0) {
        flagB = 1;
    } else {
        flagB = 0;
    }
    if (!(flagB & 0xFF)) {
        valueY = 0x100;
    } else {
        valueY = GetSpriteAnimValue(*M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), s32 **, 0x1C));
    }
    scaleY = valueY;
    if(scaleX==0 || scaleY==0){bankClear=*gCur3DSpriteEngine;*(*(u16 * volatile *)&bankClear) = *(*(u16 * volatile *)&bankClear) & ~DS3D_BANK_MODE3;}else{bankSet=*gCur3DSpriteEngine;*(*(u16 * volatile *)&bankSet) = *(*(u16 * volatile *)&bankSet) | DS3D_BANK_MODE3;}
    transform.scaleY = scaleY;
    transform.x = 0x80;
    transform.y = 0x88;
    transform.scaleX = scaleX;
    transform.angle = 0;
    transform.mapX = 0x80;
    transform.mapY = 0x88;
    Build3DSpriteTransform((s32 *)&transform, (u16 *)((u8 *)*gCur3DSpriteEngine + 0x24));
    gCur3DSpriteEngine = savedEngine;
}

/* Reset the three animation slots of every map-select preview row, and the two
   slots of the label's shared animation pair, ready for the new selection. */
void Ov003_ResetListRowAnimations(void *screen) {
    s32 rowOffset;
    s32 row;
    row = 0;
    if ((s32)*M2C_FIELD(screen, u8 **, 0x44) > 0) {
        do {
            rowOffset = row * MAP_SELECT_ROW_STRIDE;
            ResetSlot(M2C_FIELD(M2C_FIELD(screen, u8 **, 0x48) + rowOffset, void **, 0x18), 0);
            ResetSlot(M2C_FIELD(M2C_FIELD(screen, u8 **, 0x48) + rowOffset, void **, 0x1C), 0);
            ResetSlot(M2C_FIELD(M2C_FIELD(screen, u8 **, 0x48) + rowOffset, void **, 0x20), 0);
            row++;
        } while (row < (s32)*M2C_FIELD(screen, u8 **, 0x44));
    }
    ResetSlot(M2C_FIELD(M2C_FIELD(screen, void **, 0x4C), void **, 0x18), 0);
    ResetSlot(M2C_FIELD(M2C_FIELD(screen, void **, 0x4C), void **, 0x1C), 0);
}

#pragma push
#pragma scheduling off
void Ov003_RefreshListRowAnimations(void *arg0, s32 arg1, s32 arg2);
#pragma pop
/* Step the tween of each preview row's three animations, then the screen's own
 * two animations, and refresh the label transforms. */
void StepMapSelectAnimations(void *screen);

