/* Split from main_020AC7DC.c; original range 0x020ACE54–0x020AD4A0. */
#include "common.h"
#include "ds3dsprite.h"

s32 *RecordsMenu_GetRecord(s32);

/* Per-frame update of a screen-fade transition sprite: advances its elapsed
 * frames and, on each screen it selected, eases its bank brightness (modes 0/1)
 * or split windows (mode 2); once the duration is reached it applies the new
 * screen mode and lets the sprite's animation finish. */
void ScreenFadeSprite_Update(void *fade);

s32 FindTransitionSpriteByType(M2C_UNK parent, s32 type);

/* Delete both transition sprites (screen transition and fade) attached to a parent. */
void DeleteScreenTransitionSprites(M2C_UNK parent);

void SetScreenMode(s32 mode);

s32 ApplyScreenMode(M2C_UNK arg0);

/* When the current screen's state flag shows its transition has finished (1),
 * apply that screen's display mode. */
void FinishCurrentScreenTransition(void) {
    s32 GetScreenFlag(u8);
    M2C_UNK ApplyScreenMode(M2C_UNK);
    extern s32 g3DSpriteEngineMain, gCur3DSpriteEngine;
    u8 isPrimary = gCur3DSpriteEngine == g3DSpriteEngineMain;
    u8 screen = isPrimary != 1;
    if (GetScreenFlag(screen) != 1)
        return;
    ApplyScreenMode(3);
}

/* Plays a display transition on the screen that is not the active one: unless the
 * transition is instant (length 0, which applies the mode at once), create its
 * sprite on `layer` there, animating `mode` for `length` frames. */
void CreateScreenTransitionSprite(s32 mode, s16 length, s32 layer) {
 void *CreateSpriteFromClass(M2C_UNK *, s32);
 s32 GetScreenFlag(u8);
 void SetScreenMode(s32);
 extern M2C_UNK gScreenTransitionClass;
 extern s32 g3DSpriteEngineMain, gCur3DSpriteEngine;
 s32 spriteLayer;
 u8 currentIsPrimary;
 u8 screen;
 void *sprite;
 if(gCur3DSpriteEngine == g3DSpriteEngineMain) currentIsPrimary=1; else currentIsPrimary=0;
 if(currentIsPrimary != 1) screen=1; else screen=0;
 spriteLayer=layer;
 if(spriteLayer==0) spriteLayer=7;
 if(length==0) {
 DeleteScreenTransitionSprites(screen);
 SetScreenMode(mode);
 return;
 }
 if(GetScreenFlag(screen)==0) return;
 DeleteScreenTransitionSprites(screen);
 sprite=CreateSpriteFromClass(&gScreenTransitionClass,spriteLayer);
 M2C_FIELD(sprite,s16 *,DS3D_SPRITE_Z)=screen;
 M2C_FIELD(sprite,u8 *,TRANSITION_SPRITE_SCREEN)=screen;
 M2C_FIELD(sprite,s16 *,TRANSITION_SPRITE_LENGTH)=length;
 M2C_FIELD(sprite,s32 *,TRANSITION_SPRITE_MODE)=mode;
 M2C_FIELD(sprite,s32 *,TRANSITION_SPRITE_PARENT)=0;
}

/* Starts the screen-change transition on the screen the active 3D-sprite engine
 * draws to: a transition object slides the screen sideways (mode 0/1) or splits
 * it (mode 2) over `duration` frames.  A zero duration applies the mode at once
 * instead, and nothing is created when the screen is already set up for the
 * other kind of transition. */
void StartScreenFade(s32 mode, s16 duration, s32 createMode) {
    void *CreateSpriteFromClass(M2C_UNK *, s32);
    s32 GetScreenFlag(u8);
    M2C_UNK ApplyScreenMode(M2C_UNK);
    extern M2C_UNK gScreenFadeClass;
    extern s32 g3DSpriteEngineMain, gCur3DSpriteEngine;
    s32 variant;
    u8 isPrimary;
    u8 screen;
    DS3DSpriteScreenFade *fade;

    if (gCur3DSpriteEngine == g3DSpriteEngineMain) isPrimary = 1; else isPrimary = 0;
    if (isPrimary != 1) screen = 1; else screen = 0;
    variant = createMode;
    if (variant == 0) variant = 7;
    if (duration == 0) {
        DeleteScreenTransitionSprites(screen);
        ApplyScreenMode(mode);
        return;
    }
    if (GetScreenFlag(screen) == 1) return;
    DeleteScreenTransitionSprites(screen);
    fade = CreateSpriteFromClass(&gScreenFadeClass, variant);
    M2C_FIELD(fade, s16 *, DS3D_SPRITE_Z) = screen;
    fade->screen = screen;
    fade->length = duration;
    fade->mode = mode;
    fade->resource = 0;
}

