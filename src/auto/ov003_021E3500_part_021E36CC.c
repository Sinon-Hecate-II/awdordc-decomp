/* Split from ov003_021E3500.c; original range 0x021E36CC–0x021E3714. */
#include "common.h"
#include "ov003_scene.h"

typedef struct { u32 low:8; u32 middle:6; u32 high:6; u32 rest:12; } PreviewItemFields;
typedef struct { u32 enabled:1; u32 rest:31; } PreviewItemStatus;

typedef struct PreviewBits { u8 low:2; u8 bank:2; u8 high:4; } PreviewBits;

typedef struct MenuBits3ff8 { u8 bank:2; u8 other:6; } MenuBits3ff8;
typedef struct EngineBits3ff8 { u16 low:13; u16 shift:2; u16 high:1; } EngineBits3ff8;

void func_ov003_021e3500(void *arg0);

/* Leave the link map-select screen without starting a battle: keep map
 * confirming enabled, hide the view's sprite if it is on screen, reset the
 * scene phase and the view state, then show the view's sprites again. */
void Ov003SceneView_CancelMapSelect(Ov003SceneView *view) {
    M2C_UNK Hide3DSprite(s32);
    M2C_UNK SetOv003SceneState(M2C_UNK);
    M2C_UNK Ov003_SetMapConfirmEnabled();
    Ov003_SetMapConfirmEnabled();
    if (view->visible != 0) {
        Hide3DSprite(view->sprite4C);
    }
    SetOv003SceneState(2);
    view->state38 = 0;
    Sprite_ResumeAnimation(view);
}

/* Tail-call thunk: resume the animation of the sprite already in r0
 * (Sprite_ResumeAnimation). */
void Sprite_ResumeAnimationEntry(void *sprite) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    Sprite_ResumeAnimation(sprite);
}

#pragma push
#pragma opt_common_subs off
void func_ov003_021e3714(void *arg0);
#pragma pop
/* Draws the map-preview panel's unit-category grid: eight cells in a
 * three-column layout, each showing a category icon and, when that category has
 * units on the map, how many.  `originX`/`originY` slide the panel into place. */
void Ov003_DrawPreviewUnitCategoryGrid(void *panel, s16 originX, s16 originY);

#pragma opt_common_subs off
#pragma opt_propagation on
#pragma opt_strength_reduction on
void func_ov003_021e3aec(void *arg0, s32 arg1);

#pragma push
#pragma opt_loop_invariants off
#pragma opt_propagation off
void func_ov003_021e3ff8(void *arg0,s32 arg1,s32 arg2);
#pragma pop
