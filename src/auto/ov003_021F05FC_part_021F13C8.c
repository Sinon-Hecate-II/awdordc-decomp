/* Split from ov003_021F05FC.c; original range 0x021F13C8–0x021F15D4. */
#include "common.h"
#include "ov003_mapselect.h"

/* The ov003 battle-setup record (class/vtable data_ov003_0220fb18): it holds the
 * per-player setup (CO id and army state) of the four players and the unit sprite
 * pointers the setup screen draws. */
#define BATTLE_SETUP_PLAYERS     0x14 /* first of four player-setup entries */
#define BATTLE_SETUP_PLAYER_LEN  0x18 /* bytes per player-setup entry */
#define BATTLE_SETUP_PLAYER_COUNT 4
#define BATTLE_SETUP_SPRITES     0x78 /* first of the record's unit sprite pointers */
#define BATTLE_SETUP_SPRITE_COUNT 0x1A

void func_ov003_021f05fc(M2C_UNK arg0);

/* Releases the four-player battle object's children and re-applies its vtables
 * and per-player settings, but keeps the object itself alive. */
M2C_UNK ShutdownBattleObject(M2C_UNK obj);

/* Deleting destructor of the battle scene's CO panel record (BATTLE_SCENE_PANEL_INFO,
 * slot 1 of gBattlePanelVTable): free the record and return it. */
s32 BattlePanel_Delete(s32 panel);

/* Free the waypoint panel's sprite group: install its class, drop the panel's
 * face sprites and face children, delete the 13 label handles the group owns,
 * then free the group. WaypointPanelGroup_Destructor is the non-freeing twin. */
M2C_UNK **DestroyWaypointPanelGroup(M2C_UNK **group);

/* Destructor of the battle-setup record: install its class, release the unit
 * sprites and the four player-setup entries it owns, then free the record. */
M2C_UNK **DestroyBattleSetup(M2C_UNK **setup);

#pragma opt_strength_reduction off
/* Destructor for the four-player battle object: re-applies the vtables and the
 * per-player settings from the battle setup, then releases every child
 * allocation and the object itself. */
M2C_UNK DestroyBattleObject(M2C_UNK obj);
#pragma opt_strength_reduction reset
/* Release the waypoint panel's sprite group without freeing it: install its class,
 * drop the panel's face sprites and face children, then delete the 13 label handles
 * the group owns (one per slot plus the trailing label). DestroyWaypointPanelGroup
 * is the freeing twin. */
M2C_UNK **WaypointPanelGroup_Destructor(M2C_UNK **group);

/* Releases the battle-setup record without freeing it: re-apply its class, delete
 * the unit sprites it owns and destroy its four player-setup entries; the record
 * is left cleared for reuse.  DestroyBattleSetup is the freeing twin. */
M2C_UNK **ShutdownBattleSetup(M2C_UNK **setup);

/* Non-deleting destructor of the battle scene's CO panel record (slot 0 of
 * gBattlePanelVTable): its class has nothing to tear down.  BattlePanel_Delete is
 * its deleting twin. */
void BattlePanel_Destroy(void);

/* Deleting destructor of a bounded option-value record (Ov003OptionValue):
 * free the record and return it.  Its non-freeing twin is
 * Ov003OptionValue_Destructor. */
s32 DestroyOv003OptionValue(s32 value);

void func_ov003_021f1348(s32 arg0);

/* The live ov003 scene object of the class SetOv003SceneClass stored, or 0 before
 * a class is set.  FindObjectByClass is called without an argument because r0
 * still holds the class word from the load above. */
s32 GetOv003SceneObject(void) {
    s32 FindObjectByClass();
    extern M2C_UNK gOv003SceneState;

    if (M2C_FIELD(&gOv003SceneState, s32 *, SCENE_STATE_CLASS) == 0) {
        return 0;
    }
    return FindObjectByClass();
}

/* Set the class descriptor of the scene object the ov003 screen creates and
 * clear the scene state, so GetOv003SceneObject starts looking for the new class. */
void SetOv003SceneClass(s32 sceneClass) {
    void SetOv003SceneState(s8);
    extern M2C_UNK gOv003SceneState;
    SetOv003SceneState(0);
    M2C_FIELD(&gOv003SceneState, s32 *, SCENE_STATE_CLASS) = sceneClass;
}

/* Set the ov003 scene's lifecycle state (one of SCENE_STATE_*). */
void SetOv003SceneState(s8 state) {
    extern M2C_UNK gOv003SceneState;
    M2C_FIELD(&gOv003SceneState, s8 *, SCENE_STATE_LIFECYCLE) = state;
}

/* The ov003 scene's lifecycle state: one of SCENE_STATE_* (SCENE_STATE_CREATING
 * while it is built, ACTIVE once it takes input, ...), read by the scene checks. */
u8 GetOv003SceneState(void) {
    extern M2C_UNK gOv003SceneState;
    return M2C_FIELD(&gOv003SceneState, u8 *, SCENE_STATE_LIFECYCLE);
}

/* TRUE while the ov003 scene state is 4, the state the scene view's destructor
 * leaves behind; the map-select cursor waits for it before switching to the
 * battle scene. */
u8 IsOv003SceneClosed(void) {
    u8 closed;

    if (GetOv003SceneState() == 4) {
        closed = 1;
    } else {
        closed = 0;
    }
    return closed;
}

/* TRUE while the ov003 scene is up and taking input (state 1), which lets the
 * map-select view start its screen transition. */