/* Creates a screen-change transition sprite on the screen that is not active,
 * attached as a child of `parent`: the parent's child count is incremented so it
 * is not updated and outlives the transition (the transition's destructor
 * releases it again).  A zero length applies the mode at once instead, and
 * nothing is created when the screen is already set up for the other kind of
 * transition. */
void CreateScreenTransitionChild(s32 mode, s16 length, s32 parent) {
void *CreateSpriteFromClass(M2C_UNK *, s32);
s32 GetScreenFlag(u8);
void SetScreenMode(s32);
M2C_UNK IncrementSpriteChildCount(s32);
extern M2C_UNK gScreenTransitionClass;
extern s32 g3DSpriteEngineMain, gCur3DSpriteEngine;
u8 isPrimary, screen;
void *sprite;
if(gCur3DSpriteEngine == g3DSpriteEngineMain) isPrimary=1; else isPrimary=0;
if(isPrimary != 1) screen=1; else screen=0;
if(length==0) {
DeleteScreenTransitionSprites(screen);
SetScreenMode(mode);
return;
}
if(GetScreenFlag(screen)==0) return;
DeleteScreenTransitionSprites(screen);
sprite=CreateSpriteFromClass(&gScreenTransitionClass,1);
M2C_FIELD(sprite,s16 *,DS3D_SPRITE_Z)=screen;
M2C_FIELD(sprite,u8 *,TRANSITION_SPRITE_SCREEN)=screen;
M2C_FIELD(sprite,s16 *,TRANSITION_SPRITE_LENGTH)=length;
M2C_FIELD(sprite,s32 *,TRANSITION_SPRITE_MODE)=mode;
M2C_FIELD(sprite,s32 *,TRANSITION_SPRITE_PARENT)=parent;
IncrementSpriteChildCount(parent);
}

/* Starts a screen fade attached to a parent sprite (it counts as one of the
 * parent's children, so the parent waits for it): on the screen the active
 * 3D-sprite engine does NOT draw to, fades `mode` over `duration` frames.  A zero
 * duration applies the mode at once instead, and nothing is created when the
 * screen is already set up for a fade. */
void StartScreenFadeChild(s32 mode, s16 duration, s32 parent) {
void *CreateSpriteFromClass(M2C_UNK *, s32);
s32 GetScreenFlag(u8);
M2C_UNK ApplyScreenMode(M2C_UNK);
M2C_UNK IncrementSpriteChildCount(s32);
extern M2C_UNK gScreenFadeClass;
extern s32 g3DSpriteEngineMain, gCur3DSpriteEngine;
u8 isPrimary, screen;
void *fade;
if(gCur3DSpriteEngine == g3DSpriteEngineMain) isPrimary=1; else isPrimary=0;
if(isPrimary != 1) screen=1; else screen=0;
if(duration==0) {
DeleteScreenTransitionSprites(screen);
ApplyScreenMode(mode);
return;
}
if(GetScreenFlag(screen)==1) return;
DeleteScreenTransitionSprites(screen);
fade=CreateSpriteFromClass(&gScreenFadeClass,1);
M2C_FIELD(fade,s16 *,DS3D_SPRITE_Z)=screen;
M2C_FIELD(fade,u8 *,TRANSITION_SPRITE_SCREEN)=screen;
M2C_FIELD(fade,s16 *,TRANSITION_SPRITE_LENGTH)=duration;
M2C_FIELD(fade,s32 *,TRANSITION_SPRITE_MODE)=mode;
M2C_FIELD(fade,s32 *,TRANSITION_SPRITE_PARENT)=parent;
IncrementSpriteChildCount(parent);
}

/* Starts a screen transition on the main screen, the sub screen, both screens
 * or whichever screen is active: switches gCur3DSpriteEngine to each engine in
 * turn and creates the transition sprite on the selected ones, then puts the
 * previous engine back. */
