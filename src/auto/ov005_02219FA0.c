/* 18 functions from 0x02219FA0 to 0x0221ABF8 (ov005), found by ds-decomp. */
#include "common.h"
#include "ov005_results.h"
#include "sprite_script.h"
#include "ds3dsprite.h"
typedef struct { u16 mode:3; u16 rest:13; } Ov005ModeBits;

#pragma opt_strength_reduction off
/* Spawn one spark of the results-screen celebration: create a spark effect object
   under the result screen, give it a 3D sprite on each screen (its graphics picked
   by `variant`), store its position, then let its per-frame handler take over. */
void SpawnResultSpark(s32 x, s32 y, s32 variant) {
    void *FindObjectByClass(void *);
    void *CreateSpriteFromClass(void *, void *);
    s32 CreateScriptedSprite(s32, u8, s32, s32, s32, s32, s32, void *);
    void DrawResultSpark(void *);
    extern s32 g3DSpriteEngineSub, g3DSpriteEngineMain, gCur3DSpriteEngine;
    extern M2C_UNK gResultsScreenClass, gResultSparkVTable, data_0211e058;
    void *spark;
    s32 screen;
    void *parent;
    s32 savedEngine, engine;

    parent = FindObjectByClass(&gResultsScreenClass);
    spark = CreateSpriteFromClass(&data_0211e058, parent);
    if (!spark) return;
    M2C_FIELD(spark, void **, 0) = &gResultSparkVTable;
    savedEngine = gCur3DSpriteEngine;
    for (screen = 0; screen < 2; screen++) {
        if (screen == 0) engine = g3DSpriteEngineMain; else engine = g3DSpriteEngineSub;
        gCur3DSpriteEngine = engine;
        M2C_FIELD((char *)spark + 4 * screen, s32 *, 0x34) = CreateScriptedSprite(M2C_FIELD(parent, s32 *, 0x34), (u8)variant, 0, 0, (u16)((0x3ff & (0x178 >> ((u32)(**(u16 **)engine << 17) >> 30))) | 0xf000), 0, 0, spark);
    }
    gCur3DSpriteEngine = savedEngine;
    M2C_FIELD(spark, s32 *, 0x3c) = x;
    M2C_FIELD(spark, s32 *, 0x40) = y;
    M2C_FIELD(spark, s32 *, 0x44) = variant;
    DrawResultSpark(spark);
}

/* Draws the sprites of the medals being awarded.  Four flags at +0x44..+0x47
 * each select one medal, placed at its own tile position (+0x48..+0x57) with
 * its own sprite resource. */
