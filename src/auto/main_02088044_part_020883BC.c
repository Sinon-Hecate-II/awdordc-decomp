/* Split from main_02088044.c; original range 0x020883BC–0x02088774. */
#include "common.h"
#include "fs.h"
#include "ds3dsprite.h"
#include "ov009_link.h"
typedef struct { u32 words[2]; } Unk0200FilePair;

void SpriteCellListUpdateTouch(void *arg0);

/* Reset the resource manager at boot: clear every slot's loaded flag, then load
 * the two resources the game starts with (slots 0 and 4). */
void InitResourceSystem(void) {
    M2C_UNK LoadResource(M2C_UNK);
    extern M2C_UNK gResourceLoaded;
    s32 slot;
    u8 *flag;
    slot = 0;
    flag = (u8 *)&gResourceLoaded;
    do {
        *flag++ = 0;
        slot++;
    } while (slot < RESOURCE_SLOT_COUNT);
    LoadResource(0);
    LoadResource(4);
}

/* Load resource file `index` of the game's data archive into memory unless it
 * is already loaded: read its file header, open its range, clear the BSS after
 * the data, copy the data in 0x2800-byte chunks and run the file's initializers. */
M2C_UNK LoadResource(M2C_UNK index) {
    extern M2C_UNK gResourceLoaded, gResourceFileIds;
    s32 LoadFileHeader(void *, s32, s32);
    void InitFileRequest(void *);
    void BuildFileRange(void *, void *);
    s32 OpenFileRange(void *, Unk0200FilePair);
    void ClearFileBss(void *);
    s32 FileRead(void *, void *, s32);
    void CloseFileRequest(void *);
    void CompleteFileLoad(void *);
    M2C_UNK ClearAndRestoreInterrupts(void);

    Unk0200FilePair range;
    FSFileHeader header;
    u32 request[18];
    s32 size;
    u8 *dest;
    s32 offset, chunk;
    u32 loaded;

    loaded = ((u8 *) &gResourceLoaded)[index];
    if (loaded == 1) return loaded;
    if (!LoadFileHeader(&header, 0, ((s32 *) &gResourceFileIds)[index])) return;
    InitFileRequest(request);
    BuildFileRange(&range, &header);
    if (!OpenFileRange(request, range)) return;
    ClearFileBss(&header);
    size = request[10] - request[9];
    dest = (u8 *) header.data;
    for (offset = 0; offset < size; offset += 0x2800) {
        chunk = size - offset;
        if (chunk >= 0x2800) chunk = 0x2800;
        if (chunk != FileRead(request, dest + offset, chunk)) {
            CloseFileRequest(request);
            return;
        }
    }
    CloseFileRequest(request);
    CompleteFileLoad(&header);
    ((u8 *) &gResourceLoaded)[index] = 1;
    ClearAndRestoreInterrupts();
}

/* Unload resource slot `index` when it is loaded: drop its archive file from the
 * module loader, clear the loaded flag if the drop succeeded, then commit. */
void UnloadResource(u8 index) {
 s32 UnloadFileModule(M2C_UNK, s32);
 M2C_UNK ClearAndRestoreInterrupts();
 extern M2C_UNK gResourceFileIds, gResourceLoaded;
 if (M2C_FIELD(&gResourceLoaded, u8 *, index) == 0) return;
 if (UnloadFileModule(0, ((s32 *)&gResourceFileIds)[index]) == 1) M2C_FIELD(&gResourceLoaded, u8 *, index) = 0;
 ClearAndRestoreInterrupts();
}

/* Unload every loaded resource that shares a memory group with slot `index`
 * (their gResourceDependencyMasks entries intersect), so that `index` can be
 * loaded into the freed memory. */
void UnloadConflictingResources(s32 index) {
    extern M2C_UNK gResourceDependencyMasks;
    s32 i;
    u8 *p;
    p = (u8 *)&gResourceDependencyMasks;
    i = 0;
    do {
        if ((*p & ((u8 *)&gResourceDependencyMasks)[index]) && IsResourceLoaded((u8)i) != 0) UnloadResource(i);
        i++;
        p++;
    } while (i < RESOURCE_SLOT_COUNT);
}

/* Whether archive resource `slot` is currently loaded in memory. */
s32 IsResourceLoaded(s32 slot) {
    extern M2C_UNK gResourceLoaded;
    return M2C_FIELD(&gResourceLoaded, u8 *, slot);
}

/* Ensure resource slot 0 (one of the two resources the game keeps loaded across
 * game modes, with slot 4) is in memory: do nothing when it already is, otherwise
 * free the resources sharing its memory group and load it. */