void CreateScreenTransitions(s32 mode, s16 length, s32 target, s32 variant) {
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    s32 savedEngine;
    s32 engine;
    s32 screen;

    savedEngine = gCur3DSpriteEngine;
    screen = 0;
    do {
        if (screen == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = engine;
        if (((target != DS3D_TARGET_MAIN) || (engine == g3DSpriteEngineMain)) &&
            ((target != DS3D_TARGET_SUB) || (engine == g3DSpriteEngineSub)) &&
            ((target != DS3D_TARGET_ACTIVE) || (engine == savedEngine))) {
            CreateScreenTransitionSprite(mode, length, variant);
        }
        screen += 1;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
}

/* Starts a screen fade on the main screen, the sub screen, both screens or
 * whichever screen is active: switches gCur3DSpriteEngine to each engine in
 * turn and creates the fade on the selected ones, then puts the previous engine
 * back. */
void StartScreenFades(s32 mode, s16 length, s32 target, s32 variant) {
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    s32 savedEngine;
    s32 engine;
    s32 screen;

    savedEngine = gCur3DSpriteEngine;
    screen = 0;
    do {
        if (screen == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = engine;
        if (((target != DS3D_TARGET_MAIN) || (engine == g3DSpriteEngineMain)) &&
            ((target != DS3D_TARGET_SUB) || (engine == g3DSpriteEngineSub)) &&
            ((target != DS3D_TARGET_ACTIVE) || (engine == savedEngine))) {
            StartScreenFade(mode, length, variant);
        }
        screen += 1;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
}

/* Creates a screen transition on the main screen, the sub screen, both screens
 * or whichever screen is active, each one attached as a child of `parent`
 * (unlike CreateScreenTransitions, the transition follows that sprite): switches
 * gCur3DSpriteEngine to each engine in turn and creates the transition sprite on
 * the selected ones, then puts the previous engine back. */
void CreateScreenTransitionChildren(s32 mode, s16 length, s32 target, s32 parent) {
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    s32 savedEngine;
    s32 engine;
    s32 screen;

    savedEngine = gCur3DSpriteEngine;
    screen = 0;
    do {
        if (screen == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = engine;
        if (((target != DS3D_TARGET_MAIN) || (engine == g3DSpriteEngineMain)) &&
            ((target != DS3D_TARGET_SUB) || (engine == g3DSpriteEngineSub)) &&
            ((target != DS3D_TARGET_ACTIVE) || (engine == savedEngine))) {
            CreateScreenTransitionChild(mode, length, parent);
        }
        screen += 1;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
}

/* Starts a screen fade on the main screen, the sub screen, both screens or
 * whichever screen is active, each one attached as a child of `parent` (unlike
 * StartScreenFades, the fade follows that sprite): switches gCur3DSpriteEngine to
 * each engine in turn and creates the fade on the selected ones, then puts the
 * previous engine back. */
void StartScreenFadeChildren(s32 mode, s16 length, s32 target, s32 parent) {
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    s32 savedEngine;
    s32 engine;
    s32 screen;

    savedEngine = gCur3DSpriteEngine;
    screen = 0;
    do {
        if (screen == 0) {
            engine = g3DSpriteEngineMain;
        } else {
            engine = g3DSpriteEngineSub;
        }
        gCur3DSpriteEngine = engine;
        if (((target != DS3D_TARGET_MAIN) || (engine == g3DSpriteEngineMain)) &&
            ((target != DS3D_TARGET_SUB) || (engine == g3DSpriteEngineSub)) &&
            ((target != DS3D_TARGET_ACTIVE) || (engine == savedEngine))) {
            StartScreenFadeChild(mode, length, parent);
        }
        screen += 1;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
}

/* True while a screen change is still running: either a slide/split transition
 * or a fade is alive.  Screens wait for this before changing the display again. */
u8 IsScreenFadeActive(void) {
    s32 FindObjectByClass(M2C_UNK *);
    extern M2C_UNK gScreenTransitionClass;
    extern M2C_UNK gScreenFadeClass;
    u8 active;

    if (FindObjectByClass(&gScreenTransitionClass) != 0) {
        return 1U;
    }
    if (FindObjectByClass(&gScreenFadeClass) != 0) {
        active = 1;
    } else {
        active = 0;
    }
    return active;
}

/* Localize a map background's file name: for the two backgrounds (0x2E/0x2F) that
 * have a language-specific variant, replace the name in `nameBuffer` with the
 * localized one when the console is set to French; the buffer is returned either
 * way. */
M2C_UNK LocalizeMapBackgroundFileName(s32 background, M2C_UNK *nameBuffer) {
    u8 GetLanguage(void);
    M2C_UNK *GetLocalizedFileName(s32);

    if ((background != 0x2E) && (background != 0x2F)) {
        goto done;
    }
    if (GetLanguage() != LANGUAGE_FRENCH) {
        goto done;
    }
    return (M2C_UNK) GetLocalizedFileName((s32) nameBuffer);
done:
    return (M2C_UNK) nameBuffer;
}

/* Build a map background's ".narc" archive name: copy the background's base name,
 * append the extension and localize the result. */
void BuildMapBackgroundNarcName(s32 background) {
 M2C_UNK StringCopy(M2C_UNK *, s32);
 M2C_UNK StringAppend(M2C_UNK *, M2C_UNK *);
 M2C_UNK LocalizeMapBackgroundFileName(s32, M2C_UNK *);
 extern s32 gMapBackgroundNames[];
 extern M2C_UNK gNarcFileExtension, gMapBackgroundNarcName;
 StringCopy(&gMapBackgroundNarcName, gMapBackgroundNames[background]);
 StringAppend(&gMapBackgroundNarcName, &gNarcFileExtension);
 LocalizeMapBackgroundFileName(background, &gMapBackgroundNarcName);
}
