/* Split from ov005_0221BB70.c; original range 0x0221BB70–0x0221BCB0. */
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
void StartCoVictoryQuote(M2C_UNK screen) {
    M2C_UNK Sprite_ResumeAnimationRepeat(M2C_UNK);
    s32 func_02097e84();
    void *CreateLocalizedMessageSpriteOnLayer(s32, s32, s32, s32, s32, s32);
    s32 DidPlayerWin();
    M2C_UNK GetCurrentCoFaceId();
    s32 GetCoQuoteTextId();
    extern M2C_UNK gCoState;
    extern M2C_UNK gCoPlayerSlots;
    s32 hasCo;
    void *sprite;
    if (DidPlayerWin() == 0) hasCo = 0;
    else if (M2C_FIELD(&gCoPlayerSlots, u16 *, M2C_FIELD(&gCoState, u8 *, 4) * 12) == 0) hasCo = 0;
    else hasCo = 1;
    if (hasCo == 0) {
        Sprite_ResumeAnimationRepeat(screen);
        return;
    }
    sprite = CreateLocalizedMessageSpriteOnLayer(2, 0x14, 0, GetCoQuoteTextId(), 0, 1);
    M2C_FIELD(sprite, u16 *, 0x46) = 12;
    M2C_FIELD(sprite, u8 *, 0x55) = 2;
    /* Leaves the CO's face id in r0 for func_02097e84, which maps a character to
       the voice/effect group the message is spoken with. */
    GetCurrentCoFaceId();
    M2C_FIELD(sprite, s32 *, 0x60) = func_02097e84();
    M2C_FIELD(sprite, u8 *, 0x5C) |= 4;
}

/* Duplicate of RefreshResultPageSprite (ov005_0221ABF8.c): rebuild the results
 * screen's page sprite cell list from the page sprite's position and size. */
M2C_UNK RefreshResultPageSpriteCopy(void) {
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK RefreshUnitSpriteCell(s32);
    extern M2C_UNK gResultsScreenClass;
    RefreshUnitSpriteCell(M2C_FIELD(FindObjectByClass(&gResultsScreenClass), s32 *, RESULTS_SCREEN_PAGE));
}

/* Duplicate of ResultScreenDismissStep (ov005_0221ABF8.c): once the player presses
 * A, play the dismiss sound, remove the results page sprite's OAM cell and resume
 * the animation. */
void ResultScreenDismissStepCopy(M2C_UNK sprite) {
    void *FindObjectByClass(M2C_UNK *);
    M2C_UNK RemoveSpriteCell(void *, s32);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK Sprite_ResumeAnimation(M2C_UNK);
    extern u16 *gKeyState;
    extern M2C_UNK gResultsScreenClass;
    void *pageSprite;
    void *cells;
    u8 visible;

    if (!(*gKeyState & KEY_A)) return;
    PlaySoundEffect(0x1000D);
    pageSprite = M2C_FIELD(FindObjectByClass(&gResultsScreenClass), void **, RESULTS_SCREEN_PAGE);
    cells = M2C_FIELD(pageSprite, void **, DS3D_SPRITE_CELLS);
    visible = M2C_FIELD(cells, u8 *, SPRITE_CELL_LIST_USED) != 0;
    if (visible) RemoveSpriteCell(cells, 1);
    Sprite_ResumeAnimation(sprite);
}

#pragma scheduling on
void TickBattleResultsRows(void *arg0);
#pragma opt_common_subs off
int DrawResultsPlayerRows(void *arg0);
#pragma opt_common_subs reset
/* Class-script action thunk: forward the animation state in r0 to Tick3DSpriteAnimation. */
void Tick3DSpriteAnimationEntry(void *animState);

/* Class-script action thunk: forward the animation state in r0 to TickCoVictorySplit. */
void TickCoVictorySplitEntry(void *animState);

/* Class-script action thunk: forward the screen object in r0 to StartCoVictoryQuote. */
void StartCoVictoryQuoteEntry(M2C_UNK screen);

/* Results-screen step: hold the sprite's animation while any message or text
 * sprite is still alive, and resume it once they are all gone. */
void Sprite_ResumeAnimationWhenTextSpritesDone(M2C_UNK sprite);

/* Create the results-screen slide band that AnimateResultSlide animates and
 * DrawResultSlideBand draws: it is inserted in the layer of `owner`, linked to
 * `owner` as its parent (RESULT_SLIDE_OWNER) with the owner's child count raised,
 * its timer cleared, its y started at 0x20 and marked active, and it slides the
 * results screen's page sprite (found through its class) kept at +0x34. */
void CreateResultSlideSprite(void *owner);

/* Class-script action thunk: refresh the results screen's page sprite. */
void RefreshResultPageSpriteCopyEntry(void);

/* Class-script action thunk: forward the sprite in r0 to the duplicated result-screen dismiss step. */
void ResultScreenDismissStepCopyEntry(M2C_UNK sprite);

/* Class-script action thunk: forward the animation state in r0 to TickBattleResultsRows. */
void TickBattleResultsRowsEntry(void *state);

/* Class-script action thunk: forward the results object in r0 to DrawResultsPlayerRows. */
void DrawResultsPlayerRowsEntry(void *screen);

