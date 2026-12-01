/* Split from ov003_0220BCAC.c; original range 0x0220BCAC–0x0220BF68. */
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
void Ov003_ResetUnitListOptions(void *arg0) {
    extern s32 Divide(s32, s32);
    extern void ScrollBar_PlaceThumb(void *, s16, s16);
    extern void ApplySoundVolumeSliders(void *);

    void *sub;
    void *p;
    s16 f12, f14, f16, f08, f14p, f12p, diff;
    s16 r6;
    s32 val, q, sum;

    sub = M2C_FIELD(arg0, void **, 0x60);
    SetSliderPosition(sub,95);
    p = M2C_FIELD(sub, void **, 0x1C);
    f12 = M2C_FIELD(sub, s16 *, 0x12);
    f14p = M2C_FIELD(p, s16 *, 0x14);
    f12p = M2C_FIELD(p, s16 *, 0x12);
    f16 = M2C_FIELD(sub, s16 *, 0x16);
    f14 = M2C_FIELD(sub, s16 *, 0x14);
    r6 = M2C_FIELD(sub, s16 *, 0x8);
    diff = f14p - f12p;
    val = f12 * diff;
    q = Divide(val, f16 - f14);
    sum = r6 + q;
    p=M2C_FIELD(sub,void **,0x1c);
    ScrollBar_PlaceThumb(p, (s16)sum, M2C_FIELD(p, s16 *, 0xA));

    sub = M2C_FIELD(arg0, void **, 0x64);
    SetSliderPosition(sub,95);
    p = M2C_FIELD(sub, void **, 0x1C);
    f12 = M2C_FIELD(sub, s16 *, 0x12);
    f14p = M2C_FIELD(p, s16 *, 0x14);
    f12p = M2C_FIELD(p, s16 *, 0x12);
    f16 = M2C_FIELD(sub, s16 *, 0x16);
    f14 = M2C_FIELD(sub, s16 *, 0x14);
    r6 = M2C_FIELD(sub, s16 *, 0x8);
    diff = f14p - f12p;
    val = f12 * diff;
    q = Divide(val, f16 - f14);
    sum = r6 + q;
    p=M2C_FIELD(sub,void **,0x1c);
    ScrollBar_PlaceThumb(p, (s16)sum, M2C_FIELD(p, s16 *, 0xA));

    ApplySoundVolumeSliders(arg0);

    p = M2C_FIELD(arg0, void **, 0x40);
    M2C_FIELD(p, s32 *, 0x4) = 0;
    if (*(u8 *)((u8 *)p + 0x14)) {
        while (M2C_FIELD(p, s32 *, 0x4) > M2C_FIELD(p, s32 *, 0x8))
            M2C_FIELD(p, s32 *, 0x4) -= M2C_FIELD(p, s32 *, 0x8) - M2C_FIELD(p, s32 *, 0xC) + 1;
        while (M2C_FIELD(p, s32 *, 0x4) < M2C_FIELD(p, s32 *, 0xC))
            M2C_FIELD(p, s32 *, 0x4) += M2C_FIELD(p, s32 *, 0x8) - M2C_FIELD(p, s32 *, 0xC) + 1;
    } else {val=M2C_FIELD(p,s32 *,0x4);q=M2C_FIELD(p,s32 *,0x8);if(val<=q){q=M2C_FIELD(p,s32 *,0xC);if(val>=q)q=val;}M2C_FIELD(p,s32 *,0x4)=q;}
    M2C_FIELD(p, s32 *, 0x1C) = 0;
    if (*(u8 *)((u8 *)p + 0x2C)) {
        while (M2C_FIELD(p, s32 *, 0x1C) > M2C_FIELD(p, s32 *, 0x20))
            M2C_FIELD(p, s32 *, 0x1C) -= M2C_FIELD(p, s32 *, 0x20) - M2C_FIELD(p, s32 *, 0x24) + 1;
        while (M2C_FIELD(p, s32 *, 0x1C) < M2C_FIELD(p, s32 *, 0x24))
            M2C_FIELD(p, s32 *, 0x1C) += M2C_FIELD(p, s32 *, 0x20) - M2C_FIELD(p, s32 *, 0x24) + 1;
    } else {q=M2C_FIELD(p,s32 *,0x20);val=M2C_FIELD(p,s32 *,0x1C);if(val<=q){q=M2C_FIELD(p,s32 *,0x24);if(val>=q)q=val;}M2C_FIELD(p,s32 *,0x1C)=q;}
    M2C_FIELD(p, s32 *, 0x34) = 1;
    if (*(u8 *)((u8 *)p + 0x44)) {
        while (M2C_FIELD(p, s32 *, 0x34) > M2C_FIELD(p, s32 *, 0x38))
            M2C_FIELD(p, s32 *, 0x34) -= M2C_FIELD(p, s32 *, 0x38) - M2C_FIELD(p, s32 *, 0x3C) + 1;
        while (M2C_FIELD(p, s32 *, 0x34) < M2C_FIELD(p, s32 *, 0x3C))
            M2C_FIELD(p, s32 *, 0x34) += M2C_FIELD(p, s32 *, 0x38) - M2C_FIELD(p, s32 *, 0x3C) + 1;
    } else {q=M2C_FIELD(p,s32 *,0x38);val=M2C_FIELD(p,s32 *,0x34);if(val<=q){q=M2C_FIELD(p,s32 *,0x3C);if(val>=q)q=val;}M2C_FIELD(p,s32 *,0x34)=q;}
}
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

