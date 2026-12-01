/* Split from main_0208B884.c; original range 0x0208B884–0x0208BC00. */
#include "common.h"
#include "ds3dsprite.h"
#include "sprite.h"
#include "battle_map.h"


typedef struct { u32 low:16, mode:3, a:1, b:1, c:1, d:2, e:2, high:6; } Flags0208;
typedef struct { u32 low:10, middle:11, high:11; } Flags0208B;

void DrawScrollingTextSprite(void *sprite) {
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineMain;
    extern void *g3DSpriteEngineSub;
    extern u16 gSpriteDesc64x32[];
    void func_0209b9a8(s32, s32, s32, u16, s32);
    void DS3D_AddSpriteQuad(s32, s32, u32, u16 *);

    void *saved = gCur3DSpriteEngine;
    s32 screen;
    s32 x, y;
    for (screen = 0; screen < 2; screen++) {
        void *engine = *(screen == 0 ? &g3DSpriteEngineMain : &g3DSpriteEngineSub);
        u32 screenMode;
        u32 boundary;
        s32 length;
        u16 tile;
        u16 scroll;

        gCur3DSpriteEngine = engine;
        screenMode = ((u32)M2C_FIELD(sprite, u8 *, 0x48) << 28) >> 29;
        if ((screenMode == 0 && engine != g3DSpriteEngineMain) ||
            (screenMode == 1 && engine != g3DSpriteEngineSub) ||
            (screenMode == 3 && engine != saved)) continue;

        boundary = ((u32)**(u16 **)engine << 17) >> 30;
        tile = (u16)((((((u32)M2C_FIELD(sprite, u16 *, 0x3e) << 5) + 0x400) >> 5) >> boundary & 0x3ff) | 0x2000 | M2C_FIELD(sprite, u16 *, 0x3c));
        scroll = M2C_FIELD(sprite, u16 *, 0x5a);
        x = M2C_FIELD(sprite, s16 *, 0x34) + 1 - scroll;
        y = M2C_FIELD(sprite, s16 *, 0x36) + 15;
        length = M2C_FIELD(sprite, u16 *, 0x58);
        if (M2C_FIELD(sprite, u8 *, 0x5c) < M2C_FIELD(sprite, u8 *, 0x5d)) {
            M2C_FIELD(sprite, u8 *, 0x5c)++;
        } else {
            M2C_FIELD(sprite, u16 *, 0x5a) = (scroll + 1) & 0x1ff;
        }

        if (length > 256) {
            func_0209b9a8((u16)(x & 0x1ff), (u8)y, 256, tile, 1);
            boundary = ((u32)**(u16 **)gCur3DSpriteEngine << 17) >> 30;
            func_0209b9a8((u16)((x + 256) & 0x1ff), (u8)y, (u16)(length - 256), (u16)(tile + (0x3ff & (64 >> (s32)boundary))), 1);
        } else {
            func_0209b9a8((u16)(x & 0x1ff), (u8)y, (u16)length, tile, 1);
            func_0209b9a8((u16)((x + 256) & 0x1ff), (u8)y, (u16)(u32)length, tile, 1);
        }

        boundary = ((u32)**(u16 **)gCur3DSpriteEngine << 17) >> 30;
        tile = (u16)((((((u32)M2C_FIELD(sprite, u16 *, 0x3e) << 5) >> 5) >> boundary) & 0x3ff) |
               (((M2C_FIELD(sprite, u32 *, 0x40) << 6) >> 24) << 12) |
               M2C_FIELD(sprite, u16 *, 0x3c));
        x = M2C_FIELD(sprite, s16 *, 0x34);
        y = M2C_FIELD(sprite, s16 *, 0x36);
        DS3D_AddSpriteQuad((u16)(x & 0x1ff), (u8)y, tile, gSpriteDesc64x32);
        DS3D_AddSpriteQuad((u16)((x + 64) & 0x1ff), (u8)y, tile, gSpriteDesc64x32);
        DS3D_AddSpriteQuad((u16)((x + 128) & 0x1ff), (u8)y, tile, gSpriteDesc64x32);
        DS3D_AddSpriteQuad((u16)((x + 192) & 0x1ff), (u8)y, tile, gSpriteDesc64x32);
    }
    gCur3DSpriteEngine = saved;
}

