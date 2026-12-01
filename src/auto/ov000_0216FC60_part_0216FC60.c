/* Split from ov000_0216FC60.c; original range 0x0216FC60–0x02170110. */
#include "common.h"
#include "sound.h"
#include "ds3dsprite.h"

extern u8 gScrollListTabDesc0[40];
extern u8 gScrollListTabDesc1[40];
extern u8 gScrollListTabDesc2[40];
extern u8 gScrollListTabDesc3[40];
extern u8 gScrollListRowDesc[40];

/* Handle a click on one of the unit list's four tab buttons: the button's slot
 * id (SCROLL_LIST_TAB_ID) selects the tab, then the list is rebuilt for it and
 * its tabs and rows are redrawn. */
void ScrollListSelectTab(u8 *selectedButton) {
    void *GetScrollList(void);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK ScrollListRebuild(s16, s16);
    M2C_UNK ScrollListDrawRows(s16);
    M2C_UNK ScrollListDrawTabs(void *);
    ScrollList *list = GetScrollList();
    if (list == NULL) return;
    switch (*selectedButton) {
    case SCROLL_LIST_TAB_ID(0): list->tab = 0; break;
    case SCROLL_LIST_TAB_ID(1): list->tab = 1; break;
    case SCROLL_LIST_TAB_ID(2): list->tab = 2; break;
    case SCROLL_LIST_TAB_ID(3): list->tab = 3; break;
    default: return;
    }
    PlaySoundEffect(SOUND_MENU_TAB);
    ScrollListRebuild(list->tab, list->reverse);
    ScrollListDrawTabs(list);
    ScrollListDrawRows(list->animPos);
}

/* Navigate the six visible rows of the battle unit list. A fresh press wraps at
 * the first/last item; held directions scroll or page. Keep the selected row
 * and scroll origin consistent when changing sort or tabs. */
void ScrollListNavigate(u8 *selection) {
    void *GetScrollList(void);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK ScrollListRebuild(s16, s16);
    M2C_UNK ScrollListDrawRows(s16);
    M2C_UNK ScrollListDrawTabs(void *);
    s32 FindSpriteSlotById(s32);
    void *FocusSpriteSlotById(s32);
    s32 ScrollListScrollUp(void *);
    s16 ScrollListPageUp(void *);
    s32 ScrollListScrollDown(void *);
    s16 ScrollListPageDown(void *);
    void ScrollListConfirm(u8 *);
    M2C_UNK ScrollListCancel(s32);
    extern KeyState *gKeyState;
    ScrollList *list;
    s16 itemCount;
    s32 selected;
    s32 maxScroll;
    s16 scrollPos;
    s16 delta;

    /* Navigate the unit-list menu: d-pad scrolls, L/R change tab, Select/Start flips sort, A/B confirm/cancel. */
    list = (ScrollList *) GetScrollList();
    itemCount = list->count;
    selected = *selection;
    maxScroll = itemCount - 6;
    if (maxScroll < 0) maxScroll = 0;
    if (itemCount <= 1) goto done;
    scrollPos = list->scrollPos;
    if (scrollPos == 0 && selected == 0) {
        if (gKeyState->pressed & KEY_UP) {
            PlaySoundEffect(0x10019);
            list->scrollPos = maxScroll;
            if (list->scrollPos == 0) selected = list->count - 1;
            else selected = 5;
            goto done;
        }
    } else if (gKeyState->repeat & KEY_UP) {
        if (selected >= 2) selected--;
        else if (!ScrollListScrollUp(list)) {
            if (selected > 0) selected--;
        }
        goto done;
    }
    if (scrollPos == maxScroll && ((maxScroll > 0 && selected == 5) || (maxScroll == 0 && selected == itemCount - 1))) {
        if (gKeyState->pressed & KEY_DOWN) {
            PlaySoundEffect(0x10019);
            selected = 0;
            list->scrollPos = selected;
            goto done;
        }
    } else if (gKeyState->repeat & KEY_DOWN) {
        if (selected < 4) {
            if (FindSpriteSlotById(selected + 1)) selected++;
        } else {
            if (!ScrollListScrollDown(list) && FindSpriteSlotById(selected + 1)) selected++;
        }
        goto done;
    }
    if (gKeyState->repeat & KEY_LEFT) {
        if (maxScroll > 0) {
            delta = ScrollListPageUp(list);
            selected -= delta + 6;
            if (selected < 0) selected = 0;
            if (delta != 0 && selected == *selection) PlaySoundEffect(0x10019);
        } else {
            selected = 0;
        }
        goto done;
    }
    if (gKeyState->repeat & KEY_RIGHT) {
        if (maxScroll > 0) {
            delta = ScrollListPageDown(list);
            selected += 6 - delta;
            if (selected >= 6) selected = 5;
            if (delta != 0 && selected == *selection) PlaySoundEffect(0x10019);
        } else {
            selected = itemCount - 1;
        }
    }
done:
    if (selected != *selection) selection = (u8 *) FocusSpriteSlotById(selected);
    if (gKeyState->repeat & KEY_L) {
        if (list->tab == 0) list->tab = 3;
        else list->tab = list->tab - 1;
        PlaySoundEffect(0x10020);
        ScrollListRebuild(list->tab, list->reverse);
        ScrollListDrawTabs(list);
        ScrollListDrawRows(list->animPos);
    }
    if (gKeyState->repeat & KEY_R) {
        if (list->tab == 3) list->tab = 0;
        else list->tab = list->tab + 1;
        PlaySoundEffect(0x10020);
        ScrollListRebuild(list->tab, list->reverse);
        ScrollListDrawTabs(list);
        ScrollListDrawRows(list->animPos);
    }
    if (gKeyState->pressed & (KEY_SELECT | KEY_START)) {
        list->reverse = list->reverse + 1;
        list->reverse = list->reverse & 1;
        PlaySoundEffect(0x10019);
        ScrollListRebuild(list->tab, list->reverse);
        ScrollListDrawRows(list->animPos);
    }
    if (gKeyState->pressed & KEY_A) {
        ScrollListConfirm(selection);
        return;
    }
    if (gKeyState->pressed & KEY_B) {
        ScrollListCancel(0);
    }
}

