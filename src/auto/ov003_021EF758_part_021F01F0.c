/* Split from ov003_021EF758.c; original range 0x021F01F0–0x021F05CC. */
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

void func_ov003_021f01f0(M2C_UNK arg0) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *MemAlloc(s32);
    M2C_UNK ConstructArray(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    M2C_UNK SetOv003SceneClass(M2C_UNK *);
    void InitOv003OptionValue(void *);
    void Ov003OptionValue_Destructor(void);
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK data_ov003_0220f8e0;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK data_ov003_0220fb38;
    extern M2C_UNK data_ov003_0220fb64;
    extern M2C_UNK gBattlePanelVTable;
    extern M2C_UNK gWaypointPanelGroupVTable;
    extern M2C_UNK data_ov003_0220fb18;
    void *temp_r0;
    void *temp_r0_2;
    void *temp_r0_3;
    u8 b, r3, r5, r12, i;
    M2C_UNK *base;

    SetOv003SceneClass(&data_ov003_0220f8e0);
    temp_r0 = CreateSpriteFromClass(&data_ov003_0220f8e0, arg0);
    if (temp_r0 == NULL) return;
    M2C_FIELD(temp_r0, M2C_UNK **, 0) = &gSceneBaseVTable;
    M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &gSceneBaseIfaceVTable;
    M2C_FIELD(temp_r0, M2C_UNK **, 0) = &data_ov003_0220fb38;
    M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &data_ov003_0220fb64;
    M2C_FIELD(temp_r0, s8 *, 0x38) = 0;
    b = M2C_FIELD(temp_r0, u8 *, 0x39);
    r5 = b & ~2;
    b = r5;
    r3 = b & ~0xC;
    b = r3;
    M2C_FIELD(temp_r0, u8 *, 0x39) = r5;
    b = b & ~0xF0;
    M2C_FIELD(temp_r0, u8 *, 0x39) = b;
    b = M2C_FIELD(temp_r0, u8 *, 0x3A);
    r5 = b & ~1;
    b = r5;
    r12 = b & ~2;
    b = r12;
    r3 = b & ~4;
    b = r3;
    r5 = b & ~8;
    b = r5;
    r3 = b & ~0x70;
    b = r3;
    M2C_FIELD(temp_r0, u8 *, 0x3A) = r12;
    M2C_FIELD(temp_r0, u8 *, 0x3A) = r5;
    b = b & ~0x80;
    M2C_FIELD(temp_r0, u8 *, 0x3A) = b;
    M2C_FIELD(temp_r0, s32 *, 0x3C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x40) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x44) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x48) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x4C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x50) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x54) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x58) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x5C) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x60) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x64) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x68) = 0;
    M2C_FIELD(temp_r0, s32 *, 0x6C) = 0;
    temp_r0_2 = MemAlloc(0x12);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
    }
    M2C_FIELD(temp_r0, void **, 0x3C) = temp_r0_2;
    temp_r0_2 = MemAlloc(0x14);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, M2C_UNK **, 0) = &gBattlePanelVTable;
        M2C_FIELD(temp_r0_2, s16 *, 0x4) = 8;
        M2C_FIELD(temp_r0_2, s16 *, 0x6) = 4;
        M2C_FIELD(temp_r0_2, s16 *, 0x8) = 0xA0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 0xA0;
        M2C_FIELD(temp_r0_2, s8 *, 0x12) = 0;
        M2C_FIELD(temp_r0_2, s8 *, 0x13) = 0;
        M2C_FIELD(temp_r0_2, s8 *, 0x10) = 0x63;
        M2C_FIELD(temp_r0_2, s8 *, 0x11) = 0x63;
        M2C_FIELD(temp_r0_2, s8 *, 0xE) = 0x63;
        M2C_FIELD(temp_r0_2, s8 *, 0xF) = 0x63;
        M2C_FIELD(temp_r0_2, s8 *, 0xC) = 0x63;
        M2C_FIELD(temp_r0_2, s8 *, 0xD) = 0x63;
    }
    M2C_FIELD(temp_r0, void **, 0x40) = temp_r0_2;
    temp_r0_2 = MemAlloc(0x12);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
    }
    M2C_FIELD(temp_r0, void **, 0x44) = temp_r0_2;
    temp_r0_2 = MemAlloc(0x12);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
    }
    M2C_FIELD(temp_r0, void **, 0x48) = temp_r0_2;
    temp_r0_2 = MemAlloc(0x12);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
    }
    M2C_FIELD(temp_r0, void **, 0x4C) = temp_r0_2;
    temp_r0_2 = MemAlloc(0x12);
    if (temp_r0_2 != NULL) {
        M2C_FIELD(temp_r0_2, s8 *, 0) = 4;
        M2C_FIELD(temp_r0_2, s8 *, 1) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = 0U;
        M2C_FIELD(temp_r0_2, u16 *, 4) = 0U;
        M2C_FIELD(temp_r0_2, s16 *, 6) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 8) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0xA) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xC) = 1;
        M2C_FIELD(temp_r0_2, s16 *, 0xE) = 0;
        M2C_FIELD(temp_r0_2, s16 *, 0x10) = 0;
        M2C_FIELD(temp_r0_2, u16 *, 2) = (u16) M2C_FIELD(temp_r0_2, u16 *, 4);
    }
    M2C_FIELD(temp_r0, void **, 0x50) = temp_r0_2;
    temp_r0_3 = MemAlloc(0x48);
    if (temp_r0_3 != NULL) {
        i = 0;
        M2C_FIELD(temp_r0_3, M2C_UNK **, 0) = NULL;
        M2C_FIELD(temp_r0_3, s32 *, 4) = 0;
        do {
            base = &((M2C_UNK *)temp_r0_3)[i];
            M2C_FIELD(base, s32 *, 8) = 0;
            M2C_FIELD(base, s32 *, 0x18) = 0;
            M2C_FIELD(base, s32 *, 0x28) = 0;
            i += 1;
            M2C_FIELD(base, s32 *, 0x38) = 0;
        } while (i < 4);
    }
    M2C_FIELD(temp_r0, void **, 0x64) = temp_r0_3;
    temp_r0_3 = MemAlloc(0x80);
    if (temp_r0_3 != NULL) {
        i = 0;
        * (M2C_UNK **)temp_r0_3 = &gWaypointPanelGroupVTable;
        do {
            base = &((M2C_UNK *)temp_r0_3)[i];
            i += 1;
            M2C_FIELD(base, s32 *, 0x44) = 0;
        } while (i < 0xD);
    }
    M2C_FIELD(temp_r0, void **, 0x68) = temp_r0_3;
    temp_r0_3 = MemAlloc(0xE8);
    if (temp_r0_3 != NULL) {
        * (M2C_UNK **)temp_r0_3 = &data_ov003_0220fb18;
        ConstructArray(temp_r0_3 + 0x14, 4, 0x18, &InitOv003OptionValue, &Ov003OptionValue_Destructor);
        i = 0;
        do {
            base = &((M2C_UNK *)temp_r0_3)[i];
            i += 1;
            M2C_FIELD(base, s32 *, 0x78) = 0;
        } while (i < 0x1A);
    }
    M2C_FIELD(temp_r0, void **, 0x6C) = temp_r0_3;
    M2C_FIELD(temp_r0, u8 *, 0x39) = (u8) (M2C_FIELD(temp_r0, u8 *, 0x39) & ~1);
}

/* Construct an option-value record: install its vtable, clear the value and the
 * bounds, and start with wrapping off.  (The unk10 field is always 1.) */
void InitOv003OptionValue(void *option);

/* Non-freeing destructor of a bounded option-value record (Ov003OptionValue),
 * slot 0 of gOv003OptionRowVTable: the record owns nothing, so it only returns.
 * DestroyOv003OptionValue is its deleting twin. */
void Ov003OptionValue_Destructor(void);

