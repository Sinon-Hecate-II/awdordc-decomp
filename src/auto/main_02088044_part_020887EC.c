/* Split from main_02088044.c; original range 0x020887EC–0x02088C78. */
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

void DrawSpriteActor(void *p){
s32 func_01ff8f90(s32,s32,s32);void AddSprite(u16,u16,u16,s32,s32);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub,*g3DSpriteEngineMain;
void *saved,*bank; s32 i;u32 mode,flags;u16 x,y,attr,pal;u32 shift,tile,part;
if(M2C_FIELD(p,s32 *,0x44)==0)return;
if((M2C_FIELD(p,u32 *,0x40)>>26)==0)return;
if(((u32)(M2C_FIELD(p,u8 *,0x48)<<31)>>31)==0)return;
if(!func_01ff8f90(M2C_FIELD(p,s16 *,0x34)+M2C_FIELD(p,s16 *,0x38),M2C_FIELD(p,s16 *,0x36)+M2C_FIELD(p,s16 *,0x3a),M2C_FIELD(p,s32 *,0x44)))return;
saved=gCur3DSpriteEngine;
for(i=0;i<2;i++){
if(i==0)bank=g3DSpriteEngineMain;else bank=g3DSpriteEngineSub;
gCur3DSpriteEngine=bank;mode=(u32)(M2C_FIELD(p,u8 *,0x48)<<28)>>29;
if((mode!=0||bank==g3DSpriteEngineMain)&&(mode!=1||bank==g3DSpriteEngineSub)&&(mode!=3||bank==saved)){
shift=(u32)(M2C_FIELD(M2C_FIELD(bank,void **,0),u16 *,0)<<17)>>30;
flags=M2C_FIELD(p,u32 *,0x40);
tile=M2C_FIELD(p,u16 *,0x3e);
pal=(u16)((flags<<6)>>24);
part=(tile>>shift)&0x3ff;
part|=(u16)(pal<<12);
attr=(u16)(part|M2C_FIELD(p,u16 *,0x3c));

y=(M2C_FIELD(p,s16 *,0x36)+M2C_FIELD(p,s16 *,0x3a))&255;
if((flags>>26)!=16)y|=0x400;
AddSprite((u16)((M2C_FIELD(p,s16 *,0x34)+M2C_FIELD(p,s16 *,0x38))&0x1ff),y,attr,M2C_FIELD(p,s32 *,0x44),M2C_FIELD(p,s8 *,0x49));
}}gCur3DSpriteEngine=saved;
}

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
void UpdateSpriteFade(void *arg0) {
    void Show3DSprite(void *);
    void Hide3DSprite(void *);
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    extern void *gCur3DSpriteEngine, *g3DSpriteEngineSub, *g3DSpriteEngineMain;

    u16 *volatile flags0;
    u16 *volatile flags1;
    u16 *volatile flags2;
    u16 *volatile flags3;
    u16 *volatile flags4;
    u16 *volatile flags5;
    u16 *volatile flags6;
    u16 *volatile flags7;
    u16 *volatile flags8;
    u16 *volatile flags9;
    void *previousEngine;
    void *engine;
    void *chosen;
    s32 visibility;
    int i;
    s32 top2;
    s32 category;

    top2 = (s32)(((u32)(unsigned char)M2C_FIELD(arg0, u8 *, 0x48) << 26) >> 30);
    if (top2 == 0) {
        return;
    }
    if (M2C_FIELD(arg0, u8 *, 0x4b) == 0 && top2 == 1) {
        Show3DSprite(arg0);
    }
        M2C_FIELD(arg0, u8 *, 0x4b) = (u8)(M2C_FIELD(arg0, u8 *, 0x4b) + 1);
        visibility = EaseInterpolate(4, 0, 0x10, M2C_FIELD(arg0, u8 *, 0x4b), M2C_FIELD(arg0, u8 *, 0x4a));
        M2C_FIELD(arg0, SpriteFadeWord *, 0x40).alpha = visibility;
        if ((((u32)M2C_FIELD(arg0, u8 *, 0x48) << 26) >> 30) == 2) {
            M2C_FIELD(arg0, SpriteFadeWord *, 0x40).alpha =
                16 - M2C_FIELD(arg0, SpriteFadeWord *, 0x40).alpha;
        }

    previousEngine = gCur3DSpriteEngine;

    for (i = 0; i < 2; i++) {
        if (i == 0) {
            chosen = g3DSpriteEngineMain;
        } else {
            chosen = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = chosen;
        category = (s32)(((u32)M2C_FIELD(arg0, u8 *, 0x48) << 28) >> 29);
        if (category == 0 && chosen != g3DSpriteEngineMain) {
            continue;
        }
        if (category == 1 && chosen != g3DSpriteEngineSub) {
            continue;
        }
        if (category == 3 && chosen != previousEngine) {
            continue;
        }

        engine = M2C_FIELD(chosen, void **, 0);
        flags0 = (u16 *)((u8 *)engine + 0x12);
        *flags0 = (u16)(*flags0 & ~0x1);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags1 = (u16 *)((u8 *)engine + 0x12);
        *flags1 = (u16)(*flags1 & ~0x2);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags2 = (u16 *)((u8 *)engine + 0x12);
        *flags2 = (u16)(*flags2 & ~0x4);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags3 = (u16 *)((u8 *)engine + 0x12);
        *flags3 = (u16)(*flags3 & ~0x8);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags4 = (u16 *)((u8 *)engine + 0x12);
        *flags4 = (u16)(*flags4 & ~0x10);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags5 = (u16 *)((u8 *)engine + 0x12);
        *flags5 = (u16)(*flags5 | 0x100);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags6 = (u16 *)((u8 *)engine + 0x12);
        *flags6 = (u16)(*flags6 | 0x200);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags7 = (u16 *)((u8 *)engine + 0x12);
        *flags7 = (u16)(*flags7 | 0x400);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags8 = (u16 *)((u8 *)engine + 0x12);
        *flags8 = (u16)(*flags8 | 0x800);

        engine = M2C_FIELD(gCur3DSpriteEngine, void **, 0);
        flags9 = (u16 *)((u8 *)engine + 0x12);
        *flags9 = (u16)(*flags9 & ~0x1000);

        {
            s32 alpha = M2C_FIELD(arg0, SpriteFadeWord *, 0x40).alpha;
            ApplySpriteBlend(alpha, 16 - alpha);
        }
    }

    gCur3DSpriteEngine = previousEngine;
    if ((u8)M2C_FIELD(arg0, u8 *, 0x4b) < (u8)M2C_FIELD(arg0, u8 *, 0x4a)) {
        return;
    }
    if ((((u32)M2C_FIELD(arg0, u8 *, 0x48) << 26) >> 30) == 2) {
        Hide3DSprite(arg0);
    }
        M2C_FIELD(arg0, u8 *, 0x48) = (u8)(M2C_FIELD(arg0, u8 *, 0x48) & ~0x30);
}
#pragma scheduling reset
/* Animate a shown 3D sprite actor's slide: count the frames of the current
 * slide and ease its position from the slide origin to the target with an
 * EASE_OUT_QUAD (4) curve, then finish the slide's show/hide step. */
void UpdateSpriteSlide(void *p);

/* Make a 3D sprite actor visible to the next draw by setting its visible bit. */
void Show3DSprite(void *sprite);

/* Hide a 3D sprite actor from the next draw by clearing its visible bit. */
void Hide3DSprite(void *sprite);

/* Show a 3D sprite actor: with no fade length, show it fully opaque (alpha
 * SPRITE_ACTOR_ALPHA_MAX) and clear any fade; otherwise start fading it in over
 * `frames` frames. */
void Show3DSpriteFade(void *sprite, s32 frames);

/* Hide a sprite actor: with `frames` 0 it is hidden at once - fully transparent
 * and with the fade mode cleared - otherwise it starts fading out over `frames`. */
void Hide3DSpriteFade(void *sprite, s32 frames);

/* Set a 3D sprite's slide destination: the (targetX, targetY) point the slide
 * moves towards. */
void Set3DSpriteSlideTarget(void *sprite, s32 targetX, s32 targetY);

/* Set a 3D sprite's forward slide length, in frames. */
void Set3DSpriteSlideLength(void *sprite, s32 length);

/* Set a 3D sprite's slide origin: the (startX, startY) point the slide begins
 * from. */
void Set3DSpriteSlideStart(void *sprite, s16 startX, s32 startY);

/* Set a 3D sprite's reverse slide length, in frames. */
void Set3DSpriteSlideBackLength(void *sprite, s32 length);

/* Set both ends of a 3D sprite's slide: the destination (targetX, targetY) and
 * the origin (startX, startY) it slides from. */
void Set3DSpriteSlideTargetAndStart(void *sprite, s16 targetX, s16 targetY, s16 startX, s32 startY);

/* Slide a 3D sprite in: set the slide's origin (startX, startY) and target
 * (targetX, targetY), give it a length in frames, then start it (SPRITE_SLIDE_SHOW). */
void Slide3DSpriteIn(void *sprite, s16 startX, s32 startY, s32 targetX, s32 targetY, s32 slideLen);

/* Show a 3D sprite actor by sliding it in: keep the actor's current slide target,
 * give the slide `frames` frames and start it (mode SPRITE_SLIDE_SHOW). */
void Start3DSpriteSlideIn(void *sprite, s8 frames);

/* Show a 3D sprite by sliding it in: with no slide length, place it straight at
 * its target and show it; otherwise start the forward slide (mode SPRITE_SLIDE_SHOW). */
void Show3DSpriteSlide(void *sprite);

/* Slide a sprite out of view: start from the slide target (where it currently
 * sits) and move back to the slide start over `frames`, then hide it. */
void Slide3DSpriteOut(void *sprite, s32 targetX, s32 targetY, s16 startX, s32 startY, s32 frames);

/* Slide a 3D sprite back out: start from the origin it was slid in from, move
 * back over `frames` frames and hide it. */
void Start3DSpriteSlideOut(void *sprite, s8 frames);

