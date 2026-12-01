/* Split from main_020AE768.c; original range 0x020AEEBC–0x020AF244. */
#include "common.h"
#include "ds3dsprite.h"
#include "gx.h"
static inline u16 SpriteTileSize(s32 n) { return n << 12; }

/* Apply the CO face palette style `style` in place to `palette` (`length` bytes):
 * FACE_PALETTE_SEPIA tints it warm, FACE_PALETTE_GRAY converts it to grayscale,
 * and FACE_PALETTE_NORMAL leaves it unchanged. */
void ApplyFacePaletteStyle(u8 style, M2C_UNK palette, s32 length);

#pragma opt_lifetimes off
void Set3DSpritePaletteColor(u32 a,u32 b,u16 c);
#pragma opt_lifetimes reset
/* Pointer to the wallpaper file set at `index` in the shared wallpaper table. */
s32 GetWallpaperFileSet(s32 index);

void UpdateWallpaperScroll(void *sprite);
/* Vtable thunk: per-frame wallpaper scroll update (gWallpaperSpriteClass slot
 * +0x1C), forwarding its implicit `this` (r0) to UpdateWallpaperScroll. */
void UpdateWallpaperScrollThunk(void *sprite);

#pragma scheduling off
#pragma opt_lifetimes off
void UpdateWallpaperScroll(void *sprite);
#pragma opt_lifetimes reset
#pragma scheduling reset
void LoadWallpaperGraphics(void *wallpaperSprite, s32 layerIndex, s32 paletteIndex);
#pragma optimization_level 3
void CreateWallpaperSprites(M2C_UNK a, M2C_UNK b, M2C_UNK c, M2C_UNK d, s32 e);
#pragma optimization_level reset
/* Create the main-screen wallpaper sprite for wallpaper set `set` on sprite layer
 * `layer` with palette `palette`: take the set's two position offsets, then load
 * the set's graphics and palette into the sprite. */
void CreateMainWallpaperSprite(s32 layer,s32 palette,s32 set) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain;
extern M2C_UNK gWallpaperSpriteClass,gWallpaperSpriteVtbl;
void *CreateSpriteFromClass(M2C_UNK *,s32);
void *saved=gCur3DSpriteEngine;
void *p;
gCur3DSpriteEngine=g3DSpriteEngineMain;
p=CreateSpriteFromClass(&gWallpaperSpriteClass,1);
if(p) {
void *saved2;
M2C_FIELD(p,void **,DS3D_SPRITE_CLASS)=&gWallpaperSpriteVtbl;
M2C_FIELD(p,u8 *,WALLPAPER_SET)=set;
M2C_FIELD(p,s32 *,WALLPAPER_FILE_SET)=GetWallpaperFileSet(set);
M2C_FIELD(p,u8 *,WALLPAPER_MAIN_LAYER)=layer;
M2C_FIELD(p,u8 *,WALLPAPER_MAIN_PALETTE)=palette;
M2C_FIELD(p,s16 *,WALLPAPER_MAIN_OFFSET_A)=((WallpaperFileSet *)M2C_FIELD(p,void **,WALLPAPER_FILE_SET))->offsetA;
M2C_FIELD(p,s16 *,WALLPAPER_MAIN_OFFSET_B)=((WallpaperFileSet *)M2C_FIELD(p,void **,WALLPAPER_FILE_SET))->offsetB;
saved2=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
LoadWallpaperGraphics(p,layer,palette);
gCur3DSpriteEngine=saved2;
M2C_FIELD(p,s16 *,WALLPAPER_MAIN_STATE)=0;
}
gCur3DSpriteEngine=saved;
}

/* Create the top-screen (sub engine) wallpaper sprite for wallpaper set `set` on
 * layer `layer` with palette `palette`: its two position offsets are the set's
 * reading offsets plus the set's second-screen gap. */
