/* Split from ov003_021EF758.c; original range 0x021EFB74–0x021EFE90. */
#include "common.h"
#include "ov003_scene.h"

u32 func_ov003_021ef758(void *arg0, u32 arg1);

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual init method at vtable offset 0xC. */
void Ov003_BattleScene_CallInit(void **scene);

/* Class-script action of the ov003 battle scene: run its per-frame update/draw
 * handler on the carried scene object. */
void Ov003_BattleScene_CallUpdate(void);

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual show/enter method at vtable offset 0x14. */
void Ov003_BattleScene_CallShow(void **scene);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_propagation off
void func_ov003_021efb74(void *arg0) {
    M2C_UNK Show3DSprite(s32);
    M2C_UNK Hide3DSprite(s32);
    M2C_UNK Hide3DSpriteSlide(s32);
    M2C_UNK Show3DSpriteSlide(s32);
    M2C_UNK IsLinkSessionActive(void);
    M2C_UNK SetTextById(void *, s32);
    M2C_UNK IsWaypointOptionValid(u8);
    M2C_UNK IsRectOnScreen(s16, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK IsSessionHost(void);
    M2C_UNK IsSessionGuest(void);
    M2C_UNK InRange(s32, s32, s32);
    M2C_UNK GetSceneEntryOffset(void);
    void SetOv003SceneState(s32);

    void *r7 = arg0;
    void *r4;
    u32 r5;
    void *r2;
    void *r0p;
    void *playerSprites;
    u32 playerCount;
    u8 slot;
    s32 byte1v;
    u8 byte2;
    u32 cond2;
    u32 ok;
    void *r4b;
    u8 r5b;
    void *r4c;
    void *r1p;
    u8 b3a;
    u32 textEnabled;
    void *p6c;
    void *p6c2;
    u16 val16;
    u32 r4x;
    u8 byte39;
    u32 cond3;
    M2C_UNK _v;

    Show3DSprite(M2C_FIELD(r7, s32 *, 0x58));
    r4 = M2C_FIELD(r7, void **, 0x68);
    Show3DSprite(M2C_FIELD(r4, s32 *, 0x78));

    r5 = 0;
    do {

        if (IsWaypointOptionValid((u8)r5) != 0) {
            Show3DSprite(M2C_FIELD((char *)r4 + r5 * 4, s32 *, 0x14));
        } else {
            Hide3DSprite(M2C_FIELD((char *)r4 + r5 * 4, s32 *, 0x14));
        }
        Show3DSprite(M2C_FIELD((char *)r4 + r5 * 4, s32 *, 0x44));
        ++r5;
    } while ((s32)r5 < 12);

    Show3DSprite(M2C_FIELD(r4, s32 *, 0x74));
    _v = GetSceneEntryOffset();
    r2 = M2C_FIELD(r7, void **, 0x3c);
    M2C_FIELD(r2, s16 *, 0xe) = (s16)_v;
    M2C_FIELD(r2, s16 *, 0x10) = 0;
    M2C_FIELD(r2, s16 *, 0xc) = 0xc;
    M2C_FIELD(r2, s16 *, 0x2) = M2C_FIELD(r2, u16 *, 0x4);

    r0p = M2C_FIELD(r7, void **, 0x6c);
    playerSprites = M2C_FIELD(r7, void **, 0x64);
    byte1v = M2C_FIELD(r0p, s8 *, 0x4);
    playerCount = (u8)(s16)byte1v;
    Show3DSpriteSlide(M2C_FIELD(playerSprites, s32 *, 0x0));
    Show3DSpriteSlide(M2C_FIELD(playerSprites, s32 *, 0x4));

    slot = 0;
    if ((u32)slot < playerCount) {
        do {
            if (IsLinkSessionActive() == 0) {
                if (slot < playerCount) {

                    Show3DSprite(M2C_FIELD((char *)playerSprites + slot * 4, s32 *, 0x8));
                    Show3DSprite(M2C_FIELD((char *)playerSprites + slot * 4, s32 *, 0x18));
                    Show3DSprite(M2C_FIELD((char *)playerSprites + slot * 4, s32 *, 0x28));
                    Show3DSprite(M2C_FIELD((char *)playerSprites + slot * 4, s32 *, 0x38));
                }
            } else {
                if (IsSessionHost() != 0) {

                    Show3DSprite(M2C_FIELD((char *)playerSprites + slot * 4, s32 *, 0x28));
                    Show3DSprite(M2C_FIELD((char *)playerSprites + slot * 4, s32 *, 0x38));
                }
            }
            slot = (slot + 1) & 0xff;
        } while (slot < playerCount);
    }

    byte2 = M2C_FIELD(r7, u8 *, 0x39);
    cond2 = (((u32)byte2 << 0x1c) >> 0x1e);
    ok = (cond2 == 1) ? 1 : 0;
    if (ok & 0xff) {
        r4b = M2C_FIELD(r7, void **, 0x64);
        r5b = 0;
        do {

            Hide3DSprite(M2C_FIELD((char *)r4b + r5b * 4, s32 *, 0x8));
            Hide3DSprite(M2C_FIELD((char *)r4b + r5b * 4, s32 *, 0x18));
            ++r5b;
        } while (r5b < 4);
        if (IsSessionGuest() != 0) {
            Hide3DSprite(M2C_FIELD(r7, s32 *, 0x58));
            r4c = M2C_FIELD(r7, void **, 0x64);
            Hide3DSpriteSlide(M2C_FIELD(r4c, s32 *, 0x0));
            Hide3DSpriteSlide(M2C_FIELD(M2C_FIELD(r7, void **, 0x64), s32 *, 0x4));
            r1p = M2C_FIELD(r7, void **, 0x44);
            M2C_FIELD(r1p, s16 *, 0xe) = (s16)0xc0;
            M2C_FIELD(r1p, s16 *, 0x10) = (s16)0x24;
            M2C_FIELD(r1p, s16 *, 0xc) = (s16)0xc;
            M2C_FIELD(r1p, s16 *, 0x2) = M2C_FIELD(r1p, u16 *, 0x4);
            Show3DSpriteSlide(M2C_FIELD(r7, s32 *, 0x54));
        }
    }

    b3a = M2C_FIELD(r7, u8 *, 0x3a);
    b3a = (b3a & ~1) | 1;
    textEnabled = (u32)((u8)b3a << 31);
    M2C_FIELD(r7, u8 *, 0x3a) = b3a;

    if (textEnabled >> 31) {
    p6c = M2C_FIELD(r7, void **, 0x6c);
    p6c2 = M2C_FIELD(p6c, void **, 0xe0);
    val16 = M2C_FIELD(p6c2, u16 *, 0x2e);
    r4x = val16 & 0xff;

    if (InRange((s32)r4x, 0, 3) != 0) {
        SetTextById(M2C_FIELD(r7, void **, 0x54), 0x47000011);
    } else if (InRange((s32)r4x, 4, 7) != 0) {
        SetTextById(M2C_FIELD(r7, void **, 0x54), 0x47000012);
    } else if (InRange((s32)r4x, 8, 0x14) != 0) {
        SetTextById(M2C_FIELD(r7, void **, 0x54), 0x47000011);
    } else if (InRange((s32)r4x, 0x15, 0x18) != 0) {
        SetTextById(M2C_FIELD(r7, void **, 0x54), 0x47000010);
    } else if (r4x == 0x19) {
        byte39 = M2C_FIELD(r7, u8 *, 0x39);
        cond3 = (((u32)byte39 << 0x1c) >> 0x1e);
        ok = cond3 == 0;
        if (ok & 0xff) {
            SetTextById(M2C_FIELD(r7, void **, 0x54), 0x47000016);
        } else {
            ok = cond3 == 1;
            if (ok & 0xff) SetTextById(M2C_FIELD(r7, void **, 0x54), 0x47000017);
        }
    }

    }
    SetOv003SceneState(1);
}
#pragma pop
/* Class-script action of the ov003 battle scene: run the waypoint panel's
 * network sync and input handler on the carried scene object. */
void Ov003_BattleScene_CallWaypointSync(void);

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual hide method at vtable offset 0x18, which slides the map and its
 * panels back out. */
void Ov003_BattleScene_CallHide(void **scene);

/* Resets the battle scene's slide: starts a 12-frame tween of the map and the
 * side panels from their current positions to the scene offset or the panel
 * home x, clears the CO panel record and hides the panel sprites. */
void ResetBattleSceneSlide(void *scene);

/* Class-script action of the ov003 battle scene: forward to the scene object's
 * virtual resume method at vtable offset 0x10, which restarts the map's sprite
 * animation after it was paused. */
void Ov003_BattleScene_CallResume(void **scene);

/* Whether the battle scene's map slide tween is still running (its frame
 * counter has not reached its duration); the iface method the state machine polls. */
u8 Ov003_IsBattleSceneSlideRunning(void *scene);

/* Class-script action: sync the ov003 link player slots (tail-call thunk). */
void Ov003_SyncLinkSlotsEntry(void);

/* Entry thunk: refresh the waypoint panel's per-player ready flags (tail-call thunk). */
void WaypointPanel_RefreshPlayerReadyEntry(void *panel);

/* Intentionally empty ov003 battle-scene action stub (a bare bx lr); no C code
 * calls it. */
void Ov003_BattleScene_NoOpAction1(void);

/* Link-session start step of the ov003 map-setup screen: once the map is
 * confirmed (scene flag at 0x39, bit 0), broadcasts the chosen map settings,
 * switches the scene to its map-transfer screen and, on a guest console,
 * answers the host's start packet with the local player's CO icon. */
void Ov003_StartLinkMapTransfer(void *scene);

/* Intentionally empty ov003 battle-scene action stub (a bare bx lr); no C code
 * calls it. */
void Ov003_BattleScene_NoOpAction2(void);

/* Entry thunk: run the waypoint panel's link-session update on `scene`. */
void WaypointPanel_LinkUpdateEntry(void *scene);

/* Refresh the CO icon of every player slot in the waypoint list from that
 * player's link/online record (the local player's record for an empty slot).
 * A changed icon is written back, marks the panel dirty and, on the selected
 * slot, goes to the CO panel record too. */
void WaypointPanel_RefreshCoIcons(void *panel);

/* Mirror the waypoint panel's open flag into the scene's map-confirm state: map
 * confirm is enabled while the panel is open and disabled while it is closed. */
void Ov003_UpdateMapConfirmFromPanel(void *panel);

void func_ov003_021f01f0(M2C_UNK arg0);

/* Construct an option-value record: install its vtable, clear the value and the
 * bounds, and start with wrapping off.  (The unk10 field is always 1.) */
void InitOv003OptionValue(void *option);

/* Non-freeing destructor of a bounded option-value record (Ov003OptionValue),
 * slot 0 of gOv003OptionRowVTable: the record owns nothing, so it only returns.
 * DestroyOv003OptionValue is its deleting twin. */
void Ov003OptionValue_Destructor(void);

