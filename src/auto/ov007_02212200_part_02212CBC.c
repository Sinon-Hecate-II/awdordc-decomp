/* Split from ov007_02212200.c; original range 0x02212CBC–0x02212DCC. */
#include "common.h"

#pragma opt_strength_reduction off
void func_ov007_02212200(M2C_UNK arg0);
#pragma opt_strength_reduction on
/* Class-script action thunk: delete the map editor's unit sprites. */
void DeleteUnitSpritesEntry(void) {
    M2C_UNK DeleteUnitSprites();
    DeleteUnitSprites();
}

void func_ov007_02212cc8(M2C_UNK arg0) {
    M2C_UNK GotoSpriteAnimationLabel(M2C_UNK, M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    s32 GetMapViewHoldCount(void);
    M2C_UNK SetMapEditorTool(s32);
    s32 GetMapEditorTool(void);
    M2C_UNK func_ov007_02212dcc(void);
    extern u16 *gKeyState;
    s32 initialTimer;

    initialTimer = GetMapEditorTool();
    if (*gKeyState & 1) {
        SetMapEditorTool(0);
    }
    if (*gKeyState & 2) {
        SetMapEditorTool(1);
    }
    if (*gKeyState & 0x400) {
        SetMapEditorTool(2);
    }
    if (*gKeyState & 0x800) {
        SetMapEditorTool(3);
    }
    if (*gKeyState & 0xC0B) {
        func_ov007_02212dcc();
    }
    if (initialTimer != GetMapEditorTool()) {
        PlaySoundEffect(0x10011);
    }
    if (GetMapViewHoldCount() == 0) {
        return;
    }
    GotoSpriteAnimationLabel(arg0, 1);
}

/* Spawn the map editor's palette button screen, whose class builds and animates
 * the button sprites. */
void MapEditor_SpawnButtonScreen(void) {
    M2C_UNK CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gMapEditorButtonScreenClass;
    CreateSpriteFromClass(&gMapEditorButtonScreenClass, 7);
}

/* Free the map editor's palette button screen: delete every sprite object of
 * its class (the button sprites MapEditor_SpawnButtonScreen created). */
void MapEditor_DeleteButtonScreen(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gMapEditorButtonScreenClass;
    DeleteSpriteObjectsOfClass(&gMapEditorButtonScreenClass);
}

M2C_UNK func_ov007_02212dcc(void);

