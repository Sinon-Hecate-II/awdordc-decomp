/* Split from ov003_02207A54.c; original range 0x0220828C–0x022084F0. */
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
void Ov003_RefreshListRowAnimations(void *arg0, s32 arg1, s32 arg2) {
    s32 a, b, c, d;
    s32 i;
    s32 off;
    void *base;

    Ov003_ResetListRowAnimations(arg0);
    switch (arg1) {
    case 0:
    case 5:
        a = 12;
        c = 0;
        d = 6;
        b = 17;
        break;
    case 10:
        a = 22;
        b = 27;
        c = a;
        d = b;
        break;
    }
    for (i = 0; i < (s32)*M2C_FIELD(arg0, u8 **, 0x44); i++) {
        off = i * 0x24;
        base = M2C_FIELD(arg0, s32 *, 0x48) + off;
        if (i == arg2) {
            SetSlotAnim(M2C_FIELD(base, void **, 0x18), (void *)(data_ov003_02210ac4 + c * 12));
            SetSlotAnim(M2C_FIELD(base, void **, 0x1C), (void *)(data_ov003_02210ac4 + d * 12));
            SetSlotAnim(M2C_FIELD(base, void **, 0x20), (void *)data_ov003_02210c44);
            if (M2C_FIELD(base, u8 *, 0x11) == 0) {
                M2C_FIELD(base, u8 *, 0x13) = 0;
                M2C_FIELD(base, u8 *, 0x11) = 1;
            }
            M2C_FIELD(base, u16 *, 0xC) = 0x100;
        } else {
            SetSlotAnim(M2C_FIELD(base, void **, 0x18), (void *)(data_ov003_02210ac4 + a * 12));
            SetSlotAnim(M2C_FIELD(base, void **, 0x1C), (void *)(data_ov003_02210ac4 + b * 12));
            M2C_FIELD(M2C_FIELD(base, void **, 0x20), u8 *, 0xE) = 1;
        }
    }
    {
        s32 slot;
        slot = M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), void **, 0x18);
        M2C_FIELD(slot, s32 *, 4) = (s32)(data_ov003_02210ac4 + a * 12);
        ResetSlot(slot, 0);
        slot = M2C_FIELD(M2C_FIELD(arg0, void **, 0x4C), void **, 0x1C);
        M2C_FIELD(slot, s32 *, 4) = (s32)(data_ov003_02210ac4 + b * 12);
        ResetSlot(slot, 0);
    }
}
#pragma pop
/* Step the tween of each preview row's three animations, then the screen's own
 * two animations, and refresh the label transforms. */
void StepMapSelectAnimations(void *screen);

