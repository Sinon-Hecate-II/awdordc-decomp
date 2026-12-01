/* Split from ov001_02175F60.c; original range 0x021763CC–0x02176934. */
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
void Ov001_OpenOptionPage(void) {
    s32 Ov001_Alloc(s32, s32);
    s32 func_ov001_021711e0(s32, s32, void *, void *, void *, s32);
    void Ov001_StoreOptionPageState(void *);
    void Ov001_AllocWhBuffer(s32);
    void Ov001_FreeWhBuffer(void);
    extern M2C_UNK gOv001OptionPageState;
    s32 stateSize = 0xC;

    gOv001OptionPageState = Ov001_Alloc(stateSize, stateSize - 0x10);
    if (func_ov001_021711e0(0xF, 0x40, Ov001_StoreOptionPageState, Ov001_AllocWhBuffer, Ov001_FreeWhBuffer, 0x800) != 1) {
        SystemHalt();
    }
    SleepMilliseconds(0xA);
}

/* Free the option page: close its Wi-Fi session (halting the system if the
 * session does not shut down cleanly) and release the page's state block. */
void Ov001_FreeOptionPage(void) {
    M2C_UNK SystemHalt();
    s32 Ov001_CloseWhSession();
    M2C_UNK Ov001_FreeAlloc(M2C_UNK *);
    extern M2C_UNK gOv001OptionPageState;
    if (Ov001_CloseWhSession() != 1) {
        SystemHalt();
    }
    Ov001_FreeAlloc(&gOv001OptionPageState);
}

/* Map the option page's current state to the caller's selection code:
 * 1/2 = the two menu items, 4 = leave; state 6 is the download-play confirm,
 * where a valid received link-match setup (name class 0..3 and the flag at
 * +0x24 set) yields 3 (proceed and store the setup) and anything else yields
 * 5 (cancel). Any other state returns the caller's default. */
s32 Ov001_GetOptionChoice(s32 defaultChoice) {
    s32 Ov001_CopyLinkMatchSetup(void *);
    extern M2C_UNK gOv001OptionPageState;
    s32 setup[58];
    switch (*(u32 *)gOv001OptionPageState) {
    case 0:
    case 1:
    case 3:
    case 5: return 0;
    case 2: return 1;
    case 4: return 2;
    case 6:
        if (Ov001_CopyLinkMatchSetup(setup) != 1) SystemHalt();
        if (setup[8] >= 0 && setup[8] <= 3 && setup[9] == 1) return 3;
        return 5;
    case 7: return 4;
    }
    return defaultChoice;
}

/* Read the received link-match setup out of the Wi-Fi receive buffer and store
 * it as the saved battle's setup; a malformed setup halts the system. */
void Ov001_StoreMatchSetup(void) {
    s32 Ov001_CopyLinkMatchSetup(void *);
    M2C_UNK StoreLinkMatchSetup(void *);
    s32 matchSetup[58];

    if (Ov001_CopyLinkMatchSetup(matchSetup) != 1) SystemHalt();
    StoreLinkMatchSetup(matchSetup);
}

/* Wi-Fi callback of the option page: copy the 12-byte page state handed in by
 * the receive path into the page's allocated state block. */
void Ov001_StoreOptionPageState(void *source) {
    typedef struct { s32 values[3]; } State;
    extern M2C_UNK gOv001OptionPageState;

    *(State *)gOv001OptionPageState = *(State *)source;
}

/* Allocate the wireless packet buffer with the alignment expected by the WH session. */
void Ov001_AllocWhBuffer(M2C_UNK bufferSize) {
    M2C_UNK Ov001_Alloc(M2C_UNK, M2C_UNK);
    Ov001_Alloc(bufferSize, 0x20);
}

/* Wi-Fi session free callback: release the packet buffer that
 * Ov001_AllocWhBuffer allocated. */
void Ov001_FreeWhBuffer(void) {
    M2C_UNK Ov001_FreeHeapBlock();
    Ov001_FreeHeapBlock();
}

/* Fade both screens to white across every plane, then hand over to
 * Ov001_ShutdownScreen, which releases the ov001 resources and exits. */
void Ov001_FadeToShutdownScreen(void) {
    M2C_UNK Ov001_StartFade(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    extern M2C_UNK Ov001_ShutdownScreen;
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_SUB, OV001_BLEND_ALL, 0x14);
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_MAIN, OV001_BLEND_ALL, 0x14);
    Ov001_SetStepCallback(&Ov001_ShutdownScreen);
}

/* Final step of the ov001 front end's shutdown: once both screens' fade-outs
 * have finished, stop the task groups, release the character banks, the
 * highlight tilemap, the choice-frame sprites, the message archive and its
 * queue, and the save data, then ask the main loop to exit. */
