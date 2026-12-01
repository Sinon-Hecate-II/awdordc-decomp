/* 13 functions from 0x020B0658 to 0x020B160C (main), found by ds-decomp. */
#include "common.h"
#include "ds3dsprite.h"
#include "battle_map.h"

/* Give the current 3D sprite engine's bank a symmetric 16/16-row split: force the
   OAM attribute mode bits and the standard layer-enable set, then restart the
   engine. */
void Configure3DSpriteDefaultView(void) {
    void Set3DSpriteLayerModes(void);
    void Reset3DSpriteEngineState(void);
    extern void *gCur3DSpriteEngine;
    u16 *volatile oamC0;
    u16 *volatile oam1;
    u16 *volatile oam2;
    u16 *volatile oam4;
    u16 *volatile oam8;
    u16 *volatile oam10;
    u16 *volatile oam20;
    u16 *volatile oam100;
    u16 *volatile oam200;
    u16 *volatile oam400;
    u16 *volatile oam800;
    u16 *volatile oam1000;
    u16 *volatile oam2000;
    u8 rowsAbove = 0x10;
    u8 rowsBelow = 0x10;
    u8 zero = 0;

    Set3DSpriteLayerModes();
    oamC0 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oamC0 = (*oamC0 & ~0xc0) | 0x40;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->rowsAbove = rowsAbove;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->rowsBelow = rowsBelow;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->filler_53 = zero;
    oam1 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam1 = (*oam1 & ~1) | 1;
    oam2 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam2 = *oam2 & ~2;
    oam4 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam4 = *oam4 & ~4;
    oam8 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam8 = *oam8 & ~8;
    oam10 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam10 = *oam10 & ~0x10;
    oam20 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam20 = *oam20 & ~0x20;
    oam100 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam100 = *oam100 & ~0x100;
    oam200 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam200 = *oam200 & ~0x200;
    oam400 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam400 = *oam400 | 0x400;
    oam800 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam800 = *oam800 | 0x800;
    oam1000 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam1000 = *oam1000 & ~0x1000;
    oam2000 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam2000 = *oam2000 | 0x2000;
    Reset3DSpriteEngineState();
}

/* Vtable thunk: select the current 3D sprite engine's alternate layer mode
 * ordering, forwarding to Set3DSpriteLayerModesAlt. */
void Set3DSpriteLayerModesAltThunk(void) {
    M2C_UNK Set3DSpriteLayerModesAlt(void);
    Set3DSpriteLayerModesAlt();
}

/* Give the current 3D sprite engine's bank a fixed 6-row-above/16-row-below
   split and select layer 1, then restart the engine. */
