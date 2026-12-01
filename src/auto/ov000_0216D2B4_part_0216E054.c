/* Split from ov000_0216D2B4.c; original range 0x0216E054–0x0216E178. */
#include "common.h"
#include "ov000_ui.h"
typedef struct { u8 bytes[6]; } UnitPaletteLookup;
static inline void ArmyInfo_LoadTile(s32 tile, u32 resource, s32 palette) {
 void DrawLocalizedText(s32,s32,s32,u32,s32,s32);
 DrawLocalizedText(3,tile,1,resource,0x1000,palette);
}
static inline void *ArmyInfo_UseEngine(void **current, void *engine) {
 *current=engine;
 return engine;
}
static inline void ArmyInfo_SelectEngine(void *engine) {
 extern void *gCur3DSpriteEngine;
 gCur3DSpriteEngine=engine;
}

#pragma opt_strength_reduction off
#pragma opt_instruction_scheduling off
void func_ov000_0216d2b4(void *arg0);
#pragma opt_instruction_scheduling off
void ArmyInfo_RedrawContents(void);
/* Apply the newly selected player to the army-info window: set the file
 * directory and the selection's sprite slot, redraw the CO face on the main
 * screen, toggle the face page, restart the slide from the left (-1) and redraw
 * the window's contents. */
void ArmyInfo_ApplySelection(void) {
    extern void *gArmyInfoState;
    M2C_UNK SetArmyInfoFileDirectory(void);
    M2C_UNK FocusSpriteSlotById(u8);
    M2C_UNK ArmyInfo_DrawFaceMain(void);
    void ArmyInfo_RedrawContents(void);

    SetArmyInfoFileDirectory();
    FocusSpriteSlotById(M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_SELECTED));
    ArmyInfo_DrawFaceMain();
    M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_FACE_PAGE) = 1 - M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_FACE_PAGE);
    M2C_FIELD(gArmyInfoState, s16 *, ARMY_INFO_SLIDE_STEP) = -1;
    ArmyInfo_RedrawContents();
}

/* Select player `playerIndex` in the army-info window: store the selection and
 * copy that player's CO face id into the sub-screen face field and the main-screen
 * face field. */
void ArmyInfo_SelectPlayer(u8 playerIndex) {
    extern void *gArmyInfoState;
    M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_SELECTED) = playerIndex;
    M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_FACE_SUB) = (u8) M2C_FIELD((gArmyInfoState + M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_SELECTED)), u8 *, ARMY_INFO_FACE_TABLE);
    M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_FACE_MAIN) = (u8) M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_FACE_SUB);
}

/* Switch the army-info window to the player index pointed at (a menu callback
 * argument): when it differs from the current selection, play the cursor sound,
 * select that player and re-apply the window contents. */
void ArmyInfo_SelectPlayerIfChanged(u8 *playerIndex) {
    extern void *gArmyInfoState;
    M2C_UNK PlaySoundEffect(s32);
    void ArmyInfo_ApplySelection(void);

    if (M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_SELECTED) == *playerIndex) return;
    PlaySoundEffect(0x10019);
    ArmyInfo_SelectPlayer(*playerIndex);
    ArmyInfo_ApplySelection();
}

/* Creates one selectable sprite slot per listed player, then focuses the
 * selected player's slot. */
void ArmyInfo_CreatePlayerSlots(void) {
    extern void *gArmyInfoState;
    extern u8 gArmyInfoPlayerSlotDef[];

    void AddSpriteSlot(s32 x, s32 y, void *desc, s32 id);
    void SelectSpriteSlot(s32 index);

    s32 i;
    s32 x;

    i = 0;
    if (i < M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_COUNT)) {
        x = 0x50;
        do {
            AddSpriteSlot(x, 0xA8, gArmyInfoPlayerSlotDef, i);
            i++;
            x += 0x18;
        } while (i < M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_COUNT));
    }
    SelectSpriteSlot(M2C_FIELD(gArmyInfoState, u8 *, ARMY_INFO_SELECTED));
}

