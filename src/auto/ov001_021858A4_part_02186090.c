/* Split from ov001_021858A4.c; original range 0x02186090–0x021862D8. */
#include "common.h"
#include "wfc.h"
#include "net_session.h"
#include "ov001_menu.h"
typedef struct InitBlock68 { u32 words[17]; } InitBlock68;
typedef struct MessagePalette6 { u8 values[6]; } MessagePalette6;

void func_ov001_02185f38(u16 *);
void Ov001_MergeProfileList(u16 *);

#pragma opt_strength_reduction off
/* Second step of the ov001 option-menu close slide: slides rows 2..4 left by 8
 * pixels a frame until row 2 rests at x 80, then passes the slide task on to the
 * next step. */
void Ov001_SlideMenuCloseStep2(s32 task);
#pragma opt_strength_reduction reset
/* Third step of the ov001 option-menu close slide: slides rows 1..4 left by 8
 * pixels a frame until row 1 rests at x 32, then passes the slide task on to the
 * last step. */
void Ov001_SlideMenuCloseStep3(s32 task);

#pragma opt_strength_reduction off
/* Last step of the option-menu close slide: slide the five rows further left
 * until the first row has left the screen and wrapped in from the right edge
 * (x 0x1D6..0x100), then post the slide message, destroy the row sprites and
 * free the menu's allocation. */
void Ov001_SlideMenuCloseStep4(s32 task);
#pragma opt_strength_reduction reset
/* Whether the ov001 option menu has finished closing, or was never built: ready
 * when the menu has no sprite handles yet or their closing flag has cleared. */
s32 Ov001_IsMenuLayoutReady(void);

/* Load the localised BG screen for menu page `page` (one of the OV001_MENU_LAYOUT_*
 * screens), remember it as the menu layout and start the task that copies it to
 * the sub screen's BG1 map. */
void Ov001_LoadMenuResource(s32 page);

/* Task that finishes loading the option menu's layout resource: flush the 0x600
 * bytes of layout data out of the data cache, copy them into the sub screen's BG1
 * map, free the file and report task message 1 to the waiting caller. */
void Ov001_LoadMenuLayoutTask(s32 task);

#pragma opt_common_subs off
/* Allocate the ov001 connection state and enter the WFC server lobby: wait for
 * the library to be ready, fill the profile request block (game id, connection
 * settings, the console's own user id and user list) and start the profile
 * exchange.  The game's connection callback is called from the reply handler.
 * Returns 1 once the lobby was entered, 0 when connecting failed. */
s32 Ov001_ConnectToWfcServer(s32 callback);
#pragma opt_common_subs reset
/* Send the connection's profile record to the WFC server and register
 * Ov001_HandleServerReply as its reply callback; 1 when the packet was queued,
 * 0 otherwise. */
s32 Ov001_SendServerRequest(void);

#pragma opt_strength_reduction off
s32 Ov001_CloseWfcConnection(void);
#pragma opt_strength_reduction reset
/* Install (or clear, with a null pointer) the WFC connection screen's status
 * callback, which the lobby's state machine calls with the connection event. */
void Ov001_SetConnectionStatusCallback(void (*callback)(s32));

/* Reply callback of the ov001 WFC connection: ignores failed replies, marks the
 * lobby quit finished when the link shuts down, and answers the server's profile
 * list (the first reply builds the player roster, later ones merge into it) by
 * polling the next request.  Any other request operation halts the console. */
void Ov001_HandleServerReply(u16 *reply);

#pragma opt_strength_reduction off
void func_ov001_02185f38(u16 *arg0);
#pragma opt_strength_reduction reset
/* Merge a server profile-list reply (reply[7] = profile count, reply[4..] =
 * the profile records) into the 16 player slots.  When a reply arrived before
 * the roster was reported, report that first instead.  For each online profile
 * of this game whose user id is already in a slot, report the connection state
 * (1) once and mark the slot/flag so it is not reported again. */
void Ov001_MergeProfileList(u16 *reply) {
    void DC_InvalidateRange(void *, s32);
    s32 ByteCompareN(void *, const void *, s32);
    extern void *gOv001ConnectionState;
    extern const u8 gOv001GameId[];

    void *state = gOv001ConnectionState;
    u8 deferred = *((u8 *)state + WFC_CONN_SLOT_DEFERRED);
    if (deferred != 0) {
        void (*cb)(s32) = *(void (**)(s32))((u8 *)state + WFC_CONN_STATUS_CB);
        if (cb != 0) {
            cb(deferred);
        }
        return;
    }

    DC_InvalidateRange((u8 *)state + 0x0F00, 0x400);

    {
        u8 *profile;
        s32 i;
        s32 slot;
        u8 *slotId;
        u16 count = reply[7];

        i = 0;
        if (i < count) {
            state = gOv001ConnectionState;
            do {
                profile = ((void **)reply)[4 + i];
                if (ByteCompareN(profile + PROFILE_RECORD_GAME_ID, gOv001GameId, 8) != 0) {
                    goto next;
                }
                if (!(profile[PROFILE_RECORD_STATE] & 1)) {
                    goto next;
                }
                slotId = (u8 *)state + WFC_CONN_SLOTS;
                for (slot = 0; slot < WFC_CONN_SLOT_COUNT; slot = slot + 1) {
                    if (ByteCompareN(profile + PROFILE_RECORD_USBID, slotId, 6) == 0) {
                        if (M2C_FIELD((u8 *)state + slot * 7 + 0x1000, u8 *, 0x300 + WFC_CONN_SLOT_ONLINE) != 0) {
                            break;
                        }
                        {
                            void (*cb)(s32) = *(void (**)(s32))((u8 *)state + WFC_CONN_STATUS_CB);
                            if (cb == 0) {
                                *((u8 *)state + WFC_CONN_SLOT_DEFERRED) = 1;
                                return;
                            }
                            cb(1);
                            return;
                        }
                    }
                    slotId += WFC_CONN_SLOT_STRIDE;
                }
            next:
                i++;
            } while (i < count);
        }
    }
}