void CreateSubWallpaperSprite(s32 layer,s32 palette,s32 set) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub;
extern M2C_UNK gWallpaperSpriteClass,gWallpaperSpriteVtbl;
void *CreateSpriteFromClass(M2C_UNK *,s32);
void *saved=gCur3DSpriteEngine; void *p;
gCur3DSpriteEngine=g3DSpriteEngineSub;
p=CreateSpriteFromClass(&gWallpaperSpriteClass,1);
if(p) {void *saved2;
M2C_FIELD(p,void **,DS3D_SPRITE_CLASS)=&gWallpaperSpriteVtbl;
M2C_FIELD(p,u8 *,0x34)=set;
M2C_FIELD(p,s32 *,0x38)=GetWallpaperFileSet(set);
M2C_FIELD(p,u8 *,0x44)=layer; M2C_FIELD(p,u8 *,0x45)=palette;
M2C_FIELD(p,s16 *,0x46)=M2C_FIELD(M2C_FIELD(p,void **,0x38),s16 *,0x10)+M2C_FIELD(M2C_FIELD(p,void **,0x38),s16 *,0xa);
M2C_FIELD(p,s16 *,0x48)=M2C_FIELD(M2C_FIELD(p,void **,0x38),s16 *,0x12)+M2C_FIELD(M2C_FIELD(p,void **,0x38),s16 *,0xa);
saved2=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineSub;
LoadWallpaperGraphics(p,layer,palette); gCur3DSpriteEngine=saved2;
M2C_FIELD(p,s16 *,0x4a)=0;
} gCur3DSpriteEngine=saved;
}

/* Create the wallpaper sprite on whichever 3D sprite engine is current: the main
 * engine's wallpaper sprite or the sub engine's. */
void CreateWallpaperSprite(M2C_UNK layer, M2C_UNK palette, s32 set) {
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
    void CreateSubWallpaperSprite(M2C_UNK, M2C_UNK, s32);
    if ((u8)(gCur3DSpriteEngine == g3DSpriteEngineMain)) CreateMainWallpaperSprite(layer, palette, set);
    if ((u8)(gCur3DSpriteEngine == g3DSpriteEngineSub)) CreateSubWallpaperSprite(layer, palette, set);
}

/* Return the wallpaper set (index into gWallpaperFileSets) shown behind the
 * battle for the current map mode, the low three bits of gMapConfig. */
s32 GetMapModeWallpaperSet(void) {
    extern u16 gMapConfig;
    switch ((u32)(gMapConfig << 29) >> 29) {
    case 0:
        return 0;
    case 1:
        return 4;
    case 2:
        return 6;
    case 3:
        return 4;
    case 4:
    case 6:
    case 7:
        return 5;
    default:
        return 0;
    }
}

/* Create the main- and sub-screen wallpaper sprites for the current map mode:
 * both use the wallpaper set the map mode selector picks. */
void CreateMapModeWallpaperSprites(M2C_UNK mainLayer, M2C_UNK mainPalette, M2C_UNK subLayer, M2C_UNK subPalette) {
    s32 wallpaperSet = GetMapModeWallpaperSet();
    CreateWallpaperSprites(mainLayer, mainPalette, subLayer, subPalette, wallpaperSet);
}

/* Create the main-screen wallpaper sprite for the current map mode's wallpaper
 * set, on sprite layer `layer` with palette `palette`. */
void CreateMapModeMainWallpaperSprite(M2C_UNK layer, M2C_UNK palette) {
    s32 GetMapModeWallpaperSet();
    CreateMainWallpaperSprite(layer, palette, GetMapModeWallpaperSet());
}

/* Create the sub-screen wallpaper sprite for the current map mode's wallpaper
 * set, on sprite layer `layer` with palette `palette`. */
void CreateMapModeSubWallpaperSprite(M2C_UNK layer, M2C_UNK palette) {
    void CreateSubWallpaperSprite(s32, s32, s32);
    CreateSubWallpaperSprite(layer, palette, GetMapModeWallpaperSet());
}

