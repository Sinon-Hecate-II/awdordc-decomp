/* Split from ov001_021717FC.c; original range 0x02172418–0x021724C0. */
#include "common.h"
#include "gx.h"
#include "ov001_menu.h"
void Ov001_FreeSpriteObjects(void);
extern s32 sOv001HighlightTilemapBuffer;
extern u8 sOv001HighlightTilesPath[];
extern u8 *sOv001HighlightTilemapPaths[];
extern Ov001WfcIcon *gOv001WfcIcon;
extern const u8 gOv001WfcIconLayouts[];
void Ov001_WfcIconUpdate(s32);
s32 Ov001_AddTask(s32,void (*)(s32),s32,s32);
extern s32 gOv001ChoiceFrameSprites;
extern s8 gOv001MessagePanelActive;
extern u8 gOv001LocalizedPath[64];
extern const u8 gOv001LanguageCode[8];

/* Frame task that slides the shared icon row into view: lift it four pixels a
 * frame, and when it reaches its resting y clamp it there and switch to the
 * intro step that flashes the bars before the row takes input. */
void Ov001_IconRow_SlideOut(s32 task);

/* Intro step of the shared icon row (Ov001_IconRow_SlideOut hands over to it):
 * keep the row unselected while its four intro frames run, then switch the slide
 * step to the touch handler that lets the player pick a bar. */
void Ov001_IconRow_IntroStep(M2C_UNK task);

/* Handles a tap on the shared ov001 icon row: finds the touched bar, switches
 * it to its selected layout, moves it into place, and starts the timer that
 * restores the row after a moment. */
void Ov001_HandleIconRowTouch(void);

/* Frame task that slides the shared icon row back down out of view: drop the
 * backdrop four pixels a frame and, once it is below the screen, tear the row
 * down. */
void Ov001_IconRow_Dismiss(s32 task);

#pragma optimize_for_size on
void Ov001_IconRow_Destroy(s32 a);
#pragma optimize_for_size reset
/* Frame handler of a touch on the shared ov001 icon row: after 16 frames it
 * restores the page's bar sprites to their unselected layouts, slides the row
 * back out, clears the selection and, if a task was waiting on it, posts the
 * selection result back to that task. */
void Ov001_EndIconRowSelection(s32 message);

/* Mark the ov001 message panel as gone, without freeing its background. */
void Ov001_ClearMessagePanelActive(void);

/* Show the one-shot ov001 message panel for `messageId`, filling `value` and
 * `index` into its text, unless one is already on screen.  Returns 1 when the
 * panel was built, 0 when it was already showing. */
s32 Ov001_ShowMessagePanel(s32 messageId,s32 value,s32 index);

/* Free the message panel background built by Ov001_ShowMessagePanel, if one is
 * showing: returns 1 when a panel was released, 0 when none was up. */
s32 Ov001_FreeMessagePanel(void);

/* Copy the asset path template `pathTemplate` into the shared localized-path
 * buffer and substitute the current language's code at the template's language
 * character (index 5).  A OV001_PATH_LANG_ALL template is returned unchanged;
 * a OV001_PATH_LANG_NONJP template is returned unchanged unless the console is
 * Japanese. */
void *Ov001_GetLocalizedFileName(u8 *pathTemplate);

/* Load the asset file named by `pathTemplate` with the language code filled in,
 * flush its data cache and hand the buffer, offset 0 and size to `loadFunction`
 * (a GX load routine), then free the buffer. */
void Ov001_LoadAsset(u8 *pathTemplate, void (*loadFunction)(s32, s32, s32));

/* Open the shared ov001 menu for the next screen mode the previous screen set:
 * mode 1 builds the five-row option menu, mode 2 only loads the menu rows, and
 * mode 0 leaves the screen alone.  `variant` selects the menu's icon/tables. */
void Ov001_OpenMenuForMode(s32 variant);

/* Create the shared ov001 icon row for `variant`, but only when the screen that
 * ran before asked for one: its next-screen argument (OV001_SCREEN_NEXT_ARG) is
 * OV001_SCREEN_CREATE_ICON_ROW. */
void Ov001_CreateMenuIconRow(M2C_UNK variant);

/* Draws message `messageId` from the ov001 message archive into a fresh text
 * panel and closes it again: the small one-shot message box. */
void Ov001_ShowMessageBox(s32 messageId);

/* Builds the ov001 message panel showing message `messageId` and draws the
 * speaker's name `name` over it at the name line position of the player's
 * language. */
