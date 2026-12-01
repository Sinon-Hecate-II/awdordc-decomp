/* Split from ov005_0221CAA0.c; original range 0x0221CFF8–0x0221D818. */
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
void ResultsScreenAnimate(void *arg0);

void InitResultsMapPlayerList(void *arg0) {
void *FindObjectByClass(void*);void *CreateFrameBorderSprite(void*);s32 GetCurrentMapPlayerCount();s32 GetUiColor();
extern u8 gResultsScreenClass[];
s32 i,y;void *sprite,*p;u32 width,height;
RefreshUnitSpriteCell(M2C_FIELD(FindObjectByClass(gResultsScreenClass),s32*,0x38));
RefreshUnitSpriteCell(M2C_FIELD(FindObjectByClass(gResultsScreenClass),s32*,0x3c));
RefreshUnitSpriteCell(M2C_FIELD(FindObjectByClass(gResultsScreenClass),s32*,0x40));
i=0;
if(GetCurrentMapPlayerCount()>0){y=79;do{
AddSpriteCell(M2C_FIELD(arg0,void**,0x34),(s16)y,170,16,16,(u16)(i+3),12);
i++;y+=20;
}while(i<GetCurrentMapPlayerCount());}
SpriteCellListSelectTileImmediate(M2C_FIELD(arg0,void**,0x34),3);
M2C_FIELD(arg0,void**,0x38)=CreateFrameBorderSprite(arg0);
SetFrameBorderSpritePattern(M2C_FIELD(arg0,void**,0x38),4096,1,GetUiColor(9));
sprite=M2C_FIELD(arg0,void**,0x38);p=*(void**)M2C_FIELD(arg0,void**,0x34);
boxBounds(boxX(p)-1,boxY(p)-1,boxWidth(p)+2,boxHeight(p)+2,sprite);
Sync3DSpriteToTarget(M2C_FIELD(arg0,void**,0x38));
}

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
void UpdateResultsMapOverview(void *arg0){
    s32 sound = 0;
    s32 selection;
    s32 mode;
    if (gTouchState[0x12] || gTouchState[0x16]) {
        s32 value;
        SpriteCellListUpdateTouch(M2C_FIELD(arg0, void **, 0x34));
        value = M2C_FIELD(M2C_FIELD(arg0, void **, 0x34), s8 *, 9);
        if ((u8)(value >= 0)) {
            M2C_FIELD(arg0, s32 *, 0x50) = value - 3;
            {
                void *sprite = M2C_FIELD(arg0, void **, 0x38);
                void *p = *(void **)M2C_FIELD(arg0, void **, 0x34);
                boxBoundsSigned(boxX(p) - 1, boxY(p) - 1, boxWidth(p) + 2, boxHeight(p) + 2, sprite);
            }
            {
                s32 offset = (M2C_FIELD(arg0, s32 *, 0x50) + 1) * 140;
                void *saved = gCur3DSpriteEngine;
                gCur3DSpriteEngine = g3DSpriteEngineMain;
                CopyToObjPaletteShadow(Main_GetArmyPalette(M2C_FIELD((u8 *)*gCurrentMap + offset, u8 *, 0x67c1)), 960, 32);
                gCur3DSpriteEngine = g3DSpriteEngineSub;
                CopyToObjPaletteShadow(GetTerrainPalette(16, M2C_FIELD((u8 *)*gCurrentMap + offset, u8 *, 0x67c1)), 960, 32);
                gCur3DSpriteEngine = saved;
                sound = 0x10010;
            }
        }
    } else {
        if ((gKeyState[1] & 32) && ((selection = M2C_FIELD(arg0, s32 *, 0x50)) != 0 || (gKeyState[0] & 32))) {
            s32 n;
            if (selection)
                n = M2C_FIELD(arg0, s32 *, 0x50);
            else
                n = GetCurrentMapPlayerCount();
            M2C_FIELD(arg0, s32 *, 0x50) = n - 1;
            SpriteCellListSelectTile(M2C_FIELD(arg0, void **, 0x34), (s16)((s16)M2C_FIELD(arg0, u16 *, 0x50) + 3));
            {
                void *sprite = M2C_FIELD(arg0, void **, 0x38);
                void *p = *(void **)M2C_FIELD(arg0, void **, 0x34);
                boxBoundsSigned(boxX(p) - 1, boxY(p) - 1, boxWidth(p) + 2, boxHeight(p) + 2, sprite);
            }
            {
                s32 offset = (M2C_FIELD(arg0, s32 *, 0x50) + 1) * 140;
                void *saved = gCur3DSpriteEngine;
                gCur3DSpriteEngine = g3DSpriteEngineMain;
                CopyToObjPaletteShadow(Main_GetArmyPalette(M2C_FIELD((u8 *)*gCurrentMap + offset, u8 *, 0x67c1)), 960, 32);
                gCur3DSpriteEngine = g3DSpriteEngineSub;
                CopyToObjPaletteShadow(GetTerrainPalette(16, M2C_FIELD((u8 *)*gCurrentMap + offset, u8 *, 0x67c1)), 960, 32);
                gCur3DSpriteEngine = saved;
                sound = 0x10010;
            }
        }
        if ((gKeyState[1] & 16) && (M2C_FIELD(arg0, s32 *, 0x50) < GetCurrentMapPlayerCount() - 1 || (gKeyState[0] & 16))) {
            M2C_FIELD(arg0, s32 *, 0x50) = M2C_FIELD(arg0, s32 *, 0x50) == GetCurrentMapPlayerCount() - 1 ? 0 : M2C_FIELD(arg0, s32 *, 0x50) + 1;
            SpriteCellListSelectTile(M2C_FIELD(arg0, void **, 0x34), (s16)((s16)M2C_FIELD(arg0, u16 *, 0x50) + 3));
            {
                void *sprite = M2C_FIELD(arg0, void **, 0x38);
                void *p = *(void **)M2C_FIELD(arg0, void **, 0x34);
                boxBoundsSigned(boxX(p) - 1, boxY(p) - 1, boxWidth(p) + 2, boxHeight(p) + 2, sprite);
            }
            {
                s32 offset = (M2C_FIELD(arg0, s32 *, 0x50) + 1) * 140;
                void *saved = gCur3DSpriteEngine;
                gCur3DSpriteEngine = g3DSpriteEngineMain;
                CopyToObjPaletteShadow(Main_GetArmyPalette(M2C_FIELD((u8 *)*gCurrentMap + offset, u8 *, 0x67c1)), 960, 32);
                gCur3DSpriteEngine = g3DSpriteEngineSub;
                CopyToObjPaletteShadow(GetTerrainPalette(16, M2C_FIELD((u8 *)*gCurrentMap + offset, u8 *, 0x67c1)), 960, 32);
                gCur3DSpriteEngine = saved;
                sound = 0x10010;
            }
        }
    }
    if (gKeyState[0] & 512) {
        M2C_FIELD(arg0, s32 *, 0x54) = M2C_FIELD(arg0, s32 *, 0x54) ? M2C_FIELD(arg0, s32 *, 0x54) - 1 : 1;
        mode = M2C_FIELD(arg0, s32 *, 0x54);
        GetLocalizedFileName(data_ov005_02220f1c);
        OpenNarcArchive();
        if (mode == 0)
            LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e5c), M2C_FIELD(gCur3DSpriteEngine, void **, 0x28));
        else
            LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220eec), M2C_FIELD(gCur3DSpriteEngine, void **, 0x28));
        CloseNarcArchive();
        OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, void **, 0x28), 2048, 8192);
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 4;
        sound = 0x10020;
    }
    if (gKeyState[0] & 256) {
        M2C_FIELD(arg0, s32 *, 0x54) = M2C_FIELD(arg0, s32 *, 0x54) == 1 ? 0 : M2C_FIELD(arg0, s32 *, 0x54) + 1;
        mode = M2C_FIELD(arg0, s32 *, 0x54);
        GetLocalizedFileName(data_ov005_02220f1c);
        OpenNarcArchive();
        if (mode == 0)
            LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e5c), M2C_FIELD(gCur3DSpriteEngine, void **, 0x28));
        else
            LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220eec), M2C_FIELD(gCur3DSpriteEngine, void **, 0x28));
        CloseNarcArchive();
        OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, void **, 0x28), 2048, 8192);
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x46) |= 4;
        sound = 0x10020;
    }
    if (sound)
        PlaySoundEffect(sound);
    if (!(gKeyState[0] & 1))
        return;
    PlaySoundEffect(0x1000e);
    {
        void *p = M2C_FIELD(M2C_FIELD(FindObjectByClass(gResultsScreenClass), void **, 56), void **, 100);
        if ((u8)(M2C_FIELD(p, u8 *, 18) != 0))
            RemoveSpriteCell(p, 1);
    }
    {
        void *p = M2C_FIELD(M2C_FIELD(FindObjectByClass(gResultsScreenClass), void **, 60), void**, 100);
        if ((u8)(M2C_FIELD(p, u8 *, 18) != 0))
            RemoveSpriteCell(p, 1);
    }
    {
        void *p = M2C_FIELD(M2C_FIELD(FindObjectByClass(gResultsScreenClass), void **, 64), void **, 100);
        if ((u8)(M2C_FIELD(p, u8 *, 18) != 0))
            RemoveSpriteCell(p, 1);
    }
    SpriteCellListClear(M2C_FIELD(arg0, void **, 0x34));
    Sprite_ResumeAnimation(arg0);
}
#pragma pop
