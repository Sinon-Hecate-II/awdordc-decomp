/* Split from ov001_02181A84.c; original range 0x02181BA8–0x02181D60. */
#include "common.h"
#include "gx.h"
#include "wfc.h"
#include "ov001_wh.h"

/* Load the background-step character data and enable display backgrounds. */
void Ov001_OpenIconMenu(void);

void func_ov001_02181ba8(void) {
    s32 Ov001_GetLocalizedFileName(void *);
    M2C_UNK Ov001_LoadAsset(M2C_UNK *, M2C_UNK *);
    s32 Ov001_LoadFile(s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK data_ov001_0218fa80;
    extern M2C_UNK data_ov001_02190a0c;
    extern M2C_UNK data_ov001_02190a24;
    extern M2C_UNK data_ov001_02190a3c;
    extern M2C_UNK gOv001IconMenuState;
    extern M2C_UNK GX_LoadBGPltt;
    extern M2C_UNK GX_LoadBG2Scr;
    extern M2C_UNK GX_LoadBG2Char;
    typedef struct { u8 bytes[22]; } PathBuffer;
    PathBuffer pathBuffer = *(PathBuffer *)&data_ov001_0218fa80;
    Ov001_LoadAsset(&data_ov001_02190a0c, &GX_LoadBG2Char);
    Ov001_LoadAsset(&data_ov001_02190a24, &GX_LoadBGPltt);
    Ov001_LoadAsset(&data_ov001_02190a3c, &GX_LoadBG2Scr);
    M2C_FIELD(&gOv001IconMenuState, s32 *, 4) = Ov001_LoadFile(Ov001_GetLocalizedFileName(&pathBuffer), 0, 4);
    M2C_FIELD((void *)0x04001008, u16 *, 0) = (M2C_FIELD((void *)0x04001008, u16 *, 0) & ~3) | 3;
    M2C_FIELD((void *)0x04001008, u16 *, 2) = (M2C_FIELD((void *)0x04001008, u16 *, 2) & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 0) = (M2C_FIELD((void *)0x0400000A, u16 *, 0) & ~3) | 3;
    M2C_FIELD((void *)0x0400000A, u16 *, 2) = (M2C_FIELD((void *)0x0400000A, u16 *, 2) & ~3) | 3;
}

/* Fades in the ov001 icon menu: start the sub and main fades from white with the
 * menu's planes, show them, then run the step that opens the menu. */
void Ov001_FadeInIconMenu(void) {
    extern M2C_UNK Ov001_ShowIconMenuAfterFade;
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_SUB, GX_PLANEMASK_BG0, 8);
    Ov001_StartFade(OV001_FADE_FROM_WHITE, OV001_FADE_MAIN, GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ, 8);
    Ov001_EnableVisiblePlanes(OV001_FADE_SUB, GX_PLANEMASK_BG0);
    Ov001_EnableVisiblePlanes(OV001_FADE_MAIN, GX_PLANEMASK_BG2 | GX_PLANEMASK_OBJ);
    Ov001_SetStepCallback(&Ov001_ShowIconMenuAfterFade);
}

/* Wait for the icon menu's sub and main fade-ins to finish, then create the
 * menu's icon row and advance to its selection step. */
void Ov001_ShowIconMenuAfterFade(void) {
    M2C_UNK Ov001_CreateMenuIconRow(M2C_UNK);
    s32 Ov001_IsFadeActive(M2C_UNK);
    extern M2C_UNK Ov001_WaitIconRowSelection;
    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    if (Ov001_IsFadeActive(OV001_FADE_MAIN) != 0) {
        return;
    }
    Ov001_CreateMenuIconRow(0);
    Ov001_SetStepCallback(&Ov001_WaitIconRowSelection);
}

/* Wait for the ov001 icon menu's icon row to slide into place: while its
 * selection is OV001_ICON_ROW_NOT_READY the row takes no input; once it is,
 * unlock the row and advance to the step that runs the icon menu. */
void Ov001_WaitIconRowSelection(void) {
    s32 Ov001_GetIconRowSelection(void);
    void Ov001_UnlockIconRow(void);
    extern void Ov001_IconMenuIconRowStep(void);

    if (Ov001_GetIconRowSelection() == OV001_ICON_ROW_NOT_READY) {
        return;
    }
    Ov001_UnlockIconRow();
    Ov001_SetStepCallback((M2C_UNK *)&Ov001_IconMenuIconRowStep);
}

