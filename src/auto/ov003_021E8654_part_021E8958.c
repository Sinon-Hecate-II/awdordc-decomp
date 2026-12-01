/* Split from ov003_021E8654.c; original range 0x021E8958–0x021E8F80. */
#include "common.h"
#include "ov003_menu.h"
#include "waypoint_panel.h"

extern u16 data_ov003_0220f890;
extern u16 data_ov003_0220f892;
extern u16 data_ov003_0220f88e;
extern u16 data_ov003_0220f88c;
extern u16 data_ov003_0220f894;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineSub;
extern void *g3DSpriteEngineMain;
extern u8 data_ov003_0220fb84[];
extern u8 data_ov003_0220fb8c[];
extern u8 data_ov003_0220fb94[];
extern u8 data_ov003_0220fbac[];
extern u8 data_ov003_0220fbc0[];
extern u8 data_ov003_0220fbd0[];
extern u8 data_ov003_0220fbe4[];
extern u8 data_ov003_0220fbec[];
extern u8 data_ov003_0220fc00[];
extern u8 data_ov003_0220fc1c[];
extern u8 data_ov003_0220fc30[];
extern u8 data_ov003_0220fc38[];
extern u8 data_ov003_0220fc50[];
extern u8 data_ov003_0220fc60[];

/* Advances an options-menu counter by delta: the new value is kept when it lands
   in [minimum,maximum] (compared as 16-bit) or when force is set, otherwise the
   counter moves to the bound it overshot; afterwards the value either wraps
   around the range (when the wrap flag is set) or clamps into it. */
void StepCounter(OptionCounter *p, s32 delta, s32 force);

/* Set a sprite actor's position on its screen. */
void SetSpriteActorPosition(void *sprite, s16 x, s16 y);

/* Animate the ov003 waypoint list's 26 slot sprites and latch, for this frame,
 * the slot whose owner reports a click (WAYPOINT_LIST_CLICKED) and the slot
 * showing its base frame advanced by one, i.e. mid press (WAYPOINT_LIST_PRESSED). */
void Ov003_UpdateWaypointSlotButtons(void *list);

/* Whether a menu sprite reads as clicked this frame: its owner's press flag
 * (+0x0B) is set, or the sprite shows its alternate (pressed) frame and the
 * owner's alternate press flag (+0x0C) is set. */
u8 MenuSpriteIsClicked(void *sprite);

/* Tell the peers that this player opened the waypoint panel: take the shared
 * panel packet, raise its "opened" word and send it back out. */
void SendWaypointPanelOpened(void);

/* Reply to the waypoint panel's close: receive the shared 0x24-byte panel
 * packet, set its word 1 (the panel-closed flag) and send the packet back. */
void SendWaypointPanelClosed(void);

