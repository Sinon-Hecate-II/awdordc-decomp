/* Split from ov001_02175F60.c; original range 0x02175F8C–0x0217612C. */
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
void Ov001_InitProfileScreen(void *arg0) {
    s32 Ov001_Alloc(s32, s32);
    s32 Ov001_GetMessageText(M2C_UNK, u32);
    s32 Ov001_GetConnectEntryId(void);
    void func_ov001_02188c78(M2C_UNK, void *);
    s32 Ov001_StartProfileTransfer(void);
    void SystemHalt(void);
    M2C_UNK Ov001_AddTask(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK);
    extern void *gOv001ProfileBlock;
    extern u8 data_ov001_0219031c[28];
    extern M2C_UNK gOv001MessageArchive;
    extern void func_ov001_0217612c(void *);
    typedef struct {
        u32 a, b, c, d, e, f;
        u8 g;
        u8 pad[3];
    } Buf28;
    Buf28 buf;
    gOv001ProfileBlock = (void *)Ov001_Alloc(0x1E2A4, 0x20);
    M2C_FIELD(gOv001ProfileBlock, M2C_UNK *, 0x1E298) = (M2C_UNK)arg0;
    arg0 = 0;
    M2C_FIELD(gOv001ProfileBlock, u8 *, 0x1E2A0) = 0;
    M2C_FIELD(gOv001ProfileBlock, u8 *, 0x1E2A1) = 0;
    buf = *(Buf28 *)data_ov001_0219031c;
    buf.b = Ov001_GetMessageText(gOv001MessageArchive, 0);
    buf.c = Ov001_GetMessageText(gOv001MessageArchive, 1);
    buf.g = (u8)Ov001_GetConnectEntryId();
    func_ov001_02188c78((M2C_UNK)gOv001ProfileBlock, &buf);
    if (Ov001_StartProfileTransfer() == 0) SystemHalt();
    M2C_FIELD(gOv001ProfileBlock, M2C_UNK *, 0x1E29C) = Ov001_AddTask(0, (M2C_UNK *)&func_ov001_0217612c, 0, 0x78);
}

/* Start the profile screen's exit task: hand it the screen's teardown step and
 * its run priority. */
void Ov001_StartProfileExitTask(void) {
    M2C_UNK Ov001_AddTask(M2C_UNK, M2C_UNK *, M2C_UNK, M2C_UNK);
    void Ov001_ExitProfileTask(M2C_UNK);
    Ov001_AddTask(0, (M2C_UNK *)&Ov001_ExitProfileTask, 0, OV001_PROFILE_TASK_PRIORITY);
}

/* The WFC profile screen's exit task: wait for the profile subsystem to finish
 * leaving its setup, mark the screen's teardown as ready so the update task can
 * free the work block, and complete this task. */
void Ov001_ExitProfileTask(M2C_UNK task) {
    s32 Ov001_LeaveProfileSetup();
    M2C_UNK Ov001_PostTaskMessage(M2C_UNK, M2C_UNK);
    extern void *gOv001ProfileBlock;
    if (Ov001_LeaveProfileSetup() == 0) {
        return;
    }
    M2C_FIELD(gOv001ProfileBlock, u8 *, OV001_PROFILE_BLOCK_EXIT_DONE) = 1;
    Ov001_PostTaskMessage(0, task);
}

/* True once the WFC profile screen's work block is gone: its update task frees
 * the block at the end (the screen is finished then). */
s32 Ov001_IsProfileScreenDone(void) {
    extern void *gOv001ProfileBlock;
    return gOv001ProfileBlock == 0;
}

/* Install (or clear, with a null pointer) the profile screen's completion
 * callback: the screen's update task fires it with the event code once the
 * profile action has finished. */
void Ov001_SetProfileScreenCallback(void (*callback)(s32)) {
    extern void *gOv001ProfileBlock;
    M2C_FIELD(gOv001ProfileBlock, s32 *, OV001_PROFILE_BLOCK_CALLBACK) = (s32) callback;
}

/* Advance the WFC profile's link state (tail-call thunk). */
s32 Ov001_AdvanceProfileSetup(void) {
    s32 Ov001_AdvanceLinkState(void);
    return Ov001_AdvanceLinkState();
}

/* The player message copied into the profile work block from MultiBoot_GetPlayerInfo
 * and shown by the profile confirmation screen: a length-prefixed UTF-16 string. */
void *Ov001_GetProfileMessage(void) {
    extern void *gOv001ProfileBlock;
    return (u8 *)gOv001ProfileBlock + OV001_PROFILE_BLOCK_MESSAGE;
}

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

