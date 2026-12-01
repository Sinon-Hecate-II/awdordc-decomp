/* Split from ov003_021EAED0.c; original range 0x021EBCA4–0x021EBD64. */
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

/* Set an indexed 24-byte record value; wrap it into the stored inclusive bounds if wrapping is enabled, otherwise clamp it. */
void func_ov003_021ebca4(s32 arg0,s32 arg1,s32 arg2) {
 u32 offset;
 u32 base;
 void *p;
 void *q;
 s32 value;
 s32 temp;
 offset=arg1*0x18;
 base=arg0+0x18;
 M2C_FIELD(base,s32 *,offset)=arg2;
 p=(void *)(arg0+offset);
 if(M2C_FIELD(p,u8 *,0x28)) {
  if(M2C_FIELD(base,s32 *,offset)>M2C_FIELD(p,s32 *,0x1c)) {
   do {
    temp=M2C_FIELD(p,s32 *,0x18)-(M2C_FIELD(p,s32 *,0x1c)-M2C_FIELD(p,s32 *,0x20)+1);
    M2C_FIELD(p,s32 *,0x18)=temp;
   } while(temp>M2C_FIELD(p,s32 *,0x1c));
  }
  q=(void *)((char *)arg0+offset);
  if(M2C_FIELD(base,s32 *,offset)>=M2C_FIELD(q,s32 *,0x20)) return;
  do {
   temp=M2C_FIELD(q,s32 *,0x18)+(M2C_FIELD(q,s32 *,0x1c)-M2C_FIELD(q,s32 *,0x20)+1);
   M2C_FIELD(q,s32 *,0x18)=temp;
  } while(temp<M2C_FIELD(q,s32 *,0x20));
  return;
 }
 value=M2C_FIELD(p,s32 *,0x1c);
 temp=M2C_FIELD(base,s32 *,offset);
 if(temp<=value) {
  value=M2C_FIELD(p,s32 *,0x20);
  if(temp>=value) value=temp;
 }
 M2C_FIELD(base,s32 *,offset)=value;
}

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

