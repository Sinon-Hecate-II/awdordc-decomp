/* Split from main_02088044.c; original range 0x02088C78–0x02088FF4. */
#include "common.h"
#include "fs.h"
#include "ds3dsprite.h"
#include "ov009_link.h"
typedef struct { u32 words[2]; } Unk0200FilePair;

void SpriteCellListUpdateTouch(void *arg0);

/* Reset the resource manager at boot: clear every slot's loaded flag, then load
 * the two resources the game starts with (slots 0 and 4). */
void InitResourceSystem(void);

/* Load resource file `index` of the game's data archive into memory unless it
 * is already loaded: read its file header, open its range, clear the BSS after
 * the data, copy the data in 0x2800-byte chunks and run the file's initializers. */
M2C_UNK LoadResource(M2C_UNK index);

/* Unload resource slot `index` when it is loaded: drop its archive file from the
 * module loader, clear the loaded flag if the drop succeeded, then commit. */
void UnloadResource(u8 index);

/* Unload every loaded resource that shares a memory group with slot `index`
 * (their gResourceDependencyMasks entries intersect), so that `index` can be
 * loaded into the freed memory. */
void UnloadConflictingResources(s32 index);

/* Whether archive resource `slot` is currently loaded in memory. */
s32 IsResourceLoaded(s32 slot);

/* Ensure resource slot 0 (one of the two resources the game keeps loaded across
 * game modes, with slot 4) is in memory: do nothing when it already is, otherwise
 * free the resources sharing its memory group and load it. */
void EnsureResource0Loaded(void);

/* Make sure archive resource slot 2 is in memory: if it is already loaded, do
 * nothing; otherwise free the resources that share its memory group and load it. */
void EnsureResource2Loaded(void);

/* Release archive resource slot 2 (the counterpart of EnsureResource2Loaded). */
void UnloadResource2(void);

/* Ensure the unit-graphics resource (slot 3) is in memory: do nothing when it is
 * already loaded, otherwise free the resources sharing its memory group and load
 * it. */
void LoadUnitGraphics(void);

/* Release the unit sprite graphics resource from memory. */
void UnloadUnitGraphics(void);

/* Make sure resource slot 4 is in memory: if it already is, do nothing;
 * otherwise drop the resources that share its memory group and load it.  Slot 4
 * is one of the two resources the game keeps loaded across game modes (with
 * slot 0), reloaded after the front end and when a battle starts or ends. */
void EnsureResource4Loaded(void);

/* Ensure archive resource slot 5 is in memory: if it is not loaded yet, unload
 * the resources that share its memory group and read it in. */
void EnsureResource5Loaded(void);

/* Ensure archive resource slot 6 is in memory: if it is not loaded yet, unload
 * the resources that share its memory group and read it in. */
void EnsureResource6Loaded(void);

/* Ensure archive resource slot 7 is in memory: if it is not loaded yet, unload
 * the resources that share its memory group and read it in. */
void EnsureResource7Loaded(void);

/* Ensure the ov009 single-card (Download Play) link overlay (resource slot 9,
 * NET_RESOURCE_LINK) is in memory: do nothing when it is already loaded, otherwise
 * free the resources sharing its memory group and load it. */
void LoadLinkOverlay(void);

/* Ensure the online (WFC) overlay resource (NET_RESOURCE_ONLINE) is in memory:
 * if it is not loaded yet, unload the resources that share its memory group and
 * read it in. */
void LoadOnlineOverlay(void);

/* Make sure the ov001 front-end overlay is in memory before it is run: when it
 * is not loaded yet, drop the resources that share its memory group and load it. */
void EnsureFrontEndOverlayLoaded(void);

/* Ensure the ending resource (archive slot 0xB) is in memory: if it is not
 * loaded yet, unload the resources that share its memory group and read it in. */
void EnsureEndingResourceLoaded(void);

#pragma optimization_level 4
void CopySpritePaletteBlock(s32 a);
#pragma optimization_level reset
/* Draw a 3D sprite actor once at a temporary position and priority with the
 * given quad template, then restore its own position, priority and template. */
void DrawSpriteActorAt(void *p, s32 x, s32 y, s32 priority, s32 template);

void DrawSpriteActor(void *p);

typedef struct SpriteFadeWord {
    u32 other : 26;
    u32 alpha : 6;
} SpriteFadeWord;

static inline void ApplySpriteBlend(s32 alpha, s32 complement) {
    extern void *gCur3DSpriteEngine;
    u16 *volatile flags;
    void *engine;
    flags = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *flags = (*flags & ~0xC0) | 0x40;
    engine = *(void **)gCur3DSpriteEngine;
    M2C_FIELD(engine, u8 *, 0x51) = (u8)alpha;
    engine = *(void **)gCur3DSpriteEngine;
    M2C_FIELD(engine, u8 *, 0x52) = (u8)complement;
}


