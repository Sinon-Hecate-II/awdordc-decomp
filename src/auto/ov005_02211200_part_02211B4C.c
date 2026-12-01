/* Split from ov005_02211200.c; original range 0x02211B4C–0x022121F8. */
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

void HistoryMenu_SetRecordText(void);

void func_ov005_02211b4c(void) {
    s32 Divide(s32, s32);
    extern M2C_UNK gOptionBits;
    extern s32 gHistoryMenu;
    s32 timeVal;

    timeVal = M2C_FIELD(&gOptionBits, s32 *, 0x74);
    M2C_FIELD(gHistoryMenu, s32 *, 4) = Divide(timeVal, 0x34BC0);
    if (M2C_FIELD(gHistoryMenu, s32 *, 4) > 0x3E7) {
        M2C_FIELD(gHistoryMenu, s32 *, 4) = 0x3E7;
        M2C_FIELD(gHistoryMenu, s32 *, 8) = 0x3B;
        M2C_FIELD(gHistoryMenu, s32 *, 12) = 0x3B;
        return;
    }
    M2C_FIELD(gHistoryMenu, s32 *, 8) = Divide(timeVal, 0xE10) % 60;
    M2C_FIELD(gHistoryMenu, s32 *, 12) = Divide(timeVal, 0x3C) % 60;
}

/* Fills in a history tab's row counts: the number of rows in `count` and how
 * many of them are selectable in `selectable` (a row is selectable once its
 * record value is set, or while value display is disabled). */
void CountTabRecords(s32 tabId) {
    s32 p = HistoryTabAt(tabId);
    s32 q = GetRecordDefinition(tabId, 0);
    ((HistoryMenuTab *)p)->count = 0;
    ((HistoryMenuTab *)p)->selectable = 0;
    while (M2C_FIELD(q, s32 *, 0)) {
        if (!IsRecordValueUnset(tabId, ((HistoryMenuTab *)p)->count)) ((HistoryMenuTab *)p)->selectable++;
        ((HistoryMenuTab *)p)->count++;
        q += 0x30;
    }
}

/* Fill the records menu's summary: the localized names of the player's favourite
   record group and best record, and the rank icon/text the earned tier total
   reaches. */
void HistoryMenu_InitSummary(void) {
extern s32 gHistoryMenu;
((HistoryMenu *)gHistoryMenu)->favouriteGroupTextId=GetFavouriteGroupTextId(GetFavouriteRecordGroup());
((HistoryMenu *)gHistoryMenu)->favouriteRecordTextId=GetFavouriteRecordTextId(GetFavouriteRecordIndex());
((HistoryMenu *)gHistoryMenu)->rankIcon=(u8)GetRecordRank(GetEarnedRecordTierTotal());
((HistoryMenu *)gHistoryMenu)->rankTextId=GetRecordRankTextId(GetRecordRank(GetEarnedRecordTierTotal()));
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Recomputes the eight "medal earned" flags of the records menu from the
 * player's record values: single records reaching their top tier, whole-tab
 * tier sums, and combined tiers of specific unit records. */
void UpdateMedalFlags(void) {
 s32 GetRecordDefinition();
 s32 GetRecordTier();
 s32 HistoryTabAt();
 extern s32 gHistoryMenu;
 s32 total, i, k, j;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=0;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[0]=1; else ((HistoryMenu *)gHistoryMenu)->medals[0]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=2;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[1]=1; else ((HistoryMenu *)gHistoryMenu)->medals[1]=0;
total=0; for(j=0;j<M2C_FIELD(HistoryTabAt(1),s16 *,8);j++) total+=GetRecordTier(1,j);
if(total>=50) ((HistoryMenu *)gHistoryMenu)->medals[2]=1; else ((HistoryMenu *)gHistoryMenu)->medals[2]=0;
j=0; for(total=0;total<M2C_FIELD(HistoryTabAt(2),s16 *,8);total++) j+=GetRecordTier(2,total);
if(j>=50) ((HistoryMenu *)gHistoryMenu)->medals[3]=1; else ((HistoryMenu *)gHistoryMenu)->medals[3]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=32;i++);
for(j=0;M2C_FIELD(GetRecordDefinition(0,j),u16 *,4)!=33;j++);
if(GetRecordTier(0,i)+GetRecordTier(0,j)>=4) ((HistoryMenu *)gHistoryMenu)->medals[4]=1; else ((HistoryMenu *)gHistoryMenu)->medals[4]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=25;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[5]=1; else ((HistoryMenu *)gHistoryMenu)->medals[5]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=26;i++);
if(GetRecordTier(0,i)==3) ((HistoryMenu *)gHistoryMenu)->medals[6]=1; else ((HistoryMenu *)gHistoryMenu)->medals[6]=0;
for(i=0;M2C_FIELD(GetRecordDefinition(0,i),u16 *,4)!=29;i++);
for(j=0;M2C_FIELD(GetRecordDefinition(0,j),u16 *,4)!=30;j++);
for(k=0;M2C_FIELD(GetRecordDefinition(0,k),u16 *,4)!=31;k++);
if(GetRecordTier(0,k)+(GetRecordTier(0,i)+GetRecordTier(0,j))>=5) ((HistoryMenu *)gHistoryMenu)->medals[7]=1; else ((HistoryMenu *)gHistoryMenu)->medals[7]=0;
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Scroll the active records-menu tab up by one row, stopping at the top: play the
 * list sound and refresh the record the cursor now shows. */
s32 HistoryScrollUp(void) {
    extern s32 gHistoryMenu;
    void PlaySoundEffect(s32);
    HistoryMenuTab *tab = (HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
    s32 cursor = tab->cursor;
    if (!cursor) return 0;
    tab->cursor = cursor - 1;
    PlaySoundEffect(SOUND_MENU_SELECT);
    HistoryMenu_SetRecordText();
    return 1;
}

/* Scroll the active records-menu tab up one page (HISTORY_MENU_PAGE_ROWS rows),
 * stopping at the top, and return how many rows the view moved. */
s16 HistoryPageUp(void) {
extern s32 gHistoryMenu;
HistoryMenuTab *tab;
s16 old;
tab=(HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
old=tab->cursor;
tab->cursor=old-HISTORY_MENU_PAGE_ROWS;
if(tab->cursor<0)tab->cursor=0;
return tab->cursor-old;
}

/* Scroll the active records-menu tab down one row, if a row remains below the
 * seven-row window: play the list sound and refresh the record text. */
s32 HistoryScrollDown(void) {
extern s32 gHistoryMenu;
void PlaySoundEffect(s32);
HistoryMenuTab *tab=(HistoryMenuTab *)HistoryTabAt(((HistoryMenu *)gHistoryMenu)->tab);
s16 cursor=tab->cursor;
s32 nextRow=cursor+HISTORY_MENU_PAGE_ROWS;
if(nextRow>=tab->count)return 0;
tab->cursor++;
PlaySoundEffect(SOUND_MENU_SELECT);
HistoryMenu_SetRecordText();
return 1;
}

