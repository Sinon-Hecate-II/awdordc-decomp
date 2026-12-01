/* Split from main_020D9A98.c; original range 0x020DA7E8–0x020DAA90. */
#include "common.h"
#include "ds3dsprite.h"

/* Tear down a screen entity: run the cleanup for its driver type (+0x34/+0x38),
   reset the sprite bank of both 3D engines, release the entity's five sprite
   objects, and reset the engine scroll offsets. */
void TeardownEntity(void *a);

/* Restart the entity's animation at the label it has stored at +0x40, unless the
 * map confirm is enabled (a confirm keeps the entity in its current state). */
void ResumeEntityAnimation(void *entity);

/* Draw four 5-wide progress bars (level rows 1/6/11/16) onto the UI screen,
   mark it dirty, then update the cached entry id if it changed. */
void func_020d9d80(void *entry);

/* Takes the menu's first option: while the menu is idle and the unit in the
 * entry's slot exists, clear the second-option bit, mark the menu as chosen, and
 * play the confirm sound with the menu's close animation. */
void ConfirmFirstMenuOption(void *entry);

/* Move the focus of a five-option list with the d-pad: up goes to the previous
 * option (from the first, only a fresh press wraps to the last), down to the next,
 * and the focus sprite follows the new option when it changed. */
void HandleFiveOptionListInput(u8 *option);

#pragma scheduling off
/* Draw the option widget's four 5-wide progress bars (columns 1/6/11/16) onto
   the UI screen in one flat palette, mark the sprite layer dirty, then cache the
   widget's selected value; play the cursor sound when it changed. */
void DrawOptionProgressBars(void *entry);
#pragma scheduling reset
/* Takes the menu's second option: if the menu is still idle, presses the option's
 * sprite (frame +1 for 12 frames), records the second option as chosen and plays
 * the confirm sound with the menu's close animation. */
void ConfirmMenuOption(void *entry);

/* Input handler of the four-option settings widget: an up repeat moves the
 * highlight to the previous option, and a fresh down press returns it to the
 * first option; the option's sprite slot follows the new highlight. */
void HandleFourOptionListInput(u8 *option);

// Draws two 5-step progress bars (levels x/y growing by 5) onto a UI screen, then marks it dirty.
void func_020da0ec(void *a);

/* Press handler of the menu's first option: while the menu has not been accepted
 * and this option's press is not yet registered, play the option-press sound, mark
 * the press and resume the menu's animation. */
void PressFirstMenuOption(void *entry);

/* Moves the focus between the two options of a toggle widget on an up or down
 * key repeat, wrapping from the first or last option only on a fresh press (not
 * on auto-repeat), and focuses the newly selected option's sprite. */
void HandleToggleOptionFocus(u8 *option);

/* Two-option menu entry: draws its two 5-step bars with the selected one in the
   brighter palette, then mirrors the selection into bit 2 of the local player's
   network status while the Wi-Fi overlay is up. Plays the cursor sound on a change. */
void UpdateToggleOption(void *entry);

/* Press handler of the menu's second option: while the menu has not been accepted
 * and this option's press is not yet registered, play the option-press sound, mark
 * the press and resume the menu's animation. */
void PressSecondMenuOption(void *entry);

/* Key handler for a two-option list: up/down move the focus to the other option,
 * wrapping past an end only on a fresh press; the option's sprite slot follows. */
void HandleTwoOptionListInput(u8 *option);

#pragma push
#pragma opt_schedule off
void CreateMatchingScreen(void *arg0);
#pragma pop
void HandleLinkResult(s32,void *);
void HandleOnlineLinkResult(s32,M2C_UNK,u32,void *);
/* Dispatch an entity's driver based on its type field (+0x34) and sub-state (+0x38). */
void InitResultEntity(void *entity) {
    void HandleLinkResult(s32, void *);
    void HandleOnlineLinkResult(s32, M2C_UNK, u32, void *);

    switch (M2C_FIELD(entity, s32 *, 0x34)) {
    case 0:
        CreateLinkResultSprite(HandleLinkResult, entity);
        switch (M2C_FIELD(entity, s32 *, 0x38)) {
        case 0: GotoSpriteAnimationLabel(entity, 6); break;
        case 1: GotoSpriteAnimationLabel(entity, 7); break;
        }
        break;
    case 1:
        CreateNetErrorReporter(HandleOnlineLinkResult, entity);
        switch (M2C_FIELD(entity, s32 *, 0x38)) {
        case 0: GotoSpriteAnimationLabel(entity, 2); break;
        case 1: GotoSpriteAnimationLabel(entity, 17); break;
        }
        break;
    case 2:
        CreateNetErrorReporter(HandleOnlineLinkResult, entity);
        switch (M2C_FIELD(entity, s32 *, 0x38)) {
        case 0: GotoSpriteAnimationLabel(entity, 12); break;
        case 1: GotoSpriteAnimationLabel(entity, 13); break;
        }
        break;
    }
}