void Ov001_ShowMessageWithName(s32 name,s32 messageId);

/* Font resource id the ov001 text panels use for the current language. */
s32 Ov001_GetTextFontId(void);

/* Allocate the ov001 choice frame's sprite handle array: 16 bytes for the four
 * 32-bit handles of Ov001_LayoutChoiceFrame's corner sprites. */
void Ov001_AllocChoiceFrameSprites(void);

/* Tear down the ov001 choice frame: destroy its four corner sprites and free the
 * sprite-handle array that Ov001_AllocChoiceFrameSprites allocated. */
void Ov001_FreeChoiceFrame(void);

/* Rebuilds the two end sprites of an ov001 choice-frame row (the left and right
 * end pieces selected by `rowStyle`) and places them at the given left and
 * right edges, both on row `y`. */
void Ov001_LayoutChoiceFrameRow(s32 rowStyle,s32 left,s32 right,s32 y);

/* Rebuilds the four sprites of the ov001 choice frame (corner pieces 7..10:
 * top-left, top-right, bottom-left, bottom-right) and places them at the given
 * left, right, top and bottom edges. */
void Ov001_LayoutChoiceFrame(s32 left,s32 right,s32 top,s32 bottom);

/* Destroy the four sprites of the ov001 choice frame and clear their handles. */
void Ov001_FreeSpriteObjects(void);

/* Stage later highlight updates and load the initial BG1 tiles and tilemap. */
void Ov001_InitHighlightBackground(void);

/* Free the highlight tilemap buffer that Ov001_InitHighlightBackground allocated
 * and Ov001_UploadHighlightTilemap uploads to BG1. */
void Ov001_FreeHighlightTilemap(void);

void Ov001_UploadHighlightTilemap(s32);
/* Copy highlight layout `layout`'s tilemap block into the shared highlight
 * buffer and start the deferred BG1 upload task. */
M2C_UNK Ov001_LoadObjLayoutBlock(s32 layout);

/* Load the object layout of the save slot the current save record belongs to:
 * the record's physical slot index (0..2) picks one of the per-slot layouts,
 * which follow the first five screen layouts. */
void Ov001_LoadSaveSlotObjLayout(void);

/* Load the map-list screen's object layout for the current save slot: layouts
 * 2..4 are the three slots' map-list screens. */
void Ov001_LoadMapListSlotObjLayout(void);

/* One-shot upload task: flush the staged highlight tilemap to memory and load
 * it into the BG1 tilemap, then hand the task node back for recycling. */
void Ov001_UploadHighlightTilemap(s32 task);

/* Creates the Wi-Fi connection indicator of the given style: one sprite set to
 * the first of that style's four status layouts, its tile and palette
 * attributes fixed up, and a per-frame task that follows the WFC state.  Does
 * nothing when an indicator is already up. */
void Ov001_ShowWfcIcon(s8 style);

void Ov001_HideWfcIcon(void);

/* Per-frame task of the ov001 Wi-Fi indicator: with interrupts masked, read the
 * link status value (only when the WFC channel is up, i.e. WFC_GetPlayerMask
 * didn't answer 0x8000) and load that one of the icon style's four status
 * layouts into the sprite, then restore the OAM attribute words the layout load
 * overwrote (same fixup Ov001_ShowWfcIcon does at creation). */
void Ov001_WfcIconUpdate(s32 task) {
 s32 WFC_GetPlayerMask(void);
 s32 WFC_GetLinkStatusValue(void);
 void Ov001_LoadSpriteObjLayout(s32,s32,s32);
 volatile u16 *ime=&REG_IME;
 u16 savedIme=*ime;
 s32 status=0;
 s32 *attr0; s32 *attr1;
 *ime=0;
 if(WFC_GetPlayerMask()!=0x8000) status=WFC_GetLinkStatusValue();
 (void)*ime;
 *ime=savedIme;
 Ov001_LoadSpriteObjLayout(0,(gOv001WfcIconLayouts+gOv001WfcIcon->style*4)[status],M2C_FIELD(gOv001WfcIcon,s32 *,0));
 attr0=M2C_FIELD(gOv001WfcIcon,s32 **,0);
 *attr0=(*attr0&0xFE00FF00)|0xE50026;
 attr1=M2C_FIELD(gOv001WfcIcon,s32 **,0);
 M2C_FIELD(attr1,u16 *,4)=(M2C_FIELD(attr1,u16 *,4)&~0xC00)|0x800;
}

