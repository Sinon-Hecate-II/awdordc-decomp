/* Split from main_0208B884.c; original range 0x0208C080–0x0208C830. */
#include "common.h"
#include "ds3dsprite.h"
#include "sprite.h"
#include "battle_map.h"


typedef struct { u32 low:16, mode:3, a:1, b:1, c:1, d:2, e:2, high:6; } Flags0208;
typedef struct { u32 low:10, middle:11, high:11; } Flags0208B;

void DrawScrollingTextSprite(void *sprite);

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
void SetAnimatedSpriteFrame(void *obj) {
    M2C_UNK SetSpriteAnimFrame(s32);
    s32 GetSpriteScriptDuration(s32);
    s32 GetSpriteScriptFrameCount(s32);

    SetSpriteAnimFrame(M2C_FIELD(obj, s32 *, SPRITE_OBJ_ANIM));
    M2C_FIELD(obj, s32 *, SPRITE_OBJ_FLAGS) = (s32) ((M2C_FIELD(obj, s32 *, SPRITE_OBJ_FLAGS) & ~SPRITE_FLAGS_HIGH_MASK) | (GetSpriteScriptFrameCount(M2C_FIELD(obj, s32 *, SPRITE_OBJ_ANIM)) << 0x1A));
    M2C_FIELD(obj, s32 *, SPRITE_OBJ_TIMER) = (s32) ((M2C_FIELD(obj, s32 *, SPRITE_OBJ_TIMER) & ~SPRITE_TIMER_DURATION_MASK) | ((u32) (GetSpriteScriptDuration(M2C_FIELD(obj, s32 *, SPRITE_OBJ_ANIM)) << 0x15) >> 0xB));
}

/* Set the palette row (the fade level; 31 is full brightness) used by an animated
 * sprite's script sprite. */
void SetAnimatedSpritePaletteIndex(void *animatedSprite, u8 paletteIndex) {
    M2C_FIELD(M2C_FIELD(animatedSprite, void **, SPRITE_OBJ_ANIM), u8 *, SPRITE_PALETTE) = paletteIndex;
}

/* Compute an interpolation factor from the object's mode/position fields and store it as a byte at +0x4C/0x21. */
void func_0208c0dc(void *obj) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32); void SetAnimatedSpritePaletteIndex(void *, u8);
    u16 n = ((Flags0208B *)((char *)obj + 0x48))->middle;
    u16 mode = ((Flags0208 *)((char *)obj + 0x44))->e;
    u16 pos = ((Flags0208B *)((char *)obj + 0x48))->high;
    s32 half = n >> 1; s32 v = 31;
    switch (mode) {
        case 1: if (pos < half) v = EaseInterpolate(0, 0, 31, pos, half); break;
        case 2: if (pos > half) v = EaseInterpolate(0, 31, 0, pos - half, half); break;
        case 3: half = (s32)((s32)n + ((u32)(s32)n >> 31)) >> 1; if (pos < half) v = EaseInterpolate(0, 0, 31, pos, half); else v = EaseInterpolate(0, 31, 0, pos - half, half); break;
    }
    SetAnimatedSpritePaletteIndex(obj, (u8)v);
}

/* Take the animated sprite's pending animation-script command from its
 * sprite-animation handle (clearing it so it is handled only once). */
s32 TakeSpriteAnimCommand(void *sprite) {
    s32 Sprite_TakeCommand(s32);
    return Sprite_TakeCommand(M2C_FIELD(sprite, s32 *, SPRITE_OBJ_ANIM));
}

/* Map tile column an effect sprite's map-view x position (+0x34, in pixels) falls on. */
s32 GetObjectTileX(void *arg0) {
    M2C_UNK Divide(s32, M2C_UNK);
    return Divide(M2C_FIELD(arg0, s32 *, 0x34), MAP_TILE_SUBPIXEL);
}

/* Map tile row a map sprite sits on: its y position (map-position units) divided
 * by one tile's size. */
s32 GetObjectTileY(void *object) {
    M2C_UNK Divide(s32, M2C_UNK);
    return Divide(M2C_FIELD(object, s32 *, 0x38), MAP_TILE_SIZE);
}

/* Create method of the animated sprite object: run the object's one-time init
 * callback and, when its control word holds the map view, acquire that hold
 * and suspend dialog sequences for as long as the object is around. */
s32 InitAnimatedSpriteObject(void *obj) {
    s32 SuspendDialogs();
    M2C_UNK AcquireMapViewHold();
    M2C_UNK (*initCallback)(void *);
    u32 holdMapView;

    initCallback = M2C_FIELD(obj, M2C_UNK (**)(void *), SPRITE_OBJ_INIT_CB);
    if (initCallback != NULL) initCallback(obj);
    holdMapView = (u32)(M2C_FIELD(obj, u32 *, SPRITE_OBJ_FLAGS) << 12) >> 31;
    if (holdMapView == 0) return holdMapView;
    AcquireMapViewHold();
    return SuspendDialogs();
}