#pragma scheduling off
void UpdateSpriteFade(void *arg0);
#pragma scheduling reset
/* Animate a shown 3D sprite actor's slide: count the frames of the current
 * slide and ease its position from the slide origin to the target with an
 * EASE_OUT_QUAD (4) curve, then finish the slide's show/hide step. */
void UpdateSpriteSlide(void *p) {
void Show3DSprite(void *);void Hide3DSprite(void *);s32 EaseInterpolate(s32,s32,s32,s32,s32);
s32 slideMode,length,frame;
slideMode=(u32)(M2C_FIELD(p,u8 *,SPRITE_ACTOR_STATE)<<24)>>30;
if(!slideMode)return;
length=1;frame=0;
if(M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_DELAY)){M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_DELAY)--;return;}
if(M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_TIMER)==0 && slideMode==SPRITE_SLIDE_SHOW)Show3DSprite(p);
M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_TIMER)++;
switch((u32)(M2C_FIELD(p,u8 *,SPRITE_ACTOR_STATE)<<24)>>30){
case SPRITE_SLIDE_FORWARD:length=M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_LEN);frame=M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_TIMER);break;
case SPRITE_SLIDE_SHOW:length=M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_LEN);frame=M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_TIMER);break;
case SPRITE_SLIDE_REVERSE:length=M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_BACK_LEN);frame=length-M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_TIMER);break;
}
M2C_FIELD(p,s16 *,SPRITE_ACTOR_X)=EaseInterpolate(4,M2C_FIELD(p,s16 *,SPRITE_ACTOR_START_X),M2C_FIELD(p,s16 *,SPRITE_ACTOR_TARGET_X),frame,length);
M2C_FIELD(p,s16 *,SPRITE_ACTOR_Y)=EaseInterpolate(4,M2C_FIELD(p,s16 *,SPRITE_ACTOR_START_Y),M2C_FIELD(p,s16 *,SPRITE_ACTOR_TARGET_Y),frame,length);
if(M2C_FIELD(p,u8 *,SPRITE_ACTOR_SLIDE_TIMER)<length)return;
if(((u32)(M2C_FIELD(p,u8 *,SPRITE_ACTOR_STATE)<<24)>>30)==SPRITE_SLIDE_REVERSE)Hide3DSprite(p);
M2C_FIELD(p,u8 *,SPRITE_ACTOR_STATE)&=~0xc0;
}

/* Make a 3D sprite actor visible to the next draw by setting its visible bit. */
void Show3DSprite(void *sprite) {
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) =
        (M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_VISIBLE) | SPRITE_ACTOR_VISIBLE;
}

/* Hide a 3D sprite actor from the next draw by clearing its visible bit. */
void Hide3DSprite(void *sprite) {
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) = (u8) (M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_VISIBLE);
}

/* Show a 3D sprite actor: with no fade length, show it fully opaque (alpha
 * SPRITE_ACTOR_ALPHA_MAX) and clear any fade; otherwise start fading it in over
 * `frames` frames. */
void Show3DSpriteFade(void *sprite, s32 frames) {
    void Show3DSprite(void *);
    if (!frames) {
        Show3DSprite(sprite);
        M2C_FIELD(sprite, u32 *, SPRITE_ACTOR_SPLIT) = (M2C_FIELD(sprite, u32 *, SPRITE_ACTOR_SPLIT) & ~SPRITE_ACTOR_ALPHA_MASK) | (SPRITE_ACTOR_ALPHA_MAX << 26);
        M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) &= ~SPRITE_ACTOR_FADE_MASK;
        return;
    }
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_FADE_TIMER) = 0;
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_FADE_LEN) = frames;
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) = (M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_FADE_MASK) | (SPRITE_FADE_IN << 4);
}

/* Hide a sprite actor: with `frames` 0 it is hidden at once - fully transparent
 * and with the fade mode cleared - otherwise it starts fading out over `frames`. */
void Hide3DSpriteFade(void *sprite, s32 frames) {
    void Hide3DSprite(void *);
    if (!frames) {
        Hide3DSprite(sprite);
        M2C_FIELD(sprite, u32 *, SPRITE_ACTOR_SPLIT) &= ~SPRITE_ACTOR_ALPHA_MASK;
        M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) &= ~SPRITE_ACTOR_FADE_MASK;
        return;
    }
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_FADE_TIMER) = 0;
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_FADE_LEN) = frames;
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) = (M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_FADE_MASK) | (SPRITE_FADE_OUT << 4);
}

