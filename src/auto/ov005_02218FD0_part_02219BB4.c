/* Split from ov005_02218FD0.c; original range 0x02219BB4–0x02219FA0. */
#include "common.h"
#include "sprite_script.h"
#include "ov005_results.h"

/* A result-screen spark (SpawnResultSpark in ov005_02219FA0.c): a two-screen
 * particle that drifts towards the top-right corner and is deleted once it has
 * left the 256x384 view. */
#define RESULT_SPARK_SPRITES 0x34 /* void *[2]: the spark's main- and sub-screen sprite objects */
#define RESULT_SPARK_X       0x3C /* s32 horizontal position in the view */
#define RESULT_SPARK_Y       0x40 /* s32 vertical position in the two-screen view */
#define RESULT_SPARK_VARIANT 0x44 /* s32 sprite/motion variant */
#define RESULT_SPARK_END_X   0x108 /* x at which the spark has left the right edge */
#define RESULT_SPARK_END_Y   (-8)  /* y at which the spark has left the top edge */

#pragma scheduling off
void InitResultsScreenGraphics(void *arg0);
#pragma scheduling reset
void AnimateResultPaletteFadeIn(void *p);

#pragma push
#pragma opt_instruction_scheduling off
void AnimateResultPaletteFadeOut(void *p);
#pragma pop
/* Class-script action thunk: advance the result screen's palette fade-in. */
void AnimateResultPaletteFadeInEntry(void *obj) {
    void AnimateResultPaletteFadeIn(void *);
    AnimateResultPaletteFadeIn(obj);
}

/* Sprite-script entry thunk: forward the result-screen transition object in r0 to
 * the per-frame palette fade-out step. */
void AnimateResultPaletteFadeOutEntry(void) {
    void AnimateResultPaletteFadeOut();
    AnimateResultPaletteFadeOut();
}

/* Advances the result screen's background reveal: over 16 frames it slides the page
 * sprite down from y=160 to y=192, then loads the "/result" background image and
 * retires the transition object. */
void AnimateResultSlide(void *p) {
extern s32 gCur3DSpriteEngine;
extern u8 sResultDir[], sResultBackgroundFile[];
s32 GetUnitSpriteWidth(void *); s32 GetUnitSpriteHeight(void *);
void *q; s16 a,b,y,c,d; s32 t,u,v,w;
M2C_FIELD(p,s32 *,0x3c)++;
M2C_FIELD(p,s32 *,0x40)=EaseInterpolate(4,32,0,M2C_FIELD(p,s32 *,0x3c),16);
y=(s16)(M2C_FIELD(p,s32 *,0x40)+160);
q=M2C_FIELD(p,void **,0x34);
Set3DSpriteSlideTargetAndStart(q,224,y,224,y);
if(M2C_FIELD(M2C_FIELD(q,void **,0x64),u8 *,0x12)!=0) t=1; else t=0;
if(t&255){a=M2C_FIELD(q,s16 *,0x52);b=M2C_FIELD(q,s16 *,0x50);u=GetUnitSpriteWidth(q);SpriteCellListSetCellRect(M2C_FIELD(q,void **,0x64),1,b,a,(u16)u,(u16)GetUnitSpriteHeight(q));}
M2C_FIELD(q,s16 *,0x34)=224;M2C_FIELD(q,s16 *,0x36)=y;
if(M2C_FIELD(M2C_FIELD(q,void **,0x64),u8 *,0x12)!=0) v=1; else v=0;
if(v&255){c=M2C_FIELD(q,s16 *,0x52);d=M2C_FIELD(q,s16 *,0x50);w=GetUnitSpriteWidth(q);SpriteCellListSetCellRect(M2C_FIELD(q,void **,0x64),1,d,c,(u16)w,(u16)GetUnitSpriteHeight(q));}
if(M2C_FIELD(p,s32 *,0x3c)==16){
M2C_FIELD(p,s32 *,0x3c)=0;M2C_FIELD(p,u8 *,0x44)=0;
SetFileDirectory(sResultDir);
LoadDecompressedFileTo(sResultBackgroundFile,M2C_FIELD(gCur3DSpriteEngine,void **,0x2c)+0x540);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,void **,0x2c)+0x540,192,0x9000);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=8;
DecrementSpriteChildCount(M2C_FIELD(p,void **,0x38));M2C_FIELD(p,s32 *,0x38)=0;Sprite_ResumeAnimation(p);
}
}

/* Draw the result screen's sliding band while it is active: four 64x32 sprites
 * across the screen at the slide's y, with the tile base shifted by the sprite
 * bank's OBJ boundary mode. */
