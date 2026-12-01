/* Split from ov003_021E5E24.c; original range 0x021E6CAC–0x021E6E18. */
#include "common.h"
#include "ov003_scene.h"
typedef struct { u32 played:1;u32 rest:31; } MapPlayedFlag;
typedef struct {u32 first:8;u32 second:6;u32 third:6;u32 rest:12;} MapStampCounts;

void func_ov003_021e5e24(void *arg0,s32 slide);

/* Scene entry method: mark the ov003 scene active and create the ov006
 * map-list object attached to `parent`. */
M2C_UNK Ov003_ShowMapListScene(M2C_UNK parent);

/* Class-script action of the ov003 map-info scene: forward to the scene
 * object's virtual init method at vtable offset 0xC. */
void Ov003_MapInfoScene_CallInit(void **scene);

/* Sets up rendering layer 0xE1 and its dimensions for the given object. */
void func_ov003_021e6234(void *obj);

/* Class-script action: redraw the ov003 map-info scene (tail-call thunk). */
void Ov003_RedrawMapInfoScene(void);

/* Class-script action of the ov003 map-info scene: forward to the scene object's
 * virtual show/enter method at vtable offset 0x14. */
void Ov003_MapInfoScene_CallShow(void **scene);

/* Show the ov003 map-info scene: start its three 12-frame intro tweens (the
 * map, its heading and the unit-category strip slide into place), show the map
 * and unit sprites and mark the scene visible. */
void Ov003_ShowMapInfoScene(void *scene);

/* Class-script action of the ov003 map-info scene: run its confirm-input
 * handler on the carried scene object. */
void Ov003_MapInfoScene_CallConfirmInput(void);

/* Class-script action of the ov003 map-info scene: forward to the scene object's
 * virtual hide method at vtable offset 0x18, which slides the scene out again. */
void Ov003_MapInfoScene_CallHide(void **scene);

/* Map-info scene interface method: do nothing while the battle map's A-button
 * confirm prompt is disabled (the scene caches that state in its +0x60 flag). */
void Ov003_MapInfoScene_SkipIfConfirmDisabled(void *scene);

/* Class-script action of the ov003 map-info scene: forward to the scene object's
 * virtual resume method at vtable offset 0x10, which restarts the map-info
 * sprites' animation after it was paused. */
void Ov003_MapInfoScene_CallResume(void **scene);

/* Whether the map-info scene's top intro tween is still running (its frame
 * counter has not reached its duration). */
u8 Ov003_IsMapInfoSceneTweenRunning(void *scene);

/* Class-script action: show the ov003 map-list scene. */
void Ov003_MapListScene_ShowAction(void);

/* Scene method of the map-info scene: cache in the scene's flag byte (+0x60)
 * whether the battle map's A-button confirm prompt is currently disabled (the
 * scene takes it away while it is up) and return that value. */
u8 Ov003_UpdateMapConfirmFlag(void *scene);

/* Build an ov003 scene object (class gOv003SceneClass): install the base and
 * ov003 scene vtables, then attach its three slide tweens, a one-sprite holder,
 * four number labels and the 0x40-byte map-list child. */
void CreateOv003Scene(M2C_UNK arg0);

/* The ov003 scene's destructor slot: install the destruction vtables, release the
 * scene's heap reference, destroy each attached sub-object through the vtable
 * pointer at its start, free the owned buffers and sprites, and leave the scene
 * in state 4 without freeing the object itself. */
void *Ov003Scene_Destructor(void *scene);

/* Deleting destructor of the ov003 scene's +0x68 child object (slot 1 of
 * gOv003SceneChildVTable): free the object and return it, as a delete
 * expression expects. */
s32 Ov003SceneChild_Delete(s32 object);

/* Class-vtable action of the ov003 map-info scene at the slot the battle scene
 * uses for OpenWaypointPanel; this scene has no waypoint panel, so it does
 * nothing. */
void Ov003_MapInfoScene_OpenPanelNoOp(void *scene);

/* Tear down an ov003 scene object: install the destruction vtables, release the
 * scene's heap reference, destroy each attached sub-object through the vtable
 * pointer at its start, free the owned buffers, set the scene back to state 4
 * and finally free the scene itself. */
