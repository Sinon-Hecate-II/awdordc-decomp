/* Split from ov001_02175F60.c; original range 0x02176A20–0x02176F4C. */
#include "common.h"
#include "wfc.h"
#include "gx.h"
#include "ov001_wh.h"
static inline s32 ov001_event_value(u8 value) { return value; }

struct MenuValues2 { u8 values[2]; };
extern struct MenuValues2 gOv001WifiMenuOptionTiles;

#pragma opt_common_subs off
void Ov001_WriteIndexedHalfword(void *arg0, s32 arg1, s32 arg2, s32 arg3);
#pragma opt_common_subs reset
/* Set up the ov001 online profile screen: allocate its work block, store the
 * task's continuation callback, copy the default match settings, hand the
 * block to the profile subsystem and install the screen's task. */
void Ov001_InitProfileScreen(void *arg0);

/* Start the profile screen's exit task: hand it the screen's teardown step and
 * its run priority. */
void Ov001_StartProfileExitTask(void);

/* The WFC profile screen's exit task: wait for the profile subsystem to finish
 * leaving its setup, mark the screen's teardown as ready so the update task can
 * free the work block, and complete this task. */
void Ov001_ExitProfileTask(M2C_UNK task);

/* True once the WFC profile screen's work block is gone: its update task frees
 * the block at the end (the screen is finished then). */
s32 Ov001_IsProfileScreenDone(void);

/* Install (or clear, with a null pointer) the profile screen's completion
 * callback: the screen's update task fires it with the event code once the
 * profile action has finished. */
void Ov001_SetProfileScreenCallback(void (*callback)(s32));

/* Advance the WFC profile's link state (tail-call thunk). */
s32 Ov001_AdvanceProfileSetup(void);

/* The player message copied into the profile work block from MultiBoot_GetPlayerInfo
 * and shown by the profile confirmation screen: a length-prefixed UTF-16 string. */
void *Ov001_GetProfileMessage(void);

#pragma push
#pragma opt_propagation off
void func_ov001_0217612c(void *arg0);
#pragma pop
/* Open the ov001 option page: allocate its 12-byte state block, start the overlay's
 * Wi-Fi session with the page's state/alloc/cleanup callbacks (0x800-byte packet
 * buffer) and wait briefly for it to come up. */
void Ov001_OpenOptionPage(void);

/* Free the option page: close its Wi-Fi session (halting the system if the
 * session does not shut down cleanly) and release the page's state block. */
void Ov001_FreeOptionPage(void);

/* Map the option page's current state to the caller's selection code:
 * 1/2 = the two menu items, 4 = leave; state 6 is the download-play confirm,
 * where a valid received link-match setup (name class 0..3 and the flag at
 * +0x24 set) yields 3 (proceed and store the setup) and anything else yields
 * 5 (cancel). Any other state returns the caller's default. */
s32 Ov001_GetOptionChoice(s32 defaultChoice);

/* Read the received link-match setup out of the Wi-Fi receive buffer and store
 * it as the saved battle's setup; a malformed setup halts the system. */
void Ov001_StoreMatchSetup(void);

/* Wi-Fi callback of the option page: copy the 12-byte page state handed in by
 * the receive path into the page's allocated state block. */
void Ov001_StoreOptionPageState(void *source);

/* Allocate the wireless packet buffer with the alignment expected by the WH session. */
void Ov001_AllocWhBuffer(M2C_UNK bufferSize);

/* Wi-Fi session free callback: release the packet buffer that
 * Ov001_AllocWhBuffer allocated. */
void Ov001_FreeWhBuffer(void);

/* Fade both screens to white across every plane, then hand over to
 * Ov001_ShutdownScreen, which releases the ov001 resources and exits. */
void Ov001_FadeToShutdownScreen(void);

/* Final step of the ov001 front end's shutdown: once both screens' fade-outs
 * have finished, stop the task groups, release the character banks, the
 * highlight tilemap, the choice-frame sprites, the message archive and its
 * queue, and the save data, then ask the main loop to exit. */
