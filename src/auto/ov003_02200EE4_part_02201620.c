/* Split from ov003_02200EE4.c; original range 0x02201620–0x02201C78. */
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

void func_ov003_02201620(void *arg0, s32 arg1) {
    void *MemAlloc(s32);
    s32 Modulo(s32, s32);
    s32 Divide(s32, s32);
    void *CreateUnitSprite(s32);
    void InitUnitSprite(void *, s32, s32, s32, s32);
    void Set3DSpriteSlideTargetAndStart(void *, s32, s32, s32, s32);
    u16 GetUnitSpriteWidth(void *);
    u16 GetUnitSpriteHeight(void *);
    void *SpriteCellListSetCellRect(void *, s32, s16, s16, s32, s32);
    void Ov003_SelectSetupMenuEntry(void *, s32);
    extern u32 gMapFogOptionVTable[];
    extern u32 gWeatherOptionVTable[];
    extern u32 gMapTilesetOptionVTable[];
    extern u32 gBattleSettingOptionVTable[];
    extern u32 gFundsOptionVTable[];
    extern u32 gIncomeOptionVTable[];
    extern u32 gMapConfigFlagsOptionVTable[];
    extern u32 gMapValueFlagOptionVTable[];
    extern u16 data_ov003_022104fa[];
    s32 tmp1, tmp2;
    s32 r11, r10, r5, r6;
    u8 *cell;
    void *option;
    u32 result;
    void *sprite;
    void *newSprite;
    u16 bounds[4];
    const u16 (*rects)[4] = (const u16 (*)[4])data_ov003_022104fa;
    void *vt;
    u8 i;

    i = 0;
    do {
        if (i < 8) {
            switch (i) {
            case 0:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gMapFogOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 1:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gWeatherOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 2:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gMapTilesetOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 3:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gBattleSettingOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 4:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gFundsOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 5:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gIncomeOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 6:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gMapConfigFlagsOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            case 7:
                option = MemAlloc(4);
                if (option != 0) M2C_FIELD(option, void **, 0) = gMapValueFlagOptionVTable;
                M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8) = option;
                break;
            }
            option = M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8);
            vt = M2C_FIELD(option, void **, 0);
            result = ((s32 (*)(void *)) ((void **) vt)[3])(option);
            option = M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8);
            vt = M2C_FIELD(option, void **, 0);
            tmp2 = ((s32 (*)(void *)) ((void **) vt)[2])(option);
            cell = (u8 *)arg0 + i * 0x18;
            M2C_FIELD(cell, s32 *, 0x10) = result;
            if (M2C_FIELD(cell, u8 *, 0x1c) != 0) {
                while (M2C_FIELD(cell, s32 *, 0xc) > M2C_FIELD(cell, s32 *, 0x10))
                    M2C_FIELD(cell, s32 *, 0xc) -= M2C_FIELD(cell, s32 *, 0x10) - M2C_FIELD(cell, s32 *, 0x14) + 1;
                while (M2C_FIELD(cell, s32 *, 0xc) < M2C_FIELD(cell, s32 *, 0x14))
                    M2C_FIELD(cell, s32 *, 0xc) += M2C_FIELD(cell, s32 *, 0x10) - M2C_FIELD(cell, s32 *, 0x14) + 1;
            } else {
                s32 limit = M2C_FIELD(cell,s32 *,0x10);
                s32 value = M2C_FIELD(cell,s32 *,0xc);
                if (value <= limit) {
                    limit = M2C_FIELD(cell,s32 *,0x14);
                    if (value >= limit) limit = value;
                }
                M2C_FIELD(cell,s32 *,0xc) = limit;
            }
            M2C_FIELD(cell, s32 *, 0x14) = tmp2;
            if (M2C_FIELD(cell, u8 *, 0x1c) != 0) {
                while (M2C_FIELD(cell, s32 *, 0xc) > M2C_FIELD(cell, s32 *, 0x10))
                    M2C_FIELD(cell, s32 *, 0xc) -= M2C_FIELD(cell, s32 *, 0x10) - M2C_FIELD(cell, s32 *, 0x14) + 1;
                while (M2C_FIELD(cell, s32 *, 0xc) < M2C_FIELD(cell, s32 *, 0x14))
                    M2C_FIELD(cell, s32 *, 0xc) += M2C_FIELD(cell, s32 *, 0x10) - M2C_FIELD(cell, s32 *, 0x14) + 1;
            } else {
                s32 limit = M2C_FIELD(cell,s32 *,0x10);
                s32 value = M2C_FIELD(cell,s32 *,0xc);
                if (value <= limit) {
                    limit = M2C_FIELD(cell,s32 *,0x14);
                    if (value >= limit) limit = value;
                }
                M2C_FIELD(cell,s32 *,0xc) = limit;
            }
            option = M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8);
            vt = M2C_FIELD(option, void **, 0);
            if (((s32 (*)(void *)) ((void **) vt)[5])(option) != 0) M2C_FIELD(cell, u8 *, 0x1c) = 1;
            option = M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8);
            vt = M2C_FIELD(option, void **, 0);
            M2C_FIELD(cell, s32 *, 0x18) = ((s32 (*)(void *)) ((void **) vt)[4])(option);
            option = M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xc8);
            vt = M2C_FIELD(option, void **, 0);
            M2C_FIELD(cell, s32 *, 0xc) = ((s32 (*)(void *)) ((void **) vt)[6])(option);
            if (M2C_FIELD(cell, u8 *, 0x1c) != 0) {
                while (M2C_FIELD(cell, s32 *, 0xc) > M2C_FIELD(cell, s32 *, 0x10))
                    M2C_FIELD(cell, s32 *, 0xc) -= M2C_FIELD(cell, s32 *, 0x10) - M2C_FIELD(cell, s32 *, 0x14) + 1;
                while (M2C_FIELD(cell, s32 *, 0xc) < M2C_FIELD(cell, s32 *, 0x14))
                    M2C_FIELD(cell, s32 *, 0xc) += M2C_FIELD(cell, s32 *, 0x10) - M2C_FIELD(cell, s32 *, 0x14) + 1;
            } else {
                s32 limit = M2C_FIELD(cell,s32 *,0x10);
                s32 value = M2C_FIELD(cell,s32 *,0xc);
                if (value <= limit) {
                    limit = M2C_FIELD(cell,s32 *,0x14);
                    if (value >= limit) limit = value;
                }
                M2C_FIELD(cell,s32 *,0xc) = limit;
            }
            r6 = (s16)(Modulo(i, 4) * 64 + 4);
            r5 = (s16)(Divide(i, 4) * 0x48 + 0x38);
            r11 = 0x38;
            r10 = 0x10;
        } else {
            r6 = 0x70;
            r5 = 0xa4;
            r11 = 0x20;
            r10 = 0x18;
        }
        newSprite = CreateUnitSprite(arg1);
        M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xe8) = newSprite;
        M2C_FIELD(newSprite, u16 *, 0x2e) = i;
        InitUnitSprite(M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xe8), 0x47, 0x16c, 0, 0);
        result = (u32)M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xe8);
