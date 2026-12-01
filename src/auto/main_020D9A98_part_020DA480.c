/* Split from main_020D9A98.c; original range 0x020DA480–0x020DA7E8. */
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
void CreateMatchingScreen(void *arg0) {
    M2C_UNK ClearOverlayEventFlags(void);
    M2C_UNK DeleteVoiceChatWidgets(void);
    M2C_UNK Configure3DSpriteLayer(M2C_UNK, void *);
    M2C_UNK LoadScenePanelPalette(M2C_UNK);
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK SetFileDirectory(void *);
    M2C_UNK GetLocalizedFileName(void *);
    M2C_UNK OpenNarcArchive(M2C_UNK);
    M2C_UNK LoadNarcFileDecompressed(M2C_UNK, void *);
    M2C_UNK LoadFileToSpriteBuffer(void *, M2C_UNK, M2C_UNK);
    M2C_UNK CloseNarcArchive(void);
    M2C_UNK GetUiColor(M2C_UNK);
    M2C_UNK Load3DSpritePattern(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Clear3DSpriteLayerVram(M2C_UNK);
    M2C_UNK DisableMapConfirm(void);
    extern void **gCur3DSpriteEngine;
    extern void **g3DSpriteEngineMain;
    extern void *g3DSpriteBankMain;
    extern u8 data_0212c5f2[];
    extern u8 data_0212c5f0[];
    extern u8 data_0212d1f4[];
    extern u8 data_0212d1fc[];
    extern u8 data_0212d20c[];
    extern u8 data_0212d218[];
    extern u8 data_0212d224[];
    extern u8 data_0212d234[];
    extern void **g3DSpriteEngineSub;

    void *savedEngine;
    void *unitStruct;
    void *tmpPtr;
    M2C_UNK r0v;
    u8 displayMode;

    ClearOverlayEventFlags();
    DeleteVoiceChatWidgets();

    unitStruct = *(void **)((u8 *)arg0 + 0x68);
    *(u16 *)((u8 *)unitStruct + 0xe) = 0;
    *(u16 *)((u8 *)unitStruct + 0x10) = 0;
    *(u16 *)((u8 *)unitStruct + 0xc) = 0xc;
    *(u16 *)((u8 *)unitStruct + 0x2) = *(u16 *)((u8 *)unitStruct + 0x4);

    tmpPtr = g3DSpriteBankMain;
    *(u16 *)tmpPtr = (u16)(*(u16 *)tmpPtr & ~0x8);

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;

    Configure3DSpriteLayer(1, data_0212c5f2);
    Configure3DSpriteLayer(0, data_0212c5f0);

    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags | 0x10);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags | 0x20);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags | 0x40);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags & ~0x80);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags | 0x100);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine + 0x12);
        *flags = (u16)(*flags & ~0xc0);
    }
    ((u8 *)*gCur3DSpriteEngine)[0x51] = 0;
    ((u8 *)*gCur3DSpriteEngine)[0x52] = 0;
    ((u8 *)*gCur3DSpriteEngine)[0x53] = 0;
    displayMode = ((volatile u8 *)gCur3DSpriteEngine)[0x46];
    r0v = 9;
    ((volatile u8 *)gCur3DSpriteEngine)[0x46] = displayMode | 2;

    LoadScenePanelPalette(r0v);
    Clear3DSpriteLayer(0);
    SetFileDirectory(data_0212d1f4);
    r0v = GetLocalizedFileName(data_0212d1fc);
    OpenNarcArchive(r0v);
    LoadNarcFileDecompressed(GetLocalizedFileName(data_0212d20c), *(void **)((u8 *)gCur3DSpriteEngine + 0xc));

    LoadFileToSpriteBuffer(data_0212d218, 0xa0, 0x80);
    ((u8 *)gCur3DSpriteEngine)[0x46] |= 1;

    r0v = GetLocalizedFileName(data_0212d224);
    LoadNarcFileDecompressed(r0v, (void *)((u8 *)*(void **)((u8 *)gCur3DSpriteEngine + 0x1c) + 0x7100));

    LoadFileToSpriteBuffer(data_0212d234, 0x2c0, 0x20);
    CloseNarcArchive();
    r0v = GetUiColor(9);
    Load3DSpritePattern(0x1000, 1, r0v, 2);

    gCur3DSpriteEngine = g3DSpriteEngineSub;
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags & ~0x10);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags & ~0x20);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags | 0x40);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags & ~0x80);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine);
        *flags = (u16)(*flags | 0x100);
    }
    {
        u16 *volatile flags = (u16 *)((u8 *)*gCur3DSpriteEngine + 0x12);
        *flags = (u16)(*flags & ~0xc0);
    }
    ((u8 *)*gCur3DSpriteEngine)[0x51] = 0;
    ((u8 *)*gCur3DSpriteEngine)[0x52] = 0;
    ((u8 *)*gCur3DSpriteEngine)[0x53] = 0;

    Clear3DSpriteLayer(0);
    Clear3DSpriteLayerVram(0);
    gCur3DSpriteEngine = savedEngine;
    DisableMapConfirm();
}
#pragma pop
void HandleLinkResult(s32,void *);
void HandleOnlineLinkResult(s32,M2C_UNK,u32,void *);
/* Dispatch an entity's driver based on its type field (+0x34) and sub-state (+0x38). */
void InitResultEntity(void *entity);

/* Single-card link result callback (the ov009 twin of HandleOnlineLinkResult):
 * while the menu state no longer allows the link (or a screen fade is running)
 * clear the link step flag; otherwise, when a result code was reported, show the
 * link status label, disable the map confirm and start the entity's animation. */
void HandleLinkResult(s32 resultCode, void *entity);

/* Online session result callback: when the menu state no longer allows the link
 * (or a dialog is open) clear the link step flag; otherwise report the network
 * error into the session's result object and react to its class - the quiet
 * classes clear the session step flag, a connection failure starts the error
 * animation, and a cancel is ignored. */
void HandleOnlineLinkResult(s32 netError, M2C_UNK errorParam, u32 errorClass, void *entity);

void UpdateMainEngineMapScroll(void *scrollEffect);