void DrawAwardedMedals(void *award) {
extern s32 gCur3DSpriteEngine,g3DSpriteEngineSub;
extern M2C_UNK data_ov005_02221008,data_ov005_02220fec,data_02101f78;
void AddSprite(u16,u16,u16,void *,s32);void AddAffineSprite(u16,u16,u16,void *,s32);
s32 saved;u16 spriteX,spriteY;u32 spriteX2; s32 saved2;u32 ycoord;u16 spriteY2;
if(M2C_FIELD(award,u8 *,0x44)){
spriteY=M2C_FIELD(award,u16 *,0x4a);spriteX=M2C_FIELD(award,u16 *,0x48);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
AddSprite((spriteX&0xfe00)|((spriteX+128)&511),(spriteY&0xff00)|((spriteY+96)&255),(((0x1d8>>((u32)(**(u16 **)gCur3DSpriteEngine<<17)>>30))&1023)|0xa000),&data_ov005_02221008,5);
gCur3DSpriteEngine=saved;
}
if(M2C_FIELD(award,u8 *,0x45)){
spriteY2=M2C_FIELD(award,u16 *,0x4e);spriteX2=M2C_FIELD(award,u16 *,0x4c);
saved2=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
ycoord=(spriteY2&0xff00)|((spriteY2+96)&255);
AddSprite((spriteX2&0xfe00)|((spriteX2+64)&511),ycoord,(((0x488>>((u32)(**(u16 **)gCur3DSpriteEngine<<17)>>30))&1023)|0xc000),&data_ov005_02220fec,6);
AddAffineSprite((spriteX2&0xfe00)|((192-spriteX2)&511),ycoord,(((0x488>>((u32)(**(u16 **)gCur3DSpriteEngine<<17)>>30))&1023)|0xc000),&data_ov005_02220fec,6);
gCur3DSpriteEngine=saved2;
}
if(M2C_FIELD(award,u8 *,0x46)){
spriteY=M2C_FIELD(award,u16 *,0x52);spriteX=M2C_FIELD(award,u16 *,0x50);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
AddSprite(spriteX,spriteY,(((0x388>>((u32)(**(u16 **)gCur3DSpriteEngine<<17)>>30))&1023)|0xb000),&data_02101f78,5);
gCur3DSpriteEngine=saved;
}
if(M2C_FIELD(award,u8 *,0x47)){
spriteY=M2C_FIELD(award,u16 *,0x56);spriteX=M2C_FIELD(award,u16 *,0x54);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
AddSprite(spriteX,(spriteY&0xff00)|((spriteY+156)&255),(((0x408>>((u32)(**(u16 **)gCur3DSpriteEngine<<17)>>30))&1023)|0xb000),&data_02101f78,5);
gCur3DSpriteEngine=saved;
}
}

/* Move the awards panel's two screens' sprite-player lists to the panel's x
 * position (AWARD_PANEL_X): the main screen's list is shifted left by 0xC0, the
 * sub screen's is not; a list is only moved when the panel has one. */
void PositionAwardPanelSprites(void **panel) {
    M2C_UNK SpritePlayer_SetListPosition(s32, M2C_UNK, s16);
    extern s32 g3DSpriteEngineSub, g3DSpriteEngineMain, gCur3DSpriteEngine;
    s32 players, savedEngine, engine, x, screen;
    savedEngine = gCur3DSpriteEngine;
    screen = 0;
    do {
        if (screen == 0) engine = g3DSpriteEngineMain;
        else engine = g3DSpriteEngineSub;
        gCur3DSpriteEngine = engine;
        x = M2C_FIELD(panel, s32 *, AWARD_PANEL_X);
        players = M2C_FIELD(M2C_FIELD((panel + screen), void **, AWARD_SPRITES), s32 *, SPRITE_OWNER_PLAYER_LIST);
        if (screen == 0) x -= 0xC0;
        if (players != 0) SpritePlayer_SetListPosition(players, 0x80, (s16)x);
        screen++;
    } while (screen < 2);
    gCur3DSpriteEngine = savedEngine;
}
#pragma opt_strength_reduction reset
/* Per-frame handler of the third awarded medal: reveal it with a chime on the
 * first frame, twinkle its position randomly for 16 frames, then settle it and
 * hand the award back to its animation. */
void AnimateAwardMedal3(void *award) {
    M2C_UNK PlaySoundEffect(s32);
    s32 RandomIntRange(s32, s32);
    M2C_UNK Sprite_ResumeAnimation(void *);

    M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME)++;
    if (M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME) == 1) {
        M2C_FIELD(award, u8 *, AWARD_MEDAL_FLAG(2)) = 1;
        PlaySoundEffect(0x132);
    }
    M2C_FIELD(award, u16 *, AWARD_MEDAL_X(2)) = RandomIntRange(-AWARD_MEDAL_TWINKLE_RANGE, AWARD_MEDAL_TWINKLE_RANGE) & 0x1ff;
    M2C_FIELD(award, u16 *, AWARD_MEDAL_Y(2)) = RandomIntRange(-AWARD_MEDAL_TWINKLE_RANGE, AWARD_MEDAL_TWINKLE_RANGE) & 0xff;
    if (M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME) != AWARD_MEDAL_TWINKLE_FRAMES) return;
    M2C_FIELD(award, u16 *, AWARD_MEDAL_X(2)) = 0;
    M2C_FIELD(award, u16 *, AWARD_MEDAL_Y(2)) = 0;
    M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME) = 0;
    Sprite_ResumeAnimation(award);
}

