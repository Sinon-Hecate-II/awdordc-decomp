/* Split from ov005_0221D818.c; original range 0x0221E1B8–0x0221E5A0. */
#include "common.h"
#include "ds3dsprite.h"
#define RESULT_ATTR(tile, palette) ((u16)((((tile) >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023) | (palette)))

#pragma opt_peephole off
M2C_UNK DrawResultsMapOverview(M2C_UNK arg0);
#pragma opt_peephole reset
/* Class-script action thunk: forward the results screen object in r0 to ResultsScreenAnimate. */
void ResultsScreenAnimateEntry(M2C_UNK screen) {
    void ResultsScreenAnimate(M2C_UNK);
    ResultsScreenAnimate(screen);
}

/* Class-script action thunk: forward the results map object in r0 to InitResultsMapPlayerList. */
void InitResultsMapPlayerListEntry(void *map) {
    void InitResultsMapPlayerList(void *);
    InitResultsMapPlayerList(map);
}

/* Class-script action thunk: forward the results map overview in r0 to its per-frame update. */
void UpdateResultsMapOverviewEntry(void *overview) {
    void UpdateResultsMapOverview(void *);
    UpdateResultsMapOverview(overview);
}

/* Class-script action thunk: forward the results-map sprite in r0 to DetachSpriteFromParent. */
void DetachSpriteFromParentEntry3(void *sprite) {
    void DetachSpriteFromParent(void *);
    DetachSpriteFromParent(sprite);
}

/* Class-script action thunk: forward the results map overview in r0 to DrawResultsMapOverview. */
void DrawResultsMapOverviewEntry(M2C_UNK overview) {
    M2C_UNK DrawResultsMapOverview(M2C_UNK);
    DrawResultsMapOverview(overview);
}

/* Enter the results screen: suppress the message box, move the voice-chat widget
 * out of the way and set up the results screen's graphics. */
void Ov005EnterResultsScreen(M2C_UNK parent) {
    M2C_UNK MoveVoiceChatWidgetForMessageBox();
    M2C_UNK SetMessageBoxState(M2C_UNK);
    M2C_UNK InitResultsScreenGraphics(M2C_UNK);
    SetMessageBoxState(MESSAGE_BOX_STATE_SUPPRESSED);
    MoveVoiceChatWidgetForMessageBox();
    InitResultsScreenGraphics(parent);
}

/* Leave the ov005 results screen: delete its unit and text sprites, then clear
 * the message-box suppression and put the voice-chat widget back in place. */
void Ov005LeaveResultsScreen(void) {
    M2C_UNK ClearMessageBoxState();
    M2C_UNK RestoreVoiceChatWidgetPosition();

    DeleteUnitSprites();
    DeleteTextSprites();
    ClearMessageBoxState();
    RestoreVoiceChatWidgetPosition();
}

