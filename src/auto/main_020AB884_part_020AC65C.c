/* Split from main_020AB884.c; original range 0x020AC65C–0x020AC7A0. */
#include "common.h"
#include "ds3dsprite.h"
#include "list_widget.h"
#include "unit_sprite.h"
#include "sprite_grid.h"

/* Per-screen display state, indexed by screen 0 (main engine) or 1 (sub engine):
 * the screen flag GetScreenFlag reads, and the display mode GetScreenMode reads. */
#define SCREEN_STATE_FLAG 0x00 /* s8: nonzero when the screen is enabled */
#define SCREEN_STATE_MODE 0x02 /* s8: display mode applied to the screen */
#define SCREEN_MAIN       0    /* screen selector: the main engine */
#define SCREEN_SUB        1    /* screen selector: the sub engine */
#define SCREEN_CURRENT    3    /* screen selector: whichever engine is current */
#define SCREEN_COUNT      2    /* screens: 0 (main engine) and 1 (sub engine) */

#pragma opt_strength_reduction off
/* Scroll update for a vertical list: once its opening animation ends, clamps the
 * scroll position at either end, then rebuilds the pixel offsets of the two
 * sub-lists whose animation timers are being restarted. */
void UpdateListScroll(void *arg0);
#pragma opt_strength_reduction reset
/* Vertical pixel offset of the list window's contents: the scroll tween's value
 * plus the row sub-list tween's, restarting the row tween as a linear slide while
 * the window is still moving (its slide target has not been reached). */
s16 GetListScrollY(void *widget);

/* Unit sprite of the menu entry above `unitSprite`: menu entries are unit
 * sprites whose depth (DS3D_SPRITE_Z) is their entry index, and each one stores
 * the index its d-pad keys move to in UNIT_SPRITE_UP..RIGHT. */
void *GetUnitSpriteAbove(void *unitSprite);

/* Unit sprite of the menu entry below `unitSprite`: menu entries are unit
 * sprites whose depth (DS3D_SPRITE_Z) is their entry index, and each one stores
 * the index its d-pad keys move to in UNIT_SPRITE_UP..RIGHT. */
void *GetUnitSpriteBelow(void *unitSprite);

/* Unit sprite of the menu entry left of `unitSprite`: menu entries are unit
 * sprites whose depth (DS3D_SPRITE_Z) is their entry index, and each one stores
 * the index its d-pad keys move to in UNIT_SPRITE_UP..RIGHT. */
void *GetUnitSpriteLeft(void *unitSprite);

/* Unit sprite of the menu entry to the right of `unitSprite`: menu entries are
 * unit sprites whose depth (DS3D_SPRITE_Z) is their entry index, and each one
 * stores the index its d-pad keys move to in UNIT_SPRITE_UP..RIGHT. */
void *GetUnitSpriteRight(void *unitSprite);

/* Advance one frame of a two-axis easing animation: when its target coordinate
   (+0x10/+0x11) changes, latch it and restart; ease +0xA from +8 towards 0xA0 or
   back to 0 depending on the direction flag (+0x12), and after 8 easing frames
   plus a 4-frame hold snap the saved coordinate (+0xC/+0xD) to the target,
   toggle direction and set +0x13 unless already at the end value (0x63). */
void func_020abbfc(void *arg0);

/* Deleting destructor of the unit sprite: restore the base vtable, free the
 * sprite-cell list it owns (its cell block, then the list itself), then free the
 * sprite object.  (UnitSprite_Destroy is the non-deleting twin.) */
void *UnitSprite_Delete(void *sprite);

/* Non-deleting destructor of the unit sprite: restore the base vtable, then free
 * the sprite-cell list it owns (its cell block, then the list itself). */
void *UnitSprite_Destroy(void *sprite);

/* Non-deleting destructor of the unit sprite's button task
 * (gUnitSpriteButtonTaskVtbl slot 0): it owns nothing, so it does nothing.
 * UnitSpriteButtonTask_Delete is the deleting twin in slot 1. */
void UnitSpriteButtonTask_Destroy(void);

/* Deleting destructor of the unit sprite's button task (gUnitSpriteButtonTaskVtbl
 * slot 1): free the task and return it.  The vtable's slot 0 holds the
 * non-deleting twin. */
s32 UnitSpriteButtonTask_Delete(s32 task);

/* Set the per-screen enabled flag: screen 0 or 1, or SCREEN_CURRENT, which
 * resolves to the sub screen when the main engine is the active one and to the
 * main screen otherwise. */
void SetScreenFlag(u8 screen, s8 flag);

/* Reads the per-screen enabled flag: screen 0 or 1, or SCREEN_CURRENT, which
 * resolves to the sub screen when the main engine is the active one and to the
 * main screen otherwise. */
u8 GetScreenFlag(u8 screen);

