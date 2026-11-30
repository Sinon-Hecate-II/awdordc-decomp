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
    extern M2C_UNK data_020f3d60;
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
    QueueMemoryCopy(&data_020f3d60, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24) + 0x4900, 0x80, 0);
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
extern M2C_UNK data_020f3d60; extern M2C_UNK data_020f4160; extern M2C_UNK data_020f41a0;
extern void *gCur3DSpriteEngine; extern u32 gFrameCounter;
s16 n=M2C_FIELD(arg0,s16 *,0x6e);
if(n<8){
QueueMemoryCopy((char *)&data_020f3d60+(n<<7),M2C_FIELD(gCur3DSpriteEngine,s32 *,12)+0x2480,128,0);
M2C_FIELD(arg0,s16 *,0x6e)++;
}
if(M2C_FIELD(arg0,s16 *,0x6c)==0){
CopyBytesToObjPaletteShadow((char *)&data_020f41a0+((gFrameCounter>>2)%15)*2+2,2,30);
return;
}
CopyBytesToObjPaletteShadow((char *)&data_020f4160+((gFrameCounter>>2)%15)*2+2,2,30);
}

#pragma opt_strength_reduction reset
/* Reload the shared UI sprite palette into palette slot 3. */
void ReloadUiSpritePalette(void) {
    LoadUiSpritePalette(3);
}

/* No-op: intentionally empty placeholder, nothing calls it. */
void ReloadUiSpritePaletteNoOp(void) {

}