#define sprite ((void *)result)
        Set3DSpriteSlideTargetAndStart(sprite, r6, r5, r6, r5);
        {
            s32 b1;
            s32 a1, c1;
            s32 e1;
            s32 d1;
            if (M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0) b1 = 1; else b1 = 0;
            if ((u8)b1) {
                a1 = M2C_FIELD(sprite, s16 *, 0x52);
                c1 = M2C_FIELD(sprite, s16 *, 0x50);
                e1 = GetUnitSpriteWidth(sprite);
                d1 = GetUnitSpriteHeight(sprite);
                SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, c1, a1, (u16)e1, (u16)d1);
            }
        }
        M2C_FIELD(sprite, s16 *, 0x34) = (s16)r6;
        M2C_FIELD(sprite, s16 *, 0x36) = (s16)r5;
        {
            s32 b2;
            s32 a2, c2;
            s32 e2;
            s32 d2;
            if (M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0) b2 = 1; else b2 = 0;
            if ((u8)b2) {
                a2 = M2C_FIELD(sprite, s16 *, 0x52);
                c2 = M2C_FIELD(sprite, s16 *, 0x50);
                e2 = GetUnitSpriteWidth(sprite);
                d2 = GetUnitSpriteHeight(sprite);
                SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, c2, a2, (u16)e2, (u16)d2);
            }
        }
        M2C_FIELD(sprite, u32 *, 0x40) = (M2C_FIELD(sprite, u32 *, 0x40) & 0xFFFFFE00) | (r11 & 0x1FF);
        M2C_FIELD(sprite, u32 *, 0x40) = (M2C_FIELD(sprite, u32 *, 0x40) & 0xFFFC01FF) | ((u32)(r10 << 23) >> 14);
        {
            s32 b3;
            s32 a3, c3;
            s32 e3;
            s32 d3;
            if (M2C_FIELD(M2C_FIELD(sprite, void **, 0x64), u8 *, 0x12) != 0) b3 = 1; else b3 = 0;
            if ((u8)b3) {
                a3 = M2C_FIELD(sprite, s16 *, 0x52);
                c3 = M2C_FIELD(sprite, s16 *, 0x50);
                e3 = GetUnitSpriteWidth(sprite);
                d3 = GetUnitSpriteHeight(sprite);
                SpriteCellListSetCellRect(M2C_FIELD(sprite, void **, 0x64), 1, c3, a3, (u16)e3, (u16)d3);
            }
        }
        bounds[3] = rects[i][3];
        bounds[2] = rects[i][2];
        bounds[1] = rects[i][1];
        bounds[0] = rects[i][0];
#undef sprite
        sprite = M2C_FIELD((u8 *)arg0 + i * 4, void **, 0xe8);
        M2C_FIELD(sprite, u16 *, 0x68) = bounds[0];
        M2C_FIELD(sprite, u16 *, 0x6a) = bounds[1];
        M2C_FIELD(sprite, u16 *, 0x6c) = bounds[2];
        M2C_FIELD(sprite, u16 *, 0x6e) = bounds[3];
        i++;
    } while (i < 9);
    Ov003_SelectSetupMenuEntry(arg0, 8);
}

#pragma push
#pragma opt_propagation on
/* Creates the versus-setup panel's two backdrop sprites and the eight pairs of
 * slot sprites (selection frame and icon) on the screen's sprite list. */
void CreatePanelSprites(void *panel, s32 screen);
#pragma pop
