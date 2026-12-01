/* Split from ov001_0217EB6C.c; original range 0x0217EB6C–0x0217EDE0. */
#include "common.h"
#include "gx.h"
#include "wfc.h"
#include "ov001_wh.h"
typedef struct { u8 bytes[4]; } FourBytes;
typedef struct { u8 bytes[14]; } FourteenBytes;
typedef struct { u16 a,b,c,d; } FourShorts;

#pragma scheduling on
s32 GetMapListTouchedEntry(void){
 s32 TouchRectPressed(void *);s32 TouchRectSizePressed(FourShorts *);
 s32 HardwareDivide(u16,s32);
 extern M2C_UNK gTouchScreenRect,gMapListState;
 extern FourBytes gOv001MapListLayout;
 extern u8 gMapListRowToState[],data_ov001_0218f952[];
 FourShorts rect; s32 value,i,j,k;u8 *p;
 if(!TouchRectPressed(&gTouchScreenRect))return 14;
 value=HardwareDivide(M2C_FIELD(&gMapListState,u16 *,4),29);
 rect=*(FourShorts *)((u8 *)&gOv001MapListLayout+4);
 for(i=0;i<4;i++,value++){
 if(value!=2 && value!=6){if(TouchRectSizePressed(&rect))return gMapListRowToState[value];}
 rect.b+=29;
 }
 value=HardwareDivide(M2C_FIELD(&gMapListState,u16 *,4),29);
 for(j=0;j<4;j++,value++){
 if(value==2){
 rect=*(FourShorts *)((u8 *)&gOv001MapListLayout+20);
 rect.b+=j*29;
 if(TouchRectSizePressed(&rect))return 2;
 rect=*(FourShorts *)((u8 *)&gOv001MapListLayout+12);
 rect.b+=j*29;
 if(TouchRectSizePressed(&rect))return 3;
 break;
 }
 }
 value=HardwareDivide(M2C_FIELD(&gMapListState,u16 *,4),29);
 for(k=0;k<4;k++,value++){
 if(value==6){
 rect=*(FourShorts *)((u8 *)&gOv001MapListLayout+20);
 rect.b+=k*29;
 if(TouchRectSizePressed(&rect))return 7;
 rect=*(FourShorts *)((u8 *)&gOv001MapListLayout+12);
 rect.b+=k*29;
 if(TouchRectSizePressed(&rect))return 8;
 break;
 }
 }
 p=data_ov001_0218f952;
 for(i=0;i<3;i++,p+=8){if(TouchRectPressed(p))return i+11;}
 return 14;
}
#pragma scheduling reset
/* Screen row (0..3) at which the given absolute list row is shown under the
 * current scroll position, or -1 when the row is not one of the visible rows. */
s32 GetMapListScreenRow(s32 row);

/* Absolute list row shown at the given visible row (0..3) under the current
 * scroll position: the first visible row is the scroll offset's row. */
s32 GetMapListRowAt(s32 visibleRow);

/* One step of the map-list scroll-up animation: move the scroll position a row
 * step toward the top, and once it lands on a row boundary rebuild the row
 * sprites, move the scroll bar handle and hand the finished scroll back to the
 * list state machine. */
void MapListScrollUp(s32 message);

/* One step of the map-list scroll-down animation, the mirror of MapListScrollUp:
 * move the scroll position a row step toward the bottom, and once it lands on a
 * row boundary rebuild the rows' sprites, move the scroll-bar handle, snap the
 * selected row's state and hand the finished scroll back to the list state
 * machine; between boundaries it only advances the row sprites. */
void MapListScrollDown(s32 message);

/* Refresh the map list's background scroll when the screen object asks for it:
 * set the vertical scroll of BG0 to the list's position within the top row and
 * BG2 to that plus the top row's extra offset, then clear the request. */
void MapListUpdateBackgroundScroll(void);

/* Selects a map-layout entry from the state index and applies it via Ov001_LayoutChoiceFrameRow. */
void MapList_ApplyRowLayout(void);

/* Set the map-list screen's state from the list row under the selection: the two
 * save rows (2 and 6) pick one of two states from the working save slot's
 * empty-code flags (SAVE_SLOT_EMPTY_A/B), every other row takes its state from
 * gMapListRowToState.  The sub-screen states 11..13 keep the list's row layout,
 * and the row layout is re-applied either way. */
M2C_UNK MapList_UpdateStateFromRow(void);

/* Select map-list choice `choice`: make it the screen's state, move the row
 * highlight to the list row the choice stands for and lay that row out. */
void SelectMapListChoice(u32 choice);

void MapList_ApplyInputEvent(s32 event);

/* Upload the icon tile of the current save-slot sub-screen (states 11..13) from
 * the list's OBJ tilemap to the same OBJ VRAM tile slot, so the entry the player
 * just picked shows its icon. */
void MapList_UploadSubScreenIcon(void);

/* Per-frame map-list task: tick down each of the four rows' custom-map highlight
 * timers and redraw the info panel when one expires. */
void MapListUpdateRowHighlightTimers(void);