extern void Ov001_HandleIconMenuInput(void);
extern void Ov001_IconMenuNoop(void);
extern void Ov001_ApplyIconMenuChoice(void);
/* Per-frame step of the ov001 icon menu: read the icon row's input, let its
 * update hook run, then carry out the icon the player chose. */
void Ov001_IconMenuIconRowStep(void) {
    void Ov001_HandleIconMenuInput(void);
    void Ov001_IconMenuNoop(void);
    void Ov001_ApplyIconMenuChoice(void);
    Ov001_HandleIconMenuInput();
    Ov001_IconMenuNoop();
    Ov001_ApplyIconMenuChoice();
}

void Ov001_HandleIconMenuInput(void);

/* Empty per-frame idle hook of the ov001 icon menu, run between its input
 * handler and its choice handler; intentionally empty in this build. */
void Ov001_IconMenuNoop(void);

/* Applies the icon row's chosen action: 0 (back) plays the cancel sound, 1
 * (confirm) plays the accept sound, loads the chosen icon tile and marks the
 * choice confirmed; either way it moves on to the step that closes the menu. */
void Ov001_ApplyIconMenuChoice(void);

/* Icon-menu exit step after the player's choice: lock the icon row, hold it for
 * a few frames, then hand the step over to the menu's fade-out. */
void Ov001_BeginIconMenuClose(void);

/* Fade out the ov001 icon menu after its choice was locked: slide the icon row
 * out when the choice was confirmed (not cancelled), fade the screen, and hand
 * over to Ov001_MenuConfirm. */
void Ov001_FadeOutMenu(void);

/* Confirm/exit step of the ov001 icon menu: once the closing animation and the
 * icon row have settled, tears the screen down (frees its loaded file), starts
 * the fade and hands control to the step function of the chosen entry - a play
 * mode, the region menu (when the menu flag is set) or the map-list/name-entry
 * path (case 3). */
void Ov001_MenuConfirm(void);

void func_ov001_021820f0(M2C_UNK arg0);

/* Loads the icon tile of the highlighted icon-menu entry into the menu's OBJ
 * tiles: that one tile number is both the destination slot and the tile copied. */
void Ov001_LoadSelectedIconTile(void);

/* Entry step of the online match's WFC connect screen: load its background, show
 * the "connecting" panel and the selected save slot's map sprite on the plain
 * map path, set up the menu, then start the WFC connection and hand over to the
 * fade-in step. */
void Ov001_OpenWfcConnectScreen(void);

/* Loads the WFC connection screen's background: tile graphics, palette and map,
 * then puts BG0/BG1 on the lowest priority. */
void Ov001_LoadWfcConnectBg(void);

/* Starts the Wi-Fi (WFC) connection for the current save slot: copies the WFC
 * init-parameter template, selects the saved friend list to connect with (4 when
 * the name was just entered, otherwise the save slot + 1), initializes WFC and
 * halts when that fails, publishes the slot's record for the normal map path and
 * queues the connection step task. */
void Ov001_StartWfcConnect(void);

/* Start the Wi-Fi connect screen's fade-in: fade in the main screen's plane set
 * and, when no name was just entered, the second screen's too, then wait for the
 * fade to finish. */
void Ov001_FadeInWfcConnectScreen(void);

/* Step that waits for the Wi-Fi connect screen's sub and main fades to finish, then
 * hands over to the step that runs once the screen is ready. */
void Ov001_WaitWfcConnectFadeIn(void);

/* Step that runs once the Wi-Fi connect screen's fade-in has finished: run the
 * screen's three (empty) idle hooks. */
void Ov001_WfcConnectFadeDone(void);

/* First of the Wi-Fi connect screen's three empty idle hooks, run every frame by
 * Ov001_WfcConnectFadeDone; intentionally empty in this build. */
void Ov001_WfcConnectIdleNoOp1(void);

/* Second of the Wi-Fi connect screen's three empty idle hooks, run every frame by
 * Ov001_WfcConnectFadeDone; intentionally empty in this build. */
void Ov001_WfcConnectIdleNoOp2(void);

/* Last of the Wi-Fi connect screen's three empty idle hooks, run every frame by
 * Ov001_WfcConnectFadeDone; intentionally empty in this build. */
void Ov001_WfcConnectIdleNoOp3(void);