void Ov001_ShutdownScreen(void) {
    M2C_UNK Ov001_FreeChoiceFrame();
    M2C_UNK Ov001_FreeHighlightTilemap();
    M2C_UNK Ov001_RequestScreenExit();
    M2C_UNK Ov001_FreeMessageArchiveQueue();
    M2C_UNK Ov001_ReleaseMessageArchive(s32);
    M2C_UNK Ov001_FreeSaveData();
    M2C_UNK Ov001_FreeCharBank(M2C_UNK);
    M2C_UNK Ov001_SetTaskGroupEnabled(M2C_UNK, M2C_UNK);
    extern s32 gOv001MessageArchive;
    if (Ov001_IsFadeActive(1) != 0) {
        return;
    }
    if (Ov001_IsFadeActive(0) != 0) {
        return;
    }
    Ov001_SetTaskGroupEnabled(0, 0);
    Ov001_SetTaskGroupEnabled(1, 0);
    Ov001_FreeCharBank(1);
    Ov001_FreeCharBank(0);
    Ov001_FreeHighlightTilemap();
    Ov001_FreeChoiceFrame();
    Ov001_ReleaseMessageArchive(gOv001MessageArchive);
    Ov001_FreeMessageArchiveQueue();
    Ov001_FreeSaveData();
    Ov001_RequestScreenExit();
}

/* First step of the ov001 screen: initialise its subsystems, load the message
 * archive for the current language and the character, background and object
 * resources of both screens, set the background priority and fade in, then
 * advance to the next step. */
void Ov001_InitScreen(void) {
    void Ov001_AllocSaveData(void);
    void Ov001_InitMessageArchiveQueue(void);
    void Ov001_AllocChoiceFrameSprites(void);
    void Ov001_InitHighlightBackground(void);
    void Ov001_ClearMessagePanelActive(void);
    u8 Ov001_GetLanguage(void);
    s32 Ov001_HasScreenOption(s32);
    s32 Ov001_GetScreenLayout(void);
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    M2C_UNK Ov001_LoadMessageArchive(M2C_UNK);
    s32 Ov001_GetLocalizedFileName(void *);
    M2C_UNK Ov001_LoadAsset(M2C_UNK *, M2C_UNK *);
    void Ov001_LoadCharBank(s32, M2C_UNK);
    M2C_UNK Ov001_EnableVisiblePlanes(M2C_UNK, M2C_UNK);
    extern s32 gOv001MessageArchive;
    extern M2C_UNK gOv001MessagePathUsa;
    extern M2C_UNK gOv001MessageFilePaths[7];
    extern M2C_UNK gOv001TopCharPath;
    extern M2C_UNK gOv001BottomCharPath;
    extern M2C_UNK gOv001TopBgTilesPath;
    extern M2C_UNK gOv001TopBgMapPath;
    extern M2C_UNK gOv001TopObjTilesPath;
    extern M2C_UNK gOv001ObjMapPath;
    extern M2C_UNK gOv001BottomBgStep1TilesPath;
    extern M2C_UNK gOv001BottomBgStep1MapPath;
    extern M2C_UNK gOv001BottomObjTilesPath;
    extern M2C_UNK gOv001BottomObjMapPath;
    extern M2C_UNK gOv001TopScreenPath;
    extern M2C_UNK gOv001TopStep1Path;
    extern M2C_UNK GX_LoadBG1CharSub;
    extern M2C_UNK GX_LoadSubBGPltt;
    extern M2C_UNK GX_LoadOBJSub;
    extern M2C_UNK GX_LoadSubOBJPltt;
    extern M2C_UNK GX_LoadBG2Char;
    extern M2C_UNK GX_LoadBGPltt;
    extern M2C_UNK GX_LoadOBJ;
    extern M2C_UNK GX_LoadOBJPltt;
    extern M2C_UNK GX_LoadBG1ScrSub;
    extern M2C_UNK Ov001_FadeInInitialMenu;

    /* Bring up the screen's subsystems. */
    Ov001_AllocSaveData();
    Ov001_InitMessageArchiveQueue();
    Ov001_AllocChoiceFrameSprites();
    Ov001_InitHighlightBackground();
    Ov001_ClearMessagePanelActive();
    /* English has a separate US archive selected by option flag 2. */
    if (Ov001_GetLanguage() == 1 && Ov001_HasScreenOption(2) != 0) {
        gOv001MessageArchive = Ov001_LoadMessageArchive((M2C_UNK)&gOv001MessagePathUsa);
    } else {
        gOv001MessageArchive = Ov001_LoadMessageArchive((M2C_UNK)gOv001MessageFilePaths[Ov001_GetLanguage()]);
    }
    /* Character banks: 1 = top screen, 0 = bottom screen. */
    Ov001_LoadCharBank(1, Ov001_GetLocalizedFileName(&gOv001TopCharPath));
    Ov001_LoadCharBank(0, Ov001_GetLocalizedFileName(&gOv001BottomCharPath));
    Ov001_LoadAsset(&gOv001TopBgTilesPath, &GX_LoadBG1CharSub);
    Ov001_LoadAsset(&gOv001TopBgMapPath, &GX_LoadSubBGPltt);
    Ov001_LoadAsset(&gOv001TopObjTilesPath, &GX_LoadOBJSub);
    Ov001_LoadAsset(&gOv001ObjMapPath, &GX_LoadSubOBJPltt);
    Ov001_LoadAsset(&gOv001BottomBgStep1TilesPath, &GX_LoadBG2Char);
    Ov001_LoadAsset(&gOv001BottomBgStep1MapPath, &GX_LoadBGPltt);
    Ov001_LoadAsset(&gOv001BottomObjTilesPath, &GX_LoadOBJ);
    Ov001_LoadAsset(&gOv001BottomObjMapPath, &GX_LoadOBJPltt);
    /* The top screen's layout depends on the screen variant. */
    switch (Ov001_GetScreenLayout()) {
    case 0:
        Ov001_LoadAsset(&gOv001TopScreenPath, &GX_LoadBG1ScrSub);
        break;
    case 1:
        Ov001_LoadAsset(&gOv001TopStep1Path, &GX_LoadBG1ScrSub);
        break;
    }
    /* Both screens' BG1 use priority 3; the main screen's is written twice to
     * match the original's display register sequence. */
    M2C_FIELD((void *)0x0400100A, u16 *, 0) = (M2C_FIELD((void *)0x0400100A, u16 *, 0) & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3;
    Ov001_EnableVisiblePlanes(1, 2);
    Ov001_EnableVisiblePlanes(0, 2);
    Ov001_SetStepCallback(&Ov001_FadeInInitialMenu);
}

/* Second ov001 step: fade both screens in from white over BG1 and, once those
 * fades finish, open the initial menu. */
void Ov001_FadeInInitialMenu(void) {
    extern M2C_UNK Ov001_OpenInitialMenuAfterFade;
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_SUB, OV001_BLEND_BG1, 20);
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_MAIN, OV001_BLEND_BG1, 20);
    Ov001_SetStepCallback(&Ov001_OpenInitialMenuAfterFade);
}

