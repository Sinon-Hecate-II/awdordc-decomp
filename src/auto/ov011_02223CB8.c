/* 5 functions from 0x02223CB8 to 0x02224B9C (ov011), found by ds-decomp. */
#include "common.h"
typedef struct {u8 bytes[25];} IntroColors_022242dc;
extern const IntroColors_022242dc data_ov011_02227f64;
extern u8 data_02101f5c[],gSpriteDesc64x8[];
void G3_UpdateIntroTiles(void *,u8,s16,u16,void *);
void func_ov011_02223764(void *,s16,u8,void *);
void G3_SubmitSpriteQuad(void *,int,int,s16,s16);
int GetLanguage(void);
int EaseInterpolate(int,int,int,u16,int);
void PlaySlotPendingSound(int,int,int);
void func_ov011_02224b9c(void *,int);
void func_ov011_02224aac(void *,int);
void HandleIntroInput(void *);
int PlaySoundEffect(int);
int StopSlotSound(int,int);
void AddSpriteToMainEngine(int,int,int,void *,int);
extern u16 gIntroAnimState[6];

/* Handles an entry's per-frame update across both screen buffers for states 2 and 3. */
void func_ov011_02223cb8(void *entry){
void LoadOpeningScreenAssets(void *,s32,s32);void LoadIntroStage4Assets(void *);void ChangeMusicTrackWithFade(s32);
extern s32 gCur3DSpriteEngine,g3DSpriteEngineMain,g3DSpriteEngineSub;
u8 color[2]={0};
s32 savedEngine,bufIndex,screenEngine;
M2C_FIELD(entry,u16 *,0x34)=0;
switch(M2C_FIELD(entry,u8 *,0x39)){
case 0:
{
u16 *volatile p0;u16 *volatile p1;u16 *volatile p2;u16 *volatile p3;u16 *volatile p4;
G3_SubmitSpriteQuad(entry,2,2,0x80,0x60);
LoadOpeningScreenAssets(entry,3,0);
G3_UpdateIntroTiles(entry,0,0,0,color);
savedEngine=gCur3DSpriteEngine;bufIndex=0;
do{
if(bufIndex==0)screenEngine=g3DSpriteEngineMain;else screenEngine=g3DSpriteEngineSub;
gCur3DSpriteEngine=screenEngine;
p0=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p0=*p0&~0x10;
p1=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p1=*p1&~0x20;
p2=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p2=*p2&~0x40;
p3=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p3=*p3&~0x80;
p4=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p4=*p4|0x100;
bufIndex++;
}while(bufIndex<2);
gCur3DSpriteEngine=savedEngine;
ChangeMusicTrackWithFade(0x1000E);
}
break;
case 2:
{
u16 *volatile p0;u16 *volatile p1;u16 *volatile p2;u16 *volatile p3;u16 *volatile p4;
func_ov011_02224aac(entry,0);
G3_UpdateIntroTiles(entry,0,0,0,color);
func_ov011_02223764(entry,0,0,0);
savedEngine=gCur3DSpriteEngine;bufIndex=0;
do{
if(bufIndex==0)screenEngine=g3DSpriteEngineMain;else screenEngine=g3DSpriteEngineSub;
gCur3DSpriteEngine=screenEngine;
p0=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p0=*p0&~0x10;
p1=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p1=*p1&~0x20;
p2=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p2=*p2|0x40;
p3=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p3=*p3|0x80;
p4=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p4=*p4&~0x100;
bufIndex++;
}while(bufIndex<2);
gCur3DSpriteEngine=savedEngine;
}
break;
case 4:
{
u16 *volatile p0;u16 *volatile p1;u16 *volatile p2;u16 *volatile p3;u16 *volatile p4;
func_ov011_02224aac(entry,5);
G3_SubmitSpriteQuad(entry,2,3,0x80,0x60);
G3_UpdateIntroTiles(entry,0,0,0,color);
LoadIntroStage4Assets(entry);
savedEngine=gCur3DSpriteEngine;bufIndex=0;
do{
if(bufIndex==0)screenEngine=g3DSpriteEngineMain;else screenEngine=g3DSpriteEngineSub;
gCur3DSpriteEngine=screenEngine;
p0=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p0=*p0&~0x10;
p1=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p1=*p1&~0x20;
p2=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p2=*p2&~0x40;
p3=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p3=*p3|0x80;
p4=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p4=*p4|0x100;
bufIndex++;
}while(bufIndex<2);
gCur3DSpriteEngine=savedEngine;
}
break;
case 6:
{
u16 *volatile p0;u16 *volatile p1;u16 *volatile p2;u16 *volatile p3;u16 *volatile p4;
G3_SubmitSpriteQuad(entry,2,2,0x80,0x60);
G3_SubmitSpriteQuad(entry,2,3,0x80,0x60);
func_ov011_02224b9c(entry,1);
G3_UpdateIntroTiles(entry,0,0,0,color);
func_ov011_02223764(entry,0,0,0);
savedEngine=gCur3DSpriteEngine;bufIndex=0;
do{
if(bufIndex==0)screenEngine=g3DSpriteEngineMain;else screenEngine=g3DSpriteEngineSub;
gCur3DSpriteEngine=screenEngine;
p0=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p0=*p0&~0x10;
p1=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p1=*p1&~0x20;
p2=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p2=*p2|0x40;
p3=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p3=*p3|0x80;
p4=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p4=*p4|0x100;
bufIndex++;
}while(bufIndex<2);
gCur3DSpriteEngine=savedEngine;
}
break;
case 8:
{
u16 *volatile p0;u16 *volatile p1;u16 *volatile p2;u16 *volatile p3;u16 *volatile p4;
func_ov011_02223764(entry,0,0,0);
LoadOpeningScreenAssets(entry,6,0);
G3_UpdateIntroTiles(entry,0,0,0,color);
savedEngine=gCur3DSpriteEngine;bufIndex=0;
do{
if(bufIndex==0)screenEngine=g3DSpriteEngineMain;else screenEngine=g3DSpriteEngineSub;
gCur3DSpriteEngine=screenEngine;
p0=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p0=*p0&~0x10;
p1=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p1=*p1&~0x20;
p2=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p2=*p2&~0x40;
p3=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p3=*p3&~0x80;
p4=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0));*p4=*p4|0x100;
bufIndex++;
}while(bufIndex<2);
gCur3DSpriteEngine=savedEngine;
}
break;
case 9:
break;
}
}

