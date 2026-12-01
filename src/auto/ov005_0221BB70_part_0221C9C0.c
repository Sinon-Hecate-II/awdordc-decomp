/* Split from ov005_0221BB70.c; original range 0x0221C9C0–0x0221CAA0. */
#include "common.h"
#include "ov005_results.h"
#include "sprite_grid.h"
static inline void SetBlendAlpha(u8 a,u8 b) {
extern void *gCur3DSpriteEngine;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x51)=a;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u8 *,0x52)=b;
}
static inline s32 MaxPairU8(u8 a,u8 b) {if(a>b)return a;return b;}
static inline s32 MaxCount(s32 a,s32 b) {if(a>b)return a;return b;}
static inline s32 MaxU8(u8 a, u8 b, u8 c) {
    s32 m;
    if (a > b) m = a; else m = b;
    if (m <= c) m = c;
    return m;
}

/* Show the winning CO's victory quote: the message sprite is created with one of
 * the CO's quote texts and spoken in that character's voice group.  Without a win
 * or without a CO in the current slot there is nothing to say, so the screen
 * object is ended instead. */
void StartCoVictoryQuote(M2C_UNK screen);

/* Duplicate of RefreshResultPageSprite (ov005_0221ABF8.c): rebuild the results
 * screen's page sprite cell list from the page sprite's position and size. */
M2C_UNK RefreshResultPageSpriteCopy(void);

/* Duplicate of ResultScreenDismissStep (ov005_0221ABF8.c): once the player presses
 * A, play the dismiss sound, remove the results page sprite's OAM cell and resume
 * the animation. */
void ResultScreenDismissStepCopy(M2C_UNK sprite);

#pragma scheduling on
void TickBattleResultsRows(void *arg0);
#pragma opt_common_subs off
int DrawResultsPlayerRows(void *arg0);
#pragma opt_common_subs reset
/* Class-script action thunk: forward the animation state in r0 to Tick3DSpriteAnimation. */
void Tick3DSpriteAnimationEntry(void *animState) {
    void Tick3DSpriteAnimation(void *);
    Tick3DSpriteAnimation(animState);
}

/* Class-script action thunk: forward the animation state in r0 to TickCoVictorySplit. */
void TickCoVictorySplitEntry(void *animState) {
    void TickCoVictorySplit(void *);
    TickCoVictorySplit(animState);
}

/* Class-script action thunk: forward the screen object in r0 to StartCoVictoryQuote. */
void StartCoVictoryQuoteEntry(M2C_UNK screen) {
    void StartCoVictoryQuote(M2C_UNK);
    StartCoVictoryQuote(screen);
}

/* Results-screen step: hold the sprite's animation while any message or text
 * sprite is still alive, and resume it once they are all gone. */
void Sprite_ResumeAnimationWhenTextSpritesDone(M2C_UNK sprite) {
    s32 IsTextSpriteActive();
    M2C_UNK Sprite_ResumeAnimation(M2C_UNK);
    if (IsTextSpriteActive() != 0) {
        return;
    }
    Sprite_ResumeAnimation(sprite);
}

/* Create the results-screen slide band that AnimateResultSlide animates and
 * DrawResultSlideBand draws: it is inserted in the layer of `owner`, linked to
 * `owner` as its parent (RESULT_SLIDE_OWNER) with the owner's child count raised,
 * its timer cleared, its y started at 0x20 and marked active, and it slides the
 * results screen's page sprite (found through its class) kept at +0x34. */
void CreateResultSlideSprite(void *owner) {
    void *CreateSpriteFromClass(M2C_UNK *, s32);
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK IncrementSpriteChildCount(s32);
    u32 GetSpriteParent(void *);
    extern M2C_UNK gResultSlideAnimScript;
    extern M2C_UNK gResultsScreenClass;
    extern M2C_UNK gResultSlideSpriteVtbl;
    void *slide;

    slide = CreateSpriteFromClass(&gResultSlideAnimScript, GetSpriteParent(owner));
    if (slide == NULL) {
        return;
    }
    M2C_FIELD(slide, M2C_UNK **, DS3D_SPRITE_CLASS) = &gResultSlideSpriteVtbl;
    M2C_FIELD(slide, s32 *, RESULT_SLIDE_OWNER) = (s32) owner;
    IncrementSpriteChildCount(owner);
    M2C_FIELD(slide, s32 *, RESULT_SLIDE_TIMER) = 0;
    M2C_FIELD(slide, s32 *, RESULT_SLIDE_Y) = 0x20;
    M2C_FIELD(slide, s8 *, RESULT_SLIDE_ACTIVE) = 1;
    M2C_FIELD(slide, s32 *, 0x34) = (s32) M2C_FIELD(FindObjectByClass(&gResultsScreenClass), s32 *, 0x38);
}

/* Class-script action thunk: refresh the results screen's page sprite. */
void RefreshResultPageSpriteCopyEntry(void) {
    M2C_UNK RefreshResultPageSpriteCopy(void);
    RefreshResultPageSpriteCopy();
}

/* Class-script action thunk: forward the sprite in r0 to the duplicated result-screen dismiss step. */
void ResultScreenDismissStepCopyEntry(M2C_UNK sprite) {
    void ResultScreenDismissStepCopy(M2C_UNK);
    ResultScreenDismissStepCopy(sprite);
}

/* Class-script action thunk: forward the animation state in r0 to TickBattleResultsRows. */
void TickBattleResultsRowsEntry(void *state) {
    void TickBattleResultsRows(void *);
    TickBattleResultsRows(state);
}

/* Class-script action thunk: forward the results object in r0 to DrawResultsPlayerRows. */
void DrawResultsPlayerRowsEntry(void *screen) {
    int DrawResultsPlayerRows(void *);
    DrawResultsPlayerRows(screen);
}

