/* Split from ov003_021E8654.c; original range 0x021E8F80–0x021E8F98. */
#include "common.h"
#include "ov003_menu.h"
#include "waypoint_panel.h"

extern u16 data_ov003_0220f890;
extern u16 data_ov003_0220f892;
extern u16 data_ov003_0220f88e;
extern u16 data_ov003_0220f88c;
extern u16 data_ov003_0220f894;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineSub;
extern void *g3DSpriteEngineMain;
extern u8 data_ov003_0220fb84[];
extern u8 data_ov003_0220fb8c[];
extern u8 data_ov003_0220fb94[];
extern u8 data_ov003_0220fbac[];
extern u8 data_ov003_0220fbc0[];
extern u8 data_ov003_0220fbd0[];
extern u8 data_ov003_0220fbe4[];
extern u8 data_ov003_0220fbec[];
extern u8 data_ov003_0220fc00[];
extern u8 data_ov003_0220fc1c[];
extern u8 data_ov003_0220fc30[];
extern u8 data_ov003_0220fc38[];
extern u8 data_ov003_0220fc50[];
extern u8 data_ov003_0220fc60[];

/* Advances an options-menu counter by delta: the new value is kept when it lands
   in [minimum,maximum] (compared as 16-bit) or when force is set, otherwise the
   counter moves to the bound it overshot; afterwards the value either wraps
   around the range (when the wrap flag is set) or clamps into it. */
void StepCounter(OptionCounter *p, s32 delta, s32 force);

/* Set a sprite actor's position on its screen. */
void SetSpriteActorPosition(void *sprite, s16 x, s16 y);

/* Animate the ov003 waypoint list's 26 slot sprites and latch, for this frame,
 * the slot whose owner reports a click (WAYPOINT_LIST_CLICKED) and the slot
 * showing its base frame advanced by one, i.e. mid press (WAYPOINT_LIST_PRESSED). */
void Ov003_UpdateWaypointSlotButtons(void *list);

/* Whether a menu sprite reads as clicked this frame: its owner's press flag
 * (+0x0B) is set, or the sprite shows its alternate (pressed) frame and the
 * owner's alternate press flag (+0x0C) is set. */
u8 MenuSpriteIsClicked(void *sprite);

/* Tell the peers that this player opened the waypoint panel: take the shared
 * panel packet, raise its "opened" word and send it back out. */
void SendWaypointPanelOpened(void);

/* Reply to the waypoint panel's close: receive the shared 0x24-byte panel
 * packet, set its word 1 (the panel-closed flag) and send the packet back. */
void SendWaypointPanelClosed(void);

void func_ov003_021e8958(void *arg0);

/* Set the waypoint panel's two-player flag (bit 0 of the packed panel flags)
 * for a map that has two players. */
void SetWaypointPanelTwoPlayer(void *panel, s32 twoPlayer) {
    M2C_FIELD(panel, u8 *, WAYPOINT_PANEL_FLAGS) =
        (u8) ((M2C_FIELD(panel, u8 *, WAYPOINT_PANEL_FLAGS) & ~WAYPOINT_PANEL_TWO_PLAYER)
            | (twoPlayer & WAYPOINT_PANEL_TWO_PLAYER));
}

#pragma opt_common_subs off
#pragma opt_propagation on
void func_ov003_021e8f98(void *arg0, M2C_UNK arg1);
#pragma opt_common_subs reset
#pragma opt_propagation reset
