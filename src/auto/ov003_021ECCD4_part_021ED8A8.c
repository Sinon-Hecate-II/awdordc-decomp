/* Split from ov003_021ECCD4.c; original range 0x021ED8A8–0x021ED8F0. */
#include "common.h"

static inline s8 GetPanelCount(void *p) {
    return M2C_FIELD(p, s8 *, 4);
}

static inline void CallPanelUpdate(void *p) {
    M2C_FIELD(M2C_FIELD(p, void **, 0), void (**)(void *), 0x1c)(p);
}

#pragma opt_common_subs off
void func_ov003_021eccd4(void *arg0);

#pragma opt_propagation off
void func_ov003_021ed27c(void *arg0, u32 arg1);
#pragma opt_propagation reset

/* Whether a waypoint-list slot was clicked this frame: WAYPOINT_LIST_CLICKED
 * holds the clicked slot, or -1 when none was clicked. */
u8 IsWaypointSlotClicked(void *waypointList) {
    u8 clicked;

    if (M2C_FIELD(waypointList, s8 *, WAYPOINT_LIST_CLICKED) != -1) {
        clicked = 1;
    } else {
        clicked = 0;
    }
    return clicked;
}

/* The waypoint-list slot the player clicked this frame (WAYPOINT_LIST_CLICKED),
 * or -1 when no slot was clicked. */
s8 GetWaypointClickedSlot(void *waypointList) {
    return M2C_FIELD(waypointList, s8 *, WAYPOINT_LIST_CLICKED);
}

/* Return 1 when a waypoint-list slot is showing its pressed frame: the list's
 * WAYPOINT_LIST_PRESSED field is a slot index, or -1 when none is pressed. */
u8 IsWaypointSlotPressed(void *waypointList) {
    u8 pressed;

    if (M2C_FIELD(waypointList, s8 *, WAYPOINT_LIST_PRESSED) != -1) {
        pressed = 1;
    } else {
        pressed = 0;
    }
    return pressed;
}

/* Slot index whose waypoint-list entry is showing its pressed frame, or -1. */
s8 GetWaypointPressedSlot(void *waypointList) {
    return M2C_FIELD(waypointList, s8 *, WAYPOINT_LIST_PRESSED);
}

