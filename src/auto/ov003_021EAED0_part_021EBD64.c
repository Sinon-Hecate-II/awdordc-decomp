/* Split from ov003_021EAED0.c; original range 0x021EBD64–0x021EBEC0. */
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
u8 GetLocalPlayerWaypointSlot(void *list);

/* Whether every ready player has a network player record whose data field is set;
 * the host gates starting the match on this. */
s32 AreNetworkPlayerRecordsReady(void);

/* Opens the waypoint panel: marks it active, plays the open sound, advances the
 * CO face to its next expression/tile row, hides the two selection sprites,
 * switches the scene to its opened state and, in a link session, tells the peers
 * that this player opened it. */
void OpenWaypointPanel(void *panel);

/* Show a waypoint sprite's pressed frame (its base frame plus one) and hold it
 * for 12 frames; does nothing while the sprite's press timer is still negative. */
void PressWaypointSprite(void *sprite);

/* Whether a menu sprite is in its enabled (clickable) state: its current frame
 * is anything but the disabled frame, the base frame plus two. */
u8 IsMenuEnabled(void *sprite);

/* Put a menu sprite into its disabled (unavailable) frame - the base frame plus
 * two - and clear its press timer, so it stops accepting clicks. */
void DisableMenuSprite(void *sprite);

/* Return 1 while the waypoint panel is idle: its state nibble
 * (WAYPOINT_PANEL_STATE_MASK of WAYPOINT_PANEL_FLAGS) is WAYPOINT_PANEL_IDLE,
 * which means no menu is open. */
u8 IsWaypointPanelIdle(void *panel);

/* Put a menu sprite back into its enabled frame - the base frame - and clear its
 * press timer, so it accepts clicks again. */
void EnableMenuSprite(void *sprite);

/* Whether a frame-border sprite's highlight is currently pulsing. */
u8 IsFrameActorPulsing(void *sprite);

/* The option counter value kept for waypoint-list slot `slot`. */
u8 GetWaypointSlotOptionCounter(s32 list, s32 slot);

void func_ov003_021ebca4(s32 arg0,s32 arg1,s32 arg2);

/* Return the CO icon index a waypoint slot should show: the CO the player
 * assigned to the slot picked, or for an empty slot the local player's saved
 * choice for that slot.  Without a network player record both fall back to the
 * local CO of the same slot number. */
s8 GetWaypointSlotCoIcon(void *panel, s32 slot) {
    void *GetNetworkPlayerRecord(s32);
    void *GetLocalNetworkPlayerRecord();
    s32 GetPlayerCoId(s32);
    s32 GetPlayerCoIconIndex(u8);
    s32 playerId = M2C_FIELD(M2C_FIELD(panel, s32 *, WAYPOINT_PANEL_LIST) + slot, u8 *, WAYPOINT_LIST_IDS);
    u8 noPlayer;
    void *record;

    if (playerId == WAYPOINT_NO_PLAYER) noPlayer = 1; else noPlayer = 0;
    if (!noPlayer) {
        record = GetNetworkPlayerRecord(playerId);
        if (record) return M2C_FIELD(record, s8 *, NET_PLAYER_CO_ICON);
        return (s8)GetPlayerCoIconIndex((u8)GetPlayerCoId(slot + 1));
    }
    record = GetLocalNetworkPlayerRecord(playerId);
    if (record) return M2C_FIELD(record + slot, s8 *, NET_PLAYER_SLOT_ICONS);
    return (s8)GetPlayerCoIconIndex((u8)GetPlayerCoId(slot + 1));
}

/* Point the CO panel record at player slot `slot` and show its CO icon `icon`. */
void SetBattlePanelIcon(void *panelRecord, s8 slot, s8 icon) {
    M2C_FIELD(panelRecord, u8 *, BATTLE_PANEL_CURRENT) = slot;
    M2C_FIELD(panelRecord, u8 *, BATTLE_PANEL_ICON) = icon;
}

/* Close the waypoint panel: mark it closed, play the cancel sound, hide its
 * target cursor and slot marker and return the setup scene to its idle state.
 * The host then tells the other player the panel is closed, except on maps of
 * map-list category 3. */
void CloseWaypointPanel(void *panel) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    M2C_UNK Hide3DSprite(s32);
    M2C_UNK PlaySoundEffect(s32);
    s32 IsSessionHost();
    s32 IsMapListCategory3();
    M2C_UNK SendWaypointPanelClosed(void *);
    M2C_UNK SetOv003SceneState(M2C_UNK);
    M2C_FIELD(panel, u8 *, 0x3A) = (u8) (M2C_FIELD(panel, u8 *, 0x3A) & ~0x80);
    PlaySoundEffect(0x1000F);
    Hide3DSprite(M2C_FIELD(panel, s32 *, 0x58));
    Hide3DSprite(M2C_FIELD(panel, s32 *, 0x5C));
    SetOv003SceneState(2);
    M2C_FIELD(panel, s8 *, 0x38) = 0;
    Sprite_ResumeAnimation(panel);
    if (IsSessionHost() == 0) {
        return;
    }
    if (IsMapListCategory3() != 0) {
        return;
    }
    SendWaypointPanelClosed(panel);
}

/* Animate every sprite of a waypoint player-select set: its two slide sprites and
 * the sprite each of the four player columns holds in all four rows. */
void UpdateWaypointSelectSprites(void *sprites) {
 M2C_UNK MenuSpriteUpdate(s32);
 u8 i;
 MenuSpriteUpdate(M2C_FIELD(sprites,s32 *,WAYPOINT_SELECT_SLIDE));
 MenuSpriteUpdate(M2C_FIELD(sprites,s32 *,WAYPOINT_SELECT_SLIDE_ALT));
 for(i=0;(u32)i<4U;i++) {
  MenuSpriteUpdate(((s32 *)(sprites+WAYPOINT_SELECT_TILE))[i]);
  MenuSpriteUpdate(((s32 *)(sprites+WAYPOINT_SELECT_TILE_ALT))[i]);
  MenuSpriteUpdate(((s32 *)(sprites+WAYPOINT_SELECT_ROW_2))[i]);
  MenuSpriteUpdate(((s32 *)(sprites+WAYPOINT_SELECT_ROW_3))[i]);
 }
}

