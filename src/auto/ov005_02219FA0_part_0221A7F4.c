/* Split from ov005_02219FA0.c; original range 0x0221A7F4–0x0221AB38. */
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
void AnimateAwardPanelOutro(M2C_UNK self) {
    s32 EaseInterpolate(s32, s32, s32, s32, s32);
    M2C_UNK DeleteSpriteObject(M2C_UNK);
    extern s32 g3DSpriteEngineSub, gCur3DSpriteEngine;
    u16 *volatile sp38;
    u16 *volatile sp34;
    u16 *volatile sp30;
    u16 *volatile sp2C;
    u16 *volatile sp28;
    u16 *volatile sp24;
    u16 *volatile sp20;
    u16 *volatile sp1C;
    u16 *volatile sp18;
    u16 *volatile sp14;
    u16 *volatile sp10;
    u16 *volatile sp0C;
    u16 *volatile sp08;
    s32 saved;
    s32 tmp;

    M2C_FIELD(self, s32 *, 0x40) = M2C_FIELD(self, s32 *, 0x40) + 1;
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;

    if (M2C_FIELD(self, s32 *, 0x40) == 1) {
        s32 v0;
        M2C_FIELD(self, s16 *, 0x4A) = 0x400;
        sp38 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp38 = (*sp38 & ~0xC0) | 0x40;
        sp34 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp34 = *sp34 & ~1;
        sp30 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp30 = *sp30 & ~2;
        sp2C = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp2C = *sp2C & ~4;
        sp28 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp28 = *sp28 & ~8;
        sp24 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp24 = *sp24 & ~0x10;
        sp20 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp20 = *sp20 & ~0x20;
        sp1C = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp1C = *sp1C & ~0x100;
        sp18 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp18 = *sp18 & ~0x200;
        sp14 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp14 = *sp14 & ~0x400;
        sp10 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp10 = *sp10 | 0x800;
        sp0C = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp0C = *sp0C & ~0x1000;
        sp08 = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *sp08 = *sp08 & ~0x2000;

        v0 = EaseInterpolate(0, 0, 0x10, M2C_FIELD(self, s32 *, 0x40), 0x20);
        DS3D_BANK(gCur3DSpriteEngine)->rowsAbove = (u8)(0x10 - v0);
        DS3D_BANK(gCur3DSpriteEngine)->rowsBelow = (u8)v0;
        gCur3DSpriteEngine = saved;
        M2C_FIELD(self, s16 *, 0x4C) = (s16)(-EaseInterpolate(0, 0, 0x80, M2C_FIELD(self, s32 *, 0x40), 0x20) & 0x1FF);
        tmp = EaseInterpolate(0, 0, 0x30, M2C_FIELD(self, s32 *, 0x40), 0x20);
        M2C_FIELD(self, s16 *, 0x52) = (s16)(-tmp & 0xFF);
        M2C_FIELD(self, s16 *, 0x56) = (s16)(tmp & 0xFF);
    }

    tmp = M2C_FIELD(self, s32 *, 0x40);
    if (tmp == 0x20) {
        u16 *volatile ptr;
        s32 old = gCur3DSpriteEngine;
        gCur3DSpriteEngine = g3DSpriteEngineSub;
        ptr = &DS3D_BANK(gCur3DSpriteEngine)->oamAttr;
        *ptr = *ptr & ~0xC0;
        DS3D_BANK(gCur3DSpriteEngine)->rowsAbove = 0;
        DS3D_BANK(gCur3DSpriteEngine)->rowsBelow = 0;
        DS3D_BANK(gCur3DSpriteEngine)->filler_53 = 0;
        gCur3DSpriteEngine = old;
        M2C_FIELD(self, s32 *, 0x40) = 0;
        DeleteSpriteObject(self);
    }
}
#pragma opt_propagation reset
/* Class-script action thunk: forward the results award object in r0 to the
 * per-frame medallion draw. */
void DrawAwardedMedalsEntry(void *award);

/* Class-script action thunk: forward the results award object in r0 to the
 * per-frame animation of the third awarded medal. */
void AnimateAwardMedal3Entry(void *award);

/* Class-script action thunk: forward the results award object in r0 to the
 * fourth medallion's twinkle animation. */
void AnimateAwardMedal4Entry(void *award);

/* Class-script action thunk: forward the results award object in r0 to the
 * awards panel's slide-in animation. */
void AnimateAwardPanelSlideEntry(void *award);

/* Class-script action thunk: forward the results award object in r0 to the
 * medal reveal step. */
void RevealAwardMedalsEntry(void *award);

/* Class-script action thunk: forward the results award object in r0 to the
 * award panel's effect spawner. */
void SpawnAwardEffectEntry(void *award);

/* Class-script action thunk: forward the award object in r0 to DetachSpriteFromParent. */
void DetachSpriteFromParentEntry2(void *sprite);

/* Class-script action thunk: forward the award object in r0 to the award panel's final fade-out. */
void AnimateAwardPanelOutroEntry(M2C_UNK award);

/* Slides a results-screen score row in from the left over
 * RESULT_ROW_SLIDE_FRAMES frames; once it has arrived, the row resets its
 * counter and hands itself back to its sprite animation. */
void ResultScoreRow_SlideIn(void *row);

