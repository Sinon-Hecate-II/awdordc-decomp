/* Split from ov005_02211200.c; original range 0x0221174C–0x02211A8C. */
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
s32 Ov005_CloseHistoryScene(void) {
    s32 FreeUiGraphicsBank(s32);
    s32 DeleteWallpaperSpritesOnAllEngines();
    s32 Ov003_ResumeMapPanelAnimation();
    s32 UnloadUnitGraphics();
    FreeUiGraphicsBank(4);
    DeleteWallpaperSpritesOnAllEngines();
    Ov003_ResumeMapPanelAnimation();
    UnloadUnitGraphics();
}

#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Input/update handler of a five-tab menu: move the selection with left/right,
   animate the five tab sprites and highlight the selected one, move the cursor
   sprite, and play the move sound plus the confirm or back animation. */
void UpdateTabMenu(void *menu) {
    void MenuSpriteUpdate(void *);
    void PlaySoundEffect(s32);
    void GotoSpriteAnimationLabel(void *, s32);
    extern KeyState *gKeyState;
    s32 confirm;
    s32 cancel;
    s32 previous;
    s32 i;
    s32 j;
    s32 selection;
    void *sprite;
    void *owner;
    u8 enabled;
    u8 isSelected;
    u16 keys;

    previous = M2C_FIELD(menu, s32 *, 0x34);
    confirm = 0;
    cancel = 0;
    if (gKeyState->repeat & KEY_LEFT) {
        if (previous > 0) {
            M2C_FIELD(menu, s32 *, 0x34) = previous - 1;
        } else if (gKeyState->pressed & KEY_LEFT) {
            M2C_FIELD(menu, s32 *, 0x34) = 4;
        }
    }
    if (gKeyState->repeat & KEY_RIGHT) {
        selection = M2C_FIELD(menu, s32 *, 0x34);
        if (selection < 4) {
            M2C_FIELD(menu, s32 *, 0x34) = selection + 1;
        } else if (gKeyState->pressed & KEY_RIGHT) {
            M2C_FIELD(menu, s32 *, 0x34) = 0;
        }
    }
    keys = gKeyState->pressed;
    if (keys & KEY_A) {
        confirm = 1;
    }
    if (keys & KEY_B) {
        cancel = 1;
    }
    for (i = 0; i < 5; i++) {
        MenuSpriteUpdate(M2C_FIELD((u8 *) menu + i * 4, void **, 0x38));
        sprite = M2C_FIELD((u8 *) menu + i * 4, void **, 0x38);
        isSelected = (M2C_FIELD(M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER), s8 *, 0xC) == 1);
        if (isSelected) {
            M2C_FIELD(menu, s32 *, 0x34) = i;
        }
        enabled = 1;
        sprite = M2C_FIELD((u8 *) menu + i * 4, void **, 0x38);
        owner = M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER);
        if (M2C_FIELD(owner, s8 *, 0xB) != 1
            && !((((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1B) >> 0x1F) != 0) && M2C_FIELD(owner, s8 *, 0xC) == 1)) {
            enabled = 0;
        }
        if (enabled & 0xFF) {
            confirm = 1;
        }
    }
    for (j = 0; j < 5; j++) {
        if (M2C_FIELD(menu, s32 *, 0x34) == j) {
            sprite = M2C_FIELD((u8 *) menu + j * 4, void **, 0x38);
            M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~0x03FC0000)
                | ((u32) ((u16) (((u32) (*(volatile u8 *) ((u8 *) sprite + MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
        } else {
            sprite = M2C_FIELD((u8 *) menu + j * 4, void **, 0x38);
            M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~0x03FC0000)
                | ((u32) ((u16) ((u32) (*(volatile u8 *) ((u8 *) sprite + MENU_SPRITE_BASE) << 0x1C) >> 0x1C) << 0x18) >> 6));
        }
    }
    if (M2C_FIELD(menu, s32 *, 0x34) != previous) {
        PlaySoundEffect(0x10019);
        sprite = M2C_FIELD(menu, void **, 0x4C);
        M2C_FIELD(sprite, u16 *, 0x34) = M2C_FIELD(menu, s32 *, 0x34) * 0x28 + 0x20;
        M2C_FIELD(sprite, u16 *, 0x36) = 0x58;
    }
    if (confirm) {
        PlaySoundEffect(0x1000D);
        GotoSpriteAnimationLabel(menu, 1);
    } else if (cancel) {
        PlaySoundEffect(0x1000F);
        GotoSpriteAnimationLabel(menu, 2);
    }
}
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Confirm the map-rating screen's selection for the current campaign map: the
 * selected star (0..4, created at 2) is stored as the map's 1..5 rating. */
s32 ConfirmMapRating(void *menu) {
    s32 SetCampaignMapRating(s32, s32);
    extern void **gCurrentMap;
    return SetCampaignMapRating(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID), M2C_FIELD(menu, s32 *, 0x34) + 1);
}

/* Class-script action thunk: build the map-rating screen for the menu object. */
void Ov005_SetupMapRatingSceneEntry(M2C_UNK menu) {
    M2C_UNK Ov005_SetupMapRatingScene(M2C_UNK);
    Ov005_SetupMapRatingScene(menu);
}

/* Class-script action thunk: close the ov005 history map-preview scene. */
void Ov005_CloseHistorySceneEntry(void) {
    Ov005_CloseHistoryScene();
}

/* Class-script action thunk: run the five-tab menu's per-frame update/input. */
void UpdateTabMenuEntry(void *menu) {
    UpdateTabMenu(menu);
}

/* Class-script action thunk: confirm the map rating chosen on the menu object. */
void Ov005_ConfirmMapRatingEntry(M2C_UNK menu) {
    s32 ConfirmMapRating(void *);
    ConfirmMapRating((void *)menu);
}

/* Spawns the ov005 records/history menu page under `parent` while the battle
 * is still running and the current map is a campaign map received from another
 * player; other battles get no records page. */
void CreateHistoryMenuPanel(M2C_UNK parent) {
    M2C_UNK CreateSpriteObject(M2C_UNK *, M2C_UNK);
    s32 IsReceivedCampaignMap(u16);
    extern u8 gBattleEndState;
    extern void **gCurrentMap;
    extern M2C_UNK gHistoryMenuPanelClass;

    if (gBattleEndState != 0) {
        return;
    }
    if (IsReceivedCampaignMap(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID)) == 0) {
        return;
    }
    CreateSpriteObject(&gHistoryMenuPanelClass, parent);
}

/* Address of the shared records menu's tab `tab` (the HistoryMenu.tabs array). */
s32 HistoryTabAt(s32 tab) {
    extern s32 gHistoryMenu;

    return (s32)&((HistoryMenu *)gHistoryMenu)->tabs[tab];
}

/* Whether the records menu shows record (group, index) as blank: true when the
 * menu is displaying values and the record's accumulated value is 0.  While the
 * menu's value-suppression flag is set every record instead reads as unset. */
u8 IsRecordValueUnset(s32 group, s32 index) {
    s32 GetRecordValue(s32, s32);
    extern s32 gHistoryMenu;
    u8 unset;

    if (((HistoryMenu *)gHistoryMenu)->unk00 != 0) return 0;
    if (GetRecordValue(group, index) == 0) unset = 1; else unset = 0;
    return unset;
}

void HistoryMenu_SetRecordText(void);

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