void Ov001_ShutdownScreen(void);

/* First step of the ov001 screen: initialise its subsystems, load the message
 * archive for the current language and the character, background and object
 * resources of both screens, set the background priority and fade in, then
 * advance to the next step. */
void Ov001_InitScreen(void);

/* Second ov001 step: fade both screens in from white over BG1 and, once those
 * fades finish, open the initial menu. */
void Ov001_FadeInInitialMenu(void);

/* Wait for both screen fades, then open the initial menu selected by the layout. */
void Ov001_OpenInitialMenuAfterFade(void);

/* Open the ov001 Wi-Fi menu (its two options open the access-point list or the
 * options menu): load its background and object layout, show the menu's
 * explanation text, lay the choice frame out around the current selection and
 * chain to the fade-in step. */
void Ov001_OpenWifiMenu(void);

/* Loads the step-screen background NCL file and registers its rendering callbacks, then selects VRAM banks 3 for the displays. */
void Ov001_LoadWifiMenuBackground(void);

/* Fades in the ov001 Wi-Fi menu: start the sub and main fades from white with
 * the menu's background and object planes, show those planes, then run the step
 * that brings the menu up once both fades have finished. */
void Ov001_FadeInWifiMenu(void) {
    extern M2C_UNK Ov001_OpenWifiMenuAfterFade;
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_SUB, GX_PLANEMASK_BG0, 8);
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_MAIN, GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ, 8);
    Ov001_EnableVisiblePlanes(OV001_FADE_SUB, GX_PLANEMASK_BG0);
    Ov001_EnableVisiblePlanes(OV001_FADE_MAIN, GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    Ov001_SetStepCallback(&Ov001_OpenWifiMenuAfterFade);
}

/* Once the Wi-Fi menu's fade-in has finished on both engines, bring in its
 * back/confirm icon row and hand over to the step that waits for the row to
 * slide in and unlock. */
void Ov001_OpenWifiMenuAfterFade(void) {
    M2C_UNK Ov001_CreateMenuIconRow(M2C_UNK);
    s32 Ov001_IsFadeActive(M2C_UNK);
    extern M2C_UNK Ov001_WaitWifiMenuIconRow;
    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    if (Ov001_IsFadeActive(OV001_FADE_MAIN) != 0) {
        return;
    }
    Ov001_CreateMenuIconRow(OV001_ICON_ROW_WIFI_MENU);
    Ov001_SetStepCallback(&Ov001_WaitWifiMenuIconRow);
}

/* Wait for the Wi-Fi menu's icon row to slide in, then unlock it and hand over to
 * the menu's input step. */
void Ov001_WaitWifiMenuIconRow(void) {
    s32 Ov001_GetIconRowSelection();
    M2C_UNK Ov001_UnlockIconRow();
    extern M2C_UNK Ov001_UpdateWifiMenu;
    if (Ov001_GetIconRowSelection() == OV001_ICON_ROW_NOT_READY) {
        return;
    }
    Ov001_UnlockIconRow();
    Ov001_SetStepCallback(&Ov001_UpdateWifiMenu);
}

/* Per-frame step of the ov001 Wi-Fi menu: read the menu's input, run its
 * (empty) idle hook, then act on the latched icon-row choice. */
void Ov001_UpdateWifiMenu(void) {
    void Ov001_HandleChoiceInput(void);
    void Ov001_WifiMenuNoop(void);
    void Ov001_HandleWifiMenuChoice(void);

    Ov001_HandleChoiceInput();
    Ov001_WifiMenuNoop();
    Ov001_HandleWifiMenuChoice();
}

#pragma opt_strength_reduction off
/* Input for the two-option step menu: a touch on an option's rectangle or A
 * confirms, B cancels, and left/right move the selection and re-lay out the
 * frame of the newly selected option. */
