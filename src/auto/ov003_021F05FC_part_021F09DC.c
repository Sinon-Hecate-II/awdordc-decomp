/* Split from ov003_021F05FC.c; original range 0x021F09DC–0x021F1348. */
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
M2C_UNK ShutdownBattleObject(M2C_UNK obj) {
    M2C_UNK IsLinkSessionActive();
    M2C_UNK GetLocalPlayerIdForOverlay();
    void Link_DeleteAnnounceRefreshers();
    M2C_UNK MemFree();
    M2C_UNK DeleteSpriteObject();
    M2C_UNK GetWaypointOptionCoId();
    void SetPlayerCoId(M2C_UNK, M2C_UNK);
    void SetPlayerArmyId(M2C_UNK, M2C_UNK);
    void SetPlayerTeam(M2C_UNK, M2C_UNK);
    void SetOv003SceneState(s8);
    extern M2C_UNK data_ov003_0220fb38;
    extern M2C_UNK data_ov003_0220fb64;

    M2C_UNK *setup;
    M2C_UNK playerCount;
    u8 playerState, controlMode, playerId;
    u8 i;

    M2C_FIELD(obj, M2C_UNK **, 0) = &data_ov003_0220fb38;
    M2C_FIELD(obj, M2C_UNK **, 0x34) = &data_ov003_0220fb64;

    // block 0
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 0) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0xe);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x74);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x74) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(1, playerState);

    // block 1
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 1) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0xf);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x75);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x75) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(2, playerState);

    // block 2
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 2) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0x10);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x76);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x76) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(3, playerState);

    // block 3
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 3) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0x11);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x77);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x77) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(4, playerState);

    // per-player army colours
    SetPlayerCoId(1, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xa)));
    SetPlayerCoId(2, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xb)));
    SetPlayerCoId(3, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xc)));
    SetPlayerCoId(4, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xd)));

    // per-player teams
    SetPlayerArmyId(1, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x18) & 0xff);
    SetPlayerArmyId(2, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x30) & 0xff);
    SetPlayerArmyId(3, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x48) & 0xff);
    SetPlayerArmyId(4, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x60) & 0xff);

    if (IsLinkSessionActive() != 0) {
        Link_DeleteAnnounceRefreshers();
    }

    if (M2C_FIELD(obj, M2C_UNK **, 0x3c)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x3c));
    if (M2C_FIELD(obj, M2C_UNK **, 0x40)) {
        M2C_UNK *vtable = M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x40), M2C_UNK *, 0);
        ((void (*)(M2C_UNK))vtable[1])(M2C_FIELD(obj, M2C_UNK **, 0x40));
    }
    if (M2C_FIELD(obj, M2C_UNK **, 0x44)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x44));
    if (M2C_FIELD(obj, M2C_UNK **, 0x48)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x48));
    if (M2C_FIELD(obj, M2C_UNK **, 0x4c)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x4c));
    if (M2C_FIELD(obj, M2C_UNK **, 0x50)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x50));

    if (M2C_FIELD(obj, M2C_UNK **, 0x64)) {
        M2C_UNK *block = M2C_FIELD(obj, M2C_UNK **, 0x64);
        if (M2C_FIELD(block, M2C_UNK **, 0)) DeleteSpriteObject(M2C_FIELD(block, M2C_UNK **, 0));
        if (M2C_FIELD(block, M2C_UNK **, 4)) DeleteSpriteObject(M2C_FIELD(block, M2C_UNK **, 4));
        for (i = 0; i < 4; i++) {
            if (((M2C_UNK *)((u8 *)block + 0x8))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x8))[i]);
            if (((M2C_UNK *)((u8 *)block + 0x18))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x18))[i]);
            if (((M2C_UNK *)((u8 *)block + 0x28))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x28))[i]);
            if (((M2C_UNK *)((u8 *)block + 0x38))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x38))[i]);
        }
        MemFree(block);
    }

    if (M2C_FIELD(obj, M2C_UNK **, 0x58)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x58));
    if (M2C_FIELD(obj, M2C_UNK **, 0x5c)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x5c));
    if (M2C_FIELD(obj, M2C_UNK **, 0x54)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x54));
    if (M2C_FIELD(obj, M2C_UNK **, 0x60)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x60));

    if (M2C_FIELD(obj, M2C_UNK **, 0x68)) {
        M2C_UNK *vtable = M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x68), M2C_UNK *, 0);
        ((void (*)(M2C_UNK))vtable[1])(M2C_FIELD(obj, M2C_UNK **, 0x68));
    }
    if (M2C_FIELD(obj, M2C_UNK **, 0x6c)) {
        M2C_UNK *vtable = M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0);
        ((void (*)(M2C_UNK))vtable[1])(M2C_FIELD(obj, M2C_UNK **, 0x6c));
    }

    SetOv003SceneState(4);
    return obj;
}