/* Highlights the custom-map row the player just picked on the map list: the
 * four entries that open a custom-map list come as two pairs (local maps 2 and
 * 3, link maps 7 and 8), so the picked entry's highlight timer is started (20
 * frames, counted down by the row update task) and its pair's timer cleared. */
void MapListHighlightCustomRow(void);

/* Whether the working save slot can be opened: a map name must be stored, each
   stored pair of player codes must be present (the second pair needs only one
   valid code, the first pair both), and the first pair must agree with the slot's
   stored code word. */
s32 IsCurrentSaveSlotValid(void);

/* Map-list message-box step: wait for the player to confirm the message, then
 * play the confirm sound, close the box, restore the list background's palette
 * from its loaded palette file, and switch to the step that waits for the box to
 * finish closing. */
void MapList_DismissMessage(void);

/* Map-list step after a message box was dismissed: once the region menu has
 * finished closing, return to the map list's input step. */
void MapList_WaitMessageClosed(void);

/* Choose how the next ov001 map-list screen was entered (0 from the Wi-Fi menu,
 * 1 from the icon menu). */
void SetMapListMode(s8 mode);

/* Step that hands another screen back to the ov001 map list: reload its
 * background and save-slot sprites, commit the working save slot and fade the
 * list back in. */
void Ov001_ReopenMapListScreen(void);

/* Reload what the map-list screen draws behind its list: the background's
 * character, palette and screen files, then the two background layers of each
 * engine are pushed to the lowest priority so the list's sprites stay in front. */
void MapList_LoadBackground(void);

/* Fades in the ov001 map-list screen: start the sub and main fades from white,
 * enable its background and object planes, then move on to the step that shows
 * the connect message. */
void Ov001_FadeInMapListScreen(void);

/* Map-list fade-in step: once both engines' fades have finished, show the
 * connect message and install the step that waits for it to be dismissed. */
void Ov001_ShowMapListConnectMessage(void);

/* Per-frame map-list step that runs after the connect message is up: wait for
 * the region-column menu to close, then fade the map list out to the access-point
 * screen. */
void Ov001_MapListRegionClosed(void);

/* First empty per-frame hook the map-list region-closed step runs before it
 * checks whether the region-column menu has closed; intentionally empty in this
 * build. */
void Ov001_MapListRegionClosedNoop1(void);

/* Second empty per-frame hook the map-list region-closed step runs after its
 * first hook; intentionally empty in this build. */
void Ov001_MapListRegionClosedNoop2(void);

/* Fade the map list out to white (sub BG0, main BG2 and OBJ) and move on to the
 * step that closes it and opens the access-point menu. */
void Ov001_FadeOutMapListForAccessPoint(void);

/* Fade-out completion step of the map-list screen: once both engines' fades have
 * finished, free the option background, disable its visible planes, set the
 * access-point screen mode and install Ov001_OpenAccessPointMenu as the next
 * step. */
void Ov001_CloseMapListForAccessPoint(void);

/* TRUE while the console's lid is closed (bit SHARED_LID_CLOSED of the shared
 * work area's lid word). */
s32 Ov001_CheckLidClosed(void);

/* Open the connection screen by loading its background and message, then scheduling its fade-in. */
void Ov001_OpenConnectionScreen(void);

/* Loads the connection screen's background map and gives both engines'
 * background planes the lowest priority so the screen's sprites and text draw
 * over it. */
void Ov001_LoadConnectionBackground(void);

/* Step that fades the connection screen in from white on the main engine, reveals
 * its background and sprite planes, then hands over to the step that runs once the
 * fade has finished. */
void Ov001_FadeInConnectionScreen(void);

/* Connection-screen step once the fade-in has finished: wait for the main engine's
 * fade, put up the shared back/confirm icon row and install the step that waits for
 * the player's choice. */
void Ov001_ConnectionScreenFadeDone(void);

/* Step that runs once the Wi-Fi connection screen's icon row is up: wait for the
 * row's selection to become available, unlock it and hand over to the row's
 * per-frame input update. */
void Ov001_ConnectionScreenWaitIconRow(void);

/* Option page 1's per-frame step: wait a frame, then process the page's choice,
 * its B/lid cancel input, the no-op step and the back choice. */
void Ov001_UpdateOptionPage1(void);

/* Cancel the option-screen selection, latching the back choice: either the
 * player pressed B, or the console's lid was closed. */
void Ov001_CancelOptionSelection(void);

/* Empty per-frame hook that Ov001_UpdateOptionPage1 runs between the option
 * page's cancel handling and its back handling; intentionally empty in this
 * build (a same-shaped idle hook as the other ov001 menu NoOps). */
void Ov001_UpdateOptionPage1NoOp(void);

/* Option-menu step that runs after the page-1 input pass: when the player chose
 * back (selection 0), play the cancel sound and prepare to leave the screen. */
void Ov001_HandleOptionPage1Back(void);

/* Option-screen exit step after the player chose back: lock the icon row,
 * hold it for a few frames, then hand the step over to the screen's fade-out. */
void Ov001_PrepareOptionScreenExit(void);