/* Set a 3D sprite's slide destination: the (targetX, targetY) point the slide
 * moves towards. */
void Set3DSpriteSlideTarget(void *sprite, s32 targetX, s32 targetY) {
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TARGET_X) = targetX;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TARGET_Y) = targetY;
}

/* Set a 3D sprite's forward slide length, in frames. */
void Set3DSpriteSlideLength(void *sprite, s32 length) {
    M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_LEN) = length;
}

/* Set a 3D sprite's slide origin: the (startX, startY) point the slide begins
 * from. */
void Set3DSpriteSlideStart(void *sprite, s16 startX, s32 startY) {
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_START_X) = startX;
    M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_START_Y) = startY;
}

/* Set a 3D sprite's reverse slide length, in frames. */
void Set3DSpriteSlideBackLength(void *sprite, s32 length) {
    M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_BACK_LEN) = length;
}

/* Set both ends of a 3D sprite's slide: the destination (targetX, targetY) and
 * the origin (startX, startY) it slides from. */
void Set3DSpriteSlideTargetAndStart(void *sprite, s16 targetX, s16 targetY, s16 startX, s32 startY) {
    Set3DSpriteSlideTarget(sprite, targetX, targetY);
    Set3DSpriteSlideStart(sprite, startX, startY);
}

/* Slide a 3D sprite in: set the slide's origin (startX, startY) and target
 * (targetX, targetY), give it a length in frames, then start it (SPRITE_SLIDE_SHOW). */
void Slide3DSpriteIn(void *sprite, s16 startX, s32 startY, s32 targetX, s32 targetY, s32 slideLen) {
    void Show3DSpriteSlide(void *);
    Set3DSpriteSlideTarget(sprite, targetX, targetY);
    Set3DSpriteSlideStart(sprite, startX, startY);
    Set3DSpriteSlideLength(sprite, slideLen);
    Show3DSpriteSlide(sprite);
}

/* Show a 3D sprite actor by sliding it in: keep the actor's current slide target,
 * give the slide `frames` frames and start it (mode SPRITE_SLIDE_SHOW). */
void Start3DSpriteSlideIn(void *sprite, s8 frames) {
    void Show3DSpriteSlide(void *);
    Set3DSpriteSlideTarget(sprite, M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TARGET_X), M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TARGET_Y));
    Set3DSpriteSlideLength(sprite, frames);
    Show3DSpriteSlide(sprite);
}

/* Show a 3D sprite by sliding it in: with no slide length, place it straight at
 * its target and show it; otherwise start the forward slide (mode SPRITE_SLIDE_SHOW). */
void Show3DSpriteSlide(void *sprite) {
    if (!M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_SLIDE_LEN)) {
        M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_X) = M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TARGET_X);
        M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_Y) = M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_TARGET_Y);
        M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_DELAY) = 0;
        M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) &= ~SPRITE_ACTOR_SLIDE_MODE_MASK;
        Show3DSprite(sprite);
        return;
    }
    if ((((u32)M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) << 24) >> 30) == SPRITE_SLIDE_SHOW) {
        return;
    }
    M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_TIMER) = 0;
    M2C_FIELD(sprite, s8 *, SPRITE_ACTOR_SLIDE_DELAY) = 0;
    M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) = (u8)((M2C_FIELD(sprite, u8 *, SPRITE_ACTOR_STATE) & ~SPRITE_ACTOR_SLIDE_MODE_MASK) | 0x80);
}

/* Slide a sprite out of view: start from the slide target (where it currently
 * sits) and move back to the slide start over `frames`, then hide it. */
void Slide3DSpriteOut(void *sprite, s32 targetX, s32 targetY, s16 startX, s32 startY, s32 frames) {
void Hide3DSpriteSlide(void *);
Set3DSpriteSlideTarget(sprite, targetX, targetY);
Set3DSpriteSlideStart(sprite, startX, startY);
Set3DSpriteSlideBackLength(sprite, frames);
Hide3DSpriteSlide(sprite);
}

/* Slide a 3D sprite back out: start from the origin it was slid in from, move
 * back over `frames` frames and hide it. */
void Start3DSpriteSlideOut(void *sprite, s8 frames) {
    void Hide3DSpriteSlide(void *);
    Set3DSpriteSlideStart(sprite, M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_START_X), M2C_FIELD(sprite, s16 *, SPRITE_ACTOR_START_Y));
    Set3DSpriteSlideBackLength(sprite, frames);
    Hide3DSpriteSlide(sprite);
}