/* Deleting destructor of the battle scene's CO panel record (BATTLE_SCENE_PANEL_INFO,
 * slot 1 of gBattlePanelVTable): free the record and return it. */
s32 BattlePanel_Delete(s32 panel) {
    M2C_UNK MemFree();
    MemFree(panel);
    return panel;
}

/* Free the waypoint panel's sprite group: install its class, drop the panel's
 * face sprites and face children, delete the 13 label handles the group owns,
 * then free the group. WaypointPanelGroup_Destructor is the non-freeing twin. */
M2C_UNK **DestroyWaypointPanelGroup(M2C_UNK **group) {
    M2C_UNK DeleteSpriteObject();
    M2C_UNK DeleteAllFaceChildren();
    M2C_UNK DeleteAllFaceSprites();
    extern M2C_UNK gWaypointPanelGroupVTable;
    register s32 i;

    *group = &gWaypointPanelGroupVTable;
    DeleteAllFaceSprites();
    DeleteAllFaceChildren();
    i = 0;
    do {
        if (group[i + 0x11] != 0) {
            DeleteSpriteObject();
        }
        i += 1;
    } while (i < 0xD);
    MemFree(group);
    return group;
}

/* Destructor of the battle-setup record: install its class, release the unit
 * sprites and the four player-setup entries it owns, then free the record. */
