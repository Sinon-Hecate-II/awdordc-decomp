/* Split from ov005_0221E5A0.c; original range 0x0221E5A0–0x0221EEF4. */
#include "common.h"
#include "battle_map.h"
#include "ds3dsprite.h"
extern u8 data_ov005_02220b70[];
extern u8 gResultsMapVtbl[];
extern u8 data_ov005_02220a34[];
extern u8 data_ov005_02220f3c[];
extern u8 data_ov005_02220eac[];
extern u8 data_ov005_02220ecc[];
extern u8 data_ov005_02220f0c[];
extern u8 data_ov005_02220e8c[];
extern u8 data_ov005_02220e3c[];
extern u8 data_ov005_02220e6c[];
extern u8 data_ov005_02220e4c[];
extern u8 data_ov005_02220edc[];
extern u8 data_ov005_02220a1c[];
extern u8 data_ov005_02220f1c[];
extern u8 data_ov005_02220e5c[];
extern u8 data_ov005_02220eec[];

/* Music tracks handed to PlayMusicTrack. */
#define MUSIC_MAP_BATTLE          0x10017 /* the standard map battle theme */
#define MUSIC_MAP_BATTLE_SPECIAL  0x10018 /* the theme of maps 0xAA, 0xB0, 0xB5 and 0xBA */

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_lifetimes off
void func_ov005_0221e5a0(M2C_UNK parent) {
    void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
    s32 GetLocalizedFileName(M2C_UNK *);
    s32 GetCurrentMapPlayerCount(void);
    extern void **gCur3DSpriteEngine, **g3DSpriteEngineMain;
    extern M2C_UNK data_ov005_02220c88[], gResultsBackgroundVtbl[], data_ov005_02220a3c[];
    extern M2C_UNK data_ov005_02220f2c[], data_ov005_02220e7c[], data_ov005_02220a84[];
    extern M2C_UNK data_ov005_02220e9c[], data_ov005_02220efc[], data_ov005_02220a54[], data_ov005_02220a60[];
    extern u8 gCoState[], gBattleResults[];
    void *sprite;
    void **saved;
    u16 *volatile bank;
    s32 i;
    u32 longest;
    s32 slot;
    void **engine;

    sprite = CreateSpriteObject(data_ov005_02220c88, parent);
    if (!sprite) return;
    M2C_FIELD(sprite, void **, 0) = gResultsBackgroundVtbl;
    SetFileDirectory(data_ov005_02220a3c);
    saved = gCur3DSpriteEngine;
    gCur3DSpriteEngine = g3DSpriteEngineMain;
    Set3DSpriteLayerSize(1, 2);
    Set3DSpriteLayerSize(0, 2);
    Clear3DSpriteLayer(1);
    Clear3DSpriteLayer(0);
    OpenNarcArchive(GetLocalizedFileName(data_ov005_02220f2c));
    LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e7c), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x14));
    if (IsBattleDraw()) {
        LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220a84), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28));
        Clear3DSpriteLayer(1);
    } else {
        LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e9c), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28));
        if (DidPlayerWin()) {
            LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220efc), M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24));
        } else {
            Clear3DSpriteLayer(1);
        }
    }
    CloseNarcArchive();
    OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x28), 0x800, 0x2000);
    OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0x24), 0x800, 0x2000);
    DS3D_ENGINE(gCur3DSpriteEngine)->layerDirty |= DS3D_DIRTY_LAYER2;
    DS3D_ENGINE(gCur3DSpriteEngine)->layerDirty |= DS3D_DIRTY_LAYER1;
    DS3D_ENGINE(gCur3DSpriteEngine)->layerDirty |= DS3D_DIRTY_LAYER0;
    bank = *(u16 **)gCur3DSpriteEngine;
    *bank = *bank & ~0x20;
    LoadSpriteResource(1, 2, 0, (u8 *)DS3D_ENGINE(gCur3DSpriteEngine)->oamBuffer + 0x2c0);
    LoadDecompressedFileTo(data_ov005_02220a54, DS3D_ENGINE(gCur3DSpriteEngine)->textureAddr + 0x3b00);
    LoadFileToSpriteBuffer(data_ov005_02220a60, 0x2e0, 0x20);
    engine = gCur3DSpriteEngine;
    LoadSpriteResource(4, 0, 0, DS3D_ENGINE(engine)->textureAddr + 0x4400);
    engine = gCur3DSpriteEngine;
    LoadSpriteResource(5, 2, 0, (u8 *)DS3D_ENGINE(engine)->oamBuffer + 0x300);
    i = 0;
    if (GetCurrentMapPlayerCount() > 0) {
        s32 tile = 0x270;
        u8 *co = gCoState;
        do {
            LoadFaceTextureAndPaletteAt(M2C_FIELD(co, u16 *, 0x18), 0, tile << 5, (u16)i);
            i++;
            tile += 0x18;
            co += 0xc;
        } while (i < GetCurrentMapPlayerCount());
    }
    gCur3DSpriteEngine = saved;
    slot = 0;
    M2C_FIELD(sprite, s32 *, 0x34) = slot;
    M2C_FIELD(sprite, s32 *, 0x44) = slot;
    M2C_FIELD(sprite, s16 *, 0x38) = slot - 160;
    goto checkCount;
    nextSlot:
    M2C_FIELD((u8 *)sprite + slot * 2, s16 *, 0x3a) = 160;
    slot++;
    checkCount:
    longest = gBattleResults[13];
    if (gBattleResults[12] > longest) longest = gBattleResults[12];
    if ((s32)longest <= gBattleResults[14]) longest = gBattleResults[14];
    if (slot < (s32)longest) goto nextSlot;
}
#pragma opt_loop_invariants reset
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset
#pragma opt_propagation reset
void func_ov005_0221e88c(void *arg0) {
void *CreateSpriteObject(M2C_UNK *, M2C_UNK);
void *MemAlloc(s32);
void *HeapAllocBlock(s32);
s32 GetLocalizedFileName(M2C_UNK *);
s32 GetCurrentMapPlayerCount(void);
s32 GetCurrentMapName(void);
s32 IsCampaignBattleRules(void);
s32 GetLanguage(void);
s32 GetUnitIconTileCount(void);
s32 GetUnitIconTileTable(void);
s32 Main_GetArmyPalette(s32);
s32 MapData_GetDisplayNumber(s32);
s32 GetDigitCount(s32);
s32 GetArmyStateTiles(s32);
s32 GetArmyIconPalette(s32);
s32 GetTerrainTileData(s32);
s32 GetTerrainPalette(s32,s32);
extern void **gCur3DSpriteEngine, **g3DSpriteEngineMain, **g3DSpriteEngineSub, **gCurrentMap;
void *p, *q; void **saved, **saved2;
u8 *dst; s32 n; u8 *b; s32 i,j,k,v,t;
p=CreateSpriteObject(data_ov005_02220b70,arg0);
if (!p) return;
M2C_FIELD(p,void **,0)=gResultsMapVtbl;
SetFileDirectory(data_ov005_02220a34);
OpenNarcArchive(GetLocalizedFileName(data_ov005_02220f3c));
saved=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220eac),M2C_FIELD(gCur3DSpriteEngine,s32 *,20));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220ecc),M2C_FIELD(gCur3DSpriteEngine,s32 *,40));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220f0c),M2C_FIELD(gCur3DSpriteEngine,s32 *,36)+1280);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,40),0x800,0x2000);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,36)+0x500,0x100,0x2000);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
LoadDecompressedFileTo(data_ov005_02220e8c,M2C_FIELD(gCur3DSpriteEngine,s32 *,28)+0x7300);
LoadFileToSpriteBuffer(data_ov005_02220e3c,0x380,0x20);
gCur3DSpriteEngine=g3DSpriteEngineSub;
Set3DSpriteLayerSize(2,2); Clear3DSpriteLayer(2);
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e6c),M2C_FIELD(gCur3DSpriteEngine,s32 *,20));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e4c),M2C_FIELD(gCur3DSpriteEngine,s32 *,40));
LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220edc),M2C_FIELD(gCur3DSpriteEngine,s32 *,36));
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,40),0x800,0x2000);
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,36),0x100,0x2000);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=2;
gCur3DSpriteEngine=saved; CloseNarcArchive();
M2C_FIELD(p,s32 *,0x3c)=0; M2C_FIELD(p,s32 *,0x50)=0; M2C_FIELD(p,s32 *,0x54)=0;
q=MemAlloc(0x24);
if(q) {
M2C_FIELD(q,u16 *,16)=8; M2C_FIELD(q,u8 *,18)=0;
M2C_FIELD(q,s32 *,0)=0; M2C_FIELD(q,s32 *,4)=0;
M2C_FIELD(q,s8 *,8)=-1; M2C_FIELD(q,s8 *,9)=-1;
M2C_FIELD(q,s8 *,10)=-1; M2C_FIELD(q,s8 *,11)=-1;
M2C_FIELD(q,u8 *,13)=255; M2C_FIELD(q,s8 *,12)=-1;
M2C_FIELD(q,u8 *,14)=0; M2C_FIELD(q,u8 *,15)=255;
M2C_FIELD(q,void **,20)=HeapAllocBlock(0x60);
MI_CpuFill8(M2C_FIELD(q,void **,20),0,0x60);
}
M2C_FIELD(p,void **,0x34)=q;
M2C_FIELD(p,s32 *,0x40)=192; M2C_FIELD(p,s32 *,0x48)=192;
M2C_FIELD(p,s32 *,0x44)=-32; M2C_FIELD(p,s32 *,0x4c)=-32;
saved2=gCur3DSpriteEngine; gCur3DSpriteEngine=g3DSpriteEngineMain;
i=0;
if(GetCurrentMapPlayerCount()>0) { j=0x388; k=0; do {
dst=M2C_FIELD(gCur3DSpriteEngine,u8 **,28)+((volatile s32)j<<5);
MI_CpuCopy32(GetArmyStateTiles(M2C_FIELD((u8 *)*gCurrentMap+k,u8 *,0x6857)),dst,0x80);
CopyToObjPaletteShadow(GetArmyIconPalette(M2C_FIELD((u8 *)*gCurrentMap+k,u8 *,0x684d)),(i+24)<<5,32);
i++; j+=4; k+=0x8c;
} while(i<GetCurrentMapPlayerCount()); }
gCur3DSpriteEngine=*(void ***)&g3DSpriteEngineMain;
k=GetUnitIconTileCount()<<5; saved=(void **) (M2C_FIELD(gCur3DSpriteEngine,u8 *volatile *,28)+0x3580);
MI_CpuCopy32(GetUnitIconTileTable(),(u8 *)saved+0x4000,k);
CopyToObjPaletteShadow(Main_GetArmyPalette(M2C_FIELD((u8 *)*gCurrentMap+(M2C_FIELD(p,s32 *,0x50)+1)*140,u8 *,0x67c1)),0x3c0,32);
b=data_ov005_02220a1c; gCur3DSpriteEngine=g3DSpriteEngineSub;
k=0; if(*b) { saved=(void **)0x3ac; do {
dst=M2C_FIELD(gCur3DSpriteEngine,u8 *volatile *,28)+((s32)saved<<5);
MI_CpuCopy32(GetTerrainTileData(*b),dst,256);
b++; saved=(void **)((s32)saved+8); k++; } while(*b); }
CopyToObjPaletteShadow(GetTerrainPalette(16,M2C_FIELD((u8 *)*gCurrentMap+(M2C_FIELD(p,s32 *,0x50)+1)*140,u8 *,0x67c1)),0x3c0,32);
gCur3DSpriteEngine=g3DSpriteEngineSub; InitTextTiles(0,0,0);
v=GetCurrentMapName(); t=M2C_FIELD(*gCurrentMap,u16 *,0x52a2);
if(IsCampaignBattleRules()) {
DrawTilemapNumber(6,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),MapData_GetDisplayNumber(M2C_FIELD(*gCurrentMap,u16 *,0x5142)),0,0);
DrawTextToTilemap(8,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),v,0,0);
} else DrawTextToTilemap(5,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),v,0,0);
if(!GetLanguage()) DrawTilemapNumber(23,1,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),t,0,0);
else DrawTilemapNumber((s16)(GetDigitCount(t)+24),1,M2C_FIELD(gCur3DSpriteEngine,s32 *,32),t,0,0);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=1;
gCur3DSpriteEngine=saved2; v=M2C_FIELD(p,s32 *,0x54);
OpenNarcArchive(GetLocalizedFileName(data_ov005_02220f1c));
if(v==0) { LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220e5c),M2C_FIELD(gCur3DSpriteEngine,s32 *,40));
 } else { LoadNarcFileDecompressed(GetLocalizedFileName(data_ov005_02220eec),M2C_FIELD(gCur3DSpriteEngine,s32 *,40));
 }