/* Records a display mode for a screen's state: screen 3 resolves to the 3D sprite
   engine that is current (0 for the main engine, 1 for the sub engine). */
void SetScreenStateMode(u8 screen, s8 mode);

/* Display mode recorded for a screen's state: screen 3 resolves to the 3D sprite
 * engine that is current (0 when gCur3DSpriteEngine is the main engine, otherwise 1). */
u8 GetScreenMode(u8 screen);

/* Reset both screens to their startup display state: enable each screen (flag 1)
 * and clear its display mode. */
void ResetScreenStates(void);

/* Animates the screen-split transition from its frame/length: eases the
 * horizontal and vertical progress (0..256 and 0..192) and writes the two split
 * windows' bounds into the active engine's bank, clearing them once the split
 * has fully opened. */
void UpdateSplitTransition(u16 frame, u16 length);

/* Applies a display transition to one screen's 3D sprite engine: for each of the
 * two engines that match `screen`, it sets the OAM/bank flags for the previous
 * mode, then offsets the screen (mode 0/1) or sets up the split-blank (mode 2),
 * and records the flag and mode in the screen's state. */
void ConfigureScreenEngine(u8 screen, s32 flag, u8 mode);

/* Writes the display registers of the screen the selector names from its 3D sprite
 * bank: the main engine's for SCREEN_MAIN, the sub engine's for SCREEN_SUB, and both
 * engines' otherwise (SCREEN_CURRENT or both screens). */
void Apply3DSpriteBanksForScreen(s32 screen);

/* Class destructor of the screen-transition sprite: when it was created as a
 * child of another sprite, drop that parent's child count again. */
void ScreenTransitionSprite_ReleaseParent(void *transition);

/* Starts the screen-split transition sprite: resets its elapsed-frame counter,
 * adjusts its mode to one the screen's current display mode can show (a static
 * screen cannot slide, an offset screen cannot stay static), and configures the
 * sprite's engine for it. */
void ScreenTransitionSprite_Start(void *transition);

void func_020ac65c(void *arg0) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    void UpdateSplitTransition(u16, u16);
    void SetScreenMode(s32);
    void Sprite_ResumeAnimation(void *);
    void Apply3DSpriteBanksForScreen(s32);
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub, g3DSpriteEngineMain;

    s8 val;
    s8 neg;
    s32 saved;
    s32 temp;
    s32 i;
    void *bank;
    u8 mode;

    M2C_FIELD(arg0, u16 *, 0x38)++;
    temp = EaseInterpolate(0, 0x10, 0, M2C_FIELD(arg0, u16 *, 0x38), M2C_FIELD(arg0, u16 *, 0x3a));
    saved = gCur3DSpriteEngine;
    val = (s8)temp;
    neg = (s8)(-temp);

    i = 0;
    do {
        if (i == 0) bank = (void *)g3DSpriteEngineMain; else bank = (void *)g3DSpriteEngineSub;
        gCur3DSpriteEngine = (s32)bank;
        mode = M2C_FIELD(arg0, u8 *, 0x3c);
        if (mode == 0 && bank != (void *)g3DSpriteEngineMain) goto next;
        if (mode == 1 && bank != (void *)g3DSpriteEngineSub) goto next;
        if (mode == 3 && bank != (void *)saved) goto next;

        switch (M2C_FIELD(arg0, s32 *, 0x34)) {
        case 0:
            M2C_FIELD(M2C_FIELD(bank, s32 *, 0), s8 *, 0x50) = neg;
            break;
        case 1:
            M2C_FIELD(M2C_FIELD(bank, s32 *, 0), s8 *, 0x50) = val;
            break;
        case 2:
            UpdateSplitTransition(M2C_FIELD(arg0, u16 *, 0x38), M2C_FIELD(arg0, u16 *, 0x3a));
            break;
        }
        if (M2C_FIELD(arg0, u16 *, 0x38) >= M2C_FIELD(arg0, u16 *, 0x3a)) {
            SetScreenMode(M2C_FIELD(arg0, s32 *, 0x34) & 0xff);
            Sprite_ResumeAnimation(arg0);
        }
    next:
        ++i;
    } while (i < 2);

    gCur3DSpriteEngine = saved;
    if (M2C_FIELD(arg0, s32 *, 0x18) != 1) {
        return;
    }
    Apply3DSpriteBanksForScreen(M2C_FIELD(arg0, u8 *, 0x3c));
}

/* Class destructor of the screen-fade sprite: when it was created as a child of
 * another sprite, drop that parent's child count again. */
void ScreenFadeSprite_ReleaseParent(void *fade);

/* Restart handler of the screen-transition sprite: zero its elapsed-frame
 * counter and re-arm its screen's engine for the sprite's current mode. */
void ScreenTransitionSprite_Restart(void *transition);