/* Updates intro sequence states and effects */
void Ov011_UpdateIntroStage(void *p) {
 IntroColors_022242dc colors = data_ov011_02227f64;
 u8 mode;
 u16 time;
 switch (M2C_FIELD(p, u8 *, 0x39)) {
 case 0:
  G3_UpdateIntroTiles(p, 1, 0x7fff, 0x8052, colors.bytes);
  break;
 case 1:
  G3_UpdateIntroTiles(p, 1, 0x7ff, 0x8052, colors.bytes);
  break;
 case 2:
  if (M2C_FIELD(p, u16 *, 0x34) == 3) PlaySlotPendingSound(0, -1, 300);
  func_ov011_02224aac(p, 2);
  break;
 case 3:
  if (M2C_FIELD(p, u16 *, 0x34) == 342) PlaySoundEffect(302);
  if (M2C_FIELD(p, u16 *, 0x34) == 343) StopSlotSound(0, 96);
  break;
 case 4:
  if (GetLanguage() == 5 || GetLanguage() == 4) G3_UpdateIntroTiles(p, 5, 108, 128, colors.bytes + 20);
  else G3_UpdateIntroTiles(p, 5, 108, 128, colors.bytes + 5);
  G3_SubmitSpriteQuad(p, 2, 3, 128, (s16)(32 + EaseInterpolate(0, 0, 64, M2C_FIELD(p, u16 *, 0x34), 796)));
  break;
 case 5:
  if ((int)M2C_FIELD(p, u16 *, 0x34) - 650 > 20) {
   if (GetLanguage() == 5 || GetLanguage() == 4) func_ov011_02223764(p, -108, 5, colors.bytes + 20);
   else func_ov011_02223764(p, -108, 5, colors.bytes + 5);
  } else {
   if (GetLanguage() == 5 || GetLanguage() == 4) G3_UpdateIntroTiles(p, 5, 0x7fff, 48, colors.bytes + 20);
   else G3_UpdateIntroTiles(p, 5, 0x7fff, 48, colors.bytes + 5);
  }
  G3_SubmitSpriteQuad(p, 2, 3, 128, (s16)(32 + EaseInterpolate(0, 0, 64, M2C_FIELD(p, u16 *, 0x34), 796)));
  break;
 case 6:
  mode = GetLanguage() == 4 ? 4 : 5;
  G3_UpdateIntroTiles(p, mode, 108, 128, colors.bytes + 10);
  if ((int)M2C_FIELD(p, u16 *, 0x34) <= 618) {
   G3_SubmitSpriteQuad(p, 2, 2, (s16)(256 - EaseInterpolate(0, 0, 128, M2C_FIELD(p, u16 *, 0x34), 618)), 96);
   G3_SubmitSpriteQuad(p, 2, 3, (s16)EaseInterpolate(0, 0, -128, M2C_FIELD(p, u16 *, 0x34), 618), 96);
  }
  break;
 case 7:
  mode = GetLanguage() == 4 ? 4 : 5;
  time = (u16)(M2C_FIELD(p, u16 *, 0x34) - 650);
  if (time == 0) { func_ov011_02224b9c(p, 4); PlaySlotPendingSound(0, -1, 301); }
  if (time > 66) func_ov011_02223764(p, -98, mode, colors.bytes + 10);
  else if (time > 20) func_ov011_02224b9c(p, 3);
  G3_UpdateIntroTiles(p, (u8)(mode | 128), 0x7fff, 128, colors.bytes + 10);
  break;
 case 8:
  if (GetLanguage() == 2) G3_UpdateIntroTiles(p, 130, 286, 0x8052, colors.bytes + 15);
  else if (M2C_FIELD(p, u16 *, 0x34) > 108 && M2C_FIELD(p, u16 *, 0x34) <= 168) {
   AddSpriteToMainEngine(0, 82, 0, data_02101f5c, 0);
   AddSpriteToMainEngine(128, 82, 32, data_02101f5c, 0);
   if (GetLanguage() == 4) AddSpriteToMainEngine(0, 74, 128, gSpriteDesc64x8, 0);
  } else G3_UpdateIntroTiles(p, 2, 108, 0x8052, colors.bytes + 15);
  break;
 case 9:
  G3_UpdateIntroTiles(p, 130, 0x7fff, 0x8052, colors.bytes + 15);
  break;
 }
 HandleIntroInput(p);
 M2C_FIELD(p, u16 *, 0x34)++;
}

