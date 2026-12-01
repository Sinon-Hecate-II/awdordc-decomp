/* Split from main_020DAA90.c; original range 0x020DAA90–0x020DAACC. */
#include "common.h"
typedef void DAACC_RET;
typedef void DAE_RET;
static inline u32 DisableUnitListIme(void) { u32 old=*(volatile u16 *)0x04000208; *(volatile u16 *)0x04000208=0; return old; }
static inline u32 RestoreUnitListIme(u32 old) { u16 previous; volatile u16 *reg=(volatile u16 *)0x04000208; previous=*reg; *reg=old; return previous; }

/* Entry thunk: run the scroll effect held in the incoming argument on the main
 * sprite engine, forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollEntry(void) {
    M2C_UNK UpdateMainEngineMapScroll();
    UpdateMainEngineMapScroll();
}

/* Veneer: run the scroll effect on the main sprite engine, forwarding it
 * unchanged to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollVeneer(void *scrollEffect) {
    M2C_UNK UpdateMainEngineMapScroll();
    UpdateMainEngineMapScroll(scrollEffect);
}

/* UI-mode dispatch thunk: run the scroll effect on the main sprite engine,
 * forwarded to UpdateMainEngineMapScroll. */
void UpdateMainEngineMapScrollThunkAlt(void *scrollEffect) {
    M2C_UNK UpdateMainEngineMapScroll();
    UpdateMainEngineMapScroll(scrollEffect);
}

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk5(void) {
    UpdateMainEngineMapScrollEntry();
}

/* UI-mode dispatch thunk: run the main engine's map-scroll update, forwarded to
 * UpdateMainEngineMapScrollEntry. */
void UpdateMainEngineMapScrollThunk4(void) {
    UpdateMainEngineMapScrollEntry();
}

#pragma opt_strength_reduction off
DAACC_RET DrawLinkUnitSlotList(void *arg0);
M2C_UNK UpdateSpriteAnimation(s32);
/* Advance the unit-list menu sprite's animation (the sprite animation held at
 * menu+0x68) by one step. */
M2C_UNK UpdateUnitListAnimation(void *menu);

#pragma opt_strength_reduction off
/* Draws the unit menu's four unit slots: walks the 60 candidate units, keeps those
 * matching the menu's variant (+0x38) and draws each one's portrait and two-glyph
 * name, then fills the unused rows with the empty-slot name. */
DAE_RET DrawUnitSlotList(void *menu);
/* Veneer: draw the unit-list menu's four unit slots, forwarded unchanged to
 * DrawUnitSlotList. */
void DrawUnitSlotListVeneer(void);

/* Entry thunk: draw the connected players' unit slots for `menu`, forwarded to
 * DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListEntry(void *menu);

/* Thunk: second-level entry that draws the connected players' unit slots for
 * `menu`, forwarded to DrawLinkUnitSlotList. */
void DrawLinkUnitSlotListThunk2(void *menu);

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationThunk(void *menu);

/* Thunk: advance the unit-list menu sprite's animation for `menu`, forwarded to
 * UpdateUnitListAnimation. */
void UpdateUnitListAnimationEntry(void *menu);

/* Thunk: draw the unit-slot list for `menu`, forwarded to DrawUnitSlotList. */
void DrawUnitSlotListThunk(void *menu);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer2(void);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * to DrawUnitSlotList. */
void DrawUnitSlotListVeneer5(void);

/* Veneer: draw the unit-slot list for the menu entity passed in r0, forwarded
 * through DrawUnitSlotListVeneer to DrawUnitSlotList. */
void DrawUnitSlotListVeneer6(void);

#pragma opt_propagation off
void DrawLinkPlayerListPanel(void *arg0);
#pragma opt_propagation reset
M2C_UNK DrawOnlinePlayerListPanel(void *arg0);
/* Thunk: draw the online-mode player-list panel, forwarded to
 * DrawOnlinePlayerListPanel. */
void DrawOnlinePlayerListPanelThunkAlt(void);