/* Thunk forwarding to SetupScrollingTextRender: refresh the display banks the
 * scrolling-text sprite selects and create its render sprite. */
void SetupScrollingTextRenderThunk(void *entity);

/* UI-mode dispatch thunk: advance every sprite slide, forwarded through
 * UpdateSpriteSlideThunk to UpdateSpriteSlide. */
void UpdateSpriteSlideThunk2(void);

/* Tail-call thunk: destroy the render sprite owned by a scrolling-text object. */
void DeleteScrollingTextRenderSpriteThunk(void *scrollingTextSprite);

/* Create a scrolling text sprite owned by `owner`, initialise it, and make it
 * draw on both screens. */
void *CreateScrollingTextSprite(M2C_UNK owner);

/* Reset a newly allocated 3D sprite object: point it at the plain sprite class,
 * clear its position, attributes and timers, bind it to whichever engine is
 * current (main = screen 0, sub = screen 1) and drop its sprite and callbacks. */
M2C_UNK Init3DSpriteObject(void *obj);

/* Load an animated sprite's assets from the effect NARC named by assetName: build
   the asset's .tex/.ctx/.cl paths, open the archive once and hand the paths to
   LoadAnimatedSpriteAssets (destOffset is the frame data's VRAM offset, frameCount
   its number of frames, loadGraphics says whether to load the texture and palette). */
void LoadAnimatedSpriteAssetsFromNarc(void *sprite, M2C_UNK assetName, s32 destOffset, u16 frameCount, u8 loadGraphics);

/* Load a compressed animated sprite's assets from the asset's NARC: build the
 * asset's .cg/.ctc/.cl paths, open the archive once and hand the paths to
 * LoadCompressedSpriteAssets (destOffset is the frame data's VRAM offset,
 * frameCount its number of frames, loadGraphics says whether to load the
 * graphics and palette). */
void LoadCompressedSpriteAssetsFromNarc(M2C_UNK sprite, M2C_UNK assetName, s32 destOffset, u16 frameCount, u8 loadGraphics);

/* Set up a display object's buffers from three prepared lists. */
void LoadAnimatedSpriteAssets(void *obj, M2C_UNK list1, M2C_UNK list2, M2C_UNK list3, s32 value, u16 count, u8 flag);

void LoadCompressedSpriteAssets(void *obj, M2C_UNK a, M2C_UNK b, register M2C_UNK *c,u32 value,register u16 count,u8 flag);

/* Commit the object's sprite animation to its current frame and recompute the two
 * frame-timing fields from the script: its frame count (SpriteFlags::high) and its
 * total duration (SpriteTimer::duration). */
void SetAnimatedSpriteFrame(void *obj);

/* Set the palette row (the fade level; 31 is full brightness) used by an animated
 * sprite's script sprite. */
void SetAnimatedSpritePaletteIndex(void *animatedSprite, u8 paletteIndex);

/* Compute an interpolation factor from the object's mode/position fields and store it as a byte at +0x4C/0x21. */
void func_0208c0dc(void *obj);

/* Take the animated sprite's pending animation-script command from its
 * sprite-animation handle (clearing it so it is handled only once). */
s32 TakeSpriteAnimCommand(void *sprite);

/* Map tile column an effect sprite's map-view x position (+0x34, in pixels) falls on. */
s32 GetObjectTileX(void *arg0);

/* Map tile row a map sprite sits on: its y position (map-position units) divided
 * by one tile's size. */
s32 GetObjectTileY(void *object);