M2C_UNK **DestroyBattleSetup(M2C_UNK **setup) {
    M2C_UNK DeleteSpriteObject();
    M2C_UNK DestroyArray(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK data_ov003_0220fb18;
    extern M2C_UNK Ov003OptionValue_Destructor;
    u8 i;
    *setup = &data_ov003_0220fb18;
    i = 0;
    do {
        if (M2C_FIELD(((s32)setup + (i * 4)), s32 *, BATTLE_SETUP_SPRITES) != 0) {
            DeleteSpriteObject();
        }
        i += 1;
    } while ((u32)i < BATTLE_SETUP_SPRITE_COUNT);
    DestroyArray((u8 *)setup + BATTLE_SETUP_PLAYERS, BATTLE_SETUP_PLAYER_COUNT, BATTLE_SETUP_PLAYER_LEN, &Ov003OptionValue_Destructor);
    MemFree(setup);
    return setup;
}

#pragma opt_strength_reduction off
/* Destructor for the four-player battle object: re-applies the vtables and the
 * per-player settings from the battle setup, then releases every child
 * allocation and the object itself. */
M2C_UNK DestroyBattleObject(M2C_UNK obj) {
    M2C_UNK IsLinkSessionActive();
    M2C_UNK GetLocalPlayerIdForOverlay();
    void Link_DeleteAnnounceRefreshers();
    M2C_UNK MemFree();
    M2C_UNK DeleteSpriteObject();
    M2C_UNK GetWaypointOptionCoId();
    void SetPlayerCoId(M2C_UNK, M2C_UNK);
    void SetPlayerArmyId(M2C_UNK, M2C_UNK);
    void SetPlayerTeam(M2C_UNK, M2C_UNK);
    void SetOv003SceneState(s8);
    extern M2C_UNK data_ov003_0220fb38;
    extern M2C_UNK data_ov003_0220fb64;

    M2C_UNK *setup;
    M2C_UNK playerCount;
    u8 playerState, controlMode, playerId;
    u8 i;

    M2C_FIELD(obj, M2C_UNK **, 0) = &data_ov003_0220fb38;
    M2C_FIELD(obj, M2C_UNK **, 0x34) = &data_ov003_0220fb64;

    // block 0
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 0) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0xe);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x74);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x74) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(1, playerState);

    // block 1
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 1) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0xf);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x75);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x75) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(2, playerState);

    // block 2
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 2) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0x10);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x76);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x76) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(3, playerState);

    // block 3
    setup = M2C_FIELD(obj, M2C_UNK **, 0x6c);
    playerCount = M2C_FIELD(setup, s8 *, 4);
    if (playerCount <= 3) playerState = 0;
    else {
        controlMode = M2C_FIELD(setup, u8 *, 0x11);
        if (controlMode == 1) {
            if (IsLinkSessionActive() == 1) {
                playerId = M2C_FIELD(setup, u8 *, 0x77);
                if (playerId == GetLocalPlayerIdForOverlay()) playerState = 1;
                else playerState = (u8)((M2C_FIELD(setup, u8 *, 0x77) + 3) & 0xff);
            } else {
                playerState = 1;
            }
        } else {
            playerState = 2;
        }
    }
    SetPlayerTeam(4, playerState);

    // per-player army colours
    SetPlayerCoId(1, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xa)));
    SetPlayerCoId(2, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xb)));
    SetPlayerCoId(3, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xc)));
    SetPlayerCoId(4, GetWaypointOptionCoId(M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), u8 *, 0xd)));

    // per-player teams
    SetPlayerArmyId(1, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x18) & 0xff);
    SetPlayerArmyId(2, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x30) & 0xff);
    SetPlayerArmyId(3, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x48) & 0xff);
    SetPlayerArmyId(4, M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0x60) & 0xff);

    if (IsLinkSessionActive() != 0) {
        Link_DeleteAnnounceRefreshers();
    }

    // cleanup pointers 0x3c..0x50
    if (M2C_FIELD(obj, M2C_UNK **, 0x3c)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x3c));
    if (M2C_FIELD(obj, M2C_UNK **, 0x40)) {
        M2C_UNK *vtable = M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x40), M2C_UNK *, 0);
        ((void (*)(M2C_UNK))vtable[1])(M2C_FIELD(obj, M2C_UNK **, 0x40));
    }
    if (M2C_FIELD(obj, M2C_UNK **, 0x44)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x44));
    if (M2C_FIELD(obj, M2C_UNK **, 0x48)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x48));
    if (M2C_FIELD(obj, M2C_UNK **, 0x4c)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x4c));
    if (M2C_FIELD(obj, M2C_UNK **, 0x50)) MemFree(M2C_FIELD(obj, M2C_UNK **, 0x50));

    // 0x64 sub-block
    if (M2C_FIELD(obj, M2C_UNK **, 0x64)) {
        M2C_UNK *block = M2C_FIELD(obj, M2C_UNK **, 0x64);
        if (M2C_FIELD(block, M2C_UNK **, 0)) DeleteSpriteObject(M2C_FIELD(block, M2C_UNK **, 0));
        if (M2C_FIELD(block, M2C_UNK **, 4)) DeleteSpriteObject(M2C_FIELD(block, M2C_UNK **, 4));
        for (i = 0; i < 4; i++) {
            if (((M2C_UNK *)((u8 *)block + 0x8))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x8))[i]);
            if (((M2C_UNK *)((u8 *)block + 0x18))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x18))[i]);
            if (((M2C_UNK *)((u8 *)block + 0x28))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x28))[i]);
            if (((M2C_UNK *)((u8 *)block + 0x38))[i]) DeleteSpriteObject(((M2C_UNK *)((u8 *)block + 0x38))[i]);
        }
        MemFree(block);
    }

    if (M2C_FIELD(obj, M2C_UNK **, 0x58)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x58));
    if (M2C_FIELD(obj, M2C_UNK **, 0x5c)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x5c));
    if (M2C_FIELD(obj, M2C_UNK **, 0x54)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x54));
    if (M2C_FIELD(obj, M2C_UNK **, 0x60)) DeleteSpriteObject(M2C_FIELD(obj, M2C_UNK **, 0x60));

    if (M2C_FIELD(obj, M2C_UNK **, 0x68)) {
        M2C_UNK *vtable = M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x68), M2C_UNK *, 0);
        ((void (*)(M2C_UNK))vtable[1])(M2C_FIELD(obj, M2C_UNK **, 0x68));
    }
    if (M2C_FIELD(obj, M2C_UNK **, 0x6c)) {
        M2C_UNK *vtable = M2C_FIELD(M2C_FIELD(obj, M2C_UNK **, 0x6c), M2C_UNK *, 0);
        ((void (*)(M2C_UNK))vtable[1])(M2C_FIELD(obj, M2C_UNK **, 0x6c));
    }

    SetOv003SceneState(4);

    MemFree(obj);
    return obj;
}
#pragma opt_strength_reduction reset
/* Release the waypoint panel's sprite group without freeing it: install its class,
 * drop the panel's face sprites and face children, then delete the 13 label handles
 * the group owns (one per slot plus the trailing label). DestroyWaypointPanelGroup
 * is the freeing twin. */