/* Connection-watch timer callback: once the watch delay after the connection
 * started has passed, scan the 16 player slots and report the final state
 * (none, all online, or mixed) through the status callback, then stop the
 * timer and mark the watch done. */
void Ov001_ReportConnectionState(s32 arg0) {
    u64 GetSystemTick(void);
    s32 ByteCompareN(void *, const void *, s32);
    M2C_UNK Ov001_PostTaskMessage(M2C_UNK, M2C_UNK);
    extern void *gOv001ConnectionState;
    extern const u8 gWfcEmptySlotId[];
    u64 now;
    s32 i;
    s32 hasOnline;
    s32 hasOffline;
    u8 *slotId;
    u8 *slot;
    u8 *state;

    now = GetSystemTick();
    state = gOv001ConnectionState;
    if (now < M2C_FIELD(state, u64 *, WFC_CONN_WATCH_START) + 0x17F898) {
        return;
    }
    hasOffline = 0;
    hasOnline = 0;
    i = 0;
    slot = state;
    slotId = state + WFC_CONN_SLOTS;
    for (; i < WFC_CONN_SLOT_COUNT; i++) {
        if (ByteCompareN(slotId, gWfcEmptySlotId, 6) != 0) {
            if (M2C_FIELD(slot, u8 *, WFC_CONN_SLOTS + WFC_CONN_SLOT_ONLINE) != 0) {
                hasOnline = 1;
            } else {
                hasOffline = 1;
            }
        }
        slotId += WFC_CONN_SLOT_STRIDE;
        slot += WFC_CONN_SLOT_STRIDE;
    }
    if (hasOnline && hasOffline) {
        if (M2C_FIELD(state, void **, WFC_CONN_STATUS_CB) != NULL) {
            ((void (*)(s32)) M2C_FIELD(state, void **, WFC_CONN_STATUS_CB))(WFC_CONN_STATUS_MIXED);
        }
    } else if (hasOnline) {
        if (M2C_FIELD(state, void **, WFC_CONN_STATUS_CB) != NULL) {
            ((void (*)(s32)) M2C_FIELD(state, void **, WFC_CONN_STATUS_CB))(WFC_CONN_STATUS_ONLINE);
        }
    } else if (!hasOffline) {
        if (M2C_FIELD(state, void **, WFC_CONN_STATUS_CB) != NULL) {
            ((void (*)(s32)) M2C_FIELD(state, void **, WFC_CONN_STATUS_CB))(WFC_CONN_STATUS_NONE);
        }
    }
    M2C_FIELD(gOv001ConnectionState, s32 *, WFC_CONN_WATCH_TIMER) = 0;
    M2C_FIELD(gOv001ConnectionState, u8 *, WFC_CONN_WATCH_DONE) = 1;
    Ov001_PostTaskMessage(0, arg0);
}

#pragma scheduling on
#pragma opt_strength_reduction off
#pragma opt_propagation off
void Ov001_ShowMessage(void *a, s32 b, void *c, s32 d, s32 e);
#pragma scheduling reset
/* Close the ov001 region menu: stop the task currently animating it (task message
 * 0), then start the close-delay task and store its id on the menu. */
void Ov001_CloseRegionMenu(void);

/* Return the region menu's selected item (OV001_REGION_SELECTED_NONE/PENDING when none). */
s8 Ov001_GetRegionMenuSelection(void);

/* Whether the ov001 region-column menu is open: its column is built. */
s32 Ov001_IsRegionMenuActive(void);

/* First step of opening the region column menu when it will later fade out:
 * lower its blend level one a frame, fading through the backdrop, until it
 * reaches OV001_REGION_FADE_LEVEL, then hand the task to the slide-in step. */
void Ov001_RegionMenuFadeInStep(s32 task);

/* Open step of the ov001 region-column menu: slide the column up from the bottom
 * of the screen 12 pixels a frame until it rests at the selected region's y, then
 * hand the menu to its input task (or, for the region without items, to the
 * timeout task) and report the open step to the task that drives it. */
void Ov001_SlideRegionMenuIn(s32 task);

