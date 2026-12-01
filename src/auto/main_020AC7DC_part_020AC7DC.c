/* Split from main_020AC7DC.c; original range 0x020AC7DC–0x020ACA8C. */
#include "common.h"
#include "ds3dsprite.h"

s32 *RecordsMenu_GetRecord(s32);

/* Per-frame update of a screen-fade transition sprite: advances its elapsed
 * frames and, on each screen it selected, eases its bank brightness (modes 0/1)
 * or split windows (mode 2); once the duration is reached it applies the new
 * screen mode and lets the sprite's animation finish. */
void ScreenFadeSprite_Update(void *fade) {
extern s32 gCur3DSpriteEngine,g3DSpriteEngineSub,g3DSpriteEngineMain;
s32 EaseInterpolate(s32,s32,s32,s32,s32);
s32 amount; register s8 pos,neg;s32 savedEngine,engine; register s32 i;u8 screenMode;
M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_ELAPSED)++;
amount=EaseInterpolate(0,0,16,M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_ELAPSED),M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_LENGTH));

savedEngine=gCur3DSpriteEngine;
i=0;

do {
if(i==0)engine=g3DSpriteEngineMain;else engine=g3DSpriteEngineSub;
gCur3DSpriteEngine=engine;
screenMode=M2C_FIELD(fade,u8 *,TRANSITION_SPRITE_SCREEN);
if(screenMode==0 && engine!=g3DSpriteEngineMain)goto next;
if(screenMode==1 && engine!=g3DSpriteEngineSub)goto next;
if(screenMode==3 && engine!=savedEngine)goto next;
switch(M2C_FIELD(fade,s32 *,TRANSITION_SPRITE_MODE)){
case 0:M2C_FIELD(M2C_FIELD(engine,void **,0),s8 *,0x50)=(s8)-amount;break;
case 1:M2C_FIELD(M2C_FIELD(engine,void **,0),s8 *,0x50)=(s8)amount;break;
case 2:UpdateSplitTransition(M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_LENGTH)-M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_ELAPSED));break;
}
if(M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_ELAPSED)>=M2C_FIELD(fade,u16 *,TRANSITION_SPRITE_LENGTH)){
ApplyScreenMode((u8)M2C_FIELD(fade,s32 *,TRANSITION_SPRITE_MODE));
Sprite_ResumeAnimation(fade);
}
next: i++;
}while(i<2);
gCur3DSpriteEngine=savedEngine;
if(M2C_FIELD(fade,s32 *,0x18)==1)Apply3DSpriteBanksForScreen(M2C_FIELD(fade,u8 *,TRANSITION_SPRITE_SCREEN));
}

s32 FindTransitionSpriteByType(M2C_UNK parent, s32 type) {
    s32 Find3DSpriteByClassAndZ(M2C_UNK *, M2C_UNK);
    extern M2C_UNK gScreenTransitionClass, gScreenFadeClass;
    switch (type) {
    case 0:
        return Find3DSpriteByClassAndZ(&gScreenTransitionClass, parent);
    case 1:
        return Find3DSpriteByClassAndZ(&gScreenFadeClass, parent);
    default:
        return 0;
    }
}

/* Delete both transition sprites (screen transition and fade) attached to a parent. */
void DeleteScreenTransitionSprites(M2C_UNK parent) {
    void DeleteSpriteObject(M2C_UNK);
    s32 FindTransitionSpriteByType(M2C_UNK, s32);
    DeleteSpriteObject(FindTransitionSpriteByType(parent, 0));
    DeleteSpriteObject(FindTransitionSpriteByType(parent, 1));
}

void SetScreenMode(s32 mode) {
s32 GetScreenMode(u8); void ConfigureScreenEngine(u8,s32,s32);
extern s32 gCur3DSpriteEngine,g3DSpriteEngineMain;
u8 currentIsPrimary, screen; u16 *volatile p; u16 *volatile q;
if(gCur3DSpriteEngine==g3DSpriteEngineMain)currentIsPrimary=1;else currentIsPrimary=0;
if(currentIsPrimary!=1)screen=1;else screen=0;
if(mode==3)mode=GetScreenMode(screen);
DeleteScreenTransitionSprites(screen);ConfigureScreenEngine(screen,0,mode);
switch(mode){
case 0: case 1: M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x50)=0;break;
case 2:
p=*(u16 **)gCur3DSpriteEngine;*p = *p & ~0x200;
q=*(u16 **)gCur3DSpriteEngine;*q = *q & ~0x400;
break;
}
/* Configure the active display for the requested mode. */
}

s32 ApplyScreenMode(M2C_UNK arg0);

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
