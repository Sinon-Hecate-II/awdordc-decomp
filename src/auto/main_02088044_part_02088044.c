/* Split from main_02088044.c; original range 0x02088044–0x020883BC. */
#include "common.h"
#include "fs.h"
#include "ds3dsprite.h"
#include "ov009_link.h"
typedef struct { u32 words[2]; } Unk0200FilePair;

void SpriteCellListUpdateTouch(void *arg0) {
    void *SpriteCellListFindCell();
    M2C_UNK SpriteCellListSelectCell(void *, void *);
    s32 WidgetRectContainsPoint(void *, void *, u16, u16);
    s32 SpriteCellListBackgroundHit(void *, u16, u16);
    extern void *gTouchState;
    void *temp_r1_3;
    s8 temp_r1_2;
    u16 temp_r0;
    u16 temp_r1;
    u16 temp_r2;
    u32 var_r0;
    u32 var_r0_2;
    u8 temp_r0_5;
    void *temp_r0_2;
    void *temp_r0_3;
    void *var_r4;
    s32 var_r5;
    void *temp_r0_4;

    M2C_FIELD(arg0, s8 *, 0xA) = -1;
    M2C_FIELD(arg0, s8 *, 9) = -1;
    M2C_FIELD(arg0, s8 *, 0xB) = -1;
    var_r5 = 0;
    M2C_FIELD(arg0, s8 *, 0xD) = 0;
    M2C_FIELD(arg0, s8 *, 0xC) = -1;
    if (M2C_FIELD(gTouchState, u8 *, 0x12) != 0) {
        var_r4 = M2C_FIELD(arg0, void **, 0x14);
        if ((s32) M2C_FIELD(arg0, u16 *, 0x10) > 0) {
loop_2:
            if ((M2C_FIELD(var_r4, u16 *, 0xA) != 0) && (WidgetRectContainsPoint(arg0, var_r4, M2C_FIELD(gTouchState, u16 *, 0), M2C_FIELD(gTouchState, u16 *, 2)) != 0)) {
                if (M2C_FIELD(gTouchState, u8 *, 0x14) != 0) {
                    M2C_FIELD(arg0, s8 *, 8) = (s8) M2C_FIELD(var_r4, u16 *, 8);
                    M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                    temp_r0 = M2C_FIELD(var_r4, u16 *, 0xA);
                    if (temp_r0 & 1) {
                        if (temp_r0 & 0x20) {
                            temp_r0_2 = M2C_FIELD(arg0, void **, 0);
                            if ((temp_r0_2 != NULL) && (temp_r1 = M2C_FIELD(var_r4, u16 *, 8), (temp_r1 == M2C_FIELD(temp_r0_2, u16 *, 8)))) {
                                M2C_FIELD(arg0, s8 *, 0xB) = (s8) temp_r1;
                            } else {
                                SpriteCellListSelectCell(arg0, var_r4);
                            }
                        } else {
                            M2C_FIELD(arg0, s8 *, 0xB) = (s8) M2C_FIELD(var_r4, u16 *, 8);
                            SpriteCellListSelectCell(arg0, var_r4);
                        }
                    } else if (temp_r0 & 0xC) {
                        SpriteCellListSelectCell(arg0, var_r4);
                    }
                } else {
                    temp_r2 = M2C_FIELD(var_r4, u16 *, 8);
                    if (temp_r2 == M2C_FIELD(arg0, s8 *, 8)) {
                        if ((M2C_FIELD(gTouchState, u8 *, 0x13) != 0) && (M2C_FIELD(var_r4, u16 *, 0xA) & 0x10)) {
                            M2C_FIELD(arg0, s8 *, 0xB) = (s8) temp_r2;
                            M2C_FIELD(arg0, u8 *, 0xE) = 1U;
                        }
                    } else {
                        M2C_FIELD(arg0, s8 *, 8) = -1;
                        if (M2C_FIELD(gTouchState, u8 *, 0x13) != 0) {
                            M2C_FIELD(arg0, u8 *, 0xE) = 1U;
                            if (M2C_FIELD(var_r4, u16 *, 0xA) & 0x10) {
                                M2C_FIELD(arg0, s8 *, 0xB) = (s8) M2C_FIELD(var_r4, u16 *, 8);
                            }
                        } else {
                            M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                        }
                        if (M2C_FIELD(var_r4, u16 *, 0xA) & 8) {
                            SpriteCellListSelectCell(arg0, var_r4);
                        }
                    }
                }
                M2C_FIELD(arg0, s8 *, 0xC) = (s8) M2C_FIELD(var_r4, u16 *, 8);
            } else {
                var_r5 += 1;
                var_r4 += 0xC;
                if (var_r5 < (s32) M2C_FIELD(arg0, u16 *, 0x10)) {
                    goto loop_2;
                }
            }
        }
        if (var_r5 == M2C_FIELD(arg0, u16 *, 0x10)) {
            if ((M2C_FIELD(arg0, u16 *, 0x22) != 0) && (SpriteCellListBackgroundHit(arg0, M2C_FIELD(gTouchState, u16 *, 0), M2C_FIELD(gTouchState, u16 *, 2)) != 0)) {
                if (M2C_FIELD(gTouchState, u8 *, 0x14) != 0) {
                    M2C_FIELD(arg0, s8 *, 8) = -2;
                    M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                    if (M2C_FIELD(arg0, u16 *, 0x22) & 1) {
                        M2C_FIELD(arg0, s8 *, 0xD) = 1;
                    }
                } else if (M2C_FIELD(arg0, s8 *, 8) == -2) {
                    M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                } else {
                    M2C_FIELD(arg0, s8 *, 8) = -1;
                    M2C_FIELD(arg0, u8 *, 0xE) = 0U;
                }
            } else {
                M2C_FIELD(arg0, s8 *, 8) = -1;
                M2C_FIELD(arg0, u8 *, 0xE) = 0U;
            }
        }
    } else if (M2C_FIELD(gTouchState, u8 *, 0x16) != 0) {
        temp_r1_2 = M2C_FIELD(arg0, s8 *, 8);
        if ((temp_r1_2 != -1) && ((u32) M2C_FIELD(gTouchState, u8 *, 0x10) < 0x1EU)) {
            if (temp_r1_2 != -2) {
                temp_r0_3 = SpriteCellListFindCell();
                if ((WidgetRectContainsPoint(arg0, temp_r0_3, M2C_FIELD(gTouchState, u16 *, 0), M2C_FIELD(gTouchState, u16 *, 2)) != 0) && (M2C_FIELD(temp_r0_3, u16 *, 0xA) & 2)) {
                    if (M2C_FIELD(arg0, u8 *, 0xE) == 0) {
                        M2C_FIELD(arg0, s8 *, 0xB) = (s8) M2C_FIELD(arg0, s8 *, 8);
                    }
                }
            } else if ((SpriteCellListBackgroundHit(arg0, M2C_FIELD(gTouchState, u16 *, 0), M2C_FIELD(gTouchState, u16 *, 2)) != 0) && (M2C_FIELD(arg0, u16 *, 0x22) & 2)) {
                M2C_FIELD(arg0, s8 *, 0xD) = 1;
            }
        }
        M2C_FIELD(arg0, s8 *, 8) = -1;
        M2C_FIELD(arg0, u8 *, 0xE) = 0U;
    } else {
        M2C_FIELD(arg0, s8 *, 8) = -1;
        M2C_FIELD(arg0, u8 *, 0xE) = 0U;
    }
    if (M2C_FIELD(arg0, u8 *, 0xF) == 0) {
        temp_r1_3 = M2C_FIELD(arg0, void **, 4);
        if (temp_r1_3 != M2C_FIELD(arg0, void **, 0)) {
            if (temp_r1_3 != NULL) {
                var_r0 = M2C_FIELD(temp_r1_3, u16 *, 8);
            } else {
                var_r0 = -1U;
            }
            M2C_FIELD(arg0, s8 *, 0xA) = (s8) var_r0;
            temp_r0_4 = M2C_FIELD(arg0, void **, 0);
            if (temp_r0_4 != NULL) {
                var_r0_2 = M2C_FIELD(temp_r0_4, u16 *, 8);
            } else {
                var_r0_2 = -1U;
            }
            M2C_FIELD(arg0, s8 *, 9) = (s8) var_r0_2;
        }
    }
    temp_r0_5 = M2C_FIELD(arg0, u8 *, 0xF);
    if ((u32) temp_r0_5 < 0xFFU) {
        M2C_FIELD(arg0, u8 *, 0xF) = (u8) (temp_r0_5 + 1);
    }
}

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

