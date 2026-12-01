/* Split from ov003_021EF758.c; original range 0x021F05CC–0x021F05FC. */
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

void func_ov003_021f01f0(M2C_UNK arg0);

/* Construct an option-value record: install its vtable, clear the value and the
 * bounds, and start with wrapping off.  (The unk10 field is always 1.) */
void InitOv003OptionValue(void *option) {
    extern M2C_UNK gOv003OptionRowVTable;
    Ov003OptionValue *row = option;

    row->vtable = &gOv003OptionRowVTable;
    row->wrap = 0;
    row->upper = 0;
    row->lower = 0;
    row->value = 0;
    row->unk10 = 1;
}

/* Non-freeing destructor of a bounded option-value record (Ov003OptionValue),
 * slot 0 of gOv003OptionRowVTable: the record owns nothing, so it only returns.
 * DestroyOv003OptionValue is its deleting twin. */
void Ov003OptionValue_Destructor(void) {

}