/* Per-frame handler of the fourth awarded medal: reveal it with a chime on the
 * first frame, twinkle its position randomly for 16 frames, then settle it and
 * hand the award back to its animation. */
void AnimateAwardMedal4(void *award) {
    M2C_UNK PlaySoundEffect(s32);
    s32 RandomIntRange(s32, s32);
    M2C_UNK Sprite_ResumeAnimation(void *);

    M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME)++;
    if (M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME) == 1) {
        M2C_FIELD(award, u8 *, AWARD_MEDAL_FLAG(3)) = 1;
        PlaySoundEffect(0x132);
    }
    M2C_FIELD(award, u16 *, AWARD_MEDAL_X(3)) = RandomIntRange(-AWARD_MEDAL_TWINKLE_RANGE, AWARD_MEDAL_TWINKLE_RANGE) & 0x1ff;
    M2C_FIELD(award, u16 *, AWARD_MEDAL_Y(3)) = RandomIntRange(-AWARD_MEDAL_TWINKLE_RANGE, AWARD_MEDAL_TWINKLE_RANGE) & 0xff;
    if (M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME) != AWARD_MEDAL_TWINKLE_FRAMES) return;
    M2C_FIELD(award, u16 *, AWARD_MEDAL_X(3)) = 0;
    M2C_FIELD(award, u16 *, AWARD_MEDAL_Y(3)) = 0;
    M2C_FIELD(award, s32 *, AWARD_MEDAL_FRAME) = 0;
    Sprite_ResumeAnimation(award);
}

/* Award-panel slide animation: move the panel's x position (AWARD_PANEL_X) from
 * 0x1b0 to 0x58 over 32 frames, chime on the first frame and reposition its
 * sprites every frame; on the last frame reset the counter and hand the award
 * back to its sprite animation. */
