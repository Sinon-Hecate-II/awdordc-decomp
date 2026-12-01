/* Split from ov001_02175F60.c; original range 0x0217612C–0x021763CC. */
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
void func_ov001_0217612c(void *arg0) {
void Ov001_UpdateProfileSetup(void); s32 Ov001_PollProfileState(void*,void*); extern void *gOv001ProfileBlock;
M2C_UNK Ov001_PostTaskMessage(M2C_UNK,M2C_UNK); M2C_UNK Ov001_FreeAlloc(M2C_UNK*);
void *Ov001_GetParentPlayerInfo(void); void CopyU16(const void*,void*,u32);
u8 sp1,sp0; u8 *main; void (*fp)(s32);
Ov001_UpdateProfileSetup();
if(M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a0)!=0 && M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a1)==0){
fp=(void(*)(s32))M2C_FIELD(gOv001ProfileBlock,void**,0x1e298);if(fp)fp(0);return;}
Ov001_PollProfileState(&sp1,&sp0);
{s32 v=(s32)(u32)sp1;
if(v>26)goto high26;
if(v>=26)goto block26;
if(v>=21)goto high20;
switch((s32)v){
case 0:goto done;
case 1:goto done;
case 2:goto done;
case 3:goto done;
case 4:goto done;
case 5:goto block5;
case 6:goto done;
case 7:goto done;
case 8:goto done;
case 9:goto done;
case 10:goto done;
case 11:goto done;
case 12:goto block12;
case 13:goto block13;
case 14:goto done;
case 15:goto done;
case 16:goto done;
case 17:goto done;
case 18:goto done;
case 19:goto done;
case 20:goto block20;
default:goto done;}
high20:if(v==23)goto block20;return;
high26:if(v>29)goto high29;if(v==29)goto block26;return;
high29:if(v==34)goto tail;return;
}
block5:

if(sp0==0)return;
main=(u8*)gOv001ProfileBlock+0x2280;CopyU16(Ov001_GetParentPlayerInfo(),main+0x1c000,0x16);
fp=(void(*)(s32))M2C_FIELD(gOv001ProfileBlock,void**,0x1e298);
if(fp==0){M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a0)=1;return;}fp(0);return;
block13:
if(sp0==0)return;

fp=(void(*)(s32))M2C_FIELD(gOv001ProfileBlock,void**,0x1e298);
if(fp==0){M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a0)=1;return;}fp(1);return;
block20:
if(sp0==0)return;

fp=(void(*)(s32))M2C_FIELD(gOv001ProfileBlock,void**,0x1e298);
if(fp==0){M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a0)=1;return;}fp(3);return;
block26:
if(sp0==0)return;

fp=(void(*)(s32))M2C_FIELD(gOv001ProfileBlock,void**,0x1e298);
if(fp==0){M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a0)=1;return;}fp(4);return;
block12:
if(sp0==0)return;

fp=(void(*)(s32))M2C_FIELD(gOv001ProfileBlock,void**,0x1e298);
if(fp==0){M2C_FIELD(gOv001ProfileBlock,u8*,0x1e2a0)=1;return;}fp(2);return;
tail:Ov001_PostTaskMessage(0,(M2C_UNK)arg0);Ov001_FreeAlloc((M2C_UNK*)&gOv001ProfileBlock);done:return;}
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

