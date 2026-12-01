/* Split from ov005_0221CAA0.c; original range 0x0221CAA0–0x0221CFF8. */
#include "common.h"
#include "ds3dsprite.h"
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineMain;
extern void *g3DSpriteEngineSub;
extern u8 gResultsScreenClass[];
static inline void boxBoundsSigned(s32 x,s32 y,s32 w,s32 h,void *p) { M2C_FIELD(p,s16*,0x34)=x; M2C_FIELD(p,s16*,0x36)=y; M2C_FIELD(p,s32*,0x40)=(((M2C_FIELD(p,s32*,0x40)&~511)|(w&(-512U>>23)))&0xfffc01ff)|((u32)(h<<23)>>14); }
static inline s32 boxWidth(void *p) { return p ? M2C_FIELD(p,u16*,4):0; }
static inline s32 boxHeight(void *p) { return p ? M2C_FIELD(p,u16*,6):0; }
static inline s32 boxX(void *p) { return p ? M2C_FIELD(p,s16*,0):0; }
static inline s32 boxY(void *p) { return p ? M2C_FIELD(p,s16*,2):0; }
static inline void boxPosition(void *p,s32 x,s32 y) { M2C_FIELD(p,s16*,0x34)=x; M2C_FIELD(p,s16*,0x36)=y; }
typedef struct { u32 width:9,height:9,other:14; } BoxSizeBits;
static inline void boxSize(void *p,u32 w,u32 h) { M2C_FIELD(p,u32*,0x40)=((M2C_FIELD(p,u32*,0x40)&~511)|(w&(-512U>>23)))&0xfffc01ff | ((h<<23)>>14); }

static inline void boxBounds(s32 x,s32 y,u32 w,u32 h,void *p) { boxPosition(p,x,y); boxSize(p,w,h); }
void *FindObjectByClass(void*);
void Sprite_ResumeAnimation(void*);
s32 EaseInterpolate(s32,s32,s32,s32,s32);
void Set3DSpriteSlideTargetAndStart(void*,s32,s16,s32,s32);
s32 GetUnitSpriteWidth(void*);
s32 GetUnitSpriteHeight(void*);
void SpriteCellListSetCellRect(void*,s32,s16,s16,s32,s32);
/* Results screen intro animation: over 32 frames it cuts the cell grid of the 3D sprite into
   an upper and a lower half (the cut travels down), scrolls the results in from the right and
   from below, slides the two marker sprites up into place and finally clears the 3D sprite
   state of both screens. */
