/* Split from ov007_02219ACC.c; original range 0x0221A568–0x0221A59C. */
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

void func_ov007_0221a160(void);

/* Remove the map editor scene's sprites: switch to the sub engine, remove the
 * map view's sprites and their cursor animation and delete the wallpaper
 * sprites, then restore the previously current engine. */
void MapEditor_ClearSceneSprites(void) {
    M2C_UNK DeleteWallpaperSpritesOnAllEngines();
    M2C_UNK RemoveMapViewSprites();
    extern s32 g3DSpriteEngineSub;
    extern s32 gCur3DSpriteEngine;
    s32 savedEngine;

    savedEngine = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    RemoveMapViewSprites();
    DeleteWallpaperSpritesOnAllEngines();
    gCur3DSpriteEngine = savedEngine;
}

