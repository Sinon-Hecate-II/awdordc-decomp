/* Split from ov007_02219ACC.c; original range 0x0221A160–0x0221A568. */
#include "common.h"
#include "ds3dsprite.h"
#include "battle_map.h"
#include "ov007_map_editor.h"
#include "sound.h"

void *GetPanelObject();
M2C_UNK Sprite_ResumeAnimation(void *);
s16 EaseInterpolate(s32, s32, s32, s16, s32);

/* Start the palette panel's page-change animation: reset the animation driver's
 * frame counter and play the tab-change sound. */
void MapEditor_BeginPalettePageAnimation(void *driver);

/* Collapse step of an ov007 panel row animation: advance the driver's frame
 * counter, ease the panel's second row value from full size to zero over four
 * frames, and resume the driver's animation once it has finished. */
void UpdatePanelRowCollapse(void *driver);

/* Palette-panel animation step: store the colour the panel cursor picked
 * (the driver's +0x5C value) as the current page's owner/colour, rebuild the
 * panel's palette lists, and reset the driver's animation frame. */
void MapEditor_ApplyPaletteColorStep(void *driver);

/* Step of the map editor palette panel's open animation: advance the driver's
 * frame counter, ease the panel's second animated value from 0 to 256 over four
 * frames, and resume the driver's sprite animation once the four frames are up. */
void MapEditor_PaletteOpenStep(void *driver);

/* Create the palette panel's animation driver object under `parent`, carrying the
 * value (the colour the panel cursor picked) its palette step applies. */
void CreatePaletteColorDriver(M2C_UNK parent, s32 value);

/* Loads each of the four players' army-colour palettes from the player palette
 * table into the sub engine's OBJ palette shadow, and dims the row of a player
 * that has no team so its units read as inactive. */
void MapEditor_LoadPlayerPalettes(void);

/* Draw one cell of the map editor's unit catalogue: clear the two tiles under the
 * icon, write the number of units of that kind there when there are any, and give
 * the icon tiles their palette row (the row after the plain one, +5, when the icon
 * is shown together with a count). */
void MapEditor_DrawCatalogueCell(s32 x, s32 y, s32 paletteRow, s32 count);

#pragma opt_strength_reduction off
void MapEditor_DrawCatalogueGrid(void);
/* Prepare the selected terrain brush's tile graphics for the sub-engine sprite
 * bank: queue the brush's tiles and tile base into the back-buffer banks and copy
 * its palette in, then blend the palette unless the terrain palette page shows. */
void MapEditor_LoadTerrainBrushGraphics(void);

void MapEditor_LoadUnitBrushGraphics(void);

/* Rasterise the current map's name into the sub engine's map-name text tiles and
   cache how many tiles wide it is, so the editor panel can centre it. */
void MapEditor_RenderMapName(void);

typedef struct MapEditorBankFlags {
    u16 mode : 3;
    u16 flags : 13;
} MapEditorBankFlags;

typedef struct MapEditorPreviewPreset {
    u16 mode;
    u16 layerSetup;
    u16 layers[4];
} MapEditorPreviewPreset;

