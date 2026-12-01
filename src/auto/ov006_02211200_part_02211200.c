/* Split from ov006_02211200.c; original range 0x02211200–0x02211314. */
#include "common.h"
extern s32 gCur3DSpriteEngine,g3DSpriteEngineMain,g3DSpriteEngineSub;
extern u8 data_ov006_022183c0[],data_ov006_0221861c[],data_ov006_02218624[],data_ov006_02218634[],data_ov006_02218644[],data_ov006_02218658[],data_ov006_02218668[],data_ov006_02218670[],data_ov006_02218680[],data_ov006_02218690[],data_ov006_022186a4[];
void Clear3DSpriteLayer(s32);
void Clear3DSpriteLayerVram(s32);
void SetFileDirectory(void *);
void *GetLocalizedFileName(void *);
void OpenNarcArchive(void *);
void LoadNarcFileDecompressed(void *,s32);
void CloseNarcArchive(void);
void LoadFileSectionToSpriteBuffer(void *,s32,s32,s32);
void SetTileRectPalette(s32,s32,s32,s32);
void AddTileRectPalette(s32,s32,s32,s32);
s32 LoadSpriteResource(s32,s32,s32,s32);
void LoadScenePanelPalette(s32);
s32 GetUiColor(s32);
void Load3DSpritePattern(s32,s32,s32,s32);
void *GetLocalPlayerName(void);
void DrawGlyphString(void *,s32,s32,s32,s32,s32,s32);
void GetEarnedRecordTierTotal(void);
void *GetRecordRank(void);
void LoadRankIconGraphics(void *,s32,s32);
s32 GetFavouriteRecordGroup(void);
void *GetFavouriteGroupTextId(s32);
s32 GetFavouriteRecordIndex(void);
void *GetFavouriteRecordTextId(s32);
void *DrawLocalizedText(s32,s32,s32,void *,s32,s32);
void Show3DSpriteSlide(void *);
static inline void Bits02211388(s32 offset,u16 set,u16 clear){
u16 *volatile p=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+offset);
*p=(*p&~clear)|set;
}

static inline void SetBits02211388(u16 bit){u16 *volatile p=M2C_FIELD(gCur3DSpriteEngine,u16 **,0);*p|=bit;}
static inline void ClearBits02211388(s32 offset,u16 bit){u16 *volatile p=(u16 *)((u8 *)M2C_FIELD(gCur3DSpriteEngine,void **,0)+offset);*p&=~bit;}
void *CreateUnitSprite(void *);
void InitUnitSprite(void *,s32,s32,s32,s32);
void Set3DSpriteSlideTargetAndStart(void *,s32,s32,s32,s32);
s32 GetUnitSpriteWidth(void *);
s32 GetUnitSpriteHeight(void *);
void SpriteCellListSetCellRect(void *,s32,s32,s32,s32,s32);
void RefreshUnitSpriteCell(void *);
void SetTextSpriteValue(void *,s32);
static inline u8 Visible02211388(void *p){return M2C_FIELD(M2C_FIELD(p,void **,0x64),u8 *,0x12)!=0;}



#pragma optimization_level 3
void CreateScreenSprites(void *arg0) {
M2C_UNK Apply3DSpriteBanks();
M2C_UNK GX_SetBankForObjExtPalette(M2C_UNK);
M2C_UNK GX_ReleaseBankGrantForBGExtPalette();
M2C_UNK Apply3DSpriteLayout(M2C_UNK *);
M2C_UNK Set3DSpriteVramBanks();
void *Create3DSprite(M2C_UNK);
M2C_UNK LoadSpriteResource(M2C_UNK,M2C_UNK,M2C_UNK,s32);
s32 GetSceneSpriteQuadTemplate(void *);
M2C_UNK CreateMainWallpaperSprite(M2C_UNK,M2C_UNK,M2C_UNK);
M2C_UNK CreateSubWallpaperSprite(M2C_UNK,M2C_UNK,M2C_UNK);
extern s32 g3DSpriteEngineSub;
extern s32 g3DSpriteEngineMain;
extern s32 gCur3DSpriteEngine;
extern M2C_UNK data_ov006_022183c8;
extern M2C_UNK data_ov006_022183d4;
s32 saved; void *p;
s32 engine, destination;
s32 resource = 6;
Set3DSpriteVramBanks();GX_ReleaseBankGrantForBGExtPalette();GX_SetBankForObjExtPalette(64);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
Apply3DSpriteLayout(&data_ov006_022183c8);CreateMainWallpaperSprite(2,15,5);
gCur3DSpriteEngine=g3DSpriteEngineSub;
Apply3DSpriteLayout(&data_ov006_022183d4);CreateSubWallpaperSprite(2,15,5);
p=M2C_FIELD(arg0,void **,0x38)=Create3DSprite(9);
M2C_FIELD(p,u8 *,0x58)=resource;
engine = gCur3DSpriteEngine;
destination = M2C_FIELD(engine,s32 *,0x1c) + 0x4580;
LoadSpriteResource(2,0,resource,destination);
engine = gCur3DSpriteEngine;
destination = M2C_FIELD(engine,s32 *,0x30);
LoadSpriteResource(2,2,resource,destination + 0x320);
M2C_FIELD(p,s32 *,0x44)=GetSceneSpriteQuadTemplate(p);
M2C_FIELD(p,u16 *,0x3e)=0x22c;
M2C_FIELD(p,u32 *,0x40)=(M2C_FIELD(p,u32 *,0x40)&~0x3fc0000)|0x640000;
M2C_FIELD(p,u16 *,0x3c)=0xc00;
gCur3DSpriteEngine=saved;Apply3DSpriteBanks();
}
/* Draws the friend-code screen's prompt text on the main screen when the player
 * has no friend code of their own yet (the code digits are shown instead once
 * one is registered). */
void ShowFriendCodePrompt(void *owner);

void func_ov006_02211388(void *arg0);