/* Updates one 3D sprite object: runs its fade and per-frame callback, then draws
 * it on each screen its flags select; frees it when drawing fails or the object
 * is flagged to close on an input. */
void UpdateSpriteObject(void *obj) {
extern u16 *gKeyState; extern u8 *gTouchState;
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub,*g3DSpriteEngineMain;
void DeleteSpriteObject(void *); s32 DrawSprite3D(s32,void *,s32,s32); s32 DrawSprite2D(s32,u16,u16);
SpriteFlags *f=(SpriteFlags *)((char *)obj+0x44);
SpriteTimer *g=(SpriteTimer *)((char *)obj+0x48);
void *savedEngine,*engine; s32 pass; s32 xyz[3]; u16 spriteX,spriteY,extraY; void (*callback)(void *);
if(g->delay) { --g->delay; return; }
if(g->elapsed && f->closeOnInput && ((*gKeyState & (KEY_A|KEY_B|KEY_START|KEY_X|KEY_Y)) || gTouchState[0x14])) {DeleteSpriteObject(obj);return;}
if((u16)f->easing) func_0208c0dc(obj);
callback=M2C_FIELD(obj,void (**)(void *),0x6c); if(callback) callback(obj);
savedEngine=gCur3DSpriteEngine;
for(pass=0;pass<2;pass++){
if(pass==0) engine=g3DSpriteEngineMain; else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
if(f->screen==0 && engine!=g3DSpriteEngineMain) continue;
if(f->screen==1 && engine!=g3DSpriteEngineSub) continue;
if(f->screen==3 && engine!=savedEngine) continue;
switch((u16)f->drawMode) {
case 1:
xyz[0]=M2C_FIELD(obj,s32 *,0x34); xyz[1]=M2C_FIELD(obj,s32 *,0x38);xyz[2]=M2C_FIELD(obj,s32 *,0x3c);
if(!DrawSprite3D(M2C_FIELD(obj,s32 *,0x4c),xyz,M2C_FIELD(obj,s32 *,0x40),(M2C_FIELD(obj,u32 *,0x44)&0xffff))) {DeleteSpriteObject(obj);return;} break;
case 2:
spriteX=(u16)(M2C_FIELD(obj,s32 *,0x34)&0x1ff); spriteY=M2C_FIELD(obj,s32 *,0x38)&0xff;extraY=(u16)f->yAttr;
if(extraY) spriteY|=0x400;
if(!DrawSprite2D(M2C_FIELD(obj,s32 *,0x4c),spriteX,spriteY)) {DeleteSpriteObject(obj);return;} break;
}
}
gCur3DSpriteEngine=savedEngine; ++g->elapsed;
}

/* Release the animated sprite object's resources: clear its sprite-animation
 * handle, free its decompressed and file buffers, unregister it from the map when
 * it is on screen and then run its release callback. */
s32 ReleaseAnimatedSpriteObject(void *obj) {
    void Sprite_ClearHandle(s32 *);
    s32 ResumeDialogs();
    M2C_UNK ReleaseMapViewHold();
    M2C_UNK HeapFreeBlock(s32);
    s32 (*releaseCb)(void *);
    s32 result;

    if (M2C_FIELD(obj, s32 *, SPRITE_OBJ_ANIM) != 0) Sprite_ClearHandle(M2C_FIELD(obj, s32 *, SPRITE_OBJ_ANIM));
    if (M2C_FIELD(obj, s32 *, SPRITE_OBJ_DECOMP_BUF) != 0) HeapFreeBlock(M2C_FIELD(obj, s32 *, SPRITE_OBJ_DECOMP_BUF));
    if (M2C_FIELD(obj, s32 *, SPRITE_OBJ_FILE_BUF) != 0) HeapFreeBlock(M2C_FIELD(obj, s32 *, SPRITE_OBJ_FILE_BUF));
    result = (u32)(M2C_FIELD(obj, u32 *, SPRITE_OBJ_FLAGS) << 12) >> 31;
    if (result != 0) {
        ReleaseMapViewHold();
        result = ResumeDialogs();
    }
    releaseCb = M2C_FIELD(obj, s32 (**)(void *), SPRITE_OBJ_RELEASE_CB);
    if (releaseCb == NULL) return result;
    return releaseCb(obj);
}