void EnsureResource0Loaded(void) {
    if (IsResourceLoaded(0) != 0) {
        return;
    }
    UnloadConflictingResources(0);
    LoadResource(0);
}

/* Make sure archive resource slot 2 is in memory: if it is already loaded, do
 * nothing; otherwise free the resources that share its memory group and load it. */
void EnsureResource2Loaded(void) {
    if (IsResourceLoaded(2) != 0) {
        return;
    }
    UnloadConflictingResources(2);
    LoadResource(2);
}

/* Release archive resource slot 2 (the counterpart of EnsureResource2Loaded). */
void UnloadResource2(void) {
    UnloadResource(2);
}

/* Ensure the unit-graphics resource (slot 3) is in memory: do nothing when it is
 * already loaded, otherwise free the resources sharing its memory group and load
 * it. */
void LoadUnitGraphics(void) {
    if (IsResourceLoaded(RESOURCE_UNIT_GRAPHICS) != 0) {
        return;
    }
    UnloadConflictingResources(RESOURCE_UNIT_GRAPHICS);
    LoadResource(RESOURCE_UNIT_GRAPHICS);
}

/* Release the unit sprite graphics resource from memory. */
void UnloadUnitGraphics(void) {
    UnloadResource(RESOURCE_UNIT_GRAPHICS);
}

/* Make sure resource slot 4 is in memory: if it already is, do nothing;
 * otherwise drop the resources that share its memory group and load it.  Slot 4
 * is one of the two resources the game keeps loaded across game modes (with
 * slot 0), reloaded after the front end and when a battle starts or ends. */
void EnsureResource4Loaded(void) {
    if (IsResourceLoaded(4) != 0) {
        return;
    }
    UnloadConflictingResources(4);
    LoadResource(4);
}

/* Ensure archive resource slot 5 is in memory: if it is not loaded yet, unload
 * the resources that share its memory group and read it in. */
void EnsureResource5Loaded(void) {
    if (IsResourceLoaded(5) != 0) {
        return;
    }
    UnloadConflictingResources(5);
    LoadResource(5);
}

/* Ensure archive resource slot 6 is in memory: if it is not loaded yet, unload
 * the resources that share its memory group and read it in. */
void EnsureResource6Loaded(void) {
    if (IsResourceLoaded(6) != 0) {
        return;
    }
    UnloadConflictingResources(6);
    LoadResource(6);
}

/* Ensure archive resource slot 7 is in memory: if it is not loaded yet, unload
 * the resources that share its memory group and read it in. */
void EnsureResource7Loaded(void) {
    if (IsResourceLoaded(7) != 0) {
        return;
    }
    UnloadConflictingResources(7);
    LoadResource(7);
}

/* Ensure the ov009 single-card (Download Play) link overlay (resource slot 9,
 * NET_RESOURCE_LINK) is in memory: do nothing when it is already loaded, otherwise
 * free the resources sharing its memory group and load it. */
void LoadLinkOverlay(void) {
    if (IsResourceLoaded(NET_RESOURCE_LINK) != 0) {
        return;
    }
    UnloadConflictingResources(NET_RESOURCE_LINK);
    LoadResource(NET_RESOURCE_LINK);
}

/* Ensure the online (WFC) overlay resource (NET_RESOURCE_ONLINE) is in memory:
 * if it is not loaded yet, unload the resources that share its memory group and
 * read it in. */
void LoadOnlineOverlay(void) {
    if (IsResourceLoaded(NET_RESOURCE_ONLINE) != 0) {
        return;
    }
    UnloadConflictingResources(NET_RESOURCE_ONLINE);
    LoadResource(NET_RESOURCE_ONLINE);
}

/* Make sure the ov001 front-end overlay is in memory before it is run: when it
 * is not loaded yet, drop the resources that share its memory group and load it. */
void EnsureFrontEndOverlayLoaded(void) {
    if (IsResourceLoaded(RESOURCE_FRONT_END) != 0) {
        return;
    }
    UnloadConflictingResources(RESOURCE_FRONT_END);
    LoadResource(RESOURCE_FRONT_END);
}

/* Ensure the ending resource (archive slot 0xB) is in memory: if it is not
 * loaded yet, unload the resources that share its memory group and read it in. */
void EnsureEndingResourceLoaded(void) {
    if (IsResourceLoaded(0xB) != 0) {
        return;
    }
    UnloadConflictingResources(0xB);
    LoadResource(0xB);
}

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

