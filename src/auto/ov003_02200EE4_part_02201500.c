/* Split from ov003_02200EE4.c; original range 0x02201500–0x02201620. */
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
u8 Ov003_IsSetupPlayerSelectLayout(void *scene) {
    u8 isPlayerSelect;

    if (((u32) (M2C_FIELD(scene, u8 *, 0x3A) << 0x1A) >> 0x1A) == OV003_SETUP_LAYOUT_PLAYER_SELECT) {
        isPlayerSelect = 1;
    } else {
        isPlayerSelect = 0;
    }
    return isPlayerSelect;
}

/* Whether the battle-setup scene object was built with the wallpaper layout:
 * the low six bits of its +0x3A flags select the layout. */
u8 Ov003_IsSetupWallpaperLayout(void *scene) {
    u8 isWallpaper;

    if (((u32) (M2C_FIELD(scene, u8 *, 0x3A) << 0x1A) >> 0x1A) == OV003_SETUP_LAYOUT_WALLPAPER) {
        isWallpaper = 1;
    } else {
        isWallpaper = 0;
    }
    return isWallpaper;
}

/* Set bits 4-8 of the word pointed to by *gCur3DSpriteEngine from five boolean flags. */
void func_ov003_0220153c(s32 flag0, s32 flag1, s32 flag2, s32 flag3, u8 flag4) {
u16 * volatile reg0;
u16 * volatile reg1;
u16 * volatile reg2;
u16 * volatile reg3;
u16 * volatile reg4;
reg0 = *gCur3DSpriteEngine; *reg0 = (*reg0 & ~16) | ((u32)(flag0 << 31) >> 27);
reg1 = *gCur3DSpriteEngine; *reg1 = (*reg1 & ~32) | ((u32)(flag1 << 31) >> 26);
reg2 = *gCur3DSpriteEngine; *reg2 = (*reg2 & ~64) | ((u32)(flag2 << 31) >> 25);
reg3 = *gCur3DSpriteEngine; *reg3 = (*reg3 & ~128) | ((u32)(flag3 << 31) >> 24);
reg4 = *gCur3DSpriteEngine; *reg4 = (*reg4 & ~256) | ((u32)(flag4 << 31) >> 23);
}

void func_ov003_02201620(void *arg0, s32 arg1);

#pragma push
#pragma opt_propagation on
/* Creates the versus-setup panel's two backdrop sprites and the eight pairs of
 * slot sprites (selection frame and icon) on the screen's sprite list. */
void CreatePanelSprites(void *panel, s32 screen);
#pragma pop