/* Tail-call thunk: run the animated sprite object's create method on `obj`. */
s32 InitAnimatedSpriteObjectThunk(void *obj) {
    s32 InitAnimatedSpriteObject(void *);
    return InitAnimatedSpriteObject(obj);
}

/* Tail-call thunk: release the animated sprite object `obj` and its resources. */
s32 ReleaseAnimatedSpriteObjectThunk(void *obj) {
    s32 ReleaseAnimatedSpriteObject(void *);
    return ReleaseAnimatedSpriteObject(obj);
}

/* Tail-call thunk: run one update frame of the 3D sprite object `obj`. */
void UpdateSpriteObjectThunk(void *obj) {
    void UpdateSpriteObject(void *);
    UpdateSpriteObject(obj);
}

/* Create an object of the animated-sprite class (the class animated map sprites and
 * menu effects belong to) for `owner` and initialise its 3D sprite state. */
void CreateAnimatedSpriteObject(M2C_UNK owner) {
    s32 CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    M2C_UNK Init3DSpriteObject();
    extern M2C_UNK gAnimatedSpriteObjectClass;

    if (CreateSpriteFromClass(&gAnimatedSpriteObjectClass, owner) == 0) {
        return;
    }
    Init3DSpriteObject();
}

/* Create an animated-sprite object as a child of `owner` (an effect sprite) and
 * initialise its 3D sprite state; nothing happens when no object could be made.
 * The new object is what CreateSpriteObject returned, which Init3DSpriteObject
 * takes in r0 (see CreateEffectMapSprite, which keeps the call's result). */
void CreateEffectSpriteObject(void *owner) {
    s32 CreateSpriteObject(M2C_UNK *, void *);
    M2C_UNK Init3DSpriteObject();
    extern M2C_UNK gAnimatedSpriteObjectClass;

    if (CreateSpriteObject(&gAnimatedSpriteObjectClass, owner) == 0) {
        return;
    }
    Init3DSpriteObject();
}

/* Load a sprite's uncompressed graphics from the effect NARC: the asset's .tex
 * goes into the texture bank at textureOffset, its .cl palette into palette
 * slot paletteSlot.  Returns the texture size. */
s32 LoadSpriteGraphics(M2C_UNK assetName, s32 textureOffset, s32 paletteSlot) {
    M2C_UNK StringCopy(M2C_UNK *, s32);
    M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
    s32 QueueFileToTextureBank(M2C_UNK *, M2C_UNK);
    M2C_UNK QueueFileToObjExtPalette(M2C_UNK, s32, M2C_UNK);
    s32 BuildNarcPath();
    void OpenEffectNarcArchive(M2C_UNK);
    void CloseEffectNarcArchive(void);
    extern M2C_UNK sSpriteTextureExtension, sSpritePaletteExtension;
    M2C_UNK texPath[8], palPath[8];
    s32 narcPath, textureSize;

    narcPath = BuildNarcPath();
    StringCopy(texPath, narcPath);
    StringAppend(texPath, &sSpriteTextureExtension);
    StringCopy(palPath, narcPath);
    StringAppend(palPath, &sSpritePaletteExtension);
    OpenEffectNarcArchive(assetName);
    textureSize = QueueFileToTextureBank(texPath, textureOffset);
    QueueFileToObjExtPalette((M2C_UNK) palPath, paletteSlot << 5, 0x20);
    CloseEffectNarcArchive();
    return textureSize;
}

/* Load a compressed sprite asset's graphics and palette from the effect NARC:
 * build the asset's .cg and .cl paths, open the archive once, decompress the
 * graphics to the 3D sprite engine's texture area at destOffset and put the palette
 * into the sprite buffer behind the sixteen reserved palette slots, one per frame.
 * Returns the loaded graphics handle. */
s32 LoadCompressedSpriteGraphics(M2C_UNK assetName, s32 destOffset, s32 frameCount) {
    M2C_UNK StringCopy(M2C_UNK *, s32);
    M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
    s32 LoadDecompressedFileTo(M2C_UNK *, s32);
    M2C_UNK LoadFileToSpriteBuffer(M2C_UNK *, s32, M2C_UNK);
    s32 BuildNarcPath();
    void OpenEffectNarcArchive(M2C_UNK);
    void CloseEffectNarcArchive(void);
    extern M2C_UNK sCompressedSpriteCgExtension;
    extern M2C_UNK sCompressedSpriteClExtension;
    extern void *gCur3DSpriteEngine;
    M2C_UNK gfxPath[8], palPath[8];
    s32 narcPath;
    s32 gfx;

    narcPath = BuildNarcPath();
    StringCopy(gfxPath, narcPath);
    StringAppend(gfxPath, &sCompressedSpriteCgExtension);
    StringCopy(palPath, narcPath);
    StringAppend(palPath, &sCompressedSpriteClExtension);
    OpenEffectNarcArchive(assetName);
    gfx = LoadDecompressedFileTo(gfxPath, M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_TEXTURE) + destOffset);
    LoadFileToSpriteBuffer(palPath, (frameCount + 0x10) << 5, DS3D_PALETTE_BYTES);
    CloseEffectNarcArchive();
    return gfx;
}

