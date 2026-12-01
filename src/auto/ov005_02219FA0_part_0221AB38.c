/* Split from ov005_02219FA0.c; original range 0x0221AB38–0x0221ABF8. */
#include "common.h"
#include "ov005_results.h"
#include "sprite_script.h"
#include "ds3dsprite.h"
typedef struct { u16 mode:3; u16 rest:13; } Ov005ModeBits;

#pragma opt_strength_reduction off
/* Spawn one spark of the results-screen celebration: create a spark effect object
   under the result screen, give it a 3D sprite on each screen (its graphics picked
   by `variant`), store its position, then let its per-frame handler take over. */
void SpawnResultSpark(s32 x, s32 y, s32 variant);

/* Draws the sprites of the medals being awarded.  Four flags at +0x44..+0x47
 * each select one medal, placed at its own tile position (+0x48..+0x57) with
 * its own sprite resource. */
void DrawAwardedMedals(void *award);

/* Move the awards panel's two screens' sprite-player lists to the panel's x
 * position (AWARD_PANEL_X): the main screen's list is shifted left by 0xC0, the
 * sub screen's is not; a list is only moved when the panel has one. */
void PositionAwardPanelSprites(void **panel);
#pragma opt_strength_reduction reset
/* Per-frame handler of the third awarded medal: reveal it with a chime on the
 * first frame, twinkle its position randomly for 16 frames, then settle it and
 * hand the award back to its animation. */
void AnimateAwardMedal3(void *award);

/* Per-frame handler of the fourth awarded medal: reveal it with a chime on the
 * first frame, twinkle its position randomly for 16 frames, then settle it and
 * hand the award back to its animation. */
void AnimateAwardMedal4(void *award);

/* Award-panel slide animation: move the panel's x position (AWARD_PANEL_X) from
 * 0x1b0 to 0x58 over 32 frames, chime on the first frame and reposition its
 * sprites every frame; on the last frame reset the counter and hand the award
 * back to its sprite animation. */
void AnimateAwardPanelSlide(void *award);

#pragma opt_strength_reduction off
/* Per-frame handler of the medal-award overlay: animates the award panel up
 * into place (+0x3C) over 16 frames while the second medal bits slide in from
 * the left (+0x4C); on the first frame it reveals the second medal, and on the
 * last frame it deletes the panel's two 3D sprites (main and sub screen) and
 * finishes the effect. */
void RevealAwardMedals(void *award);

/* Create two sprite objects for a hit effect and play the appropriate sound. */
void SpawnAwardEffect(void *arg);

#pragma opt_propagation off
void AnimateAwardPanelOutro(M2C_UNK self);
#pragma opt_propagation reset
/* Class-script action thunk: forward the results award object in r0 to the
 * per-frame medallion draw. */
void DrawAwardedMedalsEntry(void *award) {
    void DrawAwardedMedals(void *);
    DrawAwardedMedals(award);
}

/* Class-script action thunk: forward the results award object in r0 to the
 * per-frame animation of the third awarded medal. */
void AnimateAwardMedal3Entry(void *award) {
    void AnimateAwardMedal3(void *);
    AnimateAwardMedal3(award);
}

/* Class-script action thunk: forward the results award object in r0 to the
 * fourth medallion's twinkle animation. */
void AnimateAwardMedal4Entry(void *award) {
    void AnimateAwardMedal4(void *);
    AnimateAwardMedal4(award);
}

/* Class-script action thunk: forward the results award object in r0 to the
 * awards panel's slide-in animation. */
void AnimateAwardPanelSlideEntry(void *award) {
    void AnimateAwardPanelSlide(void *);
    AnimateAwardPanelSlide(award);
}

/* Class-script action thunk: forward the results award object in r0 to the
 * medal reveal step. */
void RevealAwardMedalsEntry(void *award) {
    void RevealAwardMedals(void *);
    RevealAwardMedals(award);
}

/* Class-script action thunk: forward the results award object in r0 to the
 * award panel's effect spawner. */
void SpawnAwardEffectEntry(void *award) {
    void SpawnAwardEffect(void *);
    SpawnAwardEffect(award);
}

/* Class-script action thunk: forward the award object in r0 to DetachSpriteFromParent. */
void DetachSpriteFromParentEntry2(void *sprite) {
    void DetachSpriteFromParent(void *);
    DetachSpriteFromParent(sprite);
}

/* Class-script action thunk: forward the award object in r0 to the award panel's final fade-out. */
void AnimateAwardPanelOutroEntry(M2C_UNK award) {
    void AnimateAwardPanelOutro(M2C_UNK);
    AnimateAwardPanelOutro(award);
}

/* Slides a results-screen score row in from the left over
 * RESULT_ROW_SLIDE_FRAMES frames; once it has arrived, the row resets its
 * counter and hands itself back to its sprite animation. */
void ResultScoreRow_SlideIn(void *row) {
    M2C_UNK Sprite_ResumeAnimation(void *);
    s32 EaseInterpolate(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    M2C_FIELD(row, s32 *, RESULT_ROW_ELAPSED) = (s32) (M2C_FIELD(row, s32 *, RESULT_ROW_ELAPSED) + 1);
    M2C_FIELD(row, s32 *, RESULT_ROW_SLIDE_X) = EaseInterpolate(EASE_OUT_QUAD, RESULT_ROW_SLIDE_START, 0, M2C_FIELD(row, s32 *, RESULT_ROW_ELAPSED), RESULT_ROW_SLIDE_FRAMES);
    if (M2C_FIELD(row, s32 *, RESULT_ROW_ELAPSED) != RESULT_ROW_SLIDE_FRAMES) {
        return;
    }
    M2C_FIELD(row, s32 *, RESULT_ROW_ELAPSED) = 0;
    Sprite_ResumeAnimation(row);
}

