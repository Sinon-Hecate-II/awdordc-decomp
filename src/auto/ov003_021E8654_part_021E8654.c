/* Split from ov003_021E8654.c; original range 0x021E8654–0x021E8958. */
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
void StepCounter(OptionCounter *p, s32 delta, s32 force) {
    s32 InRange(s16,s16,s16);
    s32 next = delta + p->value;
    if (InRange((s16)next, (s16)p->minimum, (s16)p->maximum) || force) {
        p->value = next;
        if (p->wrap) {
            while (p->value > p->maximum)
                p->value -= p->maximum - p->minimum + 1;
            while (p->value < p->minimum)
                p->value += p->maximum - p->minimum + 1;
        } else {
            s32 x = p->value, hi = p->maximum;
            if (x <= hi) { hi = p->minimum; if (x >= hi) hi = x; }
            p->value = hi;
        }
    } else {
        s32 x = p->maximum;
        if (next <= x) { x = p->minimum; if (next >= x) x = next; }
        p->value = x;
        if (p->wrap) {
            while (p->value > p->maximum)
                p->value -= p->maximum - p->minimum + 1;
            while (p->value < p->minimum)
                p->value += p->maximum - p->minimum + 1;
        } else {
            s32 x = p->value, hi = p->maximum;
            if (x <= hi) { hi = p->minimum; if (x >= hi) hi = x; }
            p->value = hi;
        }
    }
}

/* Set a sprite actor's position on its screen. */
void SetSpriteActorPosition(void *sprite, s16 x, s16 y) {
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_X) = x;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_Y) = y;
}

/* Animate the ov003 waypoint list's 26 slot sprites and latch, for this frame,
 * the slot whose owner reports a click (WAYPOINT_LIST_CLICKED) and the slot
 * showing its base frame advanced by one, i.e. mid press (WAYPOINT_LIST_PRESSED). */
void Ov003_UpdateWaypointSlotButtons(void *list) {
    M2C_UNK MenuSpriteUpdate(s32);
    s32 clicked;
    s32 pressed;
    u8 index;
    void *sprite;
    void *owner;

    M2C_FIELD(list, s8 *, WAYPOINT_LIST_CLICKED) = -1;
    M2C_FIELD(list, s8 *, WAYPOINT_LIST_PRESSED) = -1;
    index = 0;
    do {
        MenuSpriteUpdate(M2C_FIELD((void *)((u8 *) list + (index * 4)), s32 *, WAYPOINT_LIST_SLOTS));
        sprite = M2C_FIELD((list + (index * 4)), void **, WAYPOINT_LIST_SLOTS);
        clicked = 1;
        owner = M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER);
        if ((M2C_FIELD(owner, s8 *, 0xB) != 1) && ((((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1B) >> 0x1F) == 0) || (M2C_FIELD(owner, s8 *, 0xC) != 1))) {
            clicked = 0;
        }
        if (clicked & 0xFF) {
            M2C_FIELD(list, u8 *, WAYPOINT_LIST_CLICKED) = index;
        }
        sprite = M2C_FIELD(&((u8 *) list)[index * 4], void **, WAYPOINT_LIST_SLOTS);
        if ((((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 0x1C) >> 0x1C) + 1) == (u16) ((u32) (M2C_FIELD(sprite, s32 *, 0x40) << 6) >> 0x18)) {
            pressed = 1;
        } else {
            pressed = 0;
        }
        if (pressed & 0xFF) {
            M2C_FIELD(list, u8 *, WAYPOINT_LIST_PRESSED) = index;
        }
        index += 1;
    } while ((u32) index < 0x1AU);
}

/* Whether a menu sprite reads as clicked this frame: its owner's press flag
 * (+0x0B) is set, or the sprite shows its alternate (pressed) frame and the
 * owner's alternate press flag (+0x0C) is set. */
u8 MenuSpriteIsClicked(void *sprite) {
    s32 clicked = 1;
    void *owner = M2C_FIELD(sprite, void **, MENU_SPRITE_OWNER);
    if (M2C_FIELD(owner, s8 *, 0xb) != 1
        && ((((u32) (M2C_FIELD(sprite, u8 *, MENU_SPRITE_BASE) << 27) >> 31) == 0)
            || M2C_FIELD(owner, s8 *, 0xc) != 1))
        clicked = 0;
    return clicked;
}

/* Tell the peers that this player opened the waypoint panel: take the shared
 * panel packet, raise its "opened" word and send it back out. */
void SendWaypointPanelOpened(void) {
    s32 Link_ReceivePacket(s32 *, M2C_UNK);
    M2C_UNK Link_SendPacket(s32 *, M2C_UNK);
    s32 packet[9];

    if (Link_ReceivePacket(packet, 0x24) == 0) return;
    M2C_FIELD(packet, s32 *, WAYPOINT_PACKET_OPENED) = 1;
    Link_SendPacket(packet, 0x24);
}

/* Reply to the waypoint panel's close: receive the shared 0x24-byte panel
 * packet, set its word 1 (the panel-closed flag) and send the packet back. */
void SendWaypointPanelClosed(void) {
    s32 Link_ReceivePacket(s32 *, M2C_UNK);
    M2C_UNK Link_SendPacket(s32 *, M2C_UNK);
    s32 packet[9];

    if (Link_ReceivePacket(packet, 0x24) == 0) return;
    packet[1] = 1;
    Link_SendPacket(packet, 0x24);
}

void func_ov003_021e8958(void *arg0);

/* Set the waypoint panel's two-player flag (bit 0 of the packed panel flags)
 * for a map that has two players. */
void SetWaypointPanelTwoPlayer(void *panel, s32 twoPlayer);

#pragma opt_common_subs off
#pragma opt_propagation on
void func_ov003_021e8f98(void *arg0, M2C_UNK arg1);
#pragma opt_common_subs reset
#pragma opt_propagation reset
