/* Split from ov003_02200EE4.c; original range 0x02201C78–0x02201E88. */
#include "common.h"
#include "ov003_scene.h"
s32 SetSceneLayerOverrideMain();
s32 SetSceneLayerOverrideSub();
void *CreateScrollingTextSprite();
s32 SetSpriteActorTileRow();
s32 SetSpriteActorPaletteRow();
s32 CreateMainWallpaperSprite();
s32 Apply3DSpriteBanks();
s32 Reset3DSpriteBankDisplay();
s32 SetSpriteTweenValue();
s32 func_ov003_02201e88();
void *CreateFrameBorderSprite();
s32 LoadFrameBorderSpritePattern();
s32 SetSpriteActorPositionAndSize();
s32 Sync3DSpriteToTarget();
s32 SetFrameActorHighlight();
s32 Ov003_SetSetupPanelState();
s32 Ov003_PlaceSetupCursor();
s32 Ov003_UpdateSelectedEntryText();
s32 Ov003_SetLabelBaseTile();
s32 Ov003_SetLabelGlyphTileStep();
s32 Ov003_SetLabelGlyphWidth();
s32 Ov003_SetLabelGlyphPalette();
s32 Ov003_SetLabelGlyphAdvance();
s32 SetTextSpriteValue();
s32 Ov003_SetLabelGlyphPriority();
s32 Ov003_SetLabelGlyphDesc();
s32 func_ov003_022023cc();
s32 SetFileDirectory();
s32 Clear3DSpriteLayer();
void *LoadFileToBuffer();
void *GetLocalizedFileName();
s32 LoadGraphicsBlock();
s32 HeapFreeBlock();
s32 LoadFileToSpriteBuffer();
s32 SetTileRectPalette();
s32 Mark3DSpriteLayerDirty();
s32 LoadDecompressedFileTo();
s32 LoadSetupSpriteImage();
s32 LoadSpritePalette();
s32 Ov003_LoadPlayerSelectBg();
s32 GetCurrentMapPlayerCountVeneer();
s32 Clear3DSpriteLayerVram();
s32 Modulo();
s32 Ov003_PixelXToTileX();
s32 GetWaypointSlotOffsetX();
s32 GetPlayerCoId();
s32 ClearTileRect();
s32 LoadFaceTexture();
s32 FillFaceTileMap();
s32 LoadFacePalette();
s32 LoadSpriteImage();
u8 Ov003_IsSetupPlayerSelectLayout(void *);
u8 Ov003_IsSetupWallpaperLayout(void *);
void func_ov003_0220153c(s32,s32,s32,s32,u8);
void func_ov003_02201620(void *,s32);
void CreatePanelSprites(void *,s32);
void Hide3DSprite(void *);
extern u8 data_ov003_02210456[];
extern u8 data_ov003_02210454[];
extern u8 data_ov003_02210458[];
extern u8 data_ov003_0221045a[];
extern u8 data_ov003_0221045c[];
extern u8 data_ov003_02210472[];
extern u8 data_ov003_02210900[];
extern u8 data_ov003_02210908[];
extern u8 data_ov003_02210918[];
extern u8 data_ov003_0221092c[];
extern u8 data_ov003_02210934[];
extern u8 data_ov003_02210948[];
extern u8 data_ov003_02210958[];
extern u8 data_ov003_02210970[];
extern u8 data_ov003_02210980[];
extern u8 data_ov003_02210990[];
extern u8 data_ov003_022109a4[];
extern u8 data_ov003_022109ac[];
extern u8 data_ov003_022109b4[];
extern u16 *g3DSpriteEngineSub,*g3DSpriteEngineMain;
extern u16 **gCur3DSpriteEngine;

#pragma opt_common_subs off
#pragma opt_propagation off
void func_ov003_02200ee4(void *p);
/* Whether the battle-setup scene object was built with the player-select layout:
 * the low six bits of its +0x3A flags select the layout (OV003_SETUP_LAYOUT_*). */
u8 Ov003_IsSetupPlayerSelectLayout(void *scene);

/* Whether the battle-setup scene object was built with the wallpaper layout:
 * the low six bits of its +0x3A flags select the layout. */
u8 Ov003_IsSetupWallpaperLayout(void *scene);

/* Set bits 4-8 of the word pointed to by *gCur3DSpriteEngine from five boolean flags. */
void func_ov003_0220153c(s32 flag0, s32 flag1, s32 flag2, s32 flag3, u8 flag4);

void func_ov003_02201620(void *arg0, s32 arg1);

