/* Split from ov003_02200EE4.c; original range 0x02200EE4–0x02201500. */
#include "common.h"
#include "ov003_scene.h"
s32 SetSceneLayerOverrideMain();
s32 SetSceneLayerOverrideSub();
void *CreateScrollingTextSprite();
s32 SetSpriteActorTileRow();
s32 SetSpriteActorPaletteRow();
s32 CreateMainWallpaperSprite();
s32 Apply3DSpriteBanks();
s32 Reset3DSpriteBankDisplay();
s32 SetSpriteTweenValue();
s32 func_ov003_02201e88();
void *CreateFrameBorderSprite();
s32 LoadFrameBorderSpritePattern();
s32 SetSpriteActorPositionAndSize();
s32 Sync3DSpriteToTarget();
s32 SetFrameActorHighlight();
s32 Ov003_SetSetupPanelState();
s32 Ov003_PlaceSetupCursor();
s32 Ov003_UpdateSelectedEntryText();
s32 Ov003_SetLabelBaseTile();
s32 Ov003_SetLabelGlyphTileStep();
s32 Ov003_SetLabelGlyphWidth();
s32 Ov003_SetLabelGlyphPalette();
s32 Ov003_SetLabelGlyphAdvance();
s32 SetTextSpriteValue();
s32 Ov003_SetLabelGlyphPriority();
s32 Ov003_SetLabelGlyphDesc();
s32 func_ov003_022023cc();
s32 SetFileDirectory();
s32 Clear3DSpriteLayer();
void *LoadFileToBuffer();
void *GetLocalizedFileName();
s32 LoadGraphicsBlock();
s32 HeapFreeBlock();
s32 LoadFileToSpriteBuffer();
s32 SetTileRectPalette();
s32 Mark3DSpriteLayerDirty();
s32 LoadDecompressedFileTo();
s32 LoadSetupSpriteImage();
s32 LoadSpritePalette();
s32 Ov003_LoadPlayerSelectBg();
s32 GetCurrentMapPlayerCountVeneer();
s32 Clear3DSpriteLayerVram();
s32 Modulo();
s32 Ov003_PixelXToTileX();
s32 GetWaypointSlotOffsetX();
s32 GetPlayerCoId();
s32 ClearTileRect();
s32 LoadFaceTexture();
s32 FillFaceTileMap();
s32 LoadFacePalette();
s32 LoadSpriteImage();
u8 Ov003_IsSetupPlayerSelectLayout(void *);
u8 Ov003_IsSetupWallpaperLayout(void *);
void func_ov003_0220153c(s32,s32,s32,s32,u8);
void func_ov003_02201620(void *,s32);
void CreatePanelSprites(void *,s32);
void Hide3DSprite(void *);
extern u8 data_ov003_02210456[];
extern u8 data_ov003_02210454[];
extern u8 data_ov003_02210458[];
extern u8 data_ov003_0221045a[];
extern u8 data_ov003_0221045c[];
extern u8 data_ov003_02210472[];
extern u8 data_ov003_02210900[];
extern u8 data_ov003_02210908[];
extern u8 data_ov003_02210918[];
extern u8 data_ov003_0221092c[];
extern u8 data_ov003_02210934[];
extern u8 data_ov003_02210948[];
extern u8 data_ov003_02210958[];
extern u8 data_ov003_02210970[];
extern u8 data_ov003_02210980[];
extern u8 data_ov003_02210990[];
extern u8 data_ov003_022109a4[];
extern u8 data_ov003_022109ac[];
extern u8 data_ov003_022109b4[];
extern u16 *g3DSpriteEngineSub,*g3DSpriteEngineMain;
extern u16 **gCur3DSpriteEngine;