/* Advances the intro sequence's current state: the opening (1) and title (2)
 * states run on fixed timer limits and the stage sequence (3) on
 * gIntroStateDurations, then the input handler runs. */
void UpdateIntroSequence(void *p){
void HandleIntroInput(void *);
extern const u16 gIntroStateDurations[];
switch(M2C_FIELD(p,u8 *,INTRO_STATE)){
case 1:
M2C_FIELD(p,u16 *,INTRO_TIMER)++;
if(M2C_FIELD(p,u16 *,INTRO_TIMER)>120){
M2C_FIELD(p,u16 *,INTRO_TIMER)=32;
M2C_FIELD(p,u8 *,INTRO_STATE)++;
Sprite_ResumeAnimation(p);return;
}break;
case 2:
M2C_FIELD(p,u16 *,INTRO_TIMER)++;
if(M2C_FIELD(p,u8 *,INTRO_SUBSTATE)){
if(++M2C_FIELD(p,u8 *,INTRO_SUBSTATE)>=1){
M2C_FIELD(p,u8 *,INTRO_SUBSTATE)=0;GotoSpriteAnimationLabel(p,4);
}return;
}
if(M2C_FIELD(p,u16 *,INTRO_TIMER)>=0x528){
M2C_FIELD(p,u8 *,INTRO_STATE)=3;
M2C_FIELD(p,u8 *,INTRO_STAGE)=0;GotoSpriteAnimationLabel(p,3);
}break;
case 3:
if(M2C_FIELD(p,u16 *,INTRO_TIMER)>gIntroStateDurations[M2C_FIELD(p,u8 *,INTRO_STAGE)]){
if(M2C_FIELD(p,u8 *,INTRO_STAGE)>10){
if(M2C_FIELD(p,s32 *,INTRO_MODE)==2)GotoSpriteAnimationLabel(p,4);
else GotoSpriteAnimationLabel(p,2);
return;
}
Sprite_ResumeAnimation(p);return;
}break;
}
HandleIntroInput(p);
}

