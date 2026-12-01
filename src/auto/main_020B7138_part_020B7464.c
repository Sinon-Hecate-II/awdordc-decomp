/* Split from main_020B7138.c; original range 0x020B7464–0x020B7724. */
#include "common.h"
#include "ds3dsprite.h"
void *GetLocalizedFileName(void *);
void LoadCompressedSpriteGraphics(void *,s32,s32);
void LoadCompressedSpriteAssetsFromNarc(void *,void *,s32,s32,s32);
M2C_UNK PlaySoundEffect(s32);
static inline void LoadPalette7464(u32 value) { extern void *gCur3DSpriteEngine; void OffsetTileIndices(s32,u16,s32); OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x28),(u16)value,0x6124); }
typedef struct { u8 pad[0x48]; u32 mode:10; u32 duration:11; u32 frame:11; } FadeTask;
typedef struct { u8 pad[0x44]; u32 tile:16; u32 flags:16; } SpriteTile;

/* Spawn the gas-storm order effect task under `parent`: remember the order's own
 * cell (orderX, orderY), its target cell (targetX, targetY) and the order's slot,
 * which the task's script uses to play the gas ball and storm and to apply the
 * order's damage. */
void CreateGasStormEffect(s32 orderX, s32 orderY, s32 targetX, s32 targetY, s32 orderSlot, M2C_UNK parent);

/* Rasterize a mode-selected line into the path grid, install its endpoint as
 * the next path cell, and spawn the entities along it. */
void UpdateBeamEffect(void *task);

/* Spawns the beam attack effect on a tile: a beam sprite whose task extends it
 * in the facing direction, plus a charge sprite and the cursor move. */
void SpawnBeamEffect(s32 tileX, s32 tileY, u32 facing, s32 order, void *parent);

#pragma push
#pragma opt_common_subs off
void func_020b7464(void *a) {
s32 GetArmyStateLabel(s32);s32 RenderTextToTiles(s32,s32);void LoadScenePanelPalette(s32);void *GetArmyStateTiles(s32);void MI_CpuCopy32(void *,s32,s32);void *GetArmyIconPalette(s32);void CopyToObjPaletteShadow(void *,s32,s32);void SetFileDirectory(void *);void *GetLocalizedFileName(void *);void OpenNarcArchive(void);void LoadNarcFileDecompressed(void *,s32);void LoadNarcFileToSpriteBuffer(void *,s32,s32);void CloseNarcArchive(void);s32 Get3DSpriteLayerSize(u8,s32);void OffsetTileIndices(s32,u16,s32);void *CreateUnitSprite(void *);void InitUnitSprite(void *,s32,s32,s32,s32);void Set3DSpriteSlideTargetAndStart(void *,s32,s32,s32,s32);s32 GetUnitSpriteWidth(void *);s32 GetUnitSpriteHeight(void *);void SpriteCellListSetCellRect(void *,s32,s16,s16,u16,u16);void CreateUnitSpriteButtonTask(void *,s32);void RefreshUnitSpriteCell(void *);void Show3DSpriteSlide(void *);void *CreateAnimatedSpriteObject(s32);void LoadCompressedSpriteGraphics(void *,s32,s32);void LoadCompressedSpriteAssetsFromNarc(void *,void *,s32,s32,s32);
extern void **gCurrentMap;extern void *gCur3DSpriteEngine;extern u8 data_02128fb8[],data_02128fc0[],data_02128fcc[],data_02128fd4[],data_02128fdc[],data_02128fe4[],data_02128ff0[];
void *map,*unit,*p,*q; s32 icon,kind,base,t,n; s16 y,x;u8 flag;u16 palette;
map=*gCurrentMap;unit=(u8 *)map+0x67a4+M2C_FIELD(map,u16 *,0x52a4)*140;icon=M2C_FIELD(unit,u8 *,0x27);kind=M2C_FIELD(unit,u8 *,0x1d);
M2C_FIELD(a,s32 *,0x34)=RenderTextToTiles(M2C_FIELD(gCur3DSpriteEngine,s32 *,0x1c)+0x7380,GetArmyStateLabel(icon));
LoadScenePanelPalette(0x1d);base=M2C_FIELD(gCur3DSpriteEngine,s32 *,0x1c)+0x2b80;q=GetArmyStateTiles(icon);MI_CpuCopy32(q,base+0x4000,128);
CopyToObjPaletteShadow(GetArmyIconPalette(kind),0x360,32);
SetFileDirectory(data_02128fb8);GetLocalizedFileName(data_02128fc0);OpenNarcArchive();
LoadNarcFileDecompressed(GetLocalizedFileName(data_02128fcc),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x14)+0x2480);
LoadNarcFileDecompressed(GetLocalizedFileName(data_02128fd4),M2C_FIELD(gCur3DSpriteEngine,s32 *,0x28));
LoadNarcFileToSpriteBuffer(GetLocalizedFileName(data_02128fdc),192,32);CloseNarcArchive();
palette=Get3DSpriteLayerSize((u8)((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0)<<29)>>29),2);{void *engine=gCur3DSpriteEngine;u32 value=palette;OffsetTileIndices(M2C_FIELD(engine,s32 *,0x28),value,0x6124);}
M2C_FIELD(gCur3DSpriteEngine,u8 *,0x46)|=4;
M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0x3c)=0;M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),u16 *,0x44)=0;
M2C_FIELD(a,void **,0x38)=CreateUnitSprite(a);InitUnitSprite(M2C_FIELD(a,void **,0x38),1,0x120,3,1);
p=M2C_FIELD(a,void **,0x38);Set3DSpriteSlideTargetAndStart(p,0xe0,0xa0,0x100,0xa0);
flag=M2C_FIELD(M2C_FIELD(p,void **,0x64),u8 *,0x12)!=0;
if(flag){y=M2C_FIELD(p,s16 *,0x52);x=M2C_FIELD(p,s16 *,0x50);t=GetUnitSpriteWidth(p);n=GetUnitSpriteHeight(p);SpriteCellListSetCellRect(M2C_FIELD(p,void **,0x64),1,x,y,(u16)t,(u16)n);}
CreateUnitSpriteButtonTask(M2C_FIELD(a,void **,0x38),1);RefreshUnitSpriteCell(M2C_FIELD(a,void **,0x38));Show3DSpriteSlide(M2C_FIELD(a,void **,0x38));
M2C_FIELD(a,void **,0x3c)=CreateAnimatedSpriteObject((s32)a);
LoadCompressedSpriteGraphics(GetLocalizedFileName(data_02128fe4),0x6c00,12);q=GetLocalizedFileName(data_02128ff0);LoadCompressedSpriteAssetsFromNarc(M2C_FIELD(a,void **,0x3c),q,0x6c00,12,0);
p=M2C_FIELD(a,void **,0x3c);M2C_FIELD(p,s32 *,0x34)=128;M2C_FIELD(p,s32 *,0x38)=96;M2C_FIELD(p,s32 *,0x3c)=0;
}
#pragma pop
/* Draw a centered gauge and two flanking icon sprites for the object. */
void func_020b7724(void *obj);