/* Create the current map mode's wallpaper sprite on whichever 3D sprite engine is
 * current, on sprite layer `layer` with palette `palette`. */
void CreateMapModeWallpaperSprite(M2C_UNK layer, M2C_UNK palette) {
    CreateWallpaperSprite(layer, palette, GetMapModeWallpaperSet());
}

/* Remove every wallpaper sprite of gWallpaperSpriteClass, on both the main and
 * the sub screen's 3D sprite engine (DeleteWallpaperSprites handles only the
 * current one). */
void DeleteWallpaperSpritesOnAllEngines(void) {
    M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
    extern M2C_UNK gWallpaperSpriteClass;
    DeleteSpriteObjectsOfClass(&gWallpaperSpriteClass);
}

/* Delete every wallpaper sprite drawn on the main screen's engine: make the
 * main engine current, delete gWallpaperSpriteClass' objects there and restore
 * the previously current engine. */
void DeleteMainWallpaperSprites(void) {
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain;
    extern M2C_UNK gWallpaperSpriteClass;
    M2C_UNK DeleteSpriteObjectsOfClassOnCurrentEngine(M2C_UNK *);
    void *savedEngine = gCur3DSpriteEngine;

    gCur3DSpriteEngine = g3DSpriteEngineMain;
    DeleteSpriteObjectsOfClassOnCurrentEngine(&gWallpaperSpriteClass);
    gCur3DSpriteEngine = savedEngine;
}

/* Delete every wallpaper sprite of gWallpaperSpriteClass drawn on the current 3D
 * sprite engine. */
void DeleteWallpaperSprites(void) {
    M2C_UNK DeleteSpriteObjectsOfClassOnCurrentEngine(M2C_UNK *);
    extern M2C_UNK gWallpaperSpriteClass;
    DeleteSpriteObjectsOfClassOnCurrentEngine(&gWallpaperSpriteClass);
}

#pragma opt_common_subs off
#pragma opt_propagation off
void UpdateMapSelectScrollSprite(void *sprite);
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Vtable thunk: per-frame update of the map-select scroll sprite, forwarding
 * its implicit `this` (r0) to UpdateMapSelectScrollSprite, which scrolls the
 * sprite's wallpapers and updates its background scroll registers. */
void UpdateMapSelectScrollSpriteThunk(void *sprite);

/* Creates two 3D sprite objects (primary then secondary engine) carrying a pair of 4-value payloads. */
void func_020af62c(s32 a, s32 b, s32 c, s32 d, s16 e, u8 f, s16 g, s16 h, s16 i, s16 j);

/* Delete the map-select screen's scrolling wallpaper sprites of
 * gMapSelectScrollSpriteClass (one per engine). */
void DeleteMapSelectScrollSprites(void);

/* Deleting destructor of the map-select scroll sprite (gMapSelectScrollSpriteVtbl
 * slot 1): free the object and return it.  The vtable's slot 0 holds the
 * non-deleting twin. */
s32 MapSelectScrollSprite_Delete(s32 sprite);

/* Non-deleting destructor of the map-select scroll sprite (gMapSelectScrollSpriteVtbl
 * slot 0): the sprite owns no resources, so there is nothing to release.  The
 * vtable's slot 1 holds the deleting twin, MapSelectScrollSprite_Delete. */
void MapSelectScrollSprite_Destroy(void);

/* Deleting destructor of the wallpaper sprite (gWallpaperSpriteVtbl slot 1):
 * free the object and return it.  The vtable's slot 0 holds the non-deleting
 * twin. */
s32 WallpaperSprite_Delete(s32 sprite);

/* Non-deleting destructor of the wallpaper sprite (gWallpaperSpriteVtbl slot 0):
 * it owns nothing, so it does nothing.  WallpaperSprite_Delete is slot 1. */
void WallpaperSprite_Destroy(void);