void func_ov007_0221a160(void) {
    M2C_UNK Clear3DSpriteLayer(s32);
    M2C_UNK Apply3DSpriteLayout(M2C_UNK *);
    M2C_UNK SetFileDirectory();
    M2C_UNK *GetLocalizedFileName(M2C_UNK *);
    void OpenNarcArchive(M2C_UNK);
    M2C_UNK LoadNarcFileDecompressed(M2C_UNK, M2C_UNK);
    void LoadFileToSpriteBuffer(M2C_UNK, s32, s32);
    s32 Get3DSpriteLayerSize(u8, s32);
    void OffsetTileIndices(M2C_UNK, u16, s32);
    void DrawMapPreview(s32, s32, s32, s32);
    void CreateWallpaperSprite(s32, s32, s32);
    void InitTextTiles(s32, s32, s32);
    void LoadScenePanelPalette(s32);
    void LoadSpriteResource(s32, s32, s32, M2C_UNK);
    M2C_UNK GetArmyStateTiles(s32);
    void MI_CpuCopy32(M2C_UNK, M2C_UNK, s32);
    void SetFrameRectPattern(s32, s32);
    void DimPalette(void *);
    void MapEditor_FitPreviewToMap(void);

    extern const MapEditorPreviewPreset data_ov007_0221f508;
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern M2C_UNK data_ov007_022200d8;
    extern M2C_UNK data_ov007_022200e4;
    extern M2C_UNK data_ov007_022200f0;
    extern M2C_UNK data_ov007_022200fc;
    extern M2C_UNK data_ov007_02220108;
    extern M2C_UNK data_ov007_02220114;
    extern M2C_UNK data_ov007_02220120;
    extern M2C_UNK data_ov007_02220130;
    extern M2C_UNK data_ov007_02220140;
    extern M2C_UNK data_ov007_0222014c;
    extern M2C_UNK data_ov007_02220158;
    extern M2C_UNK data_ov007_02220164;
    extern M2C_UNK data_ov007_02220170;

    u16 *volatile p0;
    u16 *volatile p1;
    u16 *volatile p2;
    u16 *volatile p3;
    u16 *volatile p4;
    u16 *volatile p5;
    s32 savedEngine;
    MapEditorPreviewPreset preset;
    s32 base;
    s32 zero, two;
    s32 i;

    preset = data_ov007_0221f508;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;

    Clear3DSpriteLayer(0);
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(2);
    Clear3DSpriteLayer(3);

    p0 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    *p0 = (u16)(*p0 & ~7);
    Apply3DSpriteLayout((M2C_UNK *)&preset);

    p1 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    *p1 = (u16)(*p1 | 0x10);
    p2 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    *p2 = (u16)(*p2 | 0x20);
    p3 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    *p3 = (u16)(*p3 | 0x40);
    p4 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    *p4 = (u16)(*p4 | 0x80);
    p5 = M2C_FIELD(gCur3DSpriteEngine, u16 **, 0);
    *p5 = (u16)(*p5 | 0x100);

    SetFileDirectory(&data_ov007_022200d8);

    OpenNarcArchive(GetLocalizedFileName(&data_ov007_022200e4));

    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov007_022200f0), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x10));

    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov007_022200fc), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24));

    CloseNarcArchive();

    LoadFileToSpriteBuffer(&data_ov007_02220108, 0x40, 0x180);

    {
        MapEditorBankFlags *flags = M2C_FIELD(gCur3DSpriteEngine, MapEditorBankFlags **, 0);
        s32 sh = Get3DSpriteLayerSize(flags->mode, 1);
        OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24), (u16)sh, 0x2000);
    }

    two = 2;
    zero = 0;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) = (u8)(M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) | 2);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u16 *, 0x3A) = two;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u16 *, 0x42) = zero;
    DrawMapPreview(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x14), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28), 1, 14);

    CreateWallpaperSprite(3, 0xF, 6);
    InitTextTiles(zero, zero, 1);
    LoadScenePanelPalette(1);

    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u16 *, 0x38) = two;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u16 *, 0x40) = 1;
    {
        char *tiles = M2C_FIELD(gCur3DSpriteEngine, char **, 0x1C);
        LoadSpriteResource(1, zero, two, tiles + 0x2800);
    }
    LoadSpriteResource(1, zero, 1, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0x2980);
    LoadSpriteResource(1, two, 1, M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x30) + 0x260);

    i = zero;
    base = 0x158;
    do {
        s32 dest = M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + (base << 5);
        M2C_UNK ret = GetArmyStateTiles(i + 1);
        MI_CpuCopy32(ret, dest, 0x80);
        i++;
        base += 4;
    } while (i < 4);

    SetFrameRectPattern(0x80, 1);

    SetFileDirectory(&data_ov007_02220114);

    LoadFileToSpriteBuffer(&data_ov007_02220120, 0x360, 0x20);
    LoadFileToSpriteBuffer(&data_ov007_02220130, 0x380, 0x20);

    DimPalette((void *)(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x30) + 0x380));

    SetFileDirectory(&data_ov007_02220140);

    OpenNarcArchive(GetLocalizedFileName(&data_ov007_0222014c));

    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov007_02220158), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0x3180);

    LoadNarcFileDecompressed(GetLocalizedFileName(&data_ov007_02220164), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x1C) + 0x3580);

    CloseNarcArchive();

    LoadFileToSpriteBuffer(&data_ov007_02220170, 0x3A0, 0x20);

    LoadScenePanelPalette(0x1E);

    gCur3DSpriteEngine = savedEngine;

    MapEditor_FitPreviewToMap();
}

/* Remove the map editor scene's sprites: switch to the sub engine, remove the
 * map view's sprites and their cursor animation and delete the wallpaper
 * sprites, then restore the previously current engine. */
void MapEditor_ClearSceneSprites(void);