#pragma push
#pragma opt_propagation on
/* Creates the versus-setup panel's two backdrop sprites and the eight pairs of
 * slot sprites (selection frame and icon) on the screen's sprite list. */
void CreatePanelSprites(void *panel, s32 screen) {
    void *SpriteCellListSetCellRect(void *, s32, s16, s16, s32, s32);
    void Hide3DSprite(void *);
    void Set3DSpriteSlideTargetAndStart(void *, s32, s32, s32, s32);
    void InitUnitSprite(void *, s32, s32, s32, s32);
    u16 GetUnitSpriteWidth(void *);
    u16 GetUnitSpriteHeight(void *);
    void *CreateUnitSprite(s32);
    void *sprite;
    s16 spriteY;
    s16 spriteX;
    u16 width;
    s32 height;
    s32 hasFrame;
    void *sprite2;
    s16 spriteY2;
    s16 spriteX2;
    u16 width2;
    s32 height2;
    s32 hasFrame2;
    s32 constZeroA;
    s32 constLayer;
    s32 constTile;
    s32 constStyle;
    s32 constZeroB;
    u8 slot;
    void *slotBase;
    void *newSprite;

    M2C_FIELD(panel, void **, 0) = CreateUnitSprite(screen);
    InitUnitSprite(M2C_FIELD(panel, void **, 0), 2, 0x14C, 3, 1);
    sprite = M2C_FIELD(panel, void **, 0);
    Set3DSpriteSlideTargetAndStart(sprite, 0xE0, 0xA0, 0xE0, 0xC0);
    if (M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0) {
        hasFrame = 1;
    } else {
        hasFrame = 0;
    }
    if (hasFrame & 0xFF) {
        spriteY = M2C_FIELD(sprite, s16 *, 0x52);
        spriteX = M2C_FIELD(sprite, s16 *, 0x50);
        width = GetUnitSpriteWidth(sprite);
        height = GetUnitSpriteHeight(sprite);
        SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, spriteX, spriteY,
                      (s32)((u32)width << 16 >> 16), (s32)((u32)height << 16 >> 16));
    }
    Hide3DSprite(M2C_FIELD(panel, void **, 0));
    M2C_FIELD(panel, void **, 4) = CreateUnitSprite(screen);
    InitUnitSprite(M2C_FIELD(panel, void **, 4), 0x20, 0x140, 3, 0);
    sprite2 = M2C_FIELD(panel, void **, 4);
    Set3DSpriteSlideTargetAndStart(sprite2, 0x70, 0xA4, 0x70, 0xC0);
    if (M2C_FIELD(M2C_FIELD(sprite2, void **, 0x64), u8 *, 0x12) != 0) {
        hasFrame2 = 1;
    } else {
        hasFrame2 = 0;
    }
    if (hasFrame2 & 0xFF) {
        spriteY2 = M2C_FIELD(sprite2, s16 *, 0x52);
        spriteX2 = M2C_FIELD(sprite2, s16 *, 0x50);
        width2 = GetUnitSpriteWidth(sprite2);
        height2 = GetUnitSpriteHeight(sprite2);
        SpriteCellListSetCellRect(M2C_FIELD(sprite2, void **, 0x64), 1, spriteX2, spriteY2,
                      (s32)((u32)width2 << 16 >> 16), (s32)((u32)height2 << 16 >> 16));
    }
    Hide3DSprite(M2C_FIELD(panel, void **, 4));

    slot = 0;
    constZeroB = slot;
    constStyle = 8;
    constTile = 0x15C;
    constLayer = 3;
    constZeroA = slot;
    do {
        newSprite = CreateUnitSprite(screen);
        slotBase = (void *)((u8 *)panel + (slot * 4));
        M2C_FIELD((u8 *)panel + slot * 4, void **, 8) = newSprite;
        InitUnitSprite(M2C_FIELD((u8 *)panel + slot * 4, void **, 8), constStyle, constTile, constLayer, constZeroB);
        Hide3DSprite(M2C_FIELD((u8 *)panel + slot * 4, void **, 8));
        newSprite = CreateUnitSprite(screen);
        M2C_FIELD((u8 *)panel + slot * 4, void **, 0x28) = newSprite;
        InitUnitSprite(M2C_FIELD((u8 *)panel + slot * 4, void **, 0x28), 9, 0x164, 3, constZeroA);
        Hide3DSprite(M2C_FIELD((u8 *)panel + slot * 4, void **, 0x28));
        slot += 1;
    } while ((u32)slot < 8U);
}
#pragma pop
