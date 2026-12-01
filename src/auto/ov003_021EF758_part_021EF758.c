/* Split from ov003_021EF758.c; original range 0x021EF758–0x021EFB40. */
#include "common.h"
#include "ov003_scene.h"

u32 func_ov003_021ef758(void *arg0, u32 arg1) {
    M2C_UNK AddSprite(u16, M2C_UNK, u16, M2C_UNK *, s32);
    M2C_UNK SpriteCellListSetCellRect(void *, M2C_UNK, s16, s16, s32, s32);
    M2C_UNK Set3DSpriteSlideTargetAndStart(void *, s16, M2C_UNK, s16, s32);
    s16 GetSpriteAnimValue(void *);
    M2C_UNK GetUnitSpriteWidth(void *);
    M2C_UNK GetUnitSpriteHeight(void *);
    M2C_UNK IsRectOnScreen(s16, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK GetWaypointSlotX(u8);
    extern M2C_UNK gSpriteDesc64x32;
    extern u16 **gCur3DSpriteEngine;
    extern M2C_UNK data_ov003_0220f89e;
    s32 sp10;
    s32 spC;
    u32 sp8;
    s32 temp_r4_6;
    s32 temp_r4_7;
    s16 temp_r7;
    s16 temp_r9;
    s32 temp_r4;
    s32 var_r0;
    s32 var_r0_2;
    s32 var_r0_3;
    s32 var_r0_4;
    s32 var_r0_5;
    u32 var_r1;
    u8 var_r8;
    void *temp_r5;

    s16 spriteX, spriteY;

    sp8 = arg1;
    var_r8 = 0;
    if (arg1 == 0) {
        return arg1;
    }
    spC = 0x3FF;
    sp10 = 0x3FF;
    do {
        temp_r4 = GetSpriteAnimValue(M2C_FIELD(arg0, s32 *, 0x50));
        temp_r9 = temp_r4 + GetWaypointSlotX(var_r8);
        temp_r5 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x64) + (var_r8 * 4)), void **, 0x28);
        temp_r7 = temp_r9 + 0xD;
        Set3DSpriteSlideTargetAndStart(temp_r5, temp_r7, 0x70, temp_r7, 0x70);
        if (M2C_FIELD(M2C_FIELD(temp_r5, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0 = 1;
        } else {
            var_r0 = 0;
        }
        if (var_r0 & 0xFF) {
            spriteY = M2C_FIELD(temp_r5, s16 *, 0x52);
            spriteX = M2C_FIELD(temp_r5, s16 *, 0x50);
            temp_r4 = GetUnitSpriteWidth(temp_r5);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r5, void **, 0x64), 1, spriteX, spriteY, (u16) temp_r4, (u16) GetUnitSpriteHeight(temp_r5));
        }
        M2C_FIELD(temp_r5, s16 *, 0x34) = temp_r7;
        M2C_FIELD(temp_r5, s16 *, 0x36) = 0x70;
        if (M2C_FIELD(M2C_FIELD(temp_r5, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0_2 = 1;
        } else {
            var_r0_2 = 0;
        }
        if (var_r0_2 & 0xFF) {
            spriteY = M2C_FIELD(temp_r5, s16 *, 0x52);
            spriteX = M2C_FIELD(temp_r5, s16 *, 0x50);
            temp_r4 = GetUnitSpriteWidth(temp_r5);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r5, void **, 0x64), 1, spriteX, spriteY, (u16) temp_r4, (u16) GetUnitSpriteHeight(temp_r5));
        }
        temp_r5 = M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x64) + (var_r8 * 4)), void **, 0x38);
        Set3DSpriteSlideTargetAndStart(temp_r5, temp_r9 + 0xD, 0x90, temp_r9 + 0xD, 0x90);
        if (M2C_FIELD(M2C_FIELD(temp_r5, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0_3 = 1;
        } else {
            var_r0_3 = 0;
        }
        if (var_r0_3 & 0xFF) {
            spriteY = M2C_FIELD(temp_r5, s16 *, 0x52);
            spriteX = M2C_FIELD(temp_r5, s16 *, 0x50);
            temp_r4 = GetUnitSpriteWidth(temp_r5);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r5, void **, 0x64), 1, spriteX, spriteY, (u16) temp_r4, (u16) GetUnitSpriteHeight(temp_r5));
        }
        M2C_FIELD(temp_r5, s16 *, 0x34) = temp_r7;
        M2C_FIELD(temp_r5, s16 *, 0x36) = 0x90;
        if (M2C_FIELD(M2C_FIELD(temp_r5, void **, 0x64), u8 *, 0x12) != 0) {
            var_r0_4 = 1;
        } else {
            var_r0_4 = 0;
        }
        if (var_r0_4 & 0xFF) {
            spriteY = M2C_FIELD(temp_r5, s16 *, 0x52);
            spriteX = M2C_FIELD(temp_r5, s16 *, 0x50);
            temp_r4 = GetUnitSpriteWidth(temp_r5);
            SpriteCellListSetCellRect(M2C_FIELD(temp_r5, void **, 0x64), 1, spriteX, spriteY, (u16) temp_r4, (u16) GetUnitSpriteHeight(temp_r5));
        }
        temp_r4_6 = temp_r9 - 1;
        if (IsRectOnScreen(temp_r4_6, 0x78, 0x40, 0x20) != 0) {
            if (((u32) (M2C_FIELD(arg0, u8 *, 0x39) << 0x18) >> 0x1C) == 3) {
                var_r0_5 = 1;
            } else {
                var_r0_5 = 0;
            }
            if ((var_r0_5 & 0xFF) && (var_r8 == M2C_FIELD(M2C_FIELD(arg0, void **, 0x6C), u8 *, 7))) {
                var_r1 = 9;
            } else {
                var_r1 = 8;
            }
            AddSprite((u16) (temp_r4_6 & 0x1FF), 0x78,
                          (u16) ((spC & (0x600 >> ((u32) (**gCur3DSpriteEngine << 0x11) >> 0x1E))) |
                                 (u16) ((u8)var_r1 << 0xC) | 0x800),
                          &gSpriteDesc64x32, 0xB);
        }
        temp_r4_7 = temp_r9 - 4;
        if (IsRectOnScreen(temp_r4_7, 0x80, 0x40, 0x10) != 0) {
            AddSprite((u16) (temp_r4_7 & 0x1FF), 0x80,
                          (u16) ((sp10 & ((s32) (u16) ((((u8) M2C_FIELD(((var_r8 * 0x18) + (s32) M2C_FIELD(arg0, void **, 0x6C)), s32 *, 0x18) - 1) * 0x10) + 0x620) >> ((u32) (**gCur3DSpriteEngine << 0x11) >> 0x1E))) | 0x6400),
                          &data_ov003_0220f89e, 0xB);
        }
        var_r8 += 1;
    } while ((u32) var_r8 < sp8);
    return sp8;
}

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
void func_ov003_021efb74(void *arg0);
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