void HandleIntroInput(void *entry) {
    M2C_UNK GotoSpriteAnimationLabel(void *, M2C_UNK);
    M2C_UNK PlaySoundEffect(s32);
    M2C_UNK StopSlotSound(M2C_UNK, M2C_UNK);
    M2C_UNK SetScreenMode(s32);
    M2C_UNK ApplyScreenMode(s32);
    extern u16 *gKeyState;
    extern void *gTouchState;
    extern s32 g3DSpriteEngineSub;
    extern s32 g3DSpriteEngineMain;
    extern s32 gCur3DSpriteEngine;
    s32 savedContext;
    s32 savedContext2;
    s32 screenIndex;
    s32 screenIndex2;
    s32 chosenContext;
    s32 chosenContext2;
    u16 keys;
    u8 state;

    keys = *gKeyState;
    if (!(keys & 1) && !(keys & 8) && (M2C_FIELD(gTouchState, u8 *, 0x14) == 0)) {
        return;
    }
    if ((M2C_FIELD(entry, s32 *, 0x3C) == 2) && !(keys & 8) && (M2C_FIELD(gTouchState, u8 *, 0x14) == 0)) {
        return;
    }
    state = M2C_FIELD(entry, u8 *, 0x38);
    switch (state) {                              /* irregular */
    case 1:
        return;
    case 2:
        if (M2C_FIELD(entry, u8 *, 0x37) != 0x20) {
            return;
        }
        screenIndex = 0;
        savedContext = gCur3DSpriteEngine;
        do {
            if (screenIndex == 0) {
                chosenContext = g3DSpriteEngineMain;
            } else {
                chosenContext = g3DSpriteEngineSub;
            }
            gCur3DSpriteEngine = chosenContext;
            SetScreenMode(0);
            screenIndex += 1;
        } while (screenIndex < 2);
        gCur3DSpriteEngine = savedContext;
        PlaySoundEffect(0x1000D);
        M2C_FIELD(entry, s8 *, 0x36) = 1;
        M2C_FIELD(entry, u8 *, 0x37) = 4U;
        return;
    case 3:
        screenIndex2 = 0;
        savedContext2 = gCur3DSpriteEngine;
        do {
            if (screenIndex2 == 0) {
                chosenContext2 = g3DSpriteEngineMain;
            } else {
                chosenContext2 = g3DSpriteEngineSub;
            }
            gCur3DSpriteEngine = chosenContext2;
            ApplyScreenMode(0);
            screenIndex2 += 1;
        } while (screenIndex2 < 2);
        gCur3DSpriteEngine = savedContext2;
        if ((u32) (u8) (M2C_FIELD(entry, u8 *, 0x39) + 0xFE) <= 1U) {
            StopSlotSound(0, 3);
        }
        if (M2C_FIELD(entry, s32 *, 0x3C) == 2) {
            GotoSpriteAnimationLabel(entry, 4);
            return;
        }
        GotoSpriteAnimationLabel(entry, 2);
        return;
    }
}

/* Configure an overlay entry's display state: set up sprite slots, refresh masks, or tear down depending on the command. */
void func_ov011_02224aac(void *entry, s32 command) {
    s32 EaseInterpolate(s32, s32, s32, u16, s32);
    void LoadOpeningAssetSet(void *, s32, s32, s32);
    void Set3DSpriteBlendLayers(void *, s32, s32, s32, s32);
    void G3_SetSpriteTransformScale(void *, s32, s32);
    switch (command) {
    case 0:
        LoadOpeningAssetSet(entry, 11, 0, 2);
        LoadOpeningAssetSet(entry, 12, 1, 2);
        LoadOpeningAssetSet(entry, 17, 0, 3);
        LoadOpeningAssetSet(entry, 18, 1, 3);
        gIntroAnimState[4] = 1;
    case 2:
        Set3DSpriteBlendLayers(entry, 2, 3, 2, (u16)EaseInterpolate(0, 16, 0, M2C_FIELD(entry, u16 *, 0x34), 0x154));
        return;
    case 5:
        G3_SetSpriteTransformScale(entry, 0, 2);
        G3_SetSpriteTransformScale(entry, 0, 3);
        return;
    }
}