/* Wait for both screen fades, then open the initial menu selected by the layout. */
void Ov001_OpenInitialMenuAfterFade(void) {
    M2C_UNK Ov001_SetNextScreenMode(M2C_UNK, M2C_UNK);
    s32 Ov001_GetScreenLayout(void);
    extern M2C_UNK Ov001_OpenWifiMenu;
    extern M2C_UNK Ov001_OpenAccessPointMenu;
    s32 layout;

    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    if (Ov001_IsFadeActive(OV001_FADE_MAIN) != 0) {
        return;
    }
    layout = Ov001_GetScreenLayout();
    switch (layout) {                              /* irregular */
    case OV001_LAYOUT_WIFI_MENU:
        Ov001_SetNextScreenMode(0, OV001_SCREEN_CREATE_ICON_ROW);
        Ov001_SetStepCallback(&Ov001_OpenWifiMenu);
        return;
    case OV001_LAYOUT_ACCESS_POINT_MENU:
        Ov001_SetNextScreenMode(1, OV001_SCREEN_CREATE_ICON_ROW);
        Ov001_SetStepCallback(&Ov001_OpenAccessPointMenu);
        return;
    }
}

/* Open the ov001 Wi-Fi menu (its two options open the access-point list or the
 * options menu): load its background and object layout, show the menu's
 * explanation text, lay the choice frame out around the current selection and
 * chain to the fade-in step. */