void *DestroyOv003Scene(void *scene);

/* Non-deleting destructor of the ov003 scene's +0x68 child object (slot 0 of
 * gOv003SceneChildVTable): its class has nothing to tear down, so this only
 * returns `this`.  Ov003SceneChild_Delete is its deleting twin. */
void Ov003SceneChild_Destroy(void);

#pragma opt_strength_reduction off
void *func_ov003_021e6c2c(void *p);
#pragma opt_strength_reduction reset
void Ov003_CloseMapInfoScene(void *);
void func_ov003_021e6c3c(void *p);

#pragma opt_peephole off
void Ov003_MapInfoScene_OpenPanelAction(s32 arg0);
#pragma opt_peephole reset
void Ov003_MapInfoScene_ResumeAnimationEntry(s32);
void func_ov003_021e6c5c(s32 arg0);

void func_ov003_021e6c6c(void *arg0);

void func_ov003_021e6c7c(void *arg0);

s32 func_ov003_021e6c8c(s32 arg0);

void *func_ov003_021e6c9c(void *arg0);

/* True (1) when `value` lies between `lower` and `upper`, both ends included. */
u8 InRange(s32 value, s32 lower, s32 upper) {
 s32 result;
 if ((lower <= value) && (value <= upper)) result = 1;
 else result = 0;
 return result;
}

/* Whether the rectangle at (x, y) with the given width and height overlaps the
 * 256x192 screen at all (a rectangle entirely off any side does not). */
s32 IsRectOnScreen(s32 x, s32 y, s32 width, s32 height) {
    if (x + width < 0 || x > SCREEN_WIDTH) return 0;
    if (y + height < 0 || y > SCREEN_HEIGHT) return 0;
    return 1;
}

/* True when the local console hosts an active network session (a session is up
 * and this console is its host); 0 with no session, or when it is a guest. */
u8 IsSessionHost(void) {
    s32 IsLinkSessionActive();
    s32 IsLocalSessionHost();
    s32 isHost;

    if (IsLinkSessionActive() && IsLocalSessionHost()) isHost = 1;
    else isHost = 0;
    return isHost;
}

/* Whether this console plays in a guest role: a link/online session is active and
 * the local side joined it as a guest rather than hosting it. */
u8 IsSessionGuest(void) {
    s32 IsLinkSessionActive();
    s32 IsLocalSessionGuest();
    s32 guest;

    if (IsLinkSessionActive() && IsLocalSessionGuest()) guest = 1;
    else guest = 0;
    return guest;
}

/* Post the ov003 battle scene's match start request ('BSLM') with `owner` as the
 * request's owner.  Second copy of the same helper in the overlay (see
 * RequestBattleSceneMatchStart). */
void RequestBattleSceneMatchStart2(M2C_UNK owner) {
    M2C_UNK Link_CreateStartRequest(s32, M2C_UNK);
    Link_CreateStartRequest(MATCH_ID_BSLM, owner);
}

/* Return the group record (first slot, count) of the waypoint-list slot that
 * contains the given slot index (0..25).  The returned bytes are read as a
 * WaypointSlotGroup by the callers. */
u8 *GetWaypointSlotGroup(s32 slot) {
    extern WaypointSlotGroup gWaypointSlotGroups[];
    s32 group = 0;

    if (InRange(slot, 0, 3) == 0) {
        if (InRange(slot, 4, 7) != 0) {
            group = 1;
        } else if (InRange(slot, 8, 0x14) != 0) {
            group = 2;
        } else if (InRange(slot, 0x15, 0x18) != 0) {
            group = 3;
        } else if (InRange(slot, 0x19, 0x19) != 0) {
            group = 4;
        }
    }
    return (u8 *) &gWaypointSlotGroups[group];
}

/* First slot index of the waypoint-list group that contains `slot`. */
u8 GetWaypointGroupFirstSlot(s32 slot) {
    u8 *GetWaypointSlotGroup(s32 slot);
    return GetWaypointSlotGroup(slot)[0];
}