/* Single-card link result callback (the ov009 twin of HandleOnlineLinkResult):
 * while the menu state no longer allows the link (or a screen fade is running)
 * clear the link step flag; otherwise, when a result code was reported, show the
 * link status label, disable the map confirm and start the entity's animation. */
void HandleLinkResult(s32 resultCode, void *entity) {
    s32 GetScreenFlag(u8);
    s32 IsScreenFadeActive();
    M2C_UNK DisableMapConfirm();
    M2C_UNK CreateLinkStatusLabel(s8, u16, s32, void *);
    M2C_UNK Ov010Online_ClearStepFlag(M2C_UNK);
    if ((GetScreenFlag(M2C_FIELD(entity, u8 *, 0x44)) == 1) || (IsScreenFadeActive() != 0)) {
        Ov010Online_ClearStepFlag(6);
        return;
    }
    if (resultCode == 0) {
        return;
    }
    CreateLinkStatusLabel((s8) M2C_FIELD(entity, u8 *, 0x44), M2C_FIELD(entity, u16 *, 0x46), resultCode, entity);
    DisableMapConfirm();
    GotoSpriteAnimationLabel(entity, 1);
}

/* Online session result callback: when the menu state no longer allows the link
 * (or a dialog is open) clear the link step flag; otherwise report the network
 * error into the session's result object and react to its class - the quiet
 * classes clear the session step flag, a connection failure starts the error
 * animation, and a cancel is ignored. */
void HandleOnlineLinkResult(s32 netError, M2C_UNK errorParam, u32 errorClass, void *entity) {
    s32 GetScreenFlag(u8);
    s32 IsScreenFadeActive(void);
    M2C_UNK ClearLinkResultFlag(M2C_UNK);
    void ClearNetErrorVeneer(void);
    M2C_UNK CreateNetErrorSprite(s8, u16, s32, M2C_UNK, u32, void *);
    M2C_UNK Ov010Online_ClearStepFlag(M2C_UNK);
    M2C_UNK DisableMapConfirm(void);
    M2C_UNK GotoSpriteAnimationLabel(void *, M2C_UNK);

    if (GetScreenFlag(M2C_FIELD(entity, u8 *, 0x44)) == 1 || IsScreenFadeActive() != 0) {
        ClearLinkResultFlag(1); return;
    }
    if (netError == 0) return;
    CreateNetErrorSprite(M2C_FIELD(entity, s8 *, 0x44), M2C_FIELD(entity, u16 *, 0x46), netError, errorParam, errorClass, entity);
    ClearNetErrorVeneer();
    switch (errorClass) {
    case 0: case 1: case 2: Ov010Online_ClearStepFlag(6); return;
    case 3: case 4: case 5: case 6: DisableMapConfirm(); GotoSpriteAnimationLabel(entity, 1); return;
    case 7: default: return;
    }
}

void UpdateMainEngineMapScroll(void *scrollEffect) {
    M2C_UNK UpdateSpriteAnimation(s32);
    s32 GetSpriteAnimValue(s32);
    M2C_UNK SetSpriteSlotScroll(s32, M2C_UNK);
    extern void **g3DSpriteEngineMain;
    extern void **gCur3DSpriteEngine;
    s32 scrollValue;
    u16 inverseScroll;
    void **savedEngine;

    /* Animate the main engine's scroll offset and apply the matching sprite-bank offset. */
    UpdateSpriteAnimation(M2C_FIELD(scrollEffect, s32 *, 0x68));
    scrollValue = GetSpriteAnimValue(M2C_FIELD(scrollEffect, s32 *, 0x68));
    SetSpriteSlotScroll(scrollValue, 0);
    savedEngine = gCur3DSpriteEngine;
    inverseScroll = 0 - scrollValue;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    M2C_FIELD(*g3DSpriteEngineMain, u16 *, DS3D_SCROLL_LAYER_Y) = inverseScroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_OFFSET2_Y) = 0;
    M2C_FIELD(*gCur3DSpriteEngine, u16 *, DS3D_SCROLL_LAYER_X) = inverseScroll;
    M2C_FIELD(*gCur3DSpriteEngine, s16 *, DS3D_OFFSET2_X) = 0;
    gCur3DSpriteEngine = savedEngine;
}

