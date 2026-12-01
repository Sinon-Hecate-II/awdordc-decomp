/* Split from ov000_0216B898.c; original range 0x0216B898–0x0216BFA4. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
#include "ov000_ui.h"
typedef struct PanelInitFlags { unsigned char bit0:1; unsigned char mid:4; unsigned char high:3; } PanelInitFlags;
extern void *gCur3DSpriteEngine;
extern u8 data_ov000_021b8384[],data_ov000_021b83a0[],data_ov000_021b837c[],data_ov000_021b83d8[],data_ov000_021b8392[];
extern s16 gSinCosTable[];
#define ENGINE M2C_FIELD(gCur3DSpriteEngine,void**,0)
#define SIZE ((u32)(M2C_FIELD(ENGINE,u16*,0)<<17)>>30)
#define ATTR(tile,pal) ((u16)(((tile)>>SIZE & 0x3ff)|(pal)))
#define GET(off) GetSpriteAnimValue(M2C_FIELD(M2C_FIELD(arg0,void**,off),void**,0))

#pragma peephole off
void func_ov000_0216b898(void *arg0){
s32 GetSpriteAnimValue(void*);s32 GetLanguage(void);
s32 IsOv000BoxOnScreen(s32,s32,s32,s32);s32 GetTextSpriteGlyphX(void*,u8);
s32 Divide(s32,s32);void SetSpriteQuad(s32,s16,s16,s16,s16);
void AddSprite(u16,u16,u16,void*,s32);void DrawTileRow(u16,s32,s32,u16,s32);
s32 x1,x2,y1,y2,anchor,xa,ya,i,tile;u16 *volatile control;
if(!M2C_FIELD(arg0,u8*,0x36))return;
switch(GetLanguage()){
case 0:{ void *tmp=M2C_FIELD(M2C_FIELD(arg0,void**,0x48),void**,0); xa=(s16)(GetSpriteAnimValue(tmp)-4); }ya=12;x1=GET(0x48);y1=34;x2=GET(0x4c);y2=60;break;
case 2:case 3:
{ void *tmp=M2C_FIELD(M2C_FIELD(arg0,void**,0x48),void**,0); xa=(s16)(GetSpriteAnimValue(tmp)-4); }ya=12;
if(M2C_FIELD(arg0,u8*,0x3d)){x2=GET(0x4c);y2=34;x1=GET(0x48);y1=68;}
else{x1=GET(0x48);y1=34;x2=GET(0x4c);y2=60;}break;
case 1:case 4:case 5:default:{ void *tmp=M2C_FIELD(M2C_FIELD(arg0,void**,0x48),void**,0); xa=(s16)(GetSpriteAnimValue(tmp)-4); }ya=38;x1=GET(0x48);y1=12;
if(M2C_FIELD(arg0,u8*,0x3d)){x2=GET(0x4c);y2=60;}else{x2=GET(0x4c);y2=42;}break;
}
anchor=GET(0x44);i=GET(0x44);
control=(u16*)(ENGINE+0x12);*control=(*control&~0xc0)|0x40;
M2C_FIELD(ENGINE,u8*,0x51)=i;M2C_FIELD(ENGINE,u8*,0x52)=16-anchor;
anchor=GET(0x5c);
if(IsOv000BoxOnScreen(anchor,134,128,32))AddSprite((u16)(anchor&511),134,ATTR(0x43e,0xb000),data_ov000_021b8384,11);
tile=M2C_FIELD(arg0,u8*,0x3d)?0x368:0x35c;
if(IsOv000BoxOnScreen(x1,y1,48,16)){u16 x=x1&511;u16 attr=ATTR(tile,0xb000);AddSprite(x,(u16)(y1&255),attr,data_ov000_021b83a0,11);}
{
void *p=M2C_FIELD(arg0,void**,0x40);
if(M2C_FIELD(p,u8*,10)==3)M2C_FIELD(p,u8*,0x17)=28;
else if(M2C_FIELD(p,u8*,10)==2)M2C_FIELD(p,u8*,0x17)=30;
else M2C_FIELD(p,u8*,0x17)=26;
}
M2C_FIELD(M2C_FIELD(arg0,void**,0x40),s16*,6)=x2;
for(i=0;i<M2C_FIELD(M2C_FIELD(arg0,void**,0x40),u8*,10);i++){
s32 x=GetTextSpriteGlyphX(M2C_FIELD(arg0,void**,0x40),(u8)i);
if(IsOv000BoxOnScreen(x,y2,32,32)){
void *p=M2C_FIELD(arg0,void**,0x40);
s32 offset=(u16)(M2C_FIELD(p,u16*,0x12)+M2C_FIELD(p,u8*,0x16)*M2C_FIELD(p+(i&255),u8*,11));
AddSprite((u16)(x&511),(u16)(y2&255),ATTR(offset+0x374,0xb000),data_ov000_021b837c,11);
}
}
if(GET(0x58)>1){
s32 a,b,c,d,scale1,scale2,sine,cosine;
if((GET(0x58)<0 ? -GET(0x58):GET(0x58))>=2)scale1=GET(0x58);else if(GET(0x58)>2)scale1=2;else if(GET(0x58)<-2)scale1=-2;else scale1=GET(0x58);
cosine=gSinCosTable[1];sine=gSinCosTable[0];
if((GET(0x58)<0 ? -GET(0x58):GET(0x58))>=2)scale2=GET(0x58);else if(GET(0x58)>2)scale2=2;else if(GET(0x58)<-2)scale2=-2;else scale2=GET(0x58);
a=Divide(cosine<<4,256);
b=Divide((-sine)<<4,scale2);
c=Divide(sine<<4,256);
d=Divide(cosine<<4,scale1);
SetSpriteQuad(0,a,b,c,d);
x1=GET(0x54);
AddSprite((u16)(x1&511),104,ATTR(0x414,0xb000),data_ov000_021b83d8,11);
if(GET(0x58)>20){x1=GET(0x54);DrawTileRow((u16)((M2C_FIELD(arg0,s16*,0x3e)+x1)&511),360,96,ATTR(0x47e,0x2000),10);}
}
if(M2C_FIELD(arg0,u8*,0x3d)&&IsOv000BoxOnScreen(xa,ya,48,16))
{u16 x=xa&511;u16 attr=ATTR(0x432,0xb000);AddSprite(x,(u16)(ya&255),attr,data_ov000_021b8392,11);}
}
#pragma scheduling reset
#pragma opt_scheduling reset
#pragma peephole reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
/* Per-frame update of the army info window: steps each of its seven icon
 * animations, plays the open animation's sound at frames 8 and 104, and lets the
 * player skip the rest of it with A/START or a screen tap (frame 131 finishes it
 * by itself).  Advances the window's own frame counter. */