void AnimateAwardPanelSlide(void *award) {
M2C_UNK PlaySoundEffect(s32);
s32 EaseInterpolate(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
M2C_UNK Sprite_ResumeAnimation(void *);
void PositionAwardPanelSprites(void **);
M2C_FIELD(award,s32 *,AWARD_MEDAL_FRAME)++;
if(M2C_FIELD(award,s32 *,AWARD_MEDAL_FRAME)==1) PlaySoundEffect(0xe8);
M2C_FIELD(award,s32 *,AWARD_PANEL_X)=EaseInterpolate(0,0x1b0,0x58,M2C_FIELD(award,s32 *,AWARD_MEDAL_FRAME),0x20);
PositionAwardPanelSprites(award);
if(M2C_FIELD(award,s32 *,AWARD_MEDAL_FRAME)!=0x20) return;
M2C_FIELD(award,s32 *,AWARD_MEDAL_FRAME)=0;
Sprite_ResumeAnimation(award);
}

#pragma opt_strength_reduction off
/* Per-frame handler of the medal-award overlay: animates the award panel up
 * into place (+0x3C) over 16 frames while the second medal bits slide in from
 * the left (+0x4C); on the first frame it reveals the second medal, and on the
 * last frame it deletes the panel's two 3D sprites (main and sub screen) and
 * finishes the effect. */
void RevealAwardMedals(void *award) {
    M2C_UNK EaseInterpolate(M2C_UNK, M2C_UNK, M2C_UNK, s32, s32);
    void PositionAwardPanelSprites(void **);
    M2C_UNK DeleteSpriteObject(M2C_UNK);
    M2C_UNK Sprite_ResumeAnimation(void *);
    extern s32 g3DSpriteEngineSub, g3DSpriteEngineMain, gCur3DSpriteEngine;

    s32 savedEngine;
    s32 screen;

    M2C_FIELD(award, s32 *, 0x40) = (M2C_FIELD(award, s32 *, 0x40) + 1);
    M2C_FIELD(award, s32 *, 0x3C) = EaseInterpolate(0, 0x58, 0x60, M2C_FIELD(award, s32 *, 0x40), 0x10);
    PositionAwardPanelSprites(award);
    if (M2C_FIELD(award, s32 *, 0x40) == 1) {
        M2C_FIELD(award, u8 *, 0x45) = 1;
    }
    M2C_FIELD(award, u16 *, 0x4C) = (u16)(EaseInterpolate(0, -0x80, 0, M2C_FIELD(award, s32 *, 0x40), 0x10) & 0x1FF);
    if (M2C_FIELD(award, s32 *, 0x40) != 0x10) {
        return;
    }
    savedEngine = gCur3DSpriteEngine;
    for (screen = 0; screen < 2; screen++) {
        gCur3DSpriteEngine = screen == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        DeleteSpriteObject(M2C_FIELD((char *)award + screen * 4, s32 *, 0x34));
    }
    gCur3DSpriteEngine = savedEngine;
    M2C_FIELD(award, u8 *, 0x44) = 1;
    M2C_FIELD(award, s32 *, 0x40) = 0;
    Sprite_ResumeAnimation(award);
}

/* Create two sprite objects for a hit effect and play the appropriate sound. */
void SpawnAwardEffect(void *arg) {
    M2C_UNK PlaySoundEffect(s32);
    void *CreateSpriteObject(void *, void *);
    void MI_CpuCopy32(void *, void *, s32);
    extern Ov005ModeBits gMapConfig;
    extern u8 gCoState[];
    extern s32 gCur3DSpriteEngine, g3DSpriteEngineSub;
    extern M2C_UNK gResultEffectSpriteClass, gResultEffectSpriteVtbl;
    s32 sound = 0xe9;
    s32 saved;
    void *obj;
    if ((u8)(gMapConfig.mode != 1)) {
        switch (gCoState[3]) {
        case 4: sound = 0xea; break;
        case 3: sound = 0xeb; break;
        case 2: sound = 0xec; break;
        case 1: sound = 0xed; break;
        }
    }
    PlaySoundEffect(sound);
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineSub;
    obj = CreateSpriteObject(&gResultEffectSpriteClass, arg);
    if (obj) {
        M2C_FIELD(obj, void **, 0) = &gResultEffectSpriteVtbl;
        M2C_FIELD(obj, s32 *, 0x58) = 0x7fff;
        M2C_FIELD(obj, s32 *, 0x60) = 2;
        M2C_FIELD(obj, s32 *, 0x64) = 16;
        M2C_FIELD(obj, void **, 0x54) = (char *)M2C_FIELD(gCur3DSpriteEngine, void **, 0x30) + 0x340;
        MI_CpuCopy32(M2C_FIELD(obj, void **, 0x54), (char *)obj + 0x34, 32);
        M2C_FIELD(obj, s32 *, 0x5c) = 0;
    }
    obj = CreateSpriteObject(&gResultEffectSpriteClass, arg);
    if (obj) {
        M2C_FIELD(obj, void **, 0) = &gResultEffectSpriteVtbl;
        M2C_FIELD(obj, s32 *, 0x58) = 0x7fff;
        M2C_FIELD(obj, s32 *, 0x60) = 2;
        M2C_FIELD(obj, s32 *, 0x64) = 16;
        M2C_FIELD(obj, void **, 0x54) = (char *)M2C_FIELD(gCur3DSpriteEngine, void **, 0x30) + 0x380;
        MI_CpuCopy32(M2C_FIELD(obj, void **, 0x54), (char *)obj + 0x34, 32);
        M2C_FIELD(obj, s32 *, 0x5c) = 0;
    }
    gCur3DSpriteEngine = saved;
}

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