void Configure3DSpriteView6x16(void) {
    M2C_UNK Set3DSpriteLayerModesAlt();
    void Reset3DSpriteEngineState(void);
    extern void *gCur3DSpriteEngine;
    u16 *volatile oamC0;
    u16 *volatile oam1;
    u16 *volatile oam2;
    u16 *volatile oam4;
    u16 *volatile oam8;
    u16 *volatile oam10;
    u16 *volatile oam20;
    u16 *volatile oam100;
    u16 *volatile oam200;
    u16 *volatile oam400;
    u16 *volatile oam800;
    u16 *volatile oam1000;
    u16 *volatile oam2000;
    u8 rowsAbove = 0x6;
    u8 rowsBelow = 0x10;
    u8 zero = 0;

    Set3DSpriteLayerModesAlt();
    oamC0 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oamC0 = (*oamC0 & ~0xc0) | 0x40;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->rowsAbove = rowsAbove;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->rowsBelow = rowsBelow;
    ((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->filler_53 = zero;
    oam1 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam1 = *oam1 & ~1;
    oam2 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam2 = *oam2 | 2;
    oam4 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam4 = *oam4 & ~4;
    oam8 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam8 = *oam8 & ~8;
    oam10 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam10 = *oam10 & ~0x10;
    oam20 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam20 = *oam20 & ~0x20;
    oam100 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam100 = *oam100 & ~0x100;
    oam200 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam200 = *oam200 & ~0x200;
    oam400 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam400 = *oam400 | 0x400;
    oam800 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam800 = *oam800 | 0x800;
    oam1000 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam1000 = *oam1000 | 0x1000;
    oam2000 = &((DS3DSpriteBank *)((DS3DSpriteEngine *)gCur3DSpriteEngine)->bank)->oamAttr;
    *oam2000 = *oam2000 | 0x2000;
    Reset3DSpriteEngineState();
}

/* Select the alternate layer ordering, then clear the current 3D sprite
 * engine's bank so no layers are configured. */
void Reset3DSpriteViewAlt(void) {
    M2C_UNK Reset3DSpriteBankState();
    M2C_UNK Set3DSpriteLayerModesAlt();
    Set3DSpriteLayerModesAlt();
    Reset3DSpriteBankState();
}

/* Start handler of the map-order effect sprite: when the sprite shows an order
 * effect, begin raising the map cells it highlights. */
void MapOrderEffectSprite_StartRaise(void *sprite) {
    void StartMapViewRaiseTimer(void);

    if (M2C_FIELD(sprite, s16 *, MAPORDER_EFFECT_SPRITE_KIND) == 0) {
        return;
    }
    StartMapViewRaiseTimer();
}

/* Per-frame step of the map-order effect sprite: while it shows an order effect,
 * keep advancing the map-view cell-raise animation it started. */
void MapOrderEffectSprite_UpdateRaise(void *sprite) {
    M2C_UNK AdvanceMapViewRaiseTimer();
    if (M2C_FIELD(sprite, s16 *, MAPORDER_EFFECT_SPRITE_KIND) == 0) {
        return;
    }
    AdvanceMapViewRaiseTimer();
}

/* Stop step of the map-order effect sprite: while it shows an order effect, reset
 * the map-view cell-raise animation its start handler began. */
void MapOrderEffectSprite_ResetRaise(void *sprite) {
    M2C_UNK ResetMapViewRaiseTimer();
    if (M2C_FIELD(sprite, s16 *, MAPORDER_EFFECT_SPRITE_KIND) == 0) {
        return;
    }
    ResetMapViewRaiseTimer();
}

#pragma opt_strength_reduction off
/* Begin the screen-brighten effect's stereo (3D layer) half: clear the map layer,
 * lay the bright 2x2 tile quads over the visible map at the current scroll, mark
 * the layer dirty and start the first palette upload. */
void BeginBrightEffectStereo(void *effect) {
    M2C_UNK Clear3DSpriteLayer(M2C_UNK);
    M2C_UNK WriteMapTileQuad(s16, s16);
    M2C_UNK QueueMemoryCopy(M2C_UNK *, s32, M2C_UNK, M2C_UNK);
    extern M2C_UNK sBlankPaletteBlocks;
    extern void **gCurrentMap;
    extern void *gCur3DSpriteEngine;
    s16 viewY, viewX;
    s32 rows, j, i;
    void *map;

    map = *gCurrentMap;
    viewY = M2C_FIELD(map, s16 *, MAP_VIEW_Y);
    viewX = M2C_FIELD(map, s16 *, MAP_VIEW_X);
    if (M2C_FIELD(map, u16 *, MAP_HEIGHT) - (viewY >> 4) > 12) rows = 13; else rows = 12;
    Clear3DSpriteLayer(1);
    i = 0;
    if (rows > 0) do {
        j = 0;
        loop:
        WriteMapTileQuad((s16)(j + (viewX >> 4)), (s16)(i + (viewY >> 4)));
        j++;
        if (j < 16) goto loop;
        i++;
    } while (i < rows);
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 2;
    QueueMemoryCopy(&sBlankPaletteBlocks, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24) + 0x4900, 0x80, 0);
    M2C_FIELD(effect, s16 *, 0x6e) = 2;
}

/* Stereo (3D layer) half of the screen-brighten effect's per-frame step: while
 * the first eight 128-byte blocks are left, upload block n into the engine's
 * palette area, then pulse a 16-colour synthetic-palette gradient (one of 15
 * equally spaced frames of white, so it takes 60 frames to cycle) through the
 * mixer, choosing one of the two gradients by the effect's side flag (0x6C). */
void DrawBrightEffectStereo(void *arg0) {
M2C_UNK CopyBytesToObjPaletteShadow(void *,M2C_UNK,M2C_UNK);
M2C_UNK QueueMemoryCopy(M2C_UNK *,s32,M2C_UNK,M2C_UNK);
extern M2C_UNK sBlankPaletteBlocks; extern M2C_UNK sBrightEffectGradientSide1; extern M2C_UNK sBrightEffectGradientSide0;
extern void *gCur3DSpriteEngine; extern u32 gFrameCounter;
s16 n=M2C_FIELD(arg0,s16 *,0x6e);
if(n<8){
QueueMemoryCopy((char *)&sBlankPaletteBlocks+(n<<7),M2C_FIELD(gCur3DSpriteEngine,s32 *,12)+0x2480,128,0);
M2C_FIELD(arg0,s16 *,0x6e)++;
}
if(M2C_FIELD(arg0,s16 *,0x6c)==0){
CopyBytesToObjPaletteShadow((char *)&sBrightEffectGradientSide0+((gFrameCounter>>2)%15)*2+2,2,30);
return;
}
CopyBytesToObjPaletteShadow((char *)&sBrightEffectGradientSide1+((gFrameCounter>>2)%15)*2+2,2,30);
}

#pragma opt_strength_reduction reset
/* Reload the shared UI sprite palette into palette slot 3. */
void ReloadUiSpritePalette(void) {
    LoadUiSpritePalette(3);
}

/* No-op: intentionally empty placeholder, nothing calls it. */
void ReloadUiSpritePaletteNoOp(void) {

}

/* Load one map layer/palette file selected by the battle theme's palette mode:
 * mode 0 loads the file's palette directly, modes 1-3 first blend it toward
 * white, mid grey or black and then queue it for the OBJ extended palette. */
void LoadMapThemeFile(M2C_UNK file, M2C_UNK dstPalette, s32 size, u32 blendMode) {
    M2C_UNK QueueMainOBJExtPaletteCopy(s32, M2C_UNK, s32, M2C_UNK);
    s32 LoadNarcFileToNewBuffer(M2C_UNK, s32);
    M2C_UNK LoadNarcFileToObjExtPalette();
    M2C_UNK BlendPalette(s32, s32, M2C_UNK, M2C_UNK, s32);
    s32 handle;

    switch (blendMode) {
    case 0:
        LoadNarcFileToObjExtPalette(file, dstPalette, size);
        return;
    case 1:
        handle = LoadNarcFileToNewBuffer(file, size);
        BlendPalette(handle, 0x7fff, 14, 2, size);
        QueueMainOBJExtPaletteCopy(handle, dstPalette, size, 1);
        return;
    case 2:
        handle = LoadNarcFileToNewBuffer(file, size);
        BlendPalette(handle, 0x4000, 14, 2, size);
        QueueMainOBJExtPaletteCopy(handle, dstPalette, size, 1);
        return;
    case 3:
        handle = LoadNarcFileToNewBuffer(file, size);
        BlendPalette(handle, 0x3ff, 14, 2, size);
        QueueMainOBJExtPaletteCopy(handle, dstPalette, size, 1);
        return;
    }
}

#pragma scheduling off
/* Load the map graphics archive for battle theme `theme` (0 normal, 1 snow,
 * 2 desert, 3 kouhai, 4 doom, 5 cliff, 6 ruin, 7 flower, 8 ura, 9 owl): point
 * the file system at the map directory, open the theme's NARC archive, load
 * its .tex texture and its seven .cl layer files at fixed offsets, then close
 * the archive.  `paletteMode` selects the palette blend applied to each file. */
void LoadMapTheme(M2C_UNK paletteMode, u32 theme) {
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK OpenNarcArchive(M2C_UNK *);
    M2C_UNK CloseNarcArchive();
    M2C_UNK LoadNarcFileToTextureBank(M2C_UNK *, M2C_UNK);
    M2C_UNK ApplyWeatherEffects();
    extern M2C_UNK sMapResourceDir;
    extern M2C_UNK sMapNormalNarc;
    extern M2C_UNK sMapNormalTex;
    extern M2C_UNK sMapNormalLayer;
    extern M2C_UNK sMapNormalRed;
    extern M2C_UNK sMapNormalRed2;
    extern M2C_UNK sMapNormalMove;
    extern M2C_UNK sMapNormalMove2;
    extern M2C_UNK sMapNormalSea;
    extern M2C_UNK sMapNormalBase;
    extern M2C_UNK sMapKouhaiNarc;
    extern M2C_UNK sMapKouhaiTex;
    extern M2C_UNK sMapKouhaiLayer;
    extern M2C_UNK sMapKouhaiRed;
    extern M2C_UNK sMapKouhaiRed2;
    extern M2C_UNK sMapKouhaiMove;
    extern M2C_UNK sMapKouhaiMove2;
    extern M2C_UNK sMapKouhaiSea;
    extern M2C_UNK sMapKouhaiBase;
    extern M2C_UNK sMapSnowNarc;
    extern M2C_UNK sMapSnowTex;
    extern M2C_UNK sMapSnowLayer;
    extern M2C_UNK sMapSnowRed;
    extern M2C_UNK sMapSnowRed2;
    extern M2C_UNK sMapSnowMove;
    extern M2C_UNK sMapSnowMove2;
    extern M2C_UNK sMapSnowSea;
    extern M2C_UNK sMapSnowBase;
    extern M2C_UNK sMapDesertNarc;
    extern M2C_UNK sMapDesertTex;
    extern M2C_UNK sMapDesertLayer;
    extern M2C_UNK sMapDesertRed;
    extern M2C_UNK sMapDesertRed2;
    extern M2C_UNK sMapDesertMove;
    extern M2C_UNK sMapDesertMove2;
    extern M2C_UNK sMapDesertSea;
    extern M2C_UNK sMapDesertBase;
    extern M2C_UNK sMapDoomNarc;
    extern M2C_UNK sMapDoomTex;
    extern M2C_UNK sMapDoomLayer;
    extern M2C_UNK sMapDoomRed;
    extern M2C_UNK sMapDoomRed2;
    extern M2C_UNK sMapDoomMove;
    extern M2C_UNK sMapDoomMove2;
    extern M2C_UNK sMapDoomSea;
    extern M2C_UNK sMapDoomBase;
    extern M2C_UNK sMapCliffNarc;
    extern M2C_UNK sMapCliffTex;
    extern M2C_UNK sMapCliffLayer;
    extern M2C_UNK sMapCliffRed;
    extern M2C_UNK sMapCliffRed2;
    extern M2C_UNK sMapCliffMove;
    extern M2C_UNK sMapCliffMove2;
    extern M2C_UNK sMapCliffSea;
    extern M2C_UNK sMapCliffBase;
    extern M2C_UNK sMapRuinNarc;
    extern M2C_UNK sMapRuinTex;
    extern M2C_UNK sMapRuinLayer;
    extern M2C_UNK sMapRuinRed;
    extern M2C_UNK sMapRuinRed2;
    extern M2C_UNK sMapRuinMove;
    extern M2C_UNK sMapRuinMove2;
    extern M2C_UNK sMapRuinSea;
    extern M2C_UNK sMapRuinBase;
    extern M2C_UNK sMapFlowerNarc;
    extern M2C_UNK sMapFlowerTex;
    extern M2C_UNK sMapFlowerLayer;
    extern M2C_UNK sMapFlowerRed;
    extern M2C_UNK sMapFlowerRed2;
    extern M2C_UNK sMapFlowerMove;
    extern M2C_UNK sMapFlowerMove2;
    extern M2C_UNK sMapFlowerSea;
    extern M2C_UNK sMapFlowerBase;
    extern M2C_UNK sMapUraNarc;
    extern M2C_UNK sMapUraTex;
    extern M2C_UNK sMapUraLayer;
    extern M2C_UNK sMapUraRed;
    extern M2C_UNK sMapUraRed2;
    extern M2C_UNK sMapUraMove;
    extern M2C_UNK sMapUraMove2;
    extern M2C_UNK sMapUraSea;
    extern M2C_UNK sMapUraBase;
    extern M2C_UNK sMapOwlNarc;
    extern M2C_UNK sMapOwlTex;
    extern M2C_UNK sMapOwlLayer;
    extern M2C_UNK sMapOwlRed;
    extern M2C_UNK sMapOwlRed2;
    extern M2C_UNK sMapOwlMove;
    extern M2C_UNK sMapOwlMove2;
    extern M2C_UNK sMapOwlSea;
    extern M2C_UNK sMapOwlBase;
    u32 mode = paletteMode;
    ApplyWeatherEffects();
    SetFileDirectory(&sMapResourceDir);
    switch (theme) {
    case 0:
        OpenNarcArchive(&sMapNormalNarc);
        LoadNarcFileToTextureBank(&sMapNormalTex, 0);
        LoadMapThemeFile((s32)&sMapNormalLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapNormalRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapNormalRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapNormalMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapNormalMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapNormalSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapNormalBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 3:
        OpenNarcArchive(&sMapKouhaiNarc);
        LoadNarcFileToTextureBank(&sMapKouhaiTex, 0);
        LoadMapThemeFile((s32)&sMapKouhaiLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapKouhaiRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapKouhaiRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapKouhaiMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapKouhaiMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapKouhaiSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapKouhaiBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 1:
        OpenNarcArchive(&sMapSnowNarc);
        LoadNarcFileToTextureBank(&sMapSnowTex, 0);
        LoadMapThemeFile((s32)&sMapSnowLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapSnowRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapSnowRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapSnowMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapSnowMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapSnowSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapSnowBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 2:
        OpenNarcArchive(&sMapDesertNarc);
        LoadNarcFileToTextureBank(&sMapDesertTex, 0);
        LoadMapThemeFile((s32)&sMapDesertLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapDesertRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDesertRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDesertMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDesertMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDesertSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapDesertBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 4:
        OpenNarcArchive(&sMapDoomNarc);
        LoadNarcFileToTextureBank(&sMapDoomTex, 0);
        LoadMapThemeFile((s32)&sMapDoomLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapDoomRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDoomRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDoomMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDoomMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapDoomSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapDoomBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 5:
        OpenNarcArchive(&sMapCliffNarc);
        LoadNarcFileToTextureBank(&sMapCliffTex, 0);
        LoadMapThemeFile((s32)&sMapCliffLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapCliffRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapCliffRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapCliffMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapCliffMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapCliffSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapCliffBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 6:
        OpenNarcArchive(&sMapRuinNarc);
        LoadNarcFileToTextureBank(&sMapRuinTex, 0);
        LoadMapThemeFile((s32)&sMapRuinLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapRuinRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapRuinRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapRuinMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapRuinMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapRuinSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapRuinBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 7:
        OpenNarcArchive(&sMapFlowerNarc);
        LoadNarcFileToTextureBank(&sMapFlowerTex, 0);
        LoadMapThemeFile((s32)&sMapFlowerLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapFlowerRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapFlowerRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapFlowerMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapFlowerMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapFlowerSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapFlowerBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 8:
        OpenNarcArchive(&sMapUraNarc);
        LoadNarcFileToTextureBank(&sMapUraTex, 0);
        LoadMapThemeFile((s32)&sMapUraLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapUraRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapUraRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapUraMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapUraMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapUraSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapUraBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 9:
        OpenNarcArchive(&sMapOwlNarc);
        LoadNarcFileToTextureBank(&sMapOwlTex, 0);
        LoadMapThemeFile((s32)&sMapOwlLayer, 0, 0x400, mode);
        LoadMapThemeFile((s32)&sMapOwlRed, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&sMapOwlRed2, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&sMapOwlMove, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&sMapOwlMove2, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&sMapOwlSea, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&sMapOwlBase, 0x1000, 0x200, mode);
        CloseNarcArchive();
        break;
    default: break;
    }
}
#pragma scheduling reset