void Ov001_HandleChoiceInput(void){
M2C_UNK Ov001_LatchIconRowSelection(M2C_UNK);
M2C_UNK Ov001_LayoutChoiceFrame(u16,u16,u16,u16);
void Ov001_MoveChoiceSelection(s32);
s32 KeyPressed(s32);s32 KeyHeld(s32);s32 TouchRectPressed(void *);
extern u8 gOv001ChoiceTouchRects[];
/* Frame rectangle of each option: its left, right, top and bottom edge, one
 * entry every 8 bytes. */
extern u16 gOv001ChoiceFrameLeft,gOv001ChoiceFrameRight,gOv001ChoiceFrameTop,gOv001ChoiceFrameBottom;
extern u8 gOv001WifiMenuSelection;
u32 index;u8 *rect;s32 offset;u16 left,right,top,bottom;
rect=gOv001ChoiceTouchRects;
for(index=0;index<2;index++,rect+=8){
if(TouchRectPressed(rect)){
Ov001_LatchIconRowSelection(1);
offset=(u8)index*8;
left=M2C_FIELD(&gOv001ChoiceFrameLeft,u16 *,offset);
right=M2C_FIELD(&gOv001ChoiceFrameRight,u16 *,offset);
top=M2C_FIELD(&gOv001ChoiceFrameTop,u16 *,offset);
bottom=M2C_FIELD(&gOv001ChoiceFrameBottom,u16 *,offset);
M2C_FIELD(&gOv001WifiMenuSelection,s8 *,0)=index;
Ov001_LayoutChoiceFrame(left,right,top,bottom);return;
}
}
if(KeyPressed(KEY_A)){Ov001_LatchIconRowSelection(1);return;}
if(KeyPressed(KEY_B)){Ov001_LatchIconRowSelection(0);return;}
if(KeyHeld(KEY_UP)){Ov001_MoveChoiceSelection(1);return;}
if(KeyHeld(KEY_DOWN)){Ov001_MoveChoiceSelection(3);return;}
if(KeyHeld(KEY_LEFT)){Ov001_MoveChoiceSelection(0);return;}
if(!KeyHeld(KEY_RIGHT))return;
Ov001_MoveChoiceSelection(2);
}
#pragma opt_strength_reduction reset
/* Per-frame idle hook of the ov001 Wi-Fi menu: intentionally empty.  The menu's
 * update step calls it between reading input and acting on the choice. */
void Ov001_WifiMenuNoop(void) {

}

/* Act on the Wi-Fi menu's latched icon-row choice: BACK fades the screen out to
 * shutdown, CONFIRM loads the highlighted option's tile and hands the menu to its
 * exit step.  Any other selection (no choice latched yet) does nothing. */
void Ov001_HandleWifiMenuChoice(void) {
    s32 Ov001_GetIconRowSelection();
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    void Ov001_LoadSelectedWifiMenuTile(void);
    void Ov001_WifiMenuExit(void);
    M2C_UNK Ov001_PlaySound(M2C_UNK);
    s32 choice;

    choice = Ov001_GetIconRowSelection();
    switch (choice) {
    case OV001_CHOICE_BACK:
        Ov001_PlaySound(OV001_SOUND_CANCEL);
        Ov001_SetStepCallback((M2C_UNK *)&Ov001_FadeToShutdownScreen);
        return;
    case OV001_CHOICE_CONFIRM:
        Ov001_PlaySound(OV001_SOUND_CONFIRM);
        Ov001_LoadSelectedWifiMenuTile();
        Ov001_SetStepCallback((M2C_UNK *)&Ov001_WifiMenuExit);
        return;
    }
}

/* Wi-Fi menu exit step: hold the icon row, let the menu settle for
 * OV001_STEP_DELAY_FRAMES, then start fading the screen out. */
