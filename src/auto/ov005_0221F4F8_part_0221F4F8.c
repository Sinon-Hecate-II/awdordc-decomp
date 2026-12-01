/* Split from ov005_0221F4F8.c; original range 0x0221F4F8–0x0221FA00. */
#include "common.h"
#include "ds3dsprite.h"
#include "battle_map.h"
#include "ov005_results.h"
#include "sprite_grid.h"

void func_ov005_0221f4f8(void *arg0){
s32 EaseInterpolate(s32,s32,s32,s32,s32);void AddSpriteToMainEngine(u16,u16,u16,void *,s32);void QueueBGExtPaletteUpload(void *,s32,s32,s32,s32);void Show3DSpriteSlide(void *);
extern u16 **gCur3DSpriteEngine,**g3DSpriteEngineMain,**g3DSpriteEngineSub;extern u8 data_02101f78[];
u16 *volatile p0;u16 *volatile p1;u16 *volatile p2;u16 *volatile p3;u16 *volatile p4;u16 *volatile p5;u16 *volatile p6;u16 *volatile p7;u16 *volatile p8;u16 *volatile p9;u16 *volatile p10;
s32 saved;u8 alpha;
if(M2C_FIELD(arg0,s32 *,0x38)<=30){
alpha=(u8)EaseInterpolate(0,16,0,M2C_FIELD(arg0,s32 *,0x38),30);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
p0=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p0=*p0&~1;
p1=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p1=*p1&~2;
p2=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p2=*p2&~4;
p3=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p3=*p3&~8;
p4=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p4=*p4&~16;
p5=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p5=*p5|256;
p6=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p6=*p6|512;
p7=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p7=*p7|1024;
p8=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p8=*p8|2048;
p9=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p9=*p9|4096;
p10=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+18); *p10=(*p10&~0xc0)|0x40;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,s32 *,0),u8 *,0x51)=16-alpha;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,s32 *,0),u8 *,0x52)=alpha;
gCur3DSpriteEngine=saved;
AddSpriteToMainEngine(0,0x440,(u16)((0x3FF&(0x140>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,s32 *,0),u16 *,0)<<0x11)>>0x1E)))|0x6000),data_02101f78,11);
}else AddSpriteToMainEngine(0,64,(u16)((0x3FF&(0x140>>((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,s32 *,0),u16 *,0)<<0x11)>>0x1E)))|0x6000),data_02101f78,11);
if(M2C_FIELD(arg0,s32 *,0x38)>30 && M2C_FIELD(arg0,s32 *,0x38)<126 && M2C_FIELD(arg0,s32 *,0x38)%8==0){
{
u16 index=0,color; u8 red,green,blue; u8 *data;
do{
data=M2C_FIELD(arg0,u8 **,60);
color=(u16)(data[index]|(data[index+1]<<8));
red=color&31;green=(color>>5)&31;blue=(u8)(color>>10);
if(red<green){if(red<blue)red++;else if(green<blue)green++;else blue++;}
else {if(green<blue)green++;else blue++;}
if(red>31)red=31;if(green>31)green=31;if(blue>31)blue=31;
color=(u16)(red|(green<<5)|(blue<<10));
data[index+1]=(color&0xff00)>>8;
M2C_FIELD(arg0,u8 **,60)[index]=(u8)color;
index+=2;
}while(index<512);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
QueueBGExtPaletteUpload(M2C_FIELD(arg0,void **,60),3,0,512,0);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=8;gCur3DSpriteEngine=saved;
}
{
u16 index=0,color; u8 red,green,blue; u8 *data;
do{
data=M2C_FIELD(arg0,u8 **,64);
color=(u16)(data[index]|(data[index+1]<<8));
red=color&31;green=(color>>5)&31;blue=(u8)(color>>10);
if(red<green){if(red<blue)red++;else if(green<blue)green++;else blue++;}
else {if(green<blue)green++;else blue++;}
if(red>31)red=31;if(green>31)green=31;if(blue>31)blue=31;
color=(u16)(red|(green<<5)|(blue<<10));
data[index+1]=(color&0xff00)>>8;
M2C_FIELD(arg0,u8 **,64)[index]=(u8)color;
index+=2;
}while(index<512);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
QueueBGExtPaletteUpload(M2C_FIELD(arg0,void **,64),3,0,512,0);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=8;gCur3DSpriteEngine=saved;
}
}
if(M2C_FIELD(arg0,s32 *,0x38)==126)Show3DSpriteSlide(M2C_FIELD(arg0,void **,0x34));
}

/* Spawn the game-over screen object (the defeat screen built from the
 * gameover_main/sub graphics) as a child of `parent`. */
void CreateGameOverScreen(M2C_UNK parent);

/* Enable five display-control bits (0x10/0x20/0x40/0x80/0x100) on each of the two screen contexts. */
void func_ov005_0221fa18(void);

