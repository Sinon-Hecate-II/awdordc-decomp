/* Split from ov000_02173468.c; original range 0x02173468–0x02173E6C. */
#include "common.h"
typedef struct EngineFlags_02173f78 { u8 unk_0[0x46]; u8 bg0:1,bg1:1,bg2:1,unk:5; } EngineFlags_02173f78;
typedef struct SpriteEngine_02173f78 { u8 unk_0[0x1c]; u8 *tiles; u8 unk_20[0x10]; u8 *sprites; } SpriteEngine_02173f78;
typedef struct PlayerUI_02173f78 { u8 unk_0[0x6c]; u32 sprite:8; u32 unk_6c:24; } PlayerUI_02173f78;
typedef struct { s32 values[8]; } StatsOrder1734;
typedef struct { s32 values[6]; } StatsDigits1734;
typedef struct { s32 first, second, hp, ammo; StatsDigits1734 digits; s32 count, other; u8 flags[5]; } StatsRecord1734;

#pragma push
#pragma optimization_level 4
void func_ov000_02173468(void *arg0) {
s32 GetTerrainInfoContext(void *);
s32 GetTerrainNameGraphicIndex(s32,s32);
s32 GetTerrainKindFromInfoId(s32);
void AddSprite(u16,u16,u16,void *,s32);
u8 Ov000_InfoPanel_ShouldShowHints(void *);
s32 IsOnlinePlayerVoiceChatEnabled(u8);
s32 Divide(s32,s32);
s32 MapData_HasNoCoRule(s32);
void DrawFrameBorderPulse(s16,s16,s32,s32,u16,s32);
void Ov000_DrawTurnTimer(s32,s32);
extern void *gCur3DSpriteEngine,*g3DSpriteEngineSub;
extern void **gCurrentMap;
extern u8 gMapConfig[];
extern u8 data_ov000_021b8dfc[],gSpriteDesc32x8[],gSpriteDesc8x8[],gSpriteDesc64x8[],gSpriteDesc16x16[],data_02101f3c[],gSpriteDesc16x8[];
extern s8 data_ov000_021b56a0[],data_ov000_021b5600[],data_ov000_021b5680[],data_ov000_021b56e0[];

StatsOrder1734 order;
StatsRecord1734 r,*src;
void *saved;
s32 temp,a,b,c,digit,tens,ones,i,j,hidden,y4,n,show,base;
s32 recordOffset,y1,y2,y3,mapOffset,y5,y6,y7,counter;
s32 line,xDigit;
extern StatsOrder1734 data_ov000_021ae280;
u8 *map;
temp=GetTerrainInfoContext(arg0);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
if(!M2C_FIELD(arg0,u8 *,0x15)){
if(GetTerrainNameGraphicIndex(temp,M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,0))!=-1)AddSprite(4,1,0xc144,data_ov000_021b8dfc,0);
AddSprite(135,25,(u16)(((164-M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,4))&1023)|0x6000),gSpriteDesc32x8,1);
if(M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,8)){
AddSprite(135,38,(u16)(((M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,24)+128)&1023)|0x8000),gSpriteDesc8x8,1);
AddSprite(143,38,(u16)(((M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,20)+128)&1023)|0x8000),gSpriteDesc8x8,1);
AddSprite(151,38,(u16)(((M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,16)+128)&1023)|0x8000),gSpriteDesc8x8,1);
AddSprite(159,38,(u16)(((M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,12)+128)&1023)|0x8000),gSpriteDesc8x8,1);
}else AddSprite(147,38,0x808a,gSpriteDesc8x8,1);
a=GetTerrainKindFromInfoId(M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,0));
b=GetTerrainKindFromInfoId(M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,0));
c=GetTerrainKindFromInfoId(M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,0));
base=(data_ov000_021b56a0[a]+2*data_ov000_021b5600[b]+3*data_ov000_021b5680[c])*4;
AddSprite(136,45,(u16)(((base+192)&1023)|0x6000),gSpriteDesc32x8,1);
AddSprite(136,53,(u16)(((base+224)&1023)|0x6000),gSpriteDesc32x8,1);
{order=data_ov000_021ae280;
for(line=73,i=0;i<8;i++,line+=10){
a=GetTerrainKindFromInfoId(M2C_FIELD(M2C_FIELD(arg0,void **,0x18),s32 *,0));
digit=M2C_FIELD(data_ov000_021b56e0+order.values[i]*32,s8 *,a);if(digit<0)digit=10;
AddSprite(147,(u16)line,(u16)(((digit+128)&1023)|0x8000),gSpriteDesc8x8,1);
}
}
if(Ov000_InfoPanel_ShouldShowHints(arg0)){
AddSprite(128,176,0x6100,gSpriteDesc64x8,1);
AddSprite(192,176,0x6108,gSpriteDesc64x8,1);
AddSprite(128,184,0x6110,gSpriteDesc64x8,1);
AddSprite(192,184,0x6118,gSpriteDesc64x8,1);
AddSprite(114,178,0xb140,gSpriteDesc16x16,1);
}}
counter=0;recordOffset=0;mapOffset=0;
y1=17;y2=25;y3=19;y4=35;y5=44;y6=34;y7=16;
for(;counter<4;recordOffset+=56,mapOffset+=140){
src=(StatsRecord1734 *)((u8 *)M2C_FIELD(arg0,void **,0x18)+0x3c+recordOffset);
r.first=src->first;r.second=src->second;r.hp=src->hp;r.ammo=src->ammo;
r.digits=src->digits;r.count=src->count;r.other=src->other;
r.flags[0]=src->flags[0];r.flags[1]=src->flags[1];r.flags[2]=src->flags[2];r.flags[3]=src->flags[3];r.flags[4]=src->flags[4];
if(!r.flags[3])goto next;
if(r.flags[4])a=1;else a=0;
hidden=a&255;
if(M2C_FIELD(arg0,s32 *,8)<60&&IsOnlinePlayerVoiceChatEnabled((u8)counter)){
AddSprite(241,(u16)y1,0x60be,gSpriteDesc16x8,1);
AddSprite(241,(u16)y2,0x60de,gSpriteDesc16x8,1);
}
tens=hidden?10:Divide(r.hp,10);ones=hidden?10:r.hp-tens*10;
if(tens)AddSprite(193,(u16)y3,(u16)(((tens+140)&1023)|0x8000),gSpriteDesc8x8,1);
AddSprite(201,(u16)y3,(u16)(((ones+140)&1023)|0x8000),gSpriteDesc8x8,1);
map=*gCurrentMap;show=1;
if(map[0x5156]==0&&map[0x5158]!=2)show=1;
else if(!(M2C_FIELD(map+mapOffset,u8 *,0x684f)&2)&&!gMapConfig[2])show=0;
if(show){
tens=hidden?10:Divide(r.ammo,10);ones=hidden?10:r.ammo-tens*10;
if(tens)AddSprite(193,(u16)y4,(u16)(((tens+140)&1023)|0x8000),gSpriteDesc8x8,1);
AddSprite(201,(u16)(y4+65536),(u16)(((ones+140)&1023)|0x8000),gSpriteDesc8x8,1);
for(j=0,n=r.count;j<n;j++){xDigit=(5-j)*8+206;digit=hidden?10:r.digits.values[j];AddSprite((u16)xDigit,(u16)y5,(u16)(((digit+140)&1023)|0x8000),gSpriteDesc8x8,1);}
}else{
AddSprite(193,(u16)y4,0x8096,gSpriteDesc8x8,1);
AddSprite(201,(u16)y4,0x8096,gSpriteDesc8x8,1);
for(j=0;j<6;j++)AddSprite((u16)((5-j)*8+206),(u16)y5,0x8096,gSpriteDesc8x8,1);
}
if(r.flags[2]&&!MapData_HasNoCoRule(M2C_FIELD(*gCurrentMap,u16 *,0x5142))){
a=r.second;b=a-6;if(b<0)b=0;
c=a;if(a>6)a=6;
AddSprite(212,(u16)y6,(u16)((((b%4)*3+(b/4)*32+208)&1023)|0x6000),data_02101f3c,1);
AddSprite(234,(u16)y6,(u16)((((a%4)*3+(a/4)*32+208)&1023)|0x6000),data_02101f3c,1);

}
if(counter+1==M2C_FIELD(*gCurrentMap,u16 *,0x52a4))DrawFrameBorderPulse(175,(s16)y7,84,38,(u16)(((0x40>>((u32)(**(u16 **)gCur3DSpriteEngine<<17)>>30))&1023)|0x1000),0);
y1+=40;y2+=40;y3+=40;y4+=40;y5+=40;y6+=40;y7+=40;
next:
++counter;
}
Ov000_DrawTurnTimer(0,182);
gCur3DSpriteEngine=saved;
M2C_FIELD(arg0,s32 *,8)++;
if(M2C_FIELD(arg0,s32 *,8)>90)M2C_FIELD(arg0,s32 *,8)=0;
}
#pragma pop
/* Whether the info panel draws its button-hint tiles: a unit's info must be
 * shown, the map view must not be held and no map input mode may be active. */