/* Fade the Wi-Fi connect screen out to white over the main engine's BG0/BG2/OBJ
 * planes, then hand over to the step that waits for the fade to finish. */
void Ov001_FadeOutWfcConnectScreen(void);

/* Wait for the Wi-Fi connect screen's fade-out on the main engine to finish, then
 * hand the state machine to the step that closes the screen. */
void Ov001_WaitCloseWfcConnectFade(void);

/* Close the Wi-Fi connect screen once the connection attempt has finished:
 * store the console's Wi-Fi profile code in the first two save slots, free the
 * screen's sprites and backgrounds, then show the success or error screen
 * according to the connection result. */
void Ov001_CloseWfcConnectScreen(void);

/* Wi-Fi connection step task: advance the WFC session; once it finishes, stop
 * the connecting icon and sound, flag a successful connection (or record the
 * failure progress) with its sound, then fade the screen out and finish the task. */
void Ov001_WfcConnectStep(s32 task);

/* WFC allocator callback: allocate `size` bytes aligned to 0x20 from the overlay
 * heap (the first argument is unused). */
void Ov001_AllocWfcBlock(s32 unused, s32 size);

/* WFC allocator callback: free the block `block` back to the overlay heap (the
 * first argument is unused). */
void Ov001_FreeWfcBlock(s32 unused, s32 block);

/* Open the Wi-Fi success screen: load its background, show its message box and
 * start the screen's fade-in. */
void Ov001_ShowWfcSuccessScreen(void);

/* Load the WFC success screen's background map into BG2 and give the sub- and
 * main-engine background layers it uses priority 3. */
void Ov001_LoadWfcSuccessBackground(void);

/* Fade in the WFC success screen: fade the main screen in from white with its
 * BG0/BG2 and OBJ planes, show those planes, then hand over to the step that
 * waits for the fade to finish. */
void Ov001_FadeInWfcSuccessScreen(void);

/* Step after the Wi-Fi success screen's fade-in: once the main engine's fade
 * finishes, hand over to the screen's update step. */
void Ov001_WaitWfcSuccessFadeIn(void);

/* Per-frame update of the Wi-Fi success screen: run its frame-count/next-step
 * logic, then the screen's (empty) extra update hook. */
void Ov001_UpdateWfcSuccessScreen(void);

/* Empty extra update hook the Wi-Fi success screen runs each frame after its
 * timeout/next-step logic; intentionally empty in this build. */
void Ov001_WfcSuccessScreenNoOp(void);

/* Leave the Wi-Fi success screen: when the name-entry menu was open, start its
 * slide-close task, then fade both screens out and hand the state machine on to
 * Ov001_FinishWfcScreen. */
void Ov001_LeaveWfcSuccessScreen(void);

/* Last step of the Wi-Fi (WFC) screen: waits for both close fades and for the menu
   layout to settle, frees the screen's backgrounds and hides its planes, then goes to
   the map list when the name entry mode is 0 and to the Wi-Fi menu otherwise. */
void Ov001_FinishWfcScreen(void);

/* Step that holds the Wi-Fi success screen for OV001_WFC_SUCCESS_FRAMES frames,
 * then picks the next step: shut the screen down when the layout is the Wi-Fi
 * layout and a name entry is pending, otherwise fade on to the map list or the
 * Wi-Fi menu. */
void Ov001_WfcSuccessTimeoutStep(void);

/* Entry step of the ov001 save-slot menu: frees the friend roster, loads the
 * menu's background and message panel, then follows the pending name entry -
 * building the slot sprites unless the name was just entered and committing the
 * save slot when one was picked - before handing over to the fade-in step. */
void Ov001_PrepareSaveSlotMenu(void);

/* Load the save slot menu's background map and lower the priority of the sub
 * engine's BG0/BG1 and the main engine's BG1/BG2. */
void Ov001_LoadSaveSlotMenuBg(void);

/* Fades in the ov001 save-slot menu: start the sub and main fades from white,
 * enable the sub BG0 and main BG2/OBJ planes, then hand over to the step that
 * shows the menu's message. */
void Ov001_FadeInSaveSlotMenu(void);

/* Fade-in step of the save-slot menu: once both fades are done, it shows the menu
 * with the title its name-entry argument picks (a save that went through the name
 * entry and one started without it get different texts) and hands over to the
 * step that waits for a row and closes the menu. */
void Ov001_ShowSaveSlotMenu(void);

