/* Split from ov003_021EAED0.c; original range 0x021EBA24–0x021EBCA4. */
#include "common.h"
#include "ds3dsprite.h"
#include "sound.h"
#include "ds3dsprite.h"
#include "waypoint_panel.h"
#include "ov003_scene.h"


#pragma push
#pragma scheduling off
void func_ov003_021eaed0(void *arg0);
#pragma pop
/* Return the waypoint slot the local player owns, searched over the list's used
 * slots, or -1 (0xFF) when no used slot is theirs. */
u8 GetLocalPlayerWaypointSlot(void *list) {
    s32 GetLocalPlayerIdForOverlay();
    s32 playerId;
    u8 slot;
    u8 count;
    s8 found;

    playerId = GetLocalPlayerIdForOverlay();
    count = M2C_FIELD(list, u8 *, WAYPOINT_LIST_COUNT);
    for (slot = 0; (u32)slot < (u32)count; slot++) {
        if (playerId == M2C_FIELD(list + slot, u8 *, WAYPOINT_LIST_IDS)) {
            found = (s8)slot;
            goto done;
        }
    }
    found = -1;
done:
    return (u8)found;
}

/* Whether every ready player has a network player record whose data field is set;
 * the host gates starting the match on this. */
s32 AreNetworkPlayerRecordsReady(void) {
    s32 IsLinkSessionActive();
    s32 GetSessionPlayerMask();
    void *GetNetworkPlayerRecord(s32);
    s8 i;
    s32 mask;
    void *record;

    if (IsLinkSessionActive() == 0) return 0;
    mask = GetSessionPlayerMask();
    for (i = 0; i < 4; i++) {
        if (mask & (1 << i)) {
            record = GetNetworkPlayerRecord(i);
            if (record == NULL) return 0;
            if (M2C_FIELD(record, s32 *, NET_PLAYER_DATA) == 0) return 0;
        }
    }
    return 1;
}

/* Opens the waypoint panel: marks it active, plays the open sound, advances the
 * CO face to its next expression/tile row, hides the two selection sprites,
 * switches the scene to its opened state and, in a link session, tells the peers
 * that this player opened it. */
void OpenWaypointPanel(void *panel) {
    M2C_UNK SendWaypointPanelOpened(void *);
    void *face;

    M2C_FIELD(panel, u8 *, 0x3A) = (u8) (M2C_FIELD(panel, u8 *, 0x3A) | 0x80);
    PlaySoundEffect(0x1000D);
    face = M2C_FIELD(M2C_FIELD(panel, void **, 0x64), void **, 4);
    if ((s32) M2C_FIELD(face, s8 *, FACE_SPRITE_LAYOUT) >= 0) {
        M2C_FIELD(face, s32 *, FACE_SPRITE_TILE) = (s32) ((M2C_FIELD(face, s32 *, FACE_SPRITE_TILE) & ~0x03FC0000) | ((u32) ((u16) (((u32) (M2C_FIELD(face, u8 *, FACE_SPRITE_EXPRESSION) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
        M2C_FIELD(face, s8 *, FACE_SPRITE_LAYOUT) = 0xC;
    }
    Hide3DSprite(M2C_FIELD(panel, s32 *, 0x58));
    Hide3DSprite(M2C_FIELD(panel, s32 *, 0x5C));
    SetOv003SceneState(2);
    M2C_FIELD(panel, s8 *, 0x38) = 0;
    Sprite_ResumeAnimation(panel);
    if (IsSessionHost() == 0) {
        return;
    }
    SendWaypointPanelOpened(panel);
}

/* Show a waypoint sprite's pressed frame (its base frame plus one) and hold it
 * for 12 frames; does nothing while the sprite's press timer is still negative. */
void PressWaypointSprite(void *sprite) {
    if ((s32) M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) < 0) {
        return;
    }
    M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~MENU_SPRITE_FRAME_MASK) | ((u32) ((u16) (((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 1) << 0x18) >> 6));
    M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) = 12;
}

/* Whether a menu sprite is in its enabled (clickable) state: its current frame
 * is anything but the disabled frame, the base frame plus two. */
u8 IsMenuEnabled(void *sprite) {
    u8 enabled;

    if ((((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 2) != (u16) ((u32) (M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) << 6) >> 0x18)) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    return enabled;
}

/* Put a menu sprite into its disabled (unavailable) frame - the base frame plus
 * two - and clear its press timer, so it stops accepting clicks. */
void DisableMenuSprite(void *sprite) {
    M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~MENU_SPRITE_FRAME_MASK) | ((u32) ((u16) (((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 2) << 0x18) >> 6));
    M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) = 0;
}

/* Return 1 while the waypoint panel is idle: its state nibble
 * (WAYPOINT_PANEL_STATE_MASK of WAYPOINT_PANEL_FLAGS) is WAYPOINT_PANEL_IDLE,
 * which means no menu is open. */
u8 IsWaypointPanelIdle(void *panel) {
    u8 idle;

    if (((u32) (M2C_FIELD(panel, u8 *, WAYPOINT_PANEL_FLAGS) << 0x18) >> 0x1C) == WAYPOINT_PANEL_IDLE) {
        idle = 1;
    } else {
        idle = 0;
    }
    return idle;
}

/* Put a menu sprite back into its enabled frame - the base frame - and clear its
 * press timer, so it accepts clicks again. */
void EnableMenuSprite(void *sprite) {
    M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) = (s32) ((M2C_FIELD(sprite, s32 *, MENU_SPRITE_FRAME) & ~MENU_SPRITE_FRAME_MASK) | ((u32) ((u16) ((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) << 0x18) >> 6));
    M2C_FIELD(sprite, s8 *, MENU_SPRITE_TIMER) = 0;
}

/* Whether a frame-border sprite's highlight is currently pulsing. */
u8 IsFrameActorPulsing(void *sprite) {
    return M2C_FIELD(sprite, u8 *, FRAME_ACTOR_PULSE);
}

/* The option counter value kept for waypoint-list slot `slot`. */
u8 GetWaypointSlotOptionCounter(s32 list, s32 slot) {
    return (u8) M2C_FIELD(((slot * WAYPOINT_LIST_OPTION_COUNTER_STRIDE) + list), s32 *,
                          WAYPOINT_LIST_OPTION_COUNTERS + WAYPOINT_OPTION_COUNTER_VALUE);
}

void func_ov003_021ebca4(s32 arg0,s32 arg1,s32 arg2);

/* Return the CO icon index a waypoint slot should show: the CO the player
 * assigned to the slot picked, or for an empty slot the local player's saved
 * choice for that slot.  Without a network player record both fall back to the
 * local CO of the same slot number. */
s8 GetWaypointSlotCoIcon(void *panel, s32 slot);

/* Point the CO panel record at player slot `slot` and show its CO icon `icon`. */
void SetBattlePanelIcon(void *panelRecord, s8 slot, s8 icon);

/* Close the waypoint panel: mark it closed, play the cancel sound, hide its
 * target cursor and slot marker and return the setup scene to its idle state.
 * The host then tells the other player the panel is closed, except on maps of
 * map-list category 3. */
void CloseWaypointPanel(void *panel);

/* Animate every sprite of a waypoint player-select set: its two slide sprites and
 * the sprite each of the four player columns holds in all four rows. */
void UpdateWaypointSelectSprites(void *sprites);