void Ov001_WifiMenuExit(void) {
    M2C_UNK Ov001_LockIconRow();
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    M2C_UNK Ov001_StartDelay(M2C_UNK);
    extern M2C_UNK Ov001_FadeOutWifiMenu;

    Ov001_LockIconRow();
    Ov001_StartDelay(OV001_STEP_DELAY_FRAMES);
    Ov001_SetStepCallback(&Ov001_FadeOutWifiMenu);
}

/* Fade the Wi-Fi menu out to white once its sub-screen fade has finished, then
 * hand over to Ov001_FinishWifiMenu, which releases the menu's resources. */
void Ov001_FadeOutWifiMenu(void) {
    extern M2C_UNK Ov001_FinishWifiMenu;
    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_SUB, GX_PLANEMASK_BG0, 8);
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_MAIN, GX_PLANEMASK_BG1 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ, 8);
    Ov001_SetStepCallback(&Ov001_FinishWifiMenu);
}

/* Runs after the Wi-Fi menu's fade-outs have finished: frees the menu's sprites,
 * background and text file, hides its planes, and hands over to whichever menu
 * the player picked (the access-point list or the options menu). */
void Ov001_FinishWifiMenu(void) {
    s32 Ov001_IsFadeActive(M2C_UNK);
    M2C_UNK Ov001_FreeSpriteObjects();
    M2C_UNK Ov001_FreeMessagePanel();
    M2C_UNK Ov001_FreeFile(s32);
    M2C_UNK Ov001_DisableVisiblePlanes(M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_SetNextScreenMode(M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    extern u8 gOv001WifiMenuSelection;
    extern M2C_UNK Ov001_OpenAccessPointMenu;
    extern M2C_UNK Ov001_InitOptionMenu;

    if (Ov001_IsFadeActive(1) != 0) {
        return;
    }
    if (Ov001_IsFadeActive(0) != 0) {
        return;
    }
    Ov001_FreeSpriteObjects();
    Ov001_FreeMessagePanel();
    Ov001_FreeFile(M2C_FIELD(&gOv001WifiMenuSelection, s32 *, OV001_WIFI_MENU_TEXT));
    Ov001_DisableVisiblePlanes(1, 1);
    Ov001_DisableVisiblePlanes(0, 0x14);
    switch (M2C_FIELD(&gOv001WifiMenuSelection, u8 *, OV001_WIFI_MENU_CHOICE)) {
    case OV001_WIFI_MENU_ACCESS_POINT:
        Ov001_SetNextScreenMode(1, 0);
        Ov001_SetStepCallback((M2C_UNK *)&Ov001_OpenAccessPointMenu);
        return;
    case OV001_WIFI_MENU_OPTIONS:
        Ov001_SetNextScreenMode(0, 0);
        Ov001_SetStepCallback((M2C_UNK *)&Ov001_InitOptionMenu);
        return;
    }
}

/* Left/right input for the two-option Wi-Fi menu: toggles the selected option,
 * plays the move sound and re-lays the choice frame around the new option.  The
 * vertical directions are ignored. */
void Ov001_MoveChoiceSelection(s32 direction) {
    M2C_UNK Ov001_LayoutChoiceFrame(u16, u16, u16, u16);
    M2C_UNK Ov001_PlaySound(M2C_UNK);
    extern u16 gOv001ChoiceFrameLeft, gOv001ChoiceFrameTop, gOv001ChoiceFrameRight, gOv001ChoiceFrameBottom;
    extern u8 gOv001WifiMenuSelection;
    s32 frameOffset;

    if ((direction != OV001_DIR_UP) && (direction != OV001_DIR_DOWN)) {
        gOv001WifiMenuSelection ^= 1;
        Ov001_PlaySound(8);
        frameOffset = gOv001WifiMenuSelection * 8;
        Ov001_LayoutChoiceFrame(M2C_FIELD(&gOv001ChoiceFrameLeft, u16 *, frameOffset), M2C_FIELD(&gOv001ChoiceFrameRight, u16 *, frameOffset), M2C_FIELD(&gOv001ChoiceFrameTop, u16 *, frameOffset), M2C_FIELD(&gOv001ChoiceFrameBottom, u16 *, frameOffset));
    }
}

/* Copy the picture tile of the selected Wi-Fi menu option (its index is stored
 * per option in gOv001WifiMenuOptionTiles) into the OBJ tile it is drawn from. */
void Ov001_LoadSelectedWifiMenuTile(void) {
M2C_UNK Ov001_LoadObjTile(s32,u8,u8);
extern u8 gOv001WifiMenuSelection;
struct MenuValues2 tiles=gOv001WifiMenuOptionTiles;
u8 tile=tiles.values[gOv001WifiMenuSelection];
Ov001_LoadObjTile(M2C_FIELD(&gOv001WifiMenuSelection,s32 *,OV001_WIFI_MENU_TEXT),tile,tile);
}

/* Open the ov001 WFC settings screen from the option menu: clear the screen's
 * reset flag, load its background and object layout, draw its message panel and
 * the one-shot info box, then hand over to the fade-in step. */
void Ov001_OpenWfcSettingsScreen(void) {
    M2C_UNK Ov001_ShowMessagePanel(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_ShowMessageBox(M2C_UNK);
    M2C_UNK Ov001_LoadObjLayoutBlock(M2C_UNK);
    void Ov001_LoadWfcSettingsBackground();
    extern s8 gOv001WfcSettingsReset;
    extern M2C_UNK Ov001_FadeInWfcSettingsScreen;
    gOv001WfcSettingsReset = 0;
    Ov001_LoadWfcSettingsBackground();
    Ov001_LoadObjLayoutBlock(OV001_WFC_SETTINGS_LAYOUT);
    Ov001_ShowMessagePanel(OV001_MSG_WFC_SETTINGS, -1, 0);
    Ov001_ShowMessageBox(OV001_MSG_WFC_SETTINGS_INFO);
    Ov001_SetStepCallback(&Ov001_FadeInWfcSettingsScreen);
}

/* Load the Wi-Fi settings background map (char/yb5Multi.nsc.l) into BG2 and put
 * BG0..BG2 of the main engine and BG0/BG1 of the sub engine at the lowest
 * priority, so that the map covers them. */
void Ov001_LoadWfcSettingsBackground(void) {
    M2C_UNK Ov001_LoadAsset(M2C_UNK *, M2C_UNK *);
    extern M2C_UNK gOv001WfcSettingsBgMapPath;
    extern M2C_UNK GX_LoadBG2Scr;
    Ov001_LoadAsset(&gOv001WfcSettingsBgMapPath, &GX_LoadBG2Scr);
    REG_SUB_BG0CNT = (u16)((REG_SUB_BG0CNT & ~BG_PRIORITY_MASK) | 3);
    REG_SUB_BG1CNT = (u16)((REG_SUB_BG1CNT & ~BG_PRIORITY_MASK) | 3);
    REG_BG0CNT = (REG_BG0CNT & ~BG_PRIORITY_MASK) | 3;
    REG_BG1CNT = (u16)((REG_BG1CNT & ~BG_PRIORITY_MASK) | 3);
    REG_BG2CNT = (u16)((REG_BG2CNT & ~BG_PRIORITY_MASK) | 3);
}

/* Fades in the ov001 WFC settings screen: start the sub and main fades from
 * white with the screen's background and object planes, show those planes, then
 * run the step that waits for the fades and opens the settings menu. */
void Ov001_FadeInWfcSettingsScreen(void) {
    extern M2C_UNK Ov001_WaitWfcSettingsFadeIn;
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_SUB, GX_PLANEMASK_BG0, 8);
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_MAIN, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ, 8);
    Ov001_EnableVisiblePlanes(OV001_FADE_SUB, GX_PLANEMASK_BG0);
    Ov001_EnableVisiblePlanes(OV001_FADE_MAIN, GX_PLANEMASK_BG0 | GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    Ov001_SetStepCallback(&Ov001_WaitWfcSettingsFadeIn);
}