/* Open the effect NARC archive, refcounted: the asset name gets the .narc
 * extension, /effect becomes the current directory and the archive is opened
 * only on the first call. */
void OpenEffectNarcArchive(M2C_UNK assetName) {
    M2C_UNK SetFileDirectory(M2C_UNK *);
    M2C_UNK StringCopy(M2C_UNK *, s32);
    M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
    M2C_UNK OpenNarcArchive(M2C_UNK *);
    extern M2C_UNK sNarcExtension;
    extern M2C_UNK sEffectDirectory;
    extern u8 gEffectNarcOpenCount;
    M2C_UNK path[8];
    u8 openCount;

    openCount = gEffectNarcOpenCount;
    gEffectNarcOpenCount = openCount + 1;
    if (openCount != 0) {
        return;
    }
    StringCopy(path, assetName);
    StringAppend(path, &sNarcExtension);
    SetFileDirectory(&sEffectDirectory);
    OpenNarcArchive(path);
}

/* Close the effect NARC archive, refcounted (see OpenEffectNarcArchive): only the
 * close that drops the open count to 0 actually closes the archive. */
void CloseEffectNarcArchive(void) {
    M2C_UNK CloseNarcArchive();
    extern u8 gEffectNarcOpenCount;
    u32 openCount;

    openCount = gEffectNarcOpenCount - 1;
    gEffectNarcOpenCount = (u8) openCount;
    if (openCount & 0xFF) {
        return;
    }
    CloseNarcArchive();
}

/* TRUE while at least one animated sprite object (gAnimatedSpriteObjectClass)
 * exists. */
u8 IsAnimatedSpriteObjectActive(void) {
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gAnimatedSpriteObjectClass;
    u8 active;

    if (FindObjectByClass(&gAnimatedSpriteObjectClass) != 0) {
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

/* Delete every live 3D sprite object that belongs to the animated-sprite class. */
void DeleteAllAnimatedSpriteObjects(void)
{
  M2C_UNK DeleteSpriteObjectsOfClass(M2C_UNK *);
  M2C_UNK *spriteClass;
  extern M2C_UNK gAnimatedSpriteObjectClass;
  spriteClass = &gAnimatedSpriteObjectClass;
  DeleteSpriteObjectsOfClass(spriteClass);
}

/* Copy the current OBJ palette shadow's `palette` slot (15 colours, index 0
 * skipped) into the fade object's `to` palette; callers give the fade a black
 * `from` palette to fade the palette in. */
void CapturePaletteFadeTarget(void *arg0, s32 palette) {
    extern void *gCur3DSpriteEngine;
    DS3DSpritePaletteFade *fade = (DS3DSpritePaletteFade *)arg0;
    u16 *src;
    s32 i;
    src = (u16 *)(M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_PALETTES) + ((palette << 5) & ~1));
    for (i = 0; i < 15; i++) {
        fade->to[i] = src[i + 1];
    }
}

/* Fill a palette fade's `from` palette (15 colours, colour 0 skipped) with one
 * colour, so the fade starts from a solid colour. */
void FillPaletteFadeFrom(DS3DSpritePaletteFade *fade, u16 color) {
    s32 i;
    for (i = 0; i < 15; i++) {
        fade->from[i] = color;
    }
}

/* Start a 3D sprite object's palette fade in: the object fades forward from its
 * `from` palette towards its `to` palette over `duration` frames; a zero duration
 * applies the `from` palette at once instead. */
void StartPaletteFadeIn(void *arg0, s8 duration) {
    extern void *gCur3DSpriteEngine;
    DS3DSpritePaletteFade *fade = (DS3DSpritePaletteFade *)arg0;
    s32 i;
    u16 *dest;
    if (duration == 0) {
        dest = (u16 *)(M2C_FIELD(gCur3DSpriteEngine, s32 *, DS3D_ENGINE_PALETTES) + ((fade->palette << 5) & ~1));
        for (i = 0; i < 15; i++) {
            dest[i + 1] = fade->from[i];
        }
        M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_DIRTY) |= DS3D_DIRTY_PALETTE;
        return;
    }
    fade->timer = 0;
    fade->duration = duration;
    fade->flags = DS3D_FADE_ACTIVE | DS3D_FADE_FORWARD;
}