void ArmyInfo_UpdateWindow(void *arg0);

/* Exit step of the army info window: clear the layer its sprites are drawn on
 * (layer 3), mark that layer's data dirty, and hide the window. */
void ExitArmyInfoView(void *window);

/* Enters the army info window's view of the map: runs the current map's view-setup
 * callback, switches to the map screen mode, then reconfigures the 3D sprite bank
 * for the info layout (clears the split sizes and blend level, sets the view
 * flag bits). */
void EnterArmyInfoView(void);

/* Entry thunk: run the army info window's panel setup (load the panel graphics and
 * the map-name text), forwarding the window object in r0 to func_ov000_0216b194. */
void ArmyInfo_InitPanelEntry(void *window);

/* Tail-call thunk: enter the army info view (EnterArmyInfoView) from the view's
 * action table. */
void EnterArmyInfoViewEntry(void);

/* Tail-call thunk: exit the army info view (ExitArmyInfoView) from the view's
 * action table. */
void ExitArmyInfoViewEntry(void);

// Tail-call thunk: draw the army info window's panel and contents for this frame.
void ArmyInfo_DrawWindowEntry(void);

/* Tail-call thunk: per-frame update of the army info window
 * (ArmyInfo_UpdateWindow), forwarding the window object in r0. */
void ArmyInfo_UpdateWindowEntry(void *window);

/* Builds the ov000 army info window for the player whose turn it is: a UI node
 * holding that player's army state and colour, a unit-stat panel, and seven
 * icon animations each with its own frame table. */
void BuildArmyInfoWindow(void);

