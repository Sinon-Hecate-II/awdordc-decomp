/* Split from ov005_0221D818.c; original range 0x0221D818–0x0221E1B8. */
#include "common.h"
#include "ds3dsprite.h"
#define RESULT_ATTR(tile, palette) ((u16)((((tile) >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023) | (palette)))

#pragma opt_peephole off
M2C_UNK DrawResultsMapOverview(M2C_UNK arg0) {
extern void *gCur3DSpriteEngine,*g3DSpriteEngineMain,*g3DSpriteEngineSub;
extern void **gCurrentMap;
extern u8 gSpriteDesc32x16[],data_02101f4c[],gSpriteDesc16x16[],gSpriteDesc8x8[],gSpriteDesc16x32[];
extern u8 data_0215c34a[],gCoState[],data_ov005_02220a1c[],data_ov005_02220a24[];
void AddSprite(u16,u16,u16,void *,s32);
void AddFaceSpriteTile(s32,s16,s16,u16,s32,s32);
s32 GetCurrentMapPlayerCount(void);
void DivMod(s32,s32,s32 *,s32 *);
s32 Modulo(s32,s32);
void *GetDisplayUnitKind(s32);
s32 GetPlayerUnitKindBuiltCount(s32,void *);
s32 GetPlayerUnitKindLossCount(s32,void *);
s32 GetPlayerUnitSpriteTile(s32,void *);
void *saved,*saved2;
s32 y,i,n,d,dx,x,tile,palette,count,oy,ox,ay,mode,score;
s32 loop;
u16 attr;
u32 py;
void *map;
u8 *p,*q;
saved=gCur3DSpriteEngine;
gCur3DSpriteEngine=g3DSpriteEngineMain;
AddSprite(192,M2C_FIELD(arg0,s32 *,0x44)&255,RESULT_ATTR((M2C_FIELD(arg0,s32 *,0x54)<<3)+0x398,0xc000),gSpriteDesc32x16,5);
i=M2C_FIELD(arg0,s32 *,0x50);
y=(169-M2C_FIELD(arg0,s32 *,0x44))&255;
AddFaceSpriteTile(0,7,y,RESULT_ATTR(i*24+0x270,(u32)(i<<28)>>16),1,5);
AddSprite(5,(u16)((y&0xff00)|((y+1)&255)),RESULT_ATTR(0x1d8,0x7000),data_02101f4c,6);
for(loop=0;loop<GetCurrentMapPlayerCount();loop++){
AddSprite((u16)((79+20*loop)&511),(170-M2C_FIELD(arg0,s32 *,0x44))&255,RESULT_ATTR(0x388+4*loop,(u32)((loop+8)<<28)>>16),gSpriteDesc16x16,8);
}
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0x42)=M2C_FIELD(arg0,s32 *,0x44);
gCur3DSpriteEngine=g3DSpriteEngineSub;
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0x44)=-M2C_FIELD(arg0,s32 *,0x48);
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0x42)=-M2C_FIELD(arg0,s32 *,0x4c);
M2C_FIELD(*(void **)gCur3DSpriteEngine,u16 *,0x40)=-M2C_FIELD(arg0,s32 *,0x4c);
{s32 number0,digit0;
y=M2C_FIELD(arg0,s32 *,0x48)+54;
if(y>=-8&&y<192){number0=data_0215c34a[(M2C_FIELD(arg0,s32 *,0x50)+1)*12];
ay=y&255;dx=0;
do{DivMod(number0,10,&number0,&digit0);
AddSprite((u16)((208-dx)&511),ay,(u16)((digit0&1023)+((0x140 >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023)|0x6000),gSpriteDesc8x8,0);
dx+=8;}while(number0);}}
{s32 number1,digit1;
y=M2C_FIELD(arg0,s32 *,0x48)+70;
if(y>=-8&&y<192){map=*gCurrentMap;
map=(u8 *)map+(M2C_FIELD(arg0,s32 *,0x50)+1)*140;
number1=M2C_FIELD(map,s32 *,0x67a8);
ay=(u16)(y&255);dx=0;
do{DivMod(number1,10,&number1,&digit1);
AddSprite((u16)((208-dx)&511),ay,(u16)((digit1&1023)+((0x140 >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023)|0x6000),gSpriteDesc8x8,0);
dx+=8;}while(number1);}}
{s32 number2,digit2;
y=M2C_FIELD(arg0,s32 *,0x48)+86;
if(y>=-8&&y<192){map=*gCurrentMap;
map=(u8 *)map+(M2C_FIELD(arg0,s32 *,0x50)+1)*140;
number2=M2C_FIELD(map,s32 *,0x67b0);
ay=(u16)(y&255);dx=0;
do{DivMod(number2,10,&number2,&digit2);
AddSprite((u16)((208-dx)&511),ay,(u16)((digit2&1023)+((0x140 >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023)|0x6000),gSpriteDesc8x8,0);
dx+=8;}while(number2);}}

gCur3DSpriteEngine=saved;
p=data_ov005_02220a1c;
x=0;i=0;oy=96;
if(*p){q=data_ov005_02220a24;tile=0x3ac;
do{
if(!Modulo(i,3)){oy+=32;x=51;}
map=gCoState+M2C_FIELD(arg0,s32 *,0x50)*12;
count=M2C_FIELD((u8 *)map+*q,u8 *,26);
y=oy+M2C_FIELD(arg0,s32 *,0x48);
if(y<192){
saved2=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineSub;
ay=y&255;ox=x&511;
attr=RESULT_ATTR(tile,0xe000);
if(count>99)count=99;
AddSprite((u16)ox,(u16)((ay&0xff00)|((ay-16)&255)),attr,gSpriteDesc16x32,5);
{ s32 digit,number; number=count;dx=0;
ay=(ay&0xff00)|((ay+4)&255);ox=(ox+39)&511;
do{DivMod(number,10,&number,&digit);
AddSprite((u16)((ox-dx)&511),ay,(u16)(((digit&1023)+((0x140 >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023))|0x6000),gSpriteDesc8x8,0);dx+=8;}while(number);
}
gCur3DSpriteEngine=saved2;
}
x+=56;q++;tile+=8;i++;
}while(*++p);}
ox=0;oy=-2;mode=M2C_FIELD(arg0,u8 *,0x58)?0x400:0;
for(i=0;GetDisplayUnitKind(i);i++,ox+=64){
if(!Modulo(i,4)){oy+=20;ox=8;}
if(M2C_FIELD(arg0,s32 *,0x54)==0)score=GetPlayerUnitKindBuiltCount(M2C_FIELD(arg0,s32 *,0x50)+1,GetDisplayUnitKind(i));
else score=GetPlayerUnitKindLossCount(M2C_FIELD(arg0,s32 *,0x50)+1,GetDisplayUnitKind(i));
if(score){
if(score>99)score=99;
n=M2C_FIELD(arg0,s32 *,0x50);
map=GetDisplayUnitKind(i);
ay=mode|(oy&255);x=ox&511;
py=(ay&0xff00)|(ay&255);
tile=GetPlayerUnitSpriteTile(n+1,map)+0x3ac;
AddSprite((u16)x,py,RESULT_ATTR(tile,0xe000),gSpriteDesc16x16,5);
AddSprite((u16)((x+19)&511),(u16)(((ay|(ay&255))&0xff00)|(py&255)),RESULT_ATTR(0x3a8,0xc000),gSpriteDesc16x16,5);
{ s32 digit,number; number=score;dx=0;
do{DivMod(number,10,&number,&digit);
AddSprite((u16)((x+42-dx)&511),(u16)((ay&0xff00)|((ay+5)&255)),(u16)(((digit&1023)+((0x140 >> ((u32)(**(u16 **)gCur3DSpriteEngine << 17) >> 30)) & 1023))|0x6000),gSpriteDesc8x8,0);dx+=8;}while(number);}
}
}
}
#pragma opt_peephole reset
/* Class-script action thunk: forward the results screen object in r0 to ResultsScreenAnimate. */
void ResultsScreenAnimateEntry(M2C_UNK screen);

/* Class-script action thunk: forward the results map object in r0 to InitResultsMapPlayerList. */
void InitResultsMapPlayerListEntry(void *map);

/* Class-script action thunk: forward the results map overview in r0 to its per-frame update. */
void UpdateResultsMapOverviewEntry(void *overview);

/* Class-script action thunk: forward the results-map sprite in r0 to DetachSpriteFromParent. */
void DetachSpriteFromParentEntry3(void *sprite);

/* Class-script action thunk: forward the results map overview in r0 to DrawResultsMapOverview. */
void DrawResultsMapOverviewEntry(M2C_UNK overview);

/* Enter the results screen: suppress the message box, move the voice-chat widget
 * out of the way and set up the results screen's graphics. */
void Ov005EnterResultsScreen(M2C_UNK parent);

/* Leave the ov005 results screen: delete its unit and text sprites, then clear
 * the message-box suppression and put the voice-chat widget back in place. */
void Ov005LeaveResultsScreen(void);

#pragma opt_strength_reduction off
/* Creates the results medal sprites on both screens and seeds the surrounding effects. */
void func_ov005_0221e22c(M2C_UNK parent);
/* Initializes ov005's scene state when the system is ready and the global mode is not state 1. */
void func_ov005_0221e468(M2C_UNK arg0);

