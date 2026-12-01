/* Split from main_020AE768.c; original range 0x020AE7EC–0x020AEBB8. */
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
void UpdateWallpaperScroll(void *sprite) {
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineMain, *g3DSpriteEngineSub;
    extern void *g3DSpriteBankMain;
    s32 Modulo(s32, s32);
    u8 period = M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), u8 *, 0xC);
    u8 main = gCur3DSpriteEngine == g3DSpriteEngineMain;
    u8 layer;
    s16 dx, dy;
    if (main) {
        if (period && !Modulo(M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_STATE), period)) {
            DS3D_BANK(gCur3DSpriteEngine)->corner[M2C_FIELD(sprite, u8 *, WALLPAPER_MAIN_LAYER)] = M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_A);
            M2C_FIELD((u8 *)DS3D_BANK(gCur3DSpriteEngine) + M2C_FIELD(sprite, u8 *, WALLPAPER_MAIN_LAYER) * 2, s16 *, 0x40) = M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_B);
            M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_A) += M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), s8 *, 0xD);
            if (M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_A) >= M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), u16 *, 6))
                M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_A) = 0;
            M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_B) += M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), s8 *, 0xE);
            if (M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_B) >= M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), u16 *, 8))
                M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_OFFSET_B) = 0;
        }
        layer = M2C_FIELD(sprite, u8 *, WALLPAPER_MAIN_LAYER);
        {
            void **engine = gCur3DSpriteEngine;
            DS3DSpriteEngine *offsetEngine = DS3D_ENGINE(g3DSpriteEngineMain);
            u16 x = M2C_FIELD((u8 *)*engine + layer * 2, u16 *, 0x38);
            u16 y = M2C_FIELD((u8 *)*engine + layer * 2, u16 *, 0x40);
            dx = x - offsetEngine->offsetX;
            dy = y - offsetEngine->offsetY;
        }
        switch (layer) {
        case 0:
            if (!((u8)((u32)(((DS3DSpriteBank *)g3DSpriteBankMain)->flags << 28) >> 31)))
                {u16 mask = 0x1ff; volatile u32 *reg = &REG_BG0OFS; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));}
            break;
        case 1: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x04000014; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        case 2: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x04000018; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        case 3: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x0400001C; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        }
        M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_STATE)++;
        if (M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_STATE) >= 1024)
            M2C_FIELD(sprite, s16 *, WALLPAPER_MAIN_STATE) -= 1024;
    } else {
        if (period && !Modulo(M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_STATE), period)) {
            DS3D_BANK(gCur3DSpriteEngine)->corner[M2C_FIELD(sprite, u8 *, WALLPAPER_SUB_LAYER)] = M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_A);
            M2C_FIELD((u8 *)DS3D_BANK(gCur3DSpriteEngine) + M2C_FIELD(sprite, u8 *, WALLPAPER_SUB_LAYER) * 2, s16 *, 0x40) = M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_B);
            M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_A) += M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), s8 *, 0xD);
            if (M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_A) >= M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), u16 *, 6))
                M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_A) = 0;
            M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_B) += M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), s8 *, 0xE);
            if (M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_B) >= M2C_FIELD(M2C_FIELD(sprite, WallpaperFileSet **, WALLPAPER_FILE_SET), u16 *, 8))
                M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_OFFSET_B) = 0;
        }
        layer = M2C_FIELD(sprite, u8 *, WALLPAPER_SUB_LAYER);
        {
            void **engine = gCur3DSpriteEngine;
            DS3DSpriteEngine *offsetEngine = DS3D_ENGINE(g3DSpriteEngineSub);
            u16 x = M2C_FIELD((u8 *)*engine + layer * 2, u16 *, 0x38);
            u16 y = M2C_FIELD((u8 *)*engine + layer * 2, u16 *, 0x40);
            dx = x - offsetEngine->offsetX;
            dy = y - offsetEngine->offsetY;
        }
        switch (layer) {
        case 0: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x04001010; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        case 1: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x04001014; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        case 2: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x04001018; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        case 3: {u16 mask = 0x1ff; volatile u32 *reg = &*(volatile u32 *)0x0400101C; u32 yMask = mask; yMask <<= 16; *reg = (mask & (u32)dx) | (yMask & ((u32)dy << 16));} break;
        }
        M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_STATE)++;
        if (M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_STATE) >= 1024)
            M2C_FIELD(sprite, s16 *, WALLPAPER_SUB_STATE) -= 1024;
    }
}
#pragma opt_lifetimes reset
#pragma scheduling reset
void LoadWallpaperGraphics(void *wallpaperSprite, s32 layerIndex, s32 paletteIndex);
#pragma optimization_level 3
void CreateWallpaperSprites(M2C_UNK a, M2C_UNK b, M2C_UNK c, M2C_UNK d, s32 e);
#pragma optimization_level reset
/* Create the main-screen wallpaper sprite for wallpaper set `set` on sprite layer
 * `layer` with palette `palette`: take the set's two position offsets, then load
 * the set's graphics and palette into the sprite. */
void CreateMainWallpaperSprite(s32 layer,s32 palette,s32 set);

/* Create the top-screen (sub engine) wallpaper sprite for wallpaper set `set` on
 * layer `layer` with palette `palette`: its two position offsets are the set's
 * reading offsets plus the set's second-screen gap. */
void CreateSubWallpaperSprite(s32 layer,s32 palette,s32 set);

/* Create the wallpaper sprite on whichever 3D sprite engine is current: the main
 * engine's wallpaper sprite or the sub engine's. */
void CreateWallpaperSprite(M2C_UNK layer, M2C_UNK palette, s32 set);

/* Return the wallpaper set (index into gWallpaperFileSets) shown behind the
 * battle for the current map mode, the low three bits of gMapConfig. */
s32 GetMapModeWallpaperSet(void);

/* Create the main- and sub-screen wallpaper sprites for the current map mode:
 * both use the wallpaper set the map mode selector picks. */
void CreateMapModeWallpaperSprites(M2C_UNK mainLayer, M2C_UNK mainPalette, M2C_UNK subLayer, M2C_UNK subPalette);

/* Create the main-screen wallpaper sprite for the current map mode's wallpaper
 * set, on sprite layer `layer` with palette `palette`. */
void CreateMapModeMainWallpaperSprite(M2C_UNK layer, M2C_UNK palette);

/* Create the sub-screen wallpaper sprite for the current map mode's wallpaper
 * set, on sprite layer `layer` with palette `palette`. */
void CreateMapModeSubWallpaperSprite(M2C_UNK layer, M2C_UNK palette);

/* Create the current map mode's wallpaper sprite on whichever 3D sprite engine is
 * current, on sprite layer `layer` with palette `palette`. */
void CreateMapModeWallpaperSprite(M2C_UNK layer, M2C_UNK palette);

/* Remove every wallpaper sprite of gWallpaperSpriteClass, on both the main and
 * the sub screen's 3D sprite engine (DeleteWallpaperSprites handles only the
 * current one). */
void DeleteWallpaperSpritesOnAllEngines(void);

/* Delete every wallpaper sprite drawn on the main screen's engine: make the
 * main engine current, delete gWallpaperSpriteClass' objects there and restore
 * the previously current engine. */
void DeleteMainWallpaperSprites(void);

/* Delete every wallpaper sprite of gWallpaperSpriteClass drawn on the current 3D
 * sprite engine. */
void DeleteWallpaperSprites(void);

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