/* Create method of the animated sprite object: run the object's one-time init
 * callback and, when its control word holds the map view, acquire that hold
 * and suspend dialog sequences for as long as the object is around. */
s32 InitAnimatedSpriteObject(void *obj);

/* Updates one 3D sprite object: runs its fade and per-frame callback, then draws
 * it on each screen its flags select; frees it when drawing fails or the object
 * is flagged to close on an input. */
void UpdateSpriteObject(void *obj);

/* Release the animated sprite object's resources: clear its sprite-animation
 * handle, free its decompressed and file buffers, unregister it from the map when
 * it is on screen and then run its release callback. */
s32 ReleaseAnimatedSpriteObject(void *obj);

/* Tail-call thunk: run the animated sprite object's create method on `obj`. */
s32 InitAnimatedSpriteObjectThunk(void *obj);

/* Tail-call thunk: release the animated sprite object `obj` and its resources. */
s32 ReleaseAnimatedSpriteObjectThunk(void *obj);

/* Tail-call thunk: run one update frame of the 3D sprite object `obj`. */
void UpdateSpriteObjectThunk(void *obj);

/* Create an object of the animated-sprite class (the class animated map sprites and
 * menu effects belong to) for `owner` and initialise its 3D sprite state. */
void CreateAnimatedSpriteObject(M2C_UNK owner);

/* Create an animated-sprite object as a child of `owner` (an effect sprite) and
 * initialise its 3D sprite state; nothing happens when no object could be made.
 * The new object is what CreateSpriteObject returned, which Init3DSpriteObject
 * takes in r0 (see CreateEffectMapSprite, which keeps the call's result). */
void CreateEffectSpriteObject(void *owner);

/* Load a sprite's uncompressed graphics from the effect NARC: the asset's .tex
 * goes into the texture bank at textureOffset, its .cl palette into palette
 * slot paletteSlot.  Returns the texture size. */
s32 LoadSpriteGraphics(M2C_UNK assetName, s32 textureOffset, s32 paletteSlot);

/* Load a compressed sprite asset's graphics and palette from the effect NARC:
 * build the asset's .cg and .cl paths, open the archive once, decompress the
 * graphics to the 3D sprite engine's texture area at destOffset and put the palette
 * into the sprite buffer behind the sixteen reserved palette slots, one per frame.
 * Returns the loaded graphics handle. */
s32 LoadCompressedSpriteGraphics(M2C_UNK assetName, s32 destOffset, s32 frameCount);

/* Open the effect NARC archive, refcounted: the asset name gets the .narc
 * extension, /effect becomes the current directory and the archive is opened
 * only on the first call. */
void OpenEffectNarcArchive(M2C_UNK assetName);

/* Close the effect NARC archive, refcounted (see OpenEffectNarcArchive): only the
 * close that drops the open count to 0 actually closes the archive. */
void CloseEffectNarcArchive(void);

/* TRUE while at least one animated sprite object (gAnimatedSpriteObjectClass)
 * exists. */
u8 IsAnimatedSpriteObjectActive(void);

/* Delete every live 3D sprite object that belongs to the animated-sprite class. */
void DeleteAllAnimatedSpriteObjects(void);

/* Copy the current OBJ palette shadow's `palette` slot (15 colours, index 0
 * skipped) into the fade object's `to` palette; callers give the fade a black
 * `from` palette to fade the palette in. */
void CapturePaletteFadeTarget(void *arg0, s32 palette);

/* Fill a palette fade's `from` palette (15 colours, colour 0 skipped) with one
 * colour, so the fade starts from a solid colour. */
void FillPaletteFadeFrom(DS3DSpritePaletteFade *fade, u16 color);

/* Start a 3D sprite object's palette fade in: the object fades forward from its
 * `from` palette towards its `to` palette over `duration` frames; a zero duration
 * applies the `from` palette at once instead. */
void StartPaletteFadeIn(void *arg0, s8 duration);

