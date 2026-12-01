/* Split from main_020AC7DC.c; original range 0x020ACA8C–0x020ACE54. */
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

s32 ApplyScreenMode(M2C_UNK arg0) {
    s32 GetScreenMode(u8);
    void ConfigureScreenEngine(u8, s32, s32);
    extern s32 gCur3DSpriteEngine;
    extern s32 g3DSpriteEngineMain;
    s32 mode;
    u8 screen;
    u8 currentIsPrimary;
    u16 *volatile sp44;
    u16 *volatile sp40;
    u16 *volatile sp3c;
    u16 *volatile sp38;
    u16 *volatile sp34;
    u16 *volatile sp30;
    u16 *volatile sp2c;
    u16 *volatile sp28;
    u16 *volatile sp24;
    u16 *volatile sp20;
    u16 *volatile sp1c;
    u16 *volatile sp18;
    u16 *volatile sp14;
    u16 *volatile sp10;
    u16 *volatile spC;
    u16 *volatile sp8;
    u16 *volatile sp4;
    u16 *volatile sp0;

    if (gCur3DSpriteEngine == g3DSpriteEngineMain) {
        currentIsPrimary = 1;
    } else {
        currentIsPrimary = 0;
    }
    if (currentIsPrimary != 1) {
        screen = 1;
    } else {
        screen = 0;
    }
    if (arg0 == 3) {
        mode = GetScreenMode(screen);
        DeleteScreenTransitionSprites(screen);
        ConfigureScreenEngine(screen, 1, mode);
        switch (mode) {
        case 0:
            *(s8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x50) = -16;
            break;
        case 1:
            *(s8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x50) = 0x10;
            break;
        case 2:
            goto reset_engine;
        }
        goto epilogue;
    }

reset_engine:
    sp44 = (u16 *)*(u8 **)gCur3DSpriteEngine;
    *sp44 = *sp44 | 0x200;

    sp40 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp40 = *sp40 & ~1;

    sp3c = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp3c = *sp3c & ~2;

    sp38 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp38 = *sp38 & ~4;

    sp34 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp34 = *sp34 & ~8;

    sp30 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp30 = *sp30 & ~0x10;

    sp2c = (u16 *)*(u8 **)gCur3DSpriteEngine;
    *sp2c = *sp2c | 0x400;

    sp28 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp28 = *sp28 & ~0x100;

    sp24 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp24 = *sp24 & ~0x200;

    sp20 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp20 = *sp20 & ~0x400;

    sp1c = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp1c = *sp1c & ~0x800;

    sp18 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x0e);
    *sp18 = *sp18 & ~0x1000;

    sp14 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x10);
    *sp14 = (*sp14 & ~1) | 1;

    sp10 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x10);
    *sp10 = *sp10 | 0x2;

    spC = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x10);
    *spC = *spC | 0x4;

    sp8 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x10);
    *sp8 = *sp8 | 0x8;

    sp4 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x10);
    *sp4 = *sp4 | 0x10;

    sp0 = (u16 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x10);
    *sp0 = *sp0 | 0x20;

    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x48) = 0;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x4a) = 0;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x49) = 0xff;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x4b) = 0xc0;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x4c) = 1;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x4e) = 0;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x4d) = 0;
    *(u8 *)((u8 *)*(u8 **)gCur3DSpriteEngine + 0x4f) = 0xc0;

epilogue:
    return 0;
}

/* When the current screen's state flag shows its transition has finished (1),
 * apply that screen's display mode. */
void FinishCurrentScreenTransition(void);

/* Plays a display transition on the screen that is not the active one: unless the
 * transition is instant (length 0, which applies the mode at once), create its
 * sprite on `layer` there, animating `mode` for `length` frames. */
void CreateScreenTransitionSprite(s32 mode, s16 length, s32 layer);

/* Starts the screen-change transition on the screen the active 3D-sprite engine
 * draws to: a transition object slides the screen sideways (mode 0/1) or splits
 * it (mode 2) over `duration` frames.  A zero duration applies the mode at once
 * instead, and nothing is created when the screen is already set up for the
 * other kind of transition. */
void StartScreenFade(s32 mode, s16 duration, s32 createMode);

/* Creates a screen-change transition sprite on the screen that is not active,
 * attached as a child of `parent`: the parent's child count is incremented so it
 * is not updated and outlives the transition (the transition's destructor
 * releases it again).  A zero length applies the mode at once instead, and
 * nothing is created when the screen is already set up for the other kind of
 * transition. */
void CreateScreenTransitionChild(s32 mode, s16 length, s32 parent);

/* Starts a screen fade attached to a parent sprite (it counts as one of the
 * parent's children, so the parent waits for it): on the screen the active
 * 3D-sprite engine does NOT draw to, fades `mode` over `duration` frames.  A zero
 * duration applies the mode at once instead, and nothing is created when the
 * screen is already set up for a fade. */
void StartScreenFadeChild(s32 mode, s16 duration, s32 parent);

/* Starts a screen transition on the main screen, the sub screen, both screens
 * or whichever screen is active: switches gCur3DSpriteEngine to each engine in
 * turn and creates the transition sprite on the selected ones, then puts the
 * previous engine back. */
void CreateScreenTransitions(s32 mode, s16 length, s32 target, s32 variant);

/* Starts a screen fade on the main screen, the sub screen, both screens or
 * whichever screen is active: switches gCur3DSpriteEngine to each engine in
 * turn and creates the fade on the selected ones, then puts the previous engine
 * back. */
void StartScreenFades(s32 mode, s16 length, s32 target, s32 variant);

/* Creates a screen transition on the main screen, the sub screen, both screens
 * or whichever screen is active, each one attached as a child of `parent`
 * (unlike CreateScreenTransitions, the transition follows that sprite): switches
 * gCur3DSpriteEngine to each engine in turn and creates the transition sprite on
 * the selected ones, then puts the previous engine back. */
void CreateScreenTransitionChildren(s32 mode, s16 length, s32 target, s32 parent);

/* Starts a screen fade on the main screen, the sub screen, both screens or
 * whichever screen is active, each one attached as a child of `parent` (unlike
 * StartScreenFades, the fade follows that sprite): switches gCur3DSpriteEngine to
 * each engine in turn and creates the fade on the selected ones, then puts the
 * previous engine back. */
void StartScreenFadeChildren(s32 mode, s16 length, s32 target, s32 parent);

/* True while a screen change is still running: either a slide/split transition
 * or a fade is alive.  Screens wait for this before changing the display again. */
u8 IsScreenFadeActive(void);

/* Localize a map background's file name: for the two backgrounds (0x2E/0x2F) that
 * have a language-specific variant, replace the name in `nameBuffer` with the
 * localized one when the console is set to French; the buffer is returned either
 * way. */
M2C_UNK LocalizeMapBackgroundFileName(s32 background, M2C_UNK *nameBuffer);

/* Build a map background's ".narc" archive name: copy the background's base name,
 * append the extension and localize the result. */
void BuildMapBackgroundNarcName(s32 background);
