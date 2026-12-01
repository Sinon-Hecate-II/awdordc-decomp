/* Split from ov003_021F05FC.c; original range 0x021F05FC–0x021F09DC. */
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

void func_ov003_021f05fc(M2C_UNK arg0) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    M2C_UNK ConstructArray(M2C_UNK **, M2C_UNK, M2C_UNK, M2C_UNK *, M2C_UNK *);
    M2C_UNK **MemAlloc(M2C_UNK);
    void SetOv003SceneClass(s32);
    extern M2C_UNK gSceneBaseVTable;
    extern M2C_UNK gSceneBaseIfaceVTable;
    extern M2C_UNK data_ov003_0220f8e0;
    extern M2C_UNK gBattlePanelVTable;
    extern M2C_UNK gWaypointPanelGroupVTable;
    extern M2C_UNK data_ov003_0220fb18;
    extern M2C_UNK data_ov003_0220fb38;
    extern M2C_UNK data_ov003_0220fb64;
    extern M2C_UNK InitOv003OptionValue;
    extern M2C_UNK Ov003OptionValue_Destructor;
    M2C_UNK **temp_r0_10;
    M2C_UNK **temp_r0_2;
    M2C_UNK **temp_r0_3;
    M2C_UNK **temp_r0_4;
    M2C_UNK **temp_r0_5;
    M2C_UNK **temp_r0_6;
    M2C_UNK **temp_r0_7;
    M2C_UNK **temp_r0_8;
    M2C_UNK **temp_r0_9;
    M2C_UNK **temp_r1;
    M2C_UNK **temp_r1_2;
    M2C_UNK **temp_r2;
    s32 var_r3;
    u8 temp_ip;
    u8 temp_r5;
    u8 temp_r5_2;
    u8 var_r1;
    u8 var_r3_2;
    void *temp_r0;

    SetOv003SceneClass((s32)&data_ov003_0220f8e0);
    temp_r0 = CreateSpriteFromClass(&data_ov003_0220f8e0, arg0);
    if (temp_r0 != NULL) {
        M2C_FIELD(temp_r0, M2C_UNK **, 0) = &gSceneBaseVTable;
        M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &gSceneBaseIfaceVTable;
        M2C_FIELD(temp_r0, M2C_UNK **, 0) = &data_ov003_0220fb38;
        M2C_FIELD(temp_r0, M2C_UNK **, 0x34) = &data_ov003_0220fb64;
        M2C_FIELD(temp_r0, s8 *, 0x38) = 0;
        temp_r5 = M2C_FIELD(temp_r0, u8 *, 0x39) & ~2;
        M2C_FIELD(temp_r0, u8 *, 0x39) = temp_r5;
        M2C_FIELD(temp_r0, u8 *, 0x39) = (u8) ((u8) (temp_r5 & ~0xC) & ~0xF0);
        temp_ip = (u8) (M2C_FIELD(temp_r0, u8 *, 0x3A) & ~1) & ~2;
        temp_r5_2 = (u8) (temp_ip & ~4) & ~8;
        M2C_FIELD(temp_r0, u8 *, 0x3A) = temp_ip;
        M2C_FIELD(temp_r0, u8 *, 0x3A) = temp_r5_2;
        M2C_FIELD(temp_r0, u8 *, 0x3A) = (u8) ((u8) (temp_r5_2 & ~0x70) & ~0x80);
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x3C) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x40) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x44) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x48) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x4C) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x50) = NULL;
        M2C_FIELD(temp_r0, s32 *, 0x54) = 0;
        M2C_FIELD(temp_r0, s32 *, 0x58) = 0;
        M2C_FIELD(temp_r0, s32 *, 0x5C) = 0;
        M2C_FIELD(temp_r0, s32 *, 0x60) = 0;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x64) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x68) = NULL;
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x6C) = NULL;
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
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x3C) = temp_r0_2;
        temp_r0_3 = MemAlloc(0x14);
        if (temp_r0_3 != NULL) {
            M2C_FIELD(temp_r0_3, M2C_UNK **, 0) = &gBattlePanelVTable;
            M2C_FIELD(temp_r0_3, s16 *, 4) = 8;
            M2C_FIELD(temp_r0_3, s16 *, 6) = 4;
            M2C_FIELD(temp_r0_3, s16 *, 8) = 0xA0;
            M2C_FIELD(temp_r0_3, s16 *, 0xA) = 0xA0;
            M2C_FIELD(temp_r0_3, s8 *, 0x12) = 0;
            M2C_FIELD(temp_r0_3, s8 *, 0x13) = 0;
            M2C_FIELD(temp_r0_3, s8 *, 0x10) = 0x63;
            M2C_FIELD(temp_r0_3, s8 *, 0x11) = 0x63;
            M2C_FIELD(temp_r0_3, s8 *, 0xE) = 0x63;
            M2C_FIELD(temp_r0_3, s8 *, 0xF) = 0x63;
            M2C_FIELD(temp_r0_3, s8 *, 0xC) = 0x63;
            M2C_FIELD(temp_r0_3, s8 *, 0xD) = 0x63;
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x40) = temp_r0_3;
        temp_r0_4 = MemAlloc(0x12);
        if (temp_r0_4 != NULL) {
            M2C_FIELD(temp_r0_4, s8 *, 0) = 4;
            M2C_FIELD(temp_r0_4, s8 *, 1) = 0;
            M2C_FIELD(temp_r0_4, u16 *, 2) = 0U;
            M2C_FIELD(temp_r0_4, u16 *, 4) = 0U;
            M2C_FIELD(temp_r0_4, s16 *, 6) = 1;
            M2C_FIELD(temp_r0_4, s16 *, 8) = 0;
            M2C_FIELD(temp_r0_4, s16 *, 0xA) = 1;
            M2C_FIELD(temp_r0_4, s16 *, 0xC) = 1;
            M2C_FIELD(temp_r0_4, s16 *, 0xE) = 0;
            M2C_FIELD(temp_r0_4, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r0_4, u16 *, 2) = (u16) M2C_FIELD(temp_r0_4, u16 *, 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x44) = temp_r0_4;
        temp_r0_5 = MemAlloc(0x12);
        if (temp_r0_5 != NULL) {
            M2C_FIELD(temp_r0_5, s8 *, 0) = 4;
            M2C_FIELD(temp_r0_5, s8 *, 1) = 0;
            M2C_FIELD(temp_r0_5, u16 *, 2) = 0U;
            M2C_FIELD(temp_r0_5, u16 *, 4) = 0U;
            M2C_FIELD(temp_r0_5, s16 *, 6) = 1;
            M2C_FIELD(temp_r0_5, s16 *, 8) = 0;
            M2C_FIELD(temp_r0_5, s16 *, 0xA) = 1;
            M2C_FIELD(temp_r0_5, s16 *, 0xC) = 1;
            M2C_FIELD(temp_r0_5, s16 *, 0xE) = 0;
            M2C_FIELD(temp_r0_5, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r0_5, u16 *, 2) = (u16) M2C_FIELD(temp_r0_5, u16 *, 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x48) = temp_r0_5;
        temp_r0_6 = MemAlloc(0x12);
        if (temp_r0_6 != NULL) {
            M2C_FIELD(temp_r0_6, s8 *, 0) = 4;
            M2C_FIELD(temp_r0_6, s8 *, 1) = 0;
            M2C_FIELD(temp_r0_6, u16 *, 2) = 0U;
            M2C_FIELD(temp_r0_6, u16 *, 4) = 0U;
            M2C_FIELD(temp_r0_6, s16 *, 6) = 1;
            M2C_FIELD(temp_r0_6, s16 *, 8) = 0;
            M2C_FIELD(temp_r0_6, s16 *, 0xA) = 1;
            M2C_FIELD(temp_r0_6, s16 *, 0xC) = 1;
            M2C_FIELD(temp_r0_6, s16 *, 0xE) = 0;
            M2C_FIELD(temp_r0_6, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r0_6, u16 *, 2) = (u16) M2C_FIELD(temp_r0_6, u16 *, 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x4C) = temp_r0_6;
        temp_r0_7 = MemAlloc(0x12);
        if (temp_r0_7 != NULL) {
            M2C_FIELD(temp_r0_7, s8 *, 0) = 4;
            M2C_FIELD(temp_r0_7, s8 *, 1) = 0;
            M2C_FIELD(temp_r0_7, u16 *, 2) = 0U;
            M2C_FIELD(temp_r0_7, u16 *, 4) = 0U;
            M2C_FIELD(temp_r0_7, s16 *, 6) = 1;
            M2C_FIELD(temp_r0_7, s16 *, 8) = 0;
            M2C_FIELD(temp_r0_7, s16 *, 0xA) = 1;
            M2C_FIELD(temp_r0_7, s16 *, 0xC) = 1;
            M2C_FIELD(temp_r0_7, s16 *, 0xE) = 0;
            M2C_FIELD(temp_r0_7, s16 *, 0x10) = 0;
            M2C_FIELD(temp_r0_7, u16 *, 2) = (u16) M2C_FIELD(temp_r0_7, u16 *, 4);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x50) = temp_r0_7;
        temp_r0_8 = MemAlloc(0x48);
        if (temp_r0_8 != NULL) {
            var_r1 = 0;
            M2C_FIELD(temp_r0_8, M2C_UNK **, 0) = NULL;
            M2C_FIELD(temp_r0_8, s32 *, 4) = 0;
            do {
                temp_r2 = &temp_r0_8[var_r1];
                M2C_FIELD(temp_r2, s32 *, 8) = 0;
                M2C_FIELD(temp_r2, s32 *, 0x18) = 0;
                M2C_FIELD(temp_r2, s32 *, 0x28) = 0;
                var_r1 += 1;
                M2C_FIELD(temp_r2, s32 *, 0x38) = 0;
            } while ((u32) var_r1 < 4U);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x64) = temp_r0_8;
        temp_r0_9 = MemAlloc(0x80);
        if (temp_r0_9 != NULL) {
            var_r3 = 0;
            *temp_r0_9 = &gWaypointPanelGroupVTable;
            do {
                temp_r1 = &temp_r0_9[var_r3];
                var_r3 += 1;
                M2C_FIELD(temp_r1, s32 *, 0x44) = 0;
            } while (var_r3 < 0xD);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x68) = temp_r0_9;
        temp_r0_10 = MemAlloc(0xE8);
        if (temp_r0_10 != NULL) {
            *temp_r0_10 = &data_ov003_0220fb18;
            ConstructArray(temp_r0_10 + 0x14, 4, 0x18, &InitOv003OptionValue, &Ov003OptionValue_Destructor);
            var_r3_2 = 0;
            do {
                temp_r1_2 = &temp_r0_10[var_r3_2];
                var_r3_2 += 1;
                M2C_FIELD(temp_r1_2, s32 *, 0x78) = 0;
            } while ((u32) var_r3_2 < 0x1AU);
        }
        M2C_FIELD(temp_r0, M2C_UNK ***, 0x6C) = temp_r0_10;
    }
    M2C_FIELD(temp_r0, u8 *, 0x39) = (u8) ((M2C_FIELD(temp_r0, u8 *, 0x39) & ~1) | 1);
}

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
s32 GetOv003SceneObject(void);

/* Set the class descriptor of the scene object the ov003 screen creates and
 * clear the scene state, so GetOv003SceneObject starts looking for the new class. */
void SetOv003SceneClass(s32 sceneClass);

/* Set the ov003 scene's lifecycle state (one of SCENE_STATE_*). */
void SetOv003SceneState(s8 state);

/* The ov003 scene's lifecycle state: one of SCENE_STATE_* (SCENE_STATE_CREATING
 * while it is built, ACTIVE once it takes input, ...), read by the scene checks. */
u8 GetOv003SceneState(void);

/* TRUE while the ov003 scene state is 4, the state the scene view's destructor
 * leaves behind; the map-select cursor waits for it before switching to the
 * battle scene. */
u8 IsOv003SceneClosed(void);

/* TRUE while the ov003 scene is up and taking input (state 1), which lets the
 * map-select view start its screen transition. */
u8 IsOv003SceneActive(void);

/* TRUE while the ov003 scene is in its map-select phase (state 2), the phase
 * the overlay goes back to when a sub-screen (the map info, the waypoint panel
 * or the map-select panel) closes. */
u8 IsOv003SceneMapSelect(void);

/* Pick the map-list category (MAP_LIST_*) whose maps the map-select screen shows. */
void SetMapListCategory(s8 category);

/* The map-list category (a MAP_LIST_* slot) the map-select screen is showing. */
u8 GetMapListCategory(void);

/* Mark the ov003 scene as loaded, so it may take input. */
void Ov003_SetSceneReady(void);

/* Mark the ov003 scene as not loaded yet, so the next scene start rebuilds it. */
void Ov003_ClearSceneReady(void);

/* TRUE once the ov003 scene's contents have been loaded and it may take input. */
u8 Ov003_IsSceneReady(void);

/* Store how the scene was entered (`entryState`, SCENE_ENTRY_*) and the slide
 * directions toward the next map of the list and back to the previous one. */
void SetSceneSlideDirections(s8 entryState, s8 nextMapSlide, s8 previousMapSlide);

/* Horizontal offset the ov003 scene slides a page to for a slide direction code
 * (a page can only be left through the side it has a neighbour on): -0x100 when
 * moving on to the next page (1), +0x100 when going back to the previous one
 * (2), and 0 when the scene does not slide. */
s32 GetSlideDirectionOffset(s32 direction);

/* Store how the ov003 scene was entered (one of SCENE_ENTRY_*), which
 * GetSceneEntryOffset turns into the slide the scene starts from. */
void SetSceneEntryState(s8 entryState);

/* Horizontal slide offset of the scene transition the current ov003 scene was
 * entered with (gOv003SceneState+4): +0x100 for an entry from the right, -0x100
 * for an entry from the left, and 0 when the scene does not slide. */
s32 GetSceneEntryOffset(void);

/* The slide direction the map-select screen leaves with towards the next map of
 * its list (SCENE_SLIDE_FORWARD); 0 when there is no map that way. */
u8 GetNextMapSlideDirection(void);

/* Horizontal offset the scene slides to when the player picks the next map of
 * the list (SCENE_SLIDE_FORWARD is the direction toward it). */
s32 GetNextMapSlideOffset(void);

/* The slide direction back to the previous map of the map list (0 = none,
 * 1 = slide toward it, 2 = the other way), used with GetSlideDirectionOffset. */
u8 GetPreviousMapSlideDirection(void);

/* Horizontal offset the scene slides to when the player picks the previous map
 * of the list (SCENE_SLIDE_BACK is the direction back to it). */
s32 GetPreviousMapSlideOffset(void);