/* Build the list of COs the player has unlocked - a title line followed by one
 * name per unlocked CO - and render it into a new text layer. */
void DrawUnlockedCoList(M2C_UNK owner);

/* Spawn the unlocked-CO-list screen under `owner`, but only when the player has
 * unlocked at least one CO (the first set bit of CO_STATE_UNLOCKED). */
void CreateUnlockedCoListScreen(M2C_UNK owner);

/* Initialize the ov005 screen's graphics: assign the 3D sprite VRAM banks,
 * apply the display config and enable its five display-control bits on both the
 * main and the sub screen, then load the screen's UI graphics bank. */
void Ov005_InitScreenGraphics(void);

/* Free the ov005 screen's UI graphics bank (bank 11), the one loaded by
 * Ov005_InitScreenGraphics. */
void Ov005_FreeScreenGraphics(void);

/* Spawns the results screen's campaign hint panel for a story mission
 * (map id 0xA1..0xBA) while its per-mission high event flag is clear, and then
 * sets that flag; other maps and non-campaign battles get no panel. */
void CreateCampaignHintPanel(M2C_UNK parent);

/* Deleting destructor of the results map overview object: restore its vtable,
 * free the sprite-cell list it owns (its cell block, then the list itself) and
 * then free the object. */
void *ResultsMap_Delete(void *map);

/* Non-deleting destructor of the results map overview object: restore its vtable
 * and free the sprite-cell list it owns (its cell block, then the list itself),
 * leaving the object itself to the caller. */
void *ResultsMap_Destroy(void *map);

/* Deleting destructor of the results-screen background object func_ov005_0221e5a0
 * builds (slot 1 of gResultsBackgroundVtbl): free the sprite and return it. */
s32 ResultsBackground_Delete(s32 background);

/* Non-freeing destructor of the results-screen background object (slot 0 of
 * gResultsBackgroundVtbl): the object owns no separate allocation, so this does
 * nothing. ResultsBackground_Delete is its deleting twin. */
void ResultsBackground_Destroy(void);

/* Deleting destructor of an empty class (its non-deleting twin
 * Ov005_EmptyClass_Destroy does nothing): free the object, then return it. */
s32 func_ov005_0221fe40(s32 object);

/* Non-deleting destructor of an empty ov005 class, paired with the deleting
 * twin func_ov005_0221fe40: the object owns nothing, so this does nothing. */
void Ov005_EmptyClass_Destroy(void);

#pragma opt_strength_reduction off
/* Deleting destructor of the results-screen spark: restore its vtable, delete
 * the sprite it created on each screen, then free the object. */
M2C_UNK **ResultSpark_Delete(M2C_UNK **spark);
#pragma opt_strength_reduction reset

#pragma opt_strength_reduction off
/* Destroy the results-screen spark without freeing it: restore its vtable and
 * delete the sprite it created on each screen. */
M2C_UNK **ResultSpark_Destroy(M2C_UNK **spark);

/* Deleting destructor of the result slide object: restore its vtable, drop
 * the child count of the owner sprite it was created for, then free it. */
void *ResultSlide_Delete(void *slide);

/* Non-deleting destructor of the result slide object: restore its vtable and drop
 * the child count of the owner sprite it was created for. */
void *ResultSlide_Destroy(void *slide);

/* Deleting destructor of the results screen object: restore its vtable, free the
 * bird.anm animation it loaded, then free the screen.  (ResultsScreen_Destroy is
 * the non-freeing twin.) */
void *ResultsScreen_Delete(void *screen);

/* Non-deleting destructor of the results screen object: restore its vtable and
 * free the bird.anm animation it loaded, leaving the screen itself allocated.
 * (ResultsScreen_Delete is the freeing twin.) */
void *ResultsScreen_Destroy(void *screen);

/* Non-freeing destructor of the results effect sprite (slot 0 of
 * gResultEffectSpriteVtbl): the sprite owns no separate allocation, so this does
 * nothing. ResultEffectSprite_Delete is its deleting twin. */
void ResultEffectSprite_Destroy(void);

/* Deleting destructor of the results effect sprite (the fading 16-colour sparkle
 * built from gResultEffectSpriteClass by ResultScoreRow_CountUp and the results
 * hit effect; slot 1 of gResultEffectSpriteVtbl): free it and return it. */
s32 ResultEffectSprite_Delete(s32 sprite);

/* Intentionally empty ov005 results-screen stub: no vtable in the results unit
 * points at it and nothing in this build calls it. */
void Ov005_ResultsNoOp(void);

/* Deleting destructor of the results-screen award object (the medal display
 * func_ov005_0221e22c builds; slot 1 of gAwardVtbl): free it and return it. */
s32 Award_Delete(s32 award);