/* Menu callback: play the sound for a changed or chosen list entry. */
void PlayMenuSelectSound(void) {
    M2C_UNK PlaySoundEffect(s32);
    PlaySoundEffect(SOUND_MENU_SELECT);
}

/* Create the unit list's four tab buttons and a highlight button for every visible
 * row (at most six), then select the first row. */
void ScrollListCreateButtons(void) {
    void *GetScrollList(void);
    M2C_UNK SetSpriteSlotFrameRect(s32,s32,s32,s32);
    M2C_UNK SelectSpriteSlot(s32);
    M2C_UNK AddSpriteSlot(s32,s32,void *,s32);
    ScrollList *list;
    s32 row;
    s32 y;

    list = (ScrollList *) GetScrollList();
    SetSpriteSlotFrameRect(0, -16, 256, -16);
    AddSpriteSlot(0, 0, &gScrollListTabDesc0, SCROLL_LIST_TAB_ID(0));
    AddSpriteSlot(0, 0, &gScrollListTabDesc1, SCROLL_LIST_TAB_ID(1));
    AddSpriteSlot(0, 0, &gScrollListTabDesc2, SCROLL_LIST_TAB_ID(2));
    AddSpriteSlot(0, 0, &gScrollListTabDesc3, SCROLL_LIST_TAB_ID(3));
    row = 0;
    if (list->count > 0) {
        y = SCROLL_LIST_ROW_Y;
    loop:
        if (row != SCROLL_LIST_VISIBLE_ROWS) {
            AddSpriteSlot(SCROLL_LIST_ROW_X, y, &gScrollListRowDesc, row);
            row++;
            y += SCROLL_LIST_ROW_STEP;
            if (row < list->count) goto loop;
        }
    }
    SelectSpriteSlot(0);
}

/* The unit-list menu object the game keeps (singleton of gScrollListClass), or
 * NULL when that menu is not open. */
void *GetScrollList(void) {
    void *FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gScrollListClass;
    return FindObjectByClass(&gScrollListClass);
}

#pragma push
#pragma opt_propagation off
#pragma opt_scheduling off
void func_ov000_02170110(void *arg0);
#pragma pop
void func_ov000_021703e8(void *arg0);

#pragma opt_common_subs off
/* Close the unit-list menu: free its sorted row buffer, clear the two 3D sprite
 * layers it used, mark them dirty and redraw the map view. */
void ScrollListClose(void);
#pragma opt_common_subs reset
/* Open the unit-list menu: its class takes a hold on the map view, builds and
 * draws the list, scrolls it while open, and on close releases the hold and steps
 * the cursor to the selected unit. */
void ScrollListOpen(void);

