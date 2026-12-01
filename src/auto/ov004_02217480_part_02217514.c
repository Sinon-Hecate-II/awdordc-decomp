/* Split from ov004_02217480.c; original range 0x02217514–0x02217BB8. */
#include "common.h"
extern u32 gMapProgressRecords[];
typedef struct Flags175 { u32 low:3; u32 middle:23; u32 previous:3; u32 current:3; } Flags175;
extern u8 data_ov004_0223c678[], data_ov004_0223c63c[];
static inline void *Entry175(void *base, s32 i) { if(i<0)return 0; if(i>=64)return 0; return (u8 *)base+i*32; }
static inline u8 Flag175(void *p,u32 mask) { return (M2C_FIELD(p,u8 *,4)&mask)?1:0; }
static inline u8 Available175(void *p) { return Flag175(p,4)?0:1; }
static inline void *Child175(void *p) { void *q; s32 i; for(i=0;i<4;i++){q=M2C_FIELD((u8 *)p+i*4,void **,16);if(q && Available175(q))return q;}return 0; }
static inline void *Selected175(void *base) { void *q;u8 *cursor=base;s32 i;for(i=0;i<64;i++,cursor+=32){if(i<0)q=0;else if(i>=64)q=0;else q=cursor;if(Flag175(q,2))return q;}return 0; }

/* Start the map-progress reveal on the first map-grid entry whose progress
 * record has an unacknowledged rating change (its previous rank differs from its
 * current one): reset the phase and timer, remember that entry in the view and
 * aim at its position.  When no map changed, hand over to GotoSpriteAnimationLabel. */
void BeginMapRankReveal(void *state);