M2C_UNK **WaypointPanelGroup_Destructor(M2C_UNK **group) {
    M2C_UNK DeleteSpriteObject();
    M2C_UNK DeleteAllFaceChildren();
    M2C_UNK DeleteAllFaceSprites();
    extern M2C_UNK gWaypointPanelGroupVTable;
    register s32 i;
    *group = &gWaypointPanelGroupVTable;
    DeleteAllFaceSprites();
    DeleteAllFaceChildren();
    i = 0;
    do {
        if (group[i + 0x11] != 0) {
            DeleteSpriteObject();
        }
        i += 1;
    } while (i < 0xD);
    
    return group;
}

/* Releases the battle-setup record without freeing it: re-apply its class, delete
 * the unit sprites it owns and destroy its four player-setup entries; the record
 * is left cleared for reuse.  DestroyBattleSetup is the freeing twin. */
M2C_UNK **ShutdownBattleSetup(M2C_UNK **setup) {
    M2C_UNK DeleteSpriteObject();
    M2C_UNK DestroyArray(void *, M2C_UNK, M2C_UNK, M2C_UNK *);
    extern M2C_UNK data_ov003_0220fb18;
    extern M2C_UNK Ov003OptionValue_Destructor;
    u8 i;
    *setup = &data_ov003_0220fb18;
    i = 0;
    do {
        if (M2C_FIELD(((s32)setup + (i * 4)), s32 *, BATTLE_SETUP_SPRITES) != 0) {
            DeleteSpriteObject();
        }
        i += 1;
    } while ((u32)i < BATTLE_SETUP_SPRITE_COUNT);
    DestroyArray((u8 *)setup + BATTLE_SETUP_PLAYERS, BATTLE_SETUP_PLAYER_COUNT, BATTLE_SETUP_PLAYER_LEN, &Ov003OptionValue_Destructor);
    return setup;
}

/* Non-deleting destructor of the battle scene's CO panel record (slot 0 of
 * gBattlePanelVTable): its class has nothing to tear down.  BattlePanel_Delete is
 * its deleting twin. */
void BattlePanel_Destroy(void) {

}

/* Deleting destructor of a bounded option-value record (Ov003OptionValue):
 * free the record and return it.  Its non-freeing twin is
 * Ov003OptionValue_Destructor. */
s32 DestroyOv003OptionValue(s32 value) {
    M2C_UNK MemFree();
    MemFree(value);
    return value;
}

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