void ResultsScreenAnimate(void *arg0) {
  u16 *volatile oamAttr0;
  u16 *volatile oamAttr1;
  u16 *volatile oamAttr2;
  u16 *volatile oamAttr3;
  u16 *volatile oamAttr4;
  u16 *volatile oamAttr5;
  u16 *volatile oamAttr6;
  u16 *volatile oamAttr7;
  u16 *volatile oamAttr8;
  u16 *volatile oamAttr9;
  u16 *volatile oamAttr10;
  u16 *volatile oamAttr11;
  u16 *volatile oamAttr12;
  u16 *volatile oamAttr13;
  s32 splitRow,scroll,i; void *savedEngine,*leftSprite; s16 spriteY,spriteX,panelY; s32 width,height;
  M2C_FIELD(arg0,s32*,0x3c)++;
  splitRow=EaseInterpolate(EASE_LINEAR,0,16,M2C_FIELD(arg0,s32*,0x3c),32);
  savedEngine=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
  if(M2C_FIELD(arg0,s32*,0x3c)==1) {
  /* the 3D sprite's OBJ attribute word: priority 1, affine off, not disabled, 256 colour
     palette, square shape, mosaic off, colour mode on, affine parameter 0 */
  oamAttr0=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr0=(*oamAttr0 & ~0xc0)|0x40;
  oamAttr1=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr1=*oamAttr1 & ~ 1;
  oamAttr2=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr2=*oamAttr2 & ~ 2;
  oamAttr3=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr3=*oamAttr3 | 4;
  oamAttr4=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr4=*oamAttr4 & ~ 8;
  oamAttr5=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr5=*oamAttr5 & ~ 16;
  oamAttr6=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr6=*oamAttr6 & ~ 32;
  oamAttr7=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr7=*oamAttr7 & ~ 256;
  oamAttr8=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr8=*oamAttr8 & ~ 512;
  oamAttr9=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr9=*oamAttr9 & ~ 1024;
  oamAttr10=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr10=*oamAttr10 | 2048;
  oamAttr11=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr11=*oamAttr11 & ~ 4096;
  oamAttr12=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr12=*oamAttr12 & ~ 8192;
  }
  /* rows of the 3D sprite's cell grid above and below the cut */
  M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,0x51)=splitRow;
  M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,0x52)=16-splitRow;
  gCur3DSpriteEngine=savedEngine;
  scroll=EaseInterpolate(EASE_OUT_QUAD,192,0,M2C_FIELD(arg0,s32*,0x3c),32);
  M2C_FIELD(arg0,s32*,0x40)=M2C_FIELD(arg0,s32*,0x48)=scroll;
  scroll=EaseInterpolate(EASE_OUT_QUAD,-32,0,M2C_FIELD(arg0,s32*,0x3c),32);
  M2C_FIELD(arg0,s32*,0x44)=M2C_FIELD(arg0,s32*,0x4c)=scroll;
  panelY=(s16)M2C_FIELD(arg0,s32*,0x44);
  /* the two marker sprites of the scene, at display object offsets 0x3c and 0x40 */
  leftSprite=M2C_FIELD(FindObjectByClass(gResultsScreenClass),void**,60);
  Set3DSpriteSlideTargetAndStart(leftSprite,160,panelY,160,panelY);
  if((u8)(M2C_FIELD(M2C_FIELD(leftSprite,void**,0x64),u8*,18)!=0)){
  spriteY=M2C_FIELD(leftSprite,s16*,0x52); spriteX=M2C_FIELD(leftSprite,s16*,0x50);
  width=GetUnitSpriteWidth(leftSprite); height=GetUnitSpriteHeight(leftSprite);
  SpriteCellListSetCellRect(M2C_FIELD(leftSprite,void**,0x64),1,spriteX,spriteY,(u16)width,(u16)height); }
  M2C_FIELD(leftSprite,s16*,0x34)=160; M2C_FIELD(leftSprite,s16*,0x36)=panelY;
  if((u8)(M2C_FIELD(M2C_FIELD(leftSprite,void**,0x64),u8*,18)!=0)){
  spriteY=M2C_FIELD(leftSprite,s16*,0x52); spriteX=M2C_FIELD(leftSprite,s16*,0x50);
  width=GetUnitSpriteWidth(leftSprite); height=GetUnitSpriteHeight(leftSprite);
  SpriteCellListSetCellRect(M2C_FIELD(leftSprite,void**,0x64),1,spriteX,spriteY,(u16)width,(u16)height); }
  { void *rightSprite; s16 spriteY2,spriteX2,panelY2; s32 width2,height2;
  panelY2=(s16)M2C_FIELD(arg0,s32*,0x44);
  rightSprite=M2C_FIELD(FindObjectByClass(gResultsScreenClass),void**,64);
  Set3DSpriteSlideTargetAndStart(rightSprite,224,panelY2,224,panelY2);
  if((u8)(M2C_FIELD(M2C_FIELD(rightSprite,void**,0x64),u8*,18)!=0)){
  spriteY2=M2C_FIELD(rightSprite,s16*,0x52); spriteX2=M2C_FIELD(rightSprite,s16*,0x50);
  width2=GetUnitSpriteWidth(rightSprite); height2=GetUnitSpriteHeight(rightSprite);
  SpriteCellListSetCellRect(M2C_FIELD(rightSprite,void**,0x64),1,spriteX2,spriteY2,(u16)width2,(u16)height2); }
  M2C_FIELD(rightSprite,s16*,0x34)=224; M2C_FIELD(rightSprite,s16*,0x36)=panelY2;
  if((u8)(M2C_FIELD(M2C_FIELD(rightSprite,void**,0x64),u8*,18)!=0)){
  spriteY2=M2C_FIELD(rightSprite,s16*,0x52); spriteX2=M2C_FIELD(rightSprite,s16*,0x50);
  width2=GetUnitSpriteWidth(rightSprite); height2=GetUnitSpriteHeight(rightSprite);
  SpriteCellListSetCellRect(M2C_FIELD(rightSprite,void**,0x64),1,spriteX2,spriteY2,(u16)width2,(u16)height2); }
  }
  if(M2C_FIELD(arg0,s32*,0x3c)!=32)return;
  /* the animation is over: clear the 3D sprite of both screens */
  savedEngine=gCur3DSpriteEngine;
  for(i=0;i<2;i++){
  gCur3DSpriteEngine=i==0?g3DSpriteEngineMain:g3DSpriteEngineSub;
  oamAttr13=(u16*)(*(u8**)gCur3DSpriteEngine+18); *oamAttr13=*oamAttr13 & ~0xc0;
  M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,0x51)=0;
  M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,0x52)=0;
  M2C_FIELD(*(void**)gCur3DSpriteEngine,u8*,0x53)=0;
  } gCur3DSpriteEngine=savedEngine;
  M2C_FIELD(arg0,u8*,0x58)=0; M2C_FIELD(arg0,s32*,0x3c)=0;Sprite_ResumeAnimation(arg0);
}

void InitResultsMapPlayerList(void *arg0);

extern u8 *gTouchState;
extern u16 *gKeyState;
extern void *gCur3DSpriteEngine;
extern void *g3DSpriteEngineMain;
extern void *g3DSpriteEngineSub;
extern void **gCurrentMap;
extern u8 data_ov005_02220f1c[],data_ov005_02220e5c[],data_ov005_02220eec[],gResultsScreenClass[];
void SpriteCellListUpdateTouch(void *);
void SpriteCellListSelectTile(void *,s16);
void CopyToObjPaletteShadow(s32,s32,s32);
s32 Main_GetArmyPalette(u8);
s32 GetTerrainPalette(s32,u8);
s32 GetCurrentMapPlayerCount(void);
void *GetLocalizedFileName(void *);
void OpenNarcArchive(void);
void LoadNarcFileDecompressed(void *,void *);
void CloseNarcArchive(void);
void OffsetTileIndices(void *,s32,s32);
void PlaySoundEffect(s32);
void *FindObjectByClass(void *);
void RemoveSpriteCell(void *,s32);
void SpriteCellListClear(void *);
void Sprite_ResumeAnimation(void *);
#pragma push
#pragma opt_common_subs off
void UpdateResultsMapOverview(void *arg0);
#pragma pop