void func_ov003_021e8958(void *arg0) {
    void SetWaypointPanelTwoPlayer(void *, s32);
    void func_ov003_021e8f98(void *, s32);
    s32 GetCurrentMapPlayerCount(void *);
    void SetSceneLayerOverrideMain(s32, void *);
    void SetSceneLayerOverrideSub(s32, void *);
    void Apply3DSpriteBanks(void);
    void func_ov003_021e771c(void *, void *);
    void CreateWaypointPanelSprites(void *, void *);
    void *CreateFrameBorderSprite(void *);
    void LoadFrameBorderSpritePattern(void *, s32, s32);
    void SetSpriteActorPositionAndSize(void *, s32, s32, s32, s32);
    void Sync3DSpriteToTarget(void *);
    void SetFrameActorHighlight(void *, s32);
    void ClearFrameActorPulse(void *);
    s32 Hide3DSprite(void *);
    void *CreateScrollingTextSprite(void *);
    void SetSpriteActorTileRow(void *, s32);
    void SetSpriteActorPaletteRow(void *, s32);
    s32 IsMapListCategory3(void);
    void *CreateTimerDisplay(void *);
    void SetTimerDisplayGraphics(void *, s32, s32);
    void SetTimerDisplayTicks(void *, s32);
    s32 GetSceneEntryOffset(void);
    void SetSpriteTweenValue(void *, s32);
    s32 IsLinkSessionActive(void);
    void *GetLocalNetworkPlayerRecord(void);
    void SetWaypointPanelMode(void *, s32);
    s32 IsWaypointPanelNotTwoPlayer(void *);
    void SetWaypointPanelState(void *, s32);
    void PlaceWaypointPanelCursor(void *);
    s32 GetWaypointSlotIndex(void *);
    s32 GetWaypointOption(void *);
    void InitWaypointOptionState(void *, s32, s32);
    void func_ov003_021e9eb4(void *);
    void DrawWaypointOption(void *);
    void SetFileDirectory(void *);
    void Clear3DSpriteLayer(s32);
    s32 GetWaypointSlotCount(void *);
    void Ov003_LoadPlayerSelectBg(s32, s32, s32);
    void Mark3DSpriteLayerDirty(s32);
    void LoadFaceTexture(s32, s32, s32);
    void LoadFaceTextureAndPalette(s32, s32, s32);
    void LoadSpriteImage(s32, s32, s32);
    void LoadSpritePalette(s32, s32, s32);
    void *GetLocalizedFileName(void *);
    void *LoadFileToBuffer(void *, s32);
    void LoadGraphicsBlock(void *, s32);
    void HeapFreeBlock(void *);
    void LoadDecompressedFileTo(void *, s32);
    void LoadFileToSpriteBuffer(void *, s32, s32);
    void Reset3DSpriteBankDisplay(void);
    void SetTileRectPalette(s32, s32, s32, s32);
    void LoadScenePanelPalette(s32);
    s32 t1;
    s32 t2;
    s32 v;
    s32 t3;
    void *p;
    u8 i;
    u8 *h;

    if (GetCurrentMapPlayerCount(arg0) == 2) SetWaypointPanelTwoPlayer(arg0, 1);
    SetSceneLayerOverrideMain(3, &data_ov003_0220f890);
    SetSceneLayerOverrideMain(0, &data_ov003_0220f892);
    SetSceneLayerOverrideMain(1, &data_ov003_0220f88e);
    SetSceneLayerOverrideSub(0, &data_ov003_0220f88c);
    SetSceneLayerOverrideSub(3, &data_ov003_0220f894);
    Apply3DSpriteBanks();
    func_ov003_021e771c(M2C_FIELD(arg0, void **, 0x6c), arg0);
    func_ov003_021e8f98(M2C_FIELD(arg0, void **, 0x64), arg0);
    CreateWaypointPanelSprites(M2C_FIELD(arg0, void **, 0x68), arg0);
    M2C_FIELD(arg0, void **, 0x58) = CreateFrameBorderSprite(arg0);
    LoadFrameBorderSpritePattern(M2C_FIELD(arg0, void **, 0x58), 0xb000, 0xa);
    SetSpriteActorPositionAndSize(M2C_FIELD(arg0, void **, 0x58), 0xa, 0x10, 0x38, 0x38);
    Sync3DSpriteToTarget(M2C_FIELD(arg0, void **, 0x58));
    SetFrameActorHighlight(M2C_FIELD(arg0, void **, 0x58), 1);
    Hide3DSprite(M2C_FIELD(arg0, void **, 0x58));
    M2C_FIELD(arg0, void **, 0x5c) = CreateFrameBorderSprite(arg0);
    LoadFrameBorderSpritePattern(M2C_FIELD(arg0, void **, 0x5c), 0xb400, 0xa);
    SetSpriteActorPositionAndSize(M2C_FIELD(arg0, void **, 0x5c), 0x38, 0x10, 0x38, 0x38);
    Sync3DSpriteToTarget(M2C_FIELD(arg0, void **, 0x5c));
    SetFrameActorHighlight(M2C_FIELD(arg0, void **, 0x5c), 1);
    ClearFrameActorPulse(M2C_FIELD(arg0, void **, 0x5c));
    Hide3DSprite(M2C_FIELD(arg0, void **, 0x5c));
    t1 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    M2C_FIELD(arg0, void **, 0x54) = CreateScrollingTextSprite(arg0);
    SetSpriteActorTileRow(M2C_FIELD(arg0, void **, 0x54), 0x180);
    SetSpriteActorPaletteRow(M2C_FIELD(arg0, void **, 0x54), 7);
    Hide3DSprite(M2C_FIELD(arg0, void **, 0x54));
    gCur3DSpriteEngine = t1;
    if (IsMapListCategory3()) {
        t2 = gCur3DSpriteEngine;
        gCur3DSpriteEngine = g3DSpriteEngineMain;
        M2C_FIELD(arg0, void **, 0x60) = CreateTimerDisplay(arg0);
        SetTimerDisplayGraphics(M2C_FIELD(arg0, void **, 0x60), 0xd400, 0xb);
        SetTimerDisplayTicks(M2C_FIELD(arg0, void **, 0x60), 0x708);
        SetSpriteActorPosition(M2C_FIELD(arg0, void **, 0x60), 0, 0xb6);
        gCur3DSpriteEngine = t2;
    }
    v = GetSceneEntryOffset();
    SetSpriteTweenValue(M2C_FIELD(arg0, s32 *, 0x48), v);
    SetSpriteTweenValue(M2C_FIELD(arg0, s32 *, 0x50), v);
    SetSpriteTweenValue(M2C_FIELD(arg0, s32 *, 0x4c), 0xc0);
    if (IsLinkSessionActive()) {
        p = GetLocalNetworkPlayerRecord();
        if (p == 0) return;
        SetWaypointPanelMode(arg0, M2C_FIELD(p, u8 *, 8));
    } else if (IsWaypointPanelNotTwoPlayer(arg0) && v == (s32) 0xFFFFFF00) {
        SetWaypointPanelMode(arg0, 1);
    } else {
        SetWaypointPanelMode(arg0, 0);
    }
    SetWaypointPanelState(arg0, 0);
    PlaceWaypointPanelCursor(arg0);
    Sync3DSpriteToTarget(M2C_FIELD(arg0, void **, 0x58));
    Sync3DSpriteToTarget(M2C_FIELD(arg0, void **, 0x5c));
    {
        s32 a = GetWaypointSlotIndex(M2C_FIELD(arg0, void **, 0x6c));
        s32 b = GetWaypointOption(M2C_FIELD(arg0, void **, 0x6c));
        InitWaypointOptionState(M2C_FIELD(arg0, s32 *, 0x40), a, b);
    }
    func_ov003_021e9eb4(arg0);
    DrawWaypointOption(arg0);
    t3 = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    SetFileDirectory(data_ov003_0220fb84);
    Clear3DSpriteLayer(3);
    Ov003_LoadPlayerSelectBg(3, 0, GetWaypointSlotCount(arg0) & 0xff);
    Mark3DSpriteLayerDirty(3);
    for (i = 0; i < 12; i++) LoadFaceTexture(i + 1, 1, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xc) + (((i << 7) + 2) << 5));
    for (i = 0; i < 13; i++) LoadFaceTextureAndPalette(i, ((i << 4) + 0x1f0) << 5, 7);
    LoadSpriteImage(4, 0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0x3400);
    LoadSpritePalette(5, 0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x30) + 0x2c0);
    SetFileDirectory(data_ov003_0220fb8c);
    h = LoadFileToBuffer(GetLocalizedFileName(data_ov003_0220fb94), 1);
    LoadGraphicsBlock(h + 0x254, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xa400);
    LoadGraphicsBlock(h + 0x460, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xa800);
    LoadGraphicsBlock(h + 0x568, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xac00);
    LoadGraphicsBlock(h + 0x164, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xb800);
    LoadGraphicsBlock(h + 0x92c, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xc000);
    LoadGraphicsBlock(h + 0x67c, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xc400);
    LoadGraphicsBlock(h + 0x9c8, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xd000);
    HeapFreeBlock(h);
    h = LoadFileToBuffer(GetLocalizedFileName(data_ov003_0220fbac), 1);
    LoadGraphicsBlock(h + 0x92c, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xcc00);
    HeapFreeBlock(h);
    LoadDecompressedFileTo(data_ov003_0220fbc0, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0xbc00);
    LoadFileToSpriteBuffer(data_ov003_0220fbd0, 0x300, 0x40);
    Reset3DSpriteBankDisplay();
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    SetFileDirectory(data_ov003_0220fbe4);
    Clear3DSpriteLayer(0);
    LoadDecompressedFileTo(GetLocalizedFileName(data_ov003_0220fbec), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0xc));
    LoadDecompressedFileTo(GetLocalizedFileName(data_ov003_0220fc00), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20));
    LoadFileToSpriteBuffer(data_ov003_0220fc1c, 0, 0x20);
    SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x20), 0x20, 0x20, 0);
    Mark3DSpriteLayerDirty(0);
    LoadScenePanelPalette(2);
    SetFileDirectory(data_ov003_0220fc30);
    h = LoadFileToBuffer(GetLocalizedFileName(data_ov003_0220fc38), 1);
    LoadGraphicsBlock(h, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0x2800);
    HeapFreeBlock(h);
    LoadDecompressedFileTo(data_ov003_0220fc50, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1c) + 0x2c00);
    LoadFileToSpriteBuffer(data_ov003_0220fc60, 0x2c0, 0x20);
    Reset3DSpriteBankDisplay();
    gCur3DSpriteEngine = t3;
}

/* Set the waypoint panel's two-player flag (bit 0 of the packed panel flags)
 * for a map that has two players. */
void SetWaypointPanelTwoPlayer(void *panel, s32 twoPlayer);

#pragma opt_common_subs off
#pragma opt_propagation on
void func_ov003_021e8f98(void *arg0, M2C_UNK arg1);
#pragma opt_common_subs reset
#pragma opt_propagation reset
