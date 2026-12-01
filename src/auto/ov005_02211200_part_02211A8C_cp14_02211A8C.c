/* Split from ov005_02211200.c; original range 0x02211A8C–0x02211B4C. */
#include "common.h"
#include "battle_map.h"
#include "sound.h"
typedef struct { u32 x:9; u32 y:9; u32 layer:8; u32 rest:6; } Menu005Flags;

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
M2C_UNK Ov005_SetupMapRatingScene(M2C_UNK arg0);
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Close the history menu's map-preview scene: free the UI graphics bank, delete
 * the wallpaper sprites, resume the map panel animation and unload the unit
 * graphics the scene loaded. */
s32 Ov005_CloseHistoryScene(void);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Input/update handler of a five-tab menu: move the selection with left/right,
   animate the five tab sprites and highlight the selected one, move the cursor
   sprite, and play the move sound plus the confirm or back animation. */
void UpdateTabMenu(void *menu);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Confirm the map-rating screen's selection for the current campaign map: the
 * selected star (0..4, created at 2) is stored as the map's 1..5 rating. */
s32 ConfirmMapRating(void *menu);

/* Class-script action thunk: build the map-rating screen for the menu object. */
void Ov005_SetupMapRatingSceneEntry(M2C_UNK menu);

/* Class-script action thunk: close the ov005 history map-preview scene. */
void Ov005_CloseHistorySceneEntry(void);

/* Class-script action thunk: run the five-tab menu's per-frame update/input. */
void UpdateTabMenuEntry(void *menu);

/* Class-script action thunk: confirm the map rating chosen on the menu object. */
void Ov005_ConfirmMapRatingEntry(M2C_UNK menu);

/* Spawns the ov005 records/history menu page under `parent` while the battle
 * is still running and the current map is a campaign map received from another
 * player; other battles get no records page. */
void CreateHistoryMenuPanel(M2C_UNK parent);

/* Address of the shared records menu's tab `tab` (the HistoryMenu.tabs array). */
s32 HistoryTabAt(s32 tab);

/* Whether the records menu shows record (group, index) as blank: true when the
 * menu is displaying values and the record's accumulated value is 0.  While the
 * menu's value-suppression flag is set every record instead reads as unset. */
u8 IsRecordValueUnset(s32 group, s32 index);

void HistoryMenu_SetRecordText(void) {
extern s32 gHistoryMenu, g3DSpriteEngineSub;
extern s32 gCur3DSpriteEngine;
extern M2C_UNK data_ov005_02220270;
s32 GetRecordDefinition(s32,s32); s32 GetRecordTier(s32,s32);
void SetTextById(s32,s32); void SetSpriteText(s32,void *);
s32 q, index, old;
s32 p=gHistoryMenu;
s32 table = HistoryTabAt(M2C_FIELD(p,s8 *,1));
s32 a = M2C_FIELD(table,s16 *,2);
s8 b = M2C_FIELD(p,s8 *,2);
q = GetRecordDefinition(M2C_FIELD(p,s8 *,1), b + a);
index = GetRecordTier(M2C_FIELD(gHistoryMenu,s8 *,1), a+b);
old = gCur3DSpriteEngine;
gCur3DSpriteEngine = g3DSpriteEngineSub;
if (IsRecordValueUnset(M2C_FIELD(gHistoryMenu,s8 *,1),a+b)==0)
SetTextById(M2C_FIELD(gHistoryMenu,s32 *,0x48),M2C_FIELD(q+index*4,s32 *,0x1c));
else SetSpriteText(M2C_FIELD(gHistoryMenu,s32 *,0x48),&data_ov005_02220270);
gCur3DSpriteEngine = old;
}

void func_ov005_02211b4c(void);

/* Fills in a history tab's row counts: the number of rows in `count` and how
 * many of them are selectable in `selectable` (a row is selectable once its
 * record value is set, or while value display is disabled). */
void CountTabRecords(s32 tabId);

/* Fill the records menu's summary: the localized names of the player's favourite
   record group and best record, and the rank icon/text the earned tier total
   reaches. */
void HistoryMenu_InitSummary(void);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Recomputes the eight "medal earned" flags of the records menu from the
 * player's record values: single records reaching their top tier, whole-tab
 * tier sums, and combined tiers of specific unit records. */
void UpdateMedalFlags(void);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Scroll the active records-menu tab up by one row, stopping at the top: play the
 * list sound and refresh the record the cursor now shows. */
s32 HistoryScrollUp(void);

/* Scroll the active records-menu tab up one page (HISTORY_MENU_PAGE_ROWS rows),
 * stopping at the top, and return how many rows the view moved. */
s16 HistoryPageUp(void);

/* Scroll the active records-menu tab down one row, if a row remains below the
 * seven-row window: play the list sound and refresh the record text. */
s32 HistoryScrollDown(void);