u8 IsOv003SceneActive(void) {
    u8 active;

    if (GetOv003SceneState() == SCENE_STATE_ACTIVE) {
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

/* TRUE while the ov003 scene is in its map-select phase (state 2), the phase
 * the overlay goes back to when a sub-screen (the map info, the waypoint panel
 * or the map-select panel) closes. */
u8 IsOv003SceneMapSelect(void) {
    u8 mapSelect;

    if (GetOv003SceneState() == 2) {
        mapSelect = 1;
    } else {
        mapSelect = 0;
    }
    return mapSelect;
}

/* Pick the map-list category (MAP_LIST_*) whose maps the map-select screen shows. */
void SetMapListCategory(s8 category) {
    extern M2C_UNK gOv003SceneState;
    M2C_FIELD(&gOv003SceneState, s8 *, SCENE_MAP_LIST_CATEGORY) = category;
}

/* The map-list category (a MAP_LIST_* slot) the map-select screen is showing. */
u8 GetMapListCategory(void) {
    extern M2C_UNK gOv003SceneState;
    return M2C_FIELD(&gOv003SceneState, u8 *, SCENE_MAP_LIST_CATEGORY);
}

/* Mark the ov003 scene as loaded, so it may take input. */
void Ov003_SetSceneReady(void) {
    extern M2C_UNK gOv003SceneState;
    M2C_FIELD(&gOv003SceneState, u8 *, SCENE_READY) = 1;
}

/* Mark the ov003 scene as not loaded yet, so the next scene start rebuilds it. */
void Ov003_ClearSceneReady(void) {
    extern M2C_UNK gOv003SceneState;
    M2C_FIELD(&gOv003SceneState, u8 *, SCENE_READY) = 0;
}

/* TRUE once the ov003 scene's contents have been loaded and it may take input. */
u8 Ov003_IsSceneReady(void) {
    extern M2C_UNK gOv003SceneState;
    return M2C_FIELD(&gOv003SceneState, u8 *, SCENE_READY);
}

/* Store how the scene was entered (`entryState`, SCENE_ENTRY_*) and the slide
 * directions toward the next map of the list and back to the previous one. */
void SetSceneSlideDirections(s8 entryState, s8 nextMapSlide, s8 previousMapSlide) {
    extern M2C_UNK gOv003SceneState;

    M2C_FIELD(&gOv003SceneState, s8 *, SCENE_ENTRY_STATE) = entryState;
    M2C_FIELD(&gOv003SceneState, s8 *, SCENE_SLIDE_FORWARD) = nextMapSlide;
    M2C_FIELD(&gOv003SceneState, s8 *, SCENE_SLIDE_BACK) = previousMapSlide;
}

/* Horizontal offset the ov003 scene slides a page to for a slide direction code
 * (a page can only be left through the side it has a neighbour on): -0x100 when
 * moving on to the next page (1), +0x100 when going back to the previous one
 * (2), and 0 when the scene does not slide. */
s32 GetSlideDirectionOffset(s32 direction) {
    switch (direction) {                            /* irregular */
    case 0:
        return 0;
    case 1:
        return -0x100;
    case 2:
        return 0x100;
    default:
        return 0;
    }
}

/* Store how the ov003 scene was entered (one of SCENE_ENTRY_*), which
 * GetSceneEntryOffset turns into the slide the scene starts from. */
void SetSceneEntryState(s8 entryState) {
    extern M2C_UNK gOv003SceneState;
    M2C_FIELD(&gOv003SceneState, s8 *, SCENE_ENTRY_STATE) = entryState;
}

/* Horizontal slide offset of the scene transition the current ov003 scene was
 * entered with (gOv003SceneState+4): +0x100 for an entry from the right, -0x100
 * for an entry from the left, and 0 when the scene does not slide. */
s32 GetSceneEntryOffset(void) {
    extern M2C_UNK gOv003SceneState;
    switch (M2C_FIELD(&gOv003SceneState, u8 *, SCENE_ENTRY_STATE)) {
    case SCENE_ENTRY_NONE: return 0;
    case SCENE_ENTRY_RIGHT: return 0x100;
    case SCENE_ENTRY_LEFT: return -0x100;
    default: return 0;
    }
}

/* The slide direction the map-select screen leaves with towards the next map of
 * its list (SCENE_SLIDE_FORWARD); 0 when there is no map that way. */
u8 GetNextMapSlideDirection(void) {
    extern M2C_UNK gOv003SceneState;
    return M2C_FIELD(&gOv003SceneState, u8 *, SCENE_SLIDE_FORWARD);
}

/* Horizontal offset the scene slides to when the player picks the next map of
 * the list (SCENE_SLIDE_FORWARD is the direction toward it). */
s32 GetNextMapSlideOffset(void) {
extern M2C_UNK gOv003SceneState;
return GetSlideDirectionOffset(M2C_FIELD(&gOv003SceneState,u8 *,SCENE_SLIDE_FORWARD));
}

/* The slide direction back to the previous map of the map list (0 = none,
 * 1 = slide toward it, 2 = the other way), used with GetSlideDirectionOffset. */
u8 GetPreviousMapSlideDirection(void) {
    extern M2C_UNK gOv003SceneState;
    return M2C_FIELD(&gOv003SceneState, u8 *, SCENE_SLIDE_BACK);
}

/* Horizontal offset the scene slides to when the player picks the previous map
 * of the list (SCENE_SLIDE_BACK is the direction back to it). */
s32 GetPreviousMapSlideOffset(void) {
extern M2C_UNK gOv003SceneState;
return GetSlideDirectionOffset(M2C_FIELD(&gOv003SceneState,u8 *,SCENE_SLIDE_BACK));
}