#pragma opt_common_subs off
#pragma opt_propagation off
void func_ov003_02200ee4(void *p) {
u16 **saved,**saved2;
void *res;
u8 i;
s32 side,side2,offset,slot;
s8 character;
SetSceneLayerOverrideMain(3,data_ov003_02210456);
if(Ov003_IsSetupPlayerSelectLayout(p)){
SetSceneLayerOverrideSub(0,data_ov003_02210454);
SetSceneLayerOverrideSub(1,data_ov003_02210458);
SetSceneLayerOverrideSub(3,data_ov003_0221045a);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=(u16 **)g3DSpriteEngineSub;
M2C_FIELD(p,void**,0x58)=CreateScrollingTextSprite(p);
SetSpriteActorTileRow(M2C_FIELD(p,void**,0x58),0x210);
SetSpriteActorPaletteRow(M2C_FIELD(p,void**,0x58),8);
gCur3DSpriteEngine=saved;
}else if(Ov003_IsSetupWallpaperLayout(p)){
SetSceneLayerOverrideMain(2,data_ov003_0221045c);
CreateMainWallpaperSprite(2,15,6);
func_ov003_0220153c(0,0,1,1,1);
}
Apply3DSpriteBanks();Reset3DSpriteBankDisplay();
SetSpriteTweenValue(M2C_FIELD(p,void**,0x48),-32);
func_ov003_02201620(M2C_FIELD(p,void**,0x44),p);
CreatePanelSprites(M2C_FIELD(p,void**,0x40),p);
if(Ov003_IsSetupPlayerSelectLayout(p))func_ov003_02201e88(M2C_FIELD(p,void**,0x50),p);
M2C_FIELD(p,void**,0x4c)=CreateFrameBorderSprite(p);
LoadFrameBorderSpritePattern(M2C_FIELD(p,void**,0x4c),0x2d80,1);
SetSpriteActorPositionAndSize(M2C_FIELD(p,void**,0x4c),112,164,58,58);
Sync3DSpriteToTarget(M2C_FIELD(p,void**,0x4c));
SetFrameActorHighlight(M2C_FIELD(p,void**,0x4c),1);
Hide3DSprite(M2C_FIELD(p,void**,0x4c));
Ov003_SetSetupPanelState(p,0);Ov003_PlaceSetupCursor(p);
Sync3DSpriteToTarget(M2C_FIELD(p,void**,0x4c));Ov003_UpdateSelectedEntryText(p);
Ov003_SetLabelBaseTile(M2C_FIELD(p,void**,0x54),0x18c);
Ov003_SetLabelGlyphTileStep(M2C_FIELD(p,void**,0x54),4);
Ov003_SetLabelGlyphWidth(M2C_FIELD(p,void**,0x54),16);
Ov003_SetLabelGlyphPalette(M2C_FIELD(p,void**,0x54),6);
Ov003_SetLabelGlyphAdvance(M2C_FIELD(p,void**,0x54),10);
SetTextSpriteValue(M2C_FIELD(p,void**,0x54),0);
Ov003_SetLabelGlyphPriority(M2C_FIELD(p,void**,0x54),1);
Ov003_SetLabelGlyphDesc(M2C_FIELD(p,void**,0x54),data_ov003_02210472);
func_ov003_022023cc(M2C_FIELD(p,void**,0x54),1);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=(u16 **)g3DSpriteEngineMain;
SetFileDirectory(data_ov003_02210900);Clear3DSpriteLayer(3);
res=LoadFileToBuffer(GetLocalizedFileName(data_ov003_02210908),1);
LoadGraphicsBlock(res,M2C_FIELD(gCur3DSpriteEngine,void**,0x18));
LoadGraphicsBlock((u8 *)res+0x3cc,M2C_FIELD(gCur3DSpriteEngine,void**,0x2c));
HeapFreeBlock(res);
LoadFileToSpriteBuffer(data_ov003_02210918,0,64);
SetTileRectPalette(M2C_FIELD(gCur3DSpriteEngine,void**,0x2c),32,32,0);
Mark3DSpriteLayerDirty(3);
SetFileDirectory(data_ov003_0221092c);
res=LoadFileToBuffer(GetLocalizedFileName(data_ov003_02210934),1);
LoadGraphicsBlock(res,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x3800);
HeapFreeBlock(res);
LoadDecompressedFileTo(data_ov003_02210948,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x3c00);
LoadFileToSpriteBuffer(data_ov003_02210958,0x2e0,32);
LoadDecompressedFileTo(GetLocalizedFileName(data_ov003_02210970),(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x4000);
LoadFileToSpriteBuffer(data_ov003_02210980,0x300,32);
LoadSetupSpriteImage(1,3,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x3180);
LoadSpritePalette(1,0,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x30)+0x2c0);
res=LoadFileToBuffer(GetLocalizedFileName(data_ov003_02210990),1);
LoadGraphicsBlock((u8 *)res+0x92c,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x6400);
HeapFreeBlock(res);gCur3DSpriteEngine=saved;
if(Ov003_IsSetupWallpaperLayout(p))return;
saved2=gCur3DSpriteEngine;gCur3DSpriteEngine=(u16 **)g3DSpriteEngineSub;
SetFileDirectory(data_ov003_022109a4);Clear3DSpriteLayer(3);
Ov003_LoadPlayerSelectBg(3,2,GetCurrentMapPlayerCountVeneer(p));
Mark3DSpriteLayerDirty(3);
Clear3DSpriteLayerVram(0);Clear3DSpriteLayerVram(1);Clear3DSpriteLayer(0);Clear3DSpriteLayer(1);
for(i=0;i<(u32)GetCurrentMapPlayerCountVeneer(p);i++){
if(Modulo(i,2)==0)side=0;else side=1;
side2=(u8)side;
if(i<2)offset=0;else offset=Ov003_PixelXToTileX((u16)GetWaypointSlotOffsetX(2));
character=GetPlayerCoId(i+1);
if(character==0){
ClearTileRect((u8 *)M2C_FIELD((u8 *)gCur3DSpriteEngine+side*4,void**,0x20)+(offset+1)*2,7,7);
}else{
slot=(i<<7)+2;
LoadFaceTexture(character,1,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,12)+(slot<<5));
FillFaceTileMap(1,offset,0,(u8 *)M2C_FIELD((u8 *)gCur3DSpriteEngine+side*4,void**,0x20)+2,(u16)((u32)slot>>1),i,0);
LoadFacePalette(character,1,side2,i,0);
}
}
Mark3DSpriteLayerDirty(0);Mark3DSpriteLayerDirty(1);
SetFileDirectory(data_ov003_022109ac);
res=LoadFileToBuffer(GetLocalizedFileName(data_ov003_022109b4),1);
LoadGraphicsBlock((u8 *)res+0x67c,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x2800);
HeapFreeBlock(res);
LoadSpriteImage(4,0,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x1c)+0x3000);
LoadSpritePalette(5,0,(u8 *)M2C_FIELD(gCur3DSpriteEngine,void**,0x30)+0x2c0);
Reset3DSpriteBankDisplay();gCur3DSpriteEngine=saved2;
}
/* Whether the battle-setup scene object was built with the player-select layout:
 * the low six bits of its +0x3A flags select the layout (OV003_SETUP_LAYOUT_*). */
u8 Ov003_IsSetupPlayerSelectLayout(void *scene);

/* Whether the battle-setup scene object was built with the wallpaper layout:
 * the low six bits of its +0x3A flags select the layout. */
u8 Ov003_IsSetupWallpaperLayout(void *scene);

/* Set bits 4-8 of the word pointed to by *gCur3DSpriteEngine from five boolean flags. */
void func_ov003_0220153c(s32 flag0, s32 flag1, s32 flag2, s32 flag3, u8 flag4);

void func_ov003_02201620(void *arg0, s32 arg1);

#pragma push
#pragma opt_propagation on
/* Creates the versus-setup panel's two backdrop sprites and the eight pairs of
 * slot sprites (selection frame and icon) on the screen's sprite list. */
void CreatePanelSprites(void *panel, s32 screen);
#pragma pop