void Ov001_OpenWifiMenu(void) {
    void Ov001_LoadWifiMenuBackground(void);
    M2C_UNK Ov001_LoadObjLayoutBlock(M2C_UNK);
    M2C_UNK Ov001_ShowMessagePanel(M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK Ov001_LoadMenuResource(M2C_UNK);
    M2C_UNK Ov001_LayoutChoiceFrame(u16, u16, u16, u16);
    void Ov001_FadeInWifiMenu(void);
    extern u8 gOv001WifiMenuSelection;
    extern u16 gOv001ChoiceFrameLeft, gOv001ChoiceFrameTop, gOv001ChoiceFrameRight, gOv001ChoiceFrameBottom;
    s32 offset;

    Ov001_LoadWifiMenuBackground();
    Ov001_LoadObjLayoutBlock(0);
    Ov001_ShowMessagePanel(0x2E, -1, 0); /* explanation text of the menu */
    Ov001_LoadMenuResource(4);
    offset = gOv001WifiMenuSelection * 8;
    Ov001_LayoutChoiceFrame(M2C_FIELD(&gOv001ChoiceFrameLeft, u16 *, offset),
                            M2C_FIELD(&gOv001ChoiceFrameRight, u16 *, offset),
                            M2C_FIELD(&gOv001ChoiceFrameTop, u16 *, offset),
                            M2C_FIELD(&gOv001ChoiceFrameBottom, u16 *, offset));
    Ov001_SetStepCallback((M2C_UNK *)&Ov001_FadeInWifiMenu);
}

/* Loads the step-screen background NCL file and registers its rendering callbacks, then selects VRAM banks 3 for the displays. */
void Ov001_LoadWifiMenuBackground(void);

/* Fades in the ov001 Wi-Fi menu: start the sub and main fades from white with
 * the menu's background and object planes, show those planes, then run the step
 * that brings the menu up once both fades have finished. */
void Ov001_FadeInWifiMenu(void);

/* Once the Wi-Fi menu's fade-in has finished on both engines, bring in its
 * back/confirm icon row and hand over to the step that waits for the row to
 * slide in and unlock. */
void Ov001_OpenWifiMenuAfterFade(void);

/* Wait for the Wi-Fi menu's icon row to slide in, then unlock it and hand over to
 * the menu's input step. */
void Ov001_WaitWifiMenuIconRow(void);

/* Per-frame step of the ov001 Wi-Fi menu: read the menu's input, run its
 * (empty) idle hook, then act on the latched icon-row choice. */
void Ov001_UpdateWifiMenu(void);

#pragma opt_strength_reduction off
/* Input for the two-option step menu: a touch on an option's rectangle or A
 * confirms, B cancels, and left/right move the selection and re-lay out the
 * frame of the newly selected option. */
void Ov001_HandleChoiceInput(void);
#pragma opt_strength_reduction reset
/* Per-frame idle hook of the ov001 Wi-Fi menu: intentionally empty.  The menu's
 * update step calls it between reading input and acting on the choice. */
void Ov001_WifiMenuNoop(void);

/* Act on the Wi-Fi menu's latched icon-row choice: BACK fades the screen out to
 * shutdown, CONFIRM loads the highlighted option's tile and hands the menu to its
 * exit step.  Any other selection (no choice latched yet) does nothing. */
void Ov001_HandleWifiMenuChoice(void);

/* Wi-Fi menu exit step: hold the icon row, let the menu settle for
 * OV001_STEP_DELAY_FRAMES, then start fading the screen out. */
void Ov001_WifiMenuExit(void);

/* Fade the Wi-Fi menu out to white once its sub-screen fade has finished, then
 * hand over to Ov001_FinishWifiMenu, which releases the menu's resources. */
void Ov001_FadeOutWifiMenu(void);

/* Runs after the Wi-Fi menu's fade-outs have finished: frees the menu's sprites,
 * background and text file, hides its planes, and hands over to whichever menu
 * the player picked (the access-point list or the options menu). */
void Ov001_FinishWifiMenu(void);

/* Left/right input for the two-option Wi-Fi menu: toggles the selected option,
 * plays the move sound and re-lays the choice frame around the new option.  The
 * vertical directions are ignored. */
void Ov001_MoveChoiceSelection(s32 direction);

/* Copy the picture tile of the selected Wi-Fi menu option (its index is stored
 * per option in gOv001WifiMenuOptionTiles) into the OBJ tile it is drawn from. */
void Ov001_LoadSelectedWifiMenuTile(void);

/* Open the ov001 WFC settings screen from the option menu: clear the screen's
 * reset flag, load its background and object layout, draw its message panel and
 * the one-shot info box, then hand over to the fade-in step. */
void Ov001_OpenWfcSettingsScreen(void);

/* Load the Wi-Fi settings background map (char/yb5Multi.nsc.l) into BG2 and put
 * BG0..BG2 of the main engine and BG0/BG1 of the sub engine at the lowest
 * priority, so that the map covers them. */
void Ov001_LoadWfcSettingsBackground(void);

/* Fades in the ov001 WFC settings screen: start the sub and main fades from
 * white with the screen's background and object planes, show those planes, then
 * run the step that waits for the fades and opens the settings menu. */
void Ov001_FadeInWfcSettingsScreen(void);