u8 Ov000_InfoPanel_ShouldShowHints(void *panel);

/* Allocate the ov000 map info window's two panels (the unit-statistics window
 * and the terrain/unit info panel), put the window in the idle state and record
 * the language it was created with. */
Ov000InfoMenu *Ov000_InfoWindow_Init(Ov000InfoMenu *menu);

/* Free both panels of the ov000 map info window: the unit-statistics window's
 * panel descriptor and then the terrain/unit info panel's entry table, leaving
 * the window object itself to its caller. */
void *Ov000_InfoWindow_FreePanels(Ov000InfoMenu *menu);

#pragma opt_if-conversion on
#pragma opt_strength_reduction off
#pragma opt_common_subs off
/* Loads and wires up all the graphics of the ov000 unit/terrain info window: it
 * points the window's sprite engine at the loaded sub engine and configures its
 * display and background layers, loads the four players' face textures and
 * palettes, then opens the cg_group archive and stages its faces, tiles, palettes
 * and name sheets before starting the open-screen transition. */
void Ov000_InfoWindow_LoadAssets(void *infoWindow);
/* Intentionally empty map-info-window teardown hook, run by
 * Ov000_InfoWindow_Destroy before the panels are freed; does nothing here. */
void Ov000_InfoWindow_DestroyNoOp(void *infoWindow);