#pragma opt_strength_reduction off
/* Creates the results medal sprites on both screens and seeds the surrounding effects. */
void func_ov005_0221e22c(M2C_UNK parent) {
    s32 DidPlayerWin(void);
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    M2C_UNK SetFileDirectory(M2C_UNK *);
    void *CreateScriptedSpriteFromFile(M2C_UNK *, s32, s32, s32, u16, s32, void *);
    void PositionAwardPanelSprites(void *);
    s32 RandomIntRange(s32, s32);
    void SpawnResultSpark(s32, s32, s32);
    extern M2C_UNK data_ov005_02220db8, gAwardVtbl, data_ov005_02220a4c, data_ov005_02220a78;
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub, *g3DSpriteEngineMain;
    extern u16 gMapConfig;
    extern u8 gCoState[];
    void *medalDisplay, *savedEngine;
    s32 i, x, y, isOtherMode;

    if (!DidPlayerWin()) return;
    medalDisplay = CreateSpriteObject(&data_ov005_02220db8, parent);
    if (medalDisplay) {
        M2C_FIELD(medalDisplay, void **, 0) = &gAwardVtbl;
        M2C_FIELD(medalDisplay, u8 *, 0x44) = 0;
        M2C_FIELD(medalDisplay, u8 *, 0x45) = 0;
        M2C_FIELD(medalDisplay, u8 *, 0x46) = 0;
        M2C_FIELD(medalDisplay, u8 *, 0x47) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x48) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x4a) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x4c) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x4e) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x50) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x52) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x54) = 0;
        M2C_FIELD(medalDisplay, u16 *, 0x56) = 0;
        M2C_FIELD(medalDisplay, s32 *, 0x40) = 0;
        M2C_FIELD(medalDisplay, s32 *, 0x3c) = 432;
        SetFileDirectory(&data_ov005_02220a4c);
        savedEngine = gCur3DSpriteEngine;
        for (i = 0; i < 2; i++) {
            gCur3DSpriteEngine = i == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
            M2C_FIELD(medalDisplay + i * 4, void **, 0x34) = CreateScriptedSpriteFromFile(&data_ov005_02220a78, 0, 0, 0, (u16)(0xa000 | ((472 >> ((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u16 *, 0) << 17) >> 30)) & 1023)), 0, medalDisplay);
        }
        gCur3DSpriteEngine = savedEngine;
        PositionAwardPanelSprites(medalDisplay);
    }
    if (((u32)(gMapConfig << 29) >> 29) != 1) isOtherMode = 1;
    else isOtherMode = 0;
    if ((isOtherMode & 255) && gCoState[3] != 4) return;
    for (i = 0; i < 8; i++) {
        x = RandomIntRange(-48, -16);
        y = RandomIntRange(288, 352);
        SpawnResultSpark(x, y, RandomIntRange(0, 3));
    }
    for (i = 0; i < 16; i++) {
        x = RandomIntRange(-32, 128);
        y = RandomIntRange(400, 432);
        SpawnResultSpark(x, y, RandomIntRange(0, 3));
    }
}
/* Initializes ov005's scene state when the system is ready and the global mode is not state 1. */
void func_ov005_0221e468(M2C_UNK arg0) {
    M2C_UNK OffsetTileIndices(s32, M2C_UNK, M2C_UNK);
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK OpenNarcArchive();
    M2C_UNK CloseNarcArchive();
    M2C_UNK LoadNarcFileDecompressed(s32, s32);
    M2C_UNK Set3DSpriteLayerSize(M2C_UNK, M2C_UNK);
    s32 DidPlayerWin();
    s32 GetLocalizedFileName(M2C_UNK *);
    extern u16 gMapConfig;
    extern void *g3DSpriteEngineMain;
    extern void *gCur3DSpriteEngine;
    extern M2C_UNK data_ov005_02220a2c;
    extern M2C_UNK data_ov005_02220a90;
    extern M2C_UNK data_ov005_02220bf0;
    extern M2C_UNK data_ov005_02220e30;
    extern M2C_UNK data_ov005_02220ebc;
    extern M2C_UNK data_ov005_02220f7c;
    s32 flag;
    void *result;
    void *savedPtr;

    if (DidPlayerWin() == 0) {
        return;
    }
    if (((u32) (gMapConfig << 0x1D) >> 0x1D) != 1) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (!(flag & 0xFF)) {
        return;
    }
    result = CreateSpriteObject(&data_ov005_02220bf0, arg0);
    if (result == NULL) {
        return;
    }
    M2C_FIELD(result, M2C_UNK **, 0) = &data_ov005_02220f7c;
    SetFileDirectory(&data_ov005_02220a2c);
    savedPtr = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    Set3DSpriteLayerSize(2, 1);
    Clear3DSpriteLayer(2);
    GetLocalizedFileName(&data_ov005_02220ebc);
    OpenNarcArchive();
    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov005_02220a90), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x14));
    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov005_02220e30), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28));
    CloseNarcArchive();
    OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28), 0x800, 0x2000);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8) (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 4);
    gCur3DSpriteEngine = savedPtr;
    M2C_FIELD(result, s32 *, 0x34) = 0;
    M2C_FIELD(result, s32 *, 0x3C) = 0;
    M2C_FIELD(result, s32 *, 0x40) = 0;
    M2C_FIELD(result, s32 *, 0x44) = 0;
    M2C_FIELD(result, s32 *, 0x38) = -0x100;
}