/* Configures the audio/channel mix for a sound playback: picks amplitude and delegates to the audio driver helpers. */
void LoadMapThemeFile(M2C_UNK channel, M2C_UNK sound, s32 duration, u32 mode) {
    M2C_UNK QueueMainOBJExtPaletteCopy(s32, M2C_UNK, s32, M2C_UNK);
    s32 LoadNarcFileToNewBuffer(M2C_UNK, s32);
    M2C_UNK LoadNarcFileToObjExtPalette();
    M2C_UNK BlendPalette(s32, s32, M2C_UNK, M2C_UNK, s32);
    s32 handle;

    switch (mode) {
    case 0:
        LoadNarcFileToObjExtPalette(channel, sound, duration);
        return;
    case 1:
        handle = LoadNarcFileToNewBuffer(channel, duration);
        BlendPalette(handle, 0x7fff, 14, 2, duration);
        QueueMainOBJExtPaletteCopy(handle, sound, duration, 1);
        return;
    case 2:
        handle = LoadNarcFileToNewBuffer(channel, duration);
        BlendPalette(handle, 0x4000, 14, 2, duration);
        QueueMainOBJExtPaletteCopy(handle, sound, duration, 1);
        return;
    case 3:
        handle = LoadNarcFileToNewBuffer(channel, duration);
        BlendPalette(handle, 0x3ff, 14, 2, duration);
        QueueMainOBJExtPaletteCopy(handle, sound, duration, 1);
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
    extern M2C_UNK data_02128064;
    extern M2C_UNK data_02128070;
    extern M2C_UNK data_02128080;
    extern M2C_UNK data_02128090;
    extern M2C_UNK data_021280a0;
    extern M2C_UNK data_021280b4;
    extern M2C_UNK data_021280c8;
    extern M2C_UNK data_021280dc;
    extern M2C_UNK data_021280f0;
    extern M2C_UNK data_02128104;
    extern M2C_UNK data_02128118;
    extern M2C_UNK data_02128128;
    extern M2C_UNK data_02128138;
    extern M2C_UNK data_02128148;
    extern M2C_UNK data_0212815c;
    extern M2C_UNK data_02128170;
    extern M2C_UNK data_02128184;
    extern M2C_UNK data_02128198;
    extern M2C_UNK data_021281ac;
    extern M2C_UNK data_021281c0;
    extern M2C_UNK data_021281d0;
    extern M2C_UNK data_021281e0;
    extern M2C_UNK data_021281ec;
    extern M2C_UNK data_021281fc;
    extern M2C_UNK data_0212820c;
    extern M2C_UNK data_02128220;
    extern M2C_UNK data_02128234;
    extern M2C_UNK data_02128244;
    extern M2C_UNK data_02128258;
    extern M2C_UNK data_02128268;
    extern M2C_UNK data_02128278;
    extern M2C_UNK data_02128288;
    extern M2C_UNK data_0212829c;
    extern M2C_UNK data_021282b0;
    extern M2C_UNK data_021282c4;
    extern M2C_UNK data_021282d8;
    extern M2C_UNK data_021282ec;
    extern M2C_UNK data_02128300;
    extern M2C_UNK data_02128310;
    extern M2C_UNK data_02128320;
    extern M2C_UNK data_0212832c;
    extern M2C_UNK data_0212833c;
    extern M2C_UNK data_0212834c;
    extern M2C_UNK data_02128360;
    extern M2C_UNK data_02128374;
    extern M2C_UNK data_02128384;
    extern M2C_UNK data_02128398;
    extern M2C_UNK data_021283a8;
    extern M2C_UNK data_021283b8;
    extern M2C_UNK data_021283c8;
    extern M2C_UNK data_021283dc;
    extern M2C_UNK data_021283f0;
    extern M2C_UNK data_02128404;
    extern M2C_UNK data_02128418;
    extern M2C_UNK data_0212842c;
    extern M2C_UNK data_02128440;
    extern M2C_UNK data_02128450;
    extern M2C_UNK data_02128460;
    extern M2C_UNK data_0212846c;
    extern M2C_UNK data_0212847c;
    extern M2C_UNK data_0212848c;
    extern M2C_UNK data_021284a0;
    extern M2C_UNK data_021284b4;
    extern M2C_UNK data_021284c4;
    extern M2C_UNK data_021284d8;
    extern M2C_UNK data_021284e8;
    extern M2C_UNK data_021284f8;
    extern M2C_UNK data_02128508;
    extern M2C_UNK data_0212851c;
    extern M2C_UNK data_02128530;
    extern M2C_UNK data_02128544;
    extern M2C_UNK data_02128558;
    extern M2C_UNK data_0212856c;
    extern M2C_UNK data_02128580;
    extern M2C_UNK data_02128590;
    extern M2C_UNK data_0212859c;
    extern M2C_UNK data_021285a8;
    extern M2C_UNK data_021285b8;
    extern M2C_UNK data_021285c8;
    extern M2C_UNK data_021285d8;
    extern M2C_UNK data_021285e8;
    extern M2C_UNK data_021285f8;
    extern M2C_UNK data_02128608;
    extern M2C_UNK data_02128618;
    extern M2C_UNK data_02128624;
    extern M2C_UNK data_02128630;
    extern M2C_UNK data_02128640;
    extern M2C_UNK data_02128650;
    extern M2C_UNK data_02128660;
    extern M2C_UNK data_02128670;
    extern M2C_UNK data_02128680;
    u32 mode = paletteMode;
    ApplyWeatherEffects();
    SetFileDirectory(&data_02128064);
    switch (theme) {
    case 0:
        OpenNarcArchive(&data_02128070);
        LoadNarcFileToTextureBank(&data_02128080, 0);
        LoadMapThemeFile((s32)&data_02128090, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_021280a0, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_021280b4, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_021280c8, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_021280dc, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_021280f0, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128104, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 3:
        OpenNarcArchive(&data_02128118);
        LoadNarcFileToTextureBank(&data_02128128, 0);
        LoadMapThemeFile((s32)&data_02128138, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128148, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212815c, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128170, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128184, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128198, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_021281ac, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 1:
        OpenNarcArchive(&data_021281c0);
        LoadNarcFileToTextureBank(&data_021281d0, 0);
        LoadMapThemeFile((s32)&data_021281e0, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_021281ec, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_021281fc, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212820c, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128220, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128234, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128244, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 2:
        OpenNarcArchive(&data_02128258);
        LoadNarcFileToTextureBank(&data_02128268, 0);
        LoadMapThemeFile((s32)&data_02128278, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128288, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212829c, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_021282b0, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_021282c4, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_021282d8, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_021282ec, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 4:
        OpenNarcArchive(&data_02128300);
        LoadNarcFileToTextureBank(&data_02128310, 0);
        LoadMapThemeFile((s32)&data_02128320, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_0212832c, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212833c, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212834c, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128360, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128374, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128384, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 5:
        OpenNarcArchive(&data_02128398);
        LoadNarcFileToTextureBank(&data_021283a8, 0);
        LoadMapThemeFile((s32)&data_021283b8, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_021283c8, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_021283dc, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_021283f0, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128404, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128418, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_0212842c, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 6:
        OpenNarcArchive(&data_02128440);
        LoadNarcFileToTextureBank(&data_02128450, 0);
        LoadMapThemeFile((s32)&data_02128460, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_0212846c, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212847c, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212848c, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_021284a0, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_021284b4, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_021284c4, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 7:
        OpenNarcArchive(&data_021284d8);
        LoadNarcFileToTextureBank(&data_021284e8, 0);
        LoadMapThemeFile((s32)&data_021284f8, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128508, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_0212851c, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128530, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128544, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128558, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_0212856c, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 8:
        OpenNarcArchive(&data_02128580);
        LoadNarcFileToTextureBank(&data_02128590, 0);
        LoadMapThemeFile((s32)&data_0212859c, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_021285a8, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_021285b8, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_021285c8, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_021285d8, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_021285e8, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_021285f8, 0x1000, 0x200, mode);
        CloseNarcArchive();
        return;
    case 9:
        OpenNarcArchive(&data_02128608);
        LoadNarcFileToTextureBank(&data_02128618, 0);
        LoadMapThemeFile((s32)&data_02128624, 0, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128630, 0x400, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128640, 0x600, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128650, 0x800, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128660, 0xA00, 0x200, mode);
        LoadMapThemeFile((s32)&data_02128670, 0xC00, 0x400, mode);
        LoadMapThemeFile((s32)&data_02128680, 0x1000, 0x200, mode);
        CloseNarcArchive();
        break;
    default: break;
    }
}
#pragma scheduling reset
