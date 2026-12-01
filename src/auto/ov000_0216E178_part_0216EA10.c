/* Split from ov000_0216E178.c; original range 0x0216EA10–0x0216ECC8. */
#include "common.h"
#include "sound.h"
#include "battle_map.h"
#include "battle_map.h"
#include "battle_map.h"
typedef struct MenuDisplayConfig { u16 fields[6]; } MenuDisplayConfig;

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void func_ov000_0216e178(void *arg0);
#pragma opt_strength_reduction reset
#pragma opt_instruction_scheduling reset
// Tail-call thunk: build the army info window's per-player slots.
/* Entry thunk that forwards to the army information player-slot constructor. */
void ArmyInfo_CreatePlayerSlotsEntry(void) {
    M2C_UNK ArmyInfo_CreatePlayerSlots();
    ArmyInfo_CreatePlayerSlots();
}

/* Handles up/down/LR input while a unit list menu is open. */
void func_ov000_0216ea1c(void) {
    extern u16 *gKeyState;
    extern s32 gArmyInfoState;
    M2C_UNK PlaySoundEffect(s32);
    void ArmyInfo_SelectPlayer(s32);
    void ArmyInfo_ApplySelection(void);
    void ArmyInfo_RedrawContents(void);
    void ArmyInfo_BeginClose(void);
    u16 keys = gKeyState[0];
    if (keys & 2) { ArmyInfo_BeginClose(); return; }
    if (gKeyState[1] & 0x10) {
        if (M2C_FIELD(gArmyInfoState, u8 *, 0xd) == M2C_FIELD(gArmyInfoState, u8 *, 0xc) - 1) {
            if (keys & 0x10) { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(0); ArmyInfo_ApplySelection(); }
        } else { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(M2C_FIELD(gArmyInfoState, u8 *, 0xd) + 1); ArmyInfo_ApplySelection(); }
    }
    if (gKeyState[1] & 0x20) {
        if (M2C_FIELD(gArmyInfoState, u8 *, 0xd) == 0) {
            if (gKeyState[0] & 0x20) { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(M2C_FIELD(gArmyInfoState, u8 *, 0xc) - 1); ArmyInfo_ApplySelection(); }
        } else { PlaySoundEffect(0x10019); ArmyInfo_SelectPlayer(M2C_FIELD(gArmyInfoState, u8 *, 0xd) - 1); ArmyInfo_ApplySelection(); }
    }
    if ((gKeyState[0] & 0x100) || (gKeyState[0] & 0x200)) {
        PlaySoundEffect(0x10020);
        M2C_FIELD(gArmyInfoState, u8 *, 0x10)++;
        M2C_FIELD(gArmyInfoState, u8 *, 0x10) &= 1;
        ArmyInfo_RedrawContents();
    }
}

/* Close the army info window: free its state block (gArmyInfoState) and delete
 * the text sprites it was drawn with. */
void ArmyInfo_Close(void) {
    M2C_UNK DeleteTextLineSprites();
    M2C_UNK HeapFreeBlock();
    extern s32 gArmyInfoState;
    if (gArmyInfoState != 0) {
        HeapFreeBlock();
        gArmyInfoState = 0;
    }
    DeleteTextLineSprites();
}

/* Leave the army info screen: play the back sound, lock and close the active
 * sprite slots, then start the screen's teardown script. */
void ArmyInfo_BeginClose(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK LockInactiveSpriteSlots();
    M2C_UNK CloseAllActiveSpriteSlots();
    extern M2C_UNK gArmyInfoCloseScript;
    PlaySoundEffect(SOUND_MENU_BACK);
    LockInactiveSpriteSlots();
    CloseAllActiveSpriteSlots();
    CreateSpriteFromClass(&gArmyInfoCloseScript, 7);
}

/* Open the army info screen for the player the map view belongs to: create the
 * screen entity in `layer` and set it to that player, sub-state 0. */
void ArmyInfo_OpenScreen(M2C_UNK layer) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    extern void **gCurrentMap;
    extern M2C_UNK gArmyInfoScreenClass;
    void *screen;

    screen = CreateSpriteObject(&gArmyInfoScreenClass, layer);
    if (screen == NULL) {
        return;
    }
    M2C_FIELD(screen, u16 *, 0x6C) = (u16) M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER);
    M2C_FIELD(screen, s16 *, 0x6E) = 0;
}

#pragma opt_lifetimes off
/* Clears the army info screen's 64-entry unit order list and counts how many of
 * the current player's unit slots hold a unit. */
s32 CountCurrentPlayerUnits(void) {
extern u8 *gUnitListRows[2];
extern void **gCurrentMap;
extern u16 gPlayerUnitIdBase[];
s32 j,i,count;
u8 zero=0;
void *base;
u8 (*units)[MAP_UNIT_STRIDE];
u16 firstId;
for(j=0;j<64;j++)gUnitListRows[1][j]=zero;
count=zero;
base=*gCurrentMap;
firstId=gPlayerUnitIdBase[M2C_FIELD(base,u16 *,MAP_CURRENT_PLAYER)];
for(i=firstId+1;i<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+MAP_UNIT_GROUP_SCAN;i++){
units=base+MAP_UNIT_RECORDS;
if((u32)(units[i][MAP_UNIT_KIND]<<26)>>26)count++;
}
return count;
}
#pragma opt_lifetimes reset