CloseNarcArchive();
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,40),0x800,0x2000);
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
M2C_FIELD(p,u8 *,0x58)=1;
}
#pragma opt_strength_reduction on
/* Per-frame update of the results-screen object: on every fourth frame it scrolls
 * both 3D sprite screens down one pixel, and when START is pressed it creates the
 * object described by data_ov005_02220ad0 (unless a screen fade is running). */
void UpdateResultsScreen(void *parent);

/* Class-script action thunk: forward the results-screen object in r0 to UpdateResultsScreen. */
void UpdateResultsScreenEntry(void *parent);

/* Play the current map's battle music: the standard theme, except on the special
 * maps 0xAA, 0xB0, 0xB5 and 0xBA while the battle mode (the low three bits of
 * gMapConfig) is 0, which use the alternate theme. */
void PlayMapBattleMusic(void);

/* Create the results screen object under `parent`: give it the results screen's
 * vtable and load the bird animation it shows from the /result directory. */
void CreateResultsScreen(M2C_UNK parent);

#pragma peephole off
void func_ov005_0221f084(void *arg0);
#pragma peephole reset
/* Per-frame handler of the results screen: once the player presses an action
 * key (A/B/START/X/Y) or starts a touch, hand the sprite back to its animation;
 * until then count the waiting frames at +0x38, capped at 0x84. */
void WaitForResultsInput(void *sprite);

/* Tear down the results screen's 3D sprite: hide it on both screens (clear the
 * sprite bank's OBJ priority and split) and free the two 0x200-byte graphic
 * buffers it loaded for the main and sub screens. */
void FreeResultsScreenGraphics(void *object);