void DrawResultSlideBand(void *slide) {
M2C_UNK AddSprite(u16,u16,u16,void *,s32);
extern s32 gCur3DSpriteEngine; extern s32 gSpriteDesc64x32;
s32 slideY; s32 screenY; s32 column; s32 columnX; u16 bankFlags; u32 boundary; s32 xMask=511,tileMask=1023,tileBase=440;
if(!M2C_FIELD(slide,u8 *,RESULT_SLIDE_ACTIVE))return;
slideY=M2C_FIELD(slide,s32 *,RESULT_SLIDE_Y);
screenY=(slideY&0xff00)|((slideY+0xa0)&255);
for(column=0;column<4;column++){
columnX=column*64;
bankFlags=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,s32 *,0),u16 *,0);
boundary=((u32)bankFlags<<17)>>30;
AddSprite((u16)(columnX&xMask),screenY,(u16)((tileMask&(tileBase>>boundary))|0xec00),&gSpriteDesc64x32,0);
}
}

/* Class-script action thunk: forward the result-screen transition object in r0 to
 * the per-frame slide step. */
void AnimateResultSlideEntry(void *obj) {
    void AnimateResultSlide(void *);
    AnimateResultSlide(obj);
}

/* Class-script action thunk: forward the result-screen slide object in r0 to
 * DrawResultSlideBand. */
void DrawResultSlideBandEntry(void *obj) {
    void DrawResultSlideBand(void *);
    DrawResultSlideBand(obj);
}

#pragma opt_strength_reduction off
/* Draw the result-screen spark on both screens: for each screen, point the current
 * 3D sprite engine at that screen's engine and move every script player of the
 * spark's sprite object to the spark's position, the top screen's copy 192 rows up. */
void DrawResultSpark(void *spark){
M2C_UNK SpritePlayer_SetListPosition(s32,s32,s16);
extern s32 g3DSpriteEngineSub,g3DSpriteEngineMain,gCur3DSpriteEngine;
s32 *subEngine=&g3DSpriteEngineSub,*mainEngine=&g3DSpriteEngineMain,*curEngine=&gCur3DSpriteEngine;
s32 saved; s32 screen,players,x,y;
saved=*curEngine;screen=0;
do{
if(screen==0)*curEngine=*mainEngine;else *curEngine=*subEngine;
x=M2C_FIELD(spark,s32*,RESULT_SPARK_X);y=M2C_FIELD(spark,s32*,RESULT_SPARK_Y);x=(s32)((s32)x<<16);
players=M2C_FIELD(M2C_FIELD(spark+screen*4,void**,RESULT_SPARK_SPRITES),s32*,SPRITE_OWNER_PLAYER_LIST);
if(screen==0)y-=192;
x=(s32)((s32)x>>16);if(players)SpritePlayer_SetListPosition(players,x,(s16)y);
screen++;
}while(screen<2);
gCur3DSpriteEngine=saved;
}
#pragma opt_strength_reduction on
/* Advance a result-screen spark one frame: the sprite variant chooses how fast it
 * drifts along each axis (variant 1 moves x every other frame, variant 3 y every
 * other frame, any other variant both every frame), then redraw it and delete it
 * once it has left the top or right edge of the view. */
void UpdateResultSpark(void *spark) {
    M2C_UNK DeleteSpriteObject(void *);
    void DrawResultSpark(void *);
    extern s32 gFrameCounter;
    s32 variant;

    variant = M2C_FIELD(spark, s32 *, RESULT_SPARK_VARIANT);
    switch (variant) {                              /* irregular */
    case 1:
        if (gFrameCounter & 1) {
            M2C_FIELD(spark, s32 *, RESULT_SPARK_X) = (s32) (M2C_FIELD(spark, s32 *, RESULT_SPARK_X) + 1);
        }
        M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) = (s32) (M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) - 1);
        break;
    case 3:
        M2C_FIELD(spark, s32 *, RESULT_SPARK_X) = (s32) (M2C_FIELD(spark, s32 *, RESULT_SPARK_X) + 1);
        if (gFrameCounter & 1) {
            M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) = (s32) (M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) - 1);
        }
        break;
    default:
        M2C_FIELD(spark, s32 *, RESULT_SPARK_X) = (s32) (M2C_FIELD(spark, s32 *, RESULT_SPARK_X) + 1);
        M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) = (s32) (M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) - 1);
        break;
    }
    DrawResultSpark(spark);
    if (((s32) M2C_FIELD(spark, s32 *, RESULT_SPARK_X) < RESULT_SPARK_END_X) && ((s32) M2C_FIELD(spark, s32 *, RESULT_SPARK_Y) >= RESULT_SPARK_END_Y)) {
        return;
    }
    DeleteSpriteObject(spark);
}