#pragma opt_strength_reduction off
void func_ov004_02217514(void *state) {
void *CreateEffectSpriteObject(void *);
void LoadAnimatedSpriteAssetsFromNarc(void *,void *,s32,s32,s32);
s32 FX_Div(s32,s32);
M2C_UNK PlaySoundEffect(s32);
u8 EaseInterpolate(M2C_UNK,s16,s16,u8,s32);
void ResetBattleMap(void);void PreloadMapTileset(s32);void LoadBattleMap(s32);void Ov003_SyncMapMenuMap(void);
s32 MapData_GetCategory(s32);void GotoSpriteAnimationLabel(void *,s32);M2C_UNK Sprite_ResumeAnimation(void *);
s32 i,value,id,ok; void *entry,*sprite,*q,*base; u32 old;u8 selected;s16 x,y;u8 *cursor;
entry=Entry175(M2C_FIELD(state,void **,0x5c),M2C_FIELD(state,u8 *,0x37));
switch(M2C_FIELD(state,u8 *,0x35)){
case 0:
sprite=CreateEffectSpriteObject(state);LoadAnimatedSpriteAssetsFromNarc(sprite,data_ov004_0223c678,0x3a800,25,1);
y=M2C_FIELD(entry,s16 *,2);x=M2C_FIELD(entry,s16 *,0);
M2C_FIELD(sprite,s32 *,0x34)=x;M2C_FIELD(sprite,s32 *,0x38)=y;
M2C_FIELD(sprite,s32 *,0x3c)=9;
M2C_FIELD(sprite,s32 *,0x40)=FX_Div(4096,M2C_FIELD(state,s32 *,0x40));
PlaySoundEffect(238);M2C_FIELD(state,u8 *,0x35)=1;return;
case 1:
sprite=CreateEffectSpriteObject(state);LoadAnimatedSpriteAssetsFromNarc(sprite,data_ov004_0223c63c,0x3a800,25,1);
y=M2C_FIELD(entry,s16 *,2);x=M2C_FIELD(entry,s16 *,0);
M2C_FIELD(sprite,s32 *,0x34)=x;M2C_FIELD(sprite,s32 *,0x38)=y;
M2C_FIELD(sprite,s32 *,0x3c)=9;
M2C_FIELD(sprite,s32 *,0x40)=FX_Div(4096,M2C_FIELD(state,s32 *,0x40));
M2C_FIELD(sprite,u32 *,0x44)=(M2C_FIELD(sprite,u32 *,0x44)&~0x3000000)|0x2000000;
M2C_FIELD(entry,u8 *,5)=gMapProgressRecords[M2C_FIELD(entry,u8 *,7)]>>29;
M2C_FIELD(state,u8 *,0x36)=0;M2C_FIELD(state,u8 *,0x35)=2;return;
case 2: { s32 i;
M2C_FIELD(state,u8 *,0x35)=5;
for(i=0;i<4;i++){q=M2C_FIELD((u8 *)entry+i*4,void **,16);if(q && !Flag175(q,1)){
M2C_FIELD(q,u8 *,4)|=1;M2C_FIELD(q,s32 *,8)=0;
if(Available175(q))M2C_FIELD(entry,s32 *,12)=0;
M2C_FIELD(state,u8 *,0x35)=3;}}return;}
case 3:
if(M2C_FIELD(state,u8 *,0x36)==0)PlaySoundEffect(239);
M2C_FIELD(state,u8 *,0x36)++;
value=EaseInterpolate(4,0,4096,M2C_FIELD(state,u8 *,0x36),16);
for(i=0;i<4;i++){q=M2C_FIELD((u8 *)entry+i*4,void **,16);if(q && M2C_FIELD(q,s32 *,8)!=4096)M2C_FIELD(q,s32 *,8)=value;}
if(M2C_FIELD(state,u8 *,0x36)!=16)return;
M2C_FIELD(state,u8 *,0x36)=0;q=Child175(entry);
if(q && M2C_FIELD(entry,s32 *,12)==0)M2C_FIELD(state,u8 *,0x35)=4;else M2C_FIELD(state,u8 *,0x35)=5;return;
case 4:
M2C_FIELD(state,u8 *,0x36)++;
value=EaseInterpolate(0,0,4096,M2C_FIELD(state,u8 *,0x36),16);
if(M2C_FIELD(entry,s32 *,12)!=4096)M2C_FIELD(entry,s32 *,12)=value;
if(M2C_FIELD(state,u8 *,0x36)!=16)return;
q=Child175(entry);base=M2C_FIELD(state,void **,0x5c);
if(q && q!=Selected175(base) && Flag175(q,1)){
for(i=0,cursor=base;i<64;i++,cursor+=32){void *p;if(i<0)p=0;else if(i>=64)p=0;else p=cursor;M2C_FIELD(p,u8 *,4)&=~2;}
M2C_FIELD(q,u8 *,4)|=2;ok=1;
}else ok=0;
if(ok){
if(q){y=M2C_FIELD(q,s16 *,2);x=M2C_FIELD(q,s16 *,0);M2C_FIELD(state,s16 *,0x48)=x;M2C_FIELD(state,s16 *,0x4a)=y;}
q=Selected175(M2C_FIELD(state,void **,0x5c));
if(q){ResetBattleMap();PreloadMapTileset(M2C_FIELD(q,u8 *,7)+161);LoadBattleMap(M2C_FIELD(q,u8 *,7)+161);Ov003_SyncMapMenuMap();}
M2C_FIELD(state,s16 *,0x4c)=0;M2C_FIELD(state,s16 *,0x4e)=0;PlaySoundEffect(240);
}
M2C_FIELD(state,u8 *,0x36)=0;M2C_FIELD(state,u8 *,0x35)=5;return;
case 5:
old=(gMapProgressRecords[M2C_FIELD(entry,u8 *,7)]<<3)>>29;
for(i=0;i<4;i++){q=M2C_FIELD((u8 *)entry+i*4,void **,16);if(q && (((Flags175 *)gMapProgressRecords)[M2C_FIELD(q,u8 *,7)].low)==0){
gMapProgressRecords[M2C_FIELD(q,u8 *,7)]=(gMapProgressRecords[M2C_FIELD(q,u8 *,7)]&~7)|1;
id=M2C_FIELD(q,u8 *,7);value=MapData_GetCategory(id+161);selected=Flag175(q,2);
M2C_FIELD(q,u8 *,4)=0;
if(value==2)M2C_FIELD(q,u8 *,4)|=4;
if((((Flags175 *)gMapProgressRecords)[id].low)!=0)M2C_FIELD(q,u8 *,4)|=1;
if((((Flags175 *)gMapProgressRecords)[id].low)==1)M2C_FIELD(q,u8 *,4)|=16;
if((((Flags175 *)gMapProgressRecords)[id].low)==3)M2C_FIELD(q,u8 *,4)|=8;
if(selected)M2C_FIELD(q,u8 *,4)|=2;
M2C_FIELD(q,u8 *,5)=(gMapProgressRecords[id]<<3)>>29;
}}
id=M2C_FIELD(entry,u8 *,7);
((Flags175 *)gMapProgressRecords)[id].previous=((Flags175 *)gMapProgressRecords)[id].current;
if(M2C_FIELD(entry,u8 *,7)+161==186 && old==0)PlaySoundEffect(286);
GotoSpriteAnimationLabel(state,3);return;
default:Sprite_ResumeAnimation(state);return;
}
}
#pragma opt_strength_reduction reset
void func_ov004_02217bb8(void *state);

/* Advances the zoom/pan interpolation one step and finalizes the transition. */
void func_ov004_02217e50(void *state);

/* Leave the map view: destroy the map menu, delete the unit sprites, and remove
 * the two frame callbacks that drive the map view's 3D rendering. */
void EndMapView(void);