/* Tear down the army-state panel: delete its unit sprite and its animated gauge
 * sprite, then wipe sprite layer 2 and mark it for redraw. */
void DestroyArmyStatePanel(void *panel);

/* Resume the task's sprite animation as soon as the player presses one of the
 * action keys (A, B, Start, X or Y) or starts a touch. */
void ResumeAnimationOnInput(void *task);

/* Spawn the turn-start panel that renders the starting army's state and waits for
 * the player to press a key before the turn continues. */
void CreateTurnStartPanel(void);

void func_020b78c4(void *arg0);

#pragma opt_scalarize off
#pragma opt_decomposeaggregates off
#pragma cplusplus on
inline void func_020b7b54_clear(u16 &r) {
    r &= ~0xC0;
}
#pragma cplusplus on
/* Reset the display state of the current 3D sprite engine's bank: clear the OBJ
 * priority bits so the sprite draws on top, un-split the cell grid and clear the
 * display blend. */
extern "C" void Reset3DSpriteBankDisplayMain(void);
#pragma cplusplus off
void func_020b7bbc(void);

/* Play the sound effect at the start of the map-clear transition. */
void PlayMapClearTransitionSound(void);

/* Per-frame fade-out for a 3D sprite: wipes the sprite's rows away over the last
   eleventh of the task and restores them in the first twelfth, playing the fade
   sound effects, then updates the bank's OAM attribute and row split. */
void func_020b7c5c(void *arg0);

#pragma cplusplus on
/* Map-clear effect finish callback: drop the 3D sprite bank's OBJ priority and
 * clear the split row display and blend level left behind by the fade. */
extern "C" void Reset3DSpriteBankSplit(void);
#pragma cplusplus off

/* Creates the map-clear WIN result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearWinObject(void);

/* Creates the map-clear LOSE result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearLoseObject(void);

/* Creates the map-clear DRAW result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearDrawObject(void);

