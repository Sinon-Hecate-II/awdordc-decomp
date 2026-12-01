/* Split from ov001_02181A84.c; original range 0x02181EE4–0x021820F0. */
#include "common.h"
#include "gx.h"
#include "wfc.h"
#include "ov001_wh.h"

/* Load the background-step character data and enable display backgrounds. */
void Ov001_OpenIconMenu(void);

void func_ov001_02181ba8(void);

/* Fades in the ov001 icon menu: start the sub and main fades from white with the
 * menu's planes, show them, then run the step that opens the menu. */
void Ov001_FadeInIconMenu(void);

/* Wait for the icon menu's sub and main fade-ins to finish, then create the
 * menu's icon row and advance to its selection step. */
void Ov001_ShowIconMenuAfterFade(void);

/* Wait for the ov001 icon menu's icon row to slide into place: while its
 * selection is OV001_ICON_ROW_NOT_READY the row takes no input; once it is,
 * unlock the row and advance to the step that runs the icon menu. */
void Ov001_WaitIconRowSelection(void);

extern void Ov001_HandleIconMenuInput(void);
extern void Ov001_IconMenuNoop(void);
extern void Ov001_ApplyIconMenuChoice(void);
/* Per-frame step of the ov001 icon menu: read the icon row's input, let its
 * update hook run, then carry out the icon the player chose. */
void Ov001_IconMenuIconRowStep(void);

void Ov001_HandleIconMenuInput(void);

/* Empty per-frame idle hook of the ov001 icon menu, run between its input
 * handler and its choice handler; intentionally empty in this build. */
void Ov001_IconMenuNoop(void) {

}

/* Applies the icon row's chosen action: 0 (back) plays the cancel sound, 1
 * (confirm) plays the accept sound, loads the chosen icon tile and marks the
 * choice confirmed; either way it moves on to the step that closes the menu. */
void Ov001_ApplyIconMenuChoice(void) {
    s32 Ov001_GetIconRowSelection(void);
    M2C_UNK Ov001_PlaySound(M2C_UNK);
    void Ov001_LoadSelectedIconTile(void);
    void Ov001_BeginIconMenuClose(void);
    extern M2C_UNK gOv001IconMenuState;
    switch (Ov001_GetIconRowSelection()) {
    case 0: Ov001_PlaySound(7); break;
    case 1:
        Ov001_PlaySound(6);
        Ov001_LoadSelectedIconTile();
        ((Ov001IconMenuState *)&gOv001IconMenuState)->confirmed = 1;
        break;
    default: return;
    }
    Ov001_SetStepCallback((M2C_UNK *)&Ov001_BeginIconMenuClose);
}

/* Icon-menu exit step after the player's choice: lock the icon row, hold it for
 * a few frames, then hand the step over to the menu's fade-out. */
void Ov001_BeginIconMenuClose(void) {
    M2C_UNK Ov001_LockIconRow();
    M2C_UNK Ov001_SetStepCallback(M2C_UNK *);
    M2C_UNK Ov001_StartDelay(M2C_UNK);
    extern M2C_UNK Ov001_FadeOutMenu;
    Ov001_LockIconRow();
    Ov001_StartDelay(OV001_STEP_DELAY_FRAMES);
    Ov001_SetStepCallback(&Ov001_FadeOutMenu);
}

/* Fade out the ov001 icon menu after its choice was locked: slide the icon row
 * out when the choice was confirmed (not cancelled), fade the screen, and hand
 * over to Ov001_MenuConfirm. */
void Ov001_FadeOutMenu(void) {
    M2C_UNK Ov001_StartIconRowSlideOut();
    extern M2C_UNK gOv001IconMenuState;
    extern M2C_UNK Ov001_MenuConfirm;
    if (Ov001_IsFadeActive(OV001_FADE_SUB) != 0) {
        return;
    }
    if (((Ov001IconMenuState *) &gOv001IconMenuState)->confirmed != 0) {
        Ov001_StartIconRowSlideOut();
    }
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_SUB, OV001_BLEND_BG0, 8);
    Ov001_StartFade(OV001_FADE_TO_WHITE, OV001_FADE_MAIN, OV001_BLEND_BG2 | OV001_BLEND_OBJ, 8);
    Ov001_SetStepCallback(&Ov001_MenuConfirm);
}

/* Confirm/exit step of the ov001 icon menu: once the closing animation and the
 * icon row have settled, tears the screen down (frees its loaded file), starts
 * the fade and hands control to the step function of the chosen entry - a play
 * mode, the region menu (when the menu flag is set) or the map-list/name-entry
 * path (case 3). */
void Ov001_MenuConfirm(void){
extern M2C_UNK gOv001IconMenuState;
extern M2C_UNK Ov001_OpenAccessPointMenu,Ov001_OpenFriendListScreen,Ov001_OpenWirelessScreen,Ov001_OpenOptionPage2,InitMapListScreen;
s32 Ov001_IsFadeActive(s32);s32 Ov001_IsIconRowIdle(void);
if(Ov001_IsFadeActive(1))return;
if(Ov001_IsFadeActive(0))return;
if(!Ov001_IsIconRowIdle())return;
Ov001_FreeSpriteObjects();Ov001_FreeMessagePanel();Ov001_FreeFile(M2C_FIELD(&gOv001IconMenuState,void **,4));
Ov001_DisableVisiblePlanes(1,1);Ov001_DisableVisiblePlanes(0,20);
if(!M2C_FIELD(&gOv001IconMenuState,u8 *,2)){Ov001_SetNextScreenMode(2,0);Ov001_SetStepCallback(&Ov001_OpenAccessPointMenu);return;}
switch(M2C_FIELD(&gOv001IconMenuState,s8 *,1)){
case 0:Ov001_SetNextScreenMode(2,1);Ov001_SetStepCallback(&Ov001_OpenFriendListScreen);return;
case 1:Ov001_SetNextScreenMode(2,1);Ov001_SetStepCallback(&Ov001_OpenWirelessScreen);return;
case 2:Ov001_SetNextScreenMode(2,1);Ov001_SetStepCallback(&Ov001_OpenOptionPage2);return;
case 3:Ov001_SetNextScreenMode(2,0);Ov001_SetNameEntryMode(0,0);SetMapListMode(1);Ov001_SetStepCallback(&InitMapListScreen);return;
}
}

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

