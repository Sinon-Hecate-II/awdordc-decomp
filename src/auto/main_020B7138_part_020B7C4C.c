/* Split from main_020B7138.c; original range 0x020B7C4C–0x020B8078. */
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
void func_020b7464(void *a);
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
void PlayMapClearTransitionSound(void) {
    M2C_UNK PlaySoundEffect(M2C_UNK);
    PlaySoundEffect(0xE5);
}

/* Per-frame fade-out for a 3D sprite: wipes the sprite's rows away over the last
   eleventh of the task and restores them in the first twelfth, playing the fade
   sound effects, then updates the bank's OAM attribute and row split. */
void func_020b7c5c(void *arg0) {
 s32 EaseInterpolate(s32,s32,s32,s32,s32);s32 TakeSpriteAnimCommand(void*);s32 PlaySoundEffect(s32);
 extern void *gCur3DSpriteEngine;
 s32 duration=(u16)((FadeTask*)arg0)->duration;
 s32 frame=(u16)((FadeTask*)arg0)->frame;
 s32 rows=16;
 s32 step;
     u16 *volatile attrClear1;
    u16 *volatile attrClear2;
    u16 *volatile attrClear4;
    u16 *volatile attrClear8;
    u16 *volatile attrClear10;
    u16 *volatile attrSet100;
    u16 *volatile attrSet200;
    u16 *volatile attrSet400;
    u16 *volatile attrSet800;
    u16 *volatile attrSet1000;
    u16 *volatile attrSetSplit;


 if(TakeSpriteAnimCommand(arg0))PlaySoundEffect(0xe6);
 if(frame==(duration*9)/12)PlaySoundEffect(0xe7);
 step=duration/12;
 if(frame<step)rows=EaseInterpolate(0,0,16,frame,step);
 if(frame>(duration*11)/12)rows=EaseInterpolate(0,rows,0,frame-(duration*11)/12,step);
     attrClear1 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrClear1 = (u16)(*attrClear1 & ~0x1);

    attrClear2 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrClear2 = (u16)(*attrClear2 & ~0x2);

    attrClear4 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrClear4 = (u16)(*attrClear4 & ~0x4);

    attrClear8 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrClear8 = (u16)(*attrClear8 & ~0x8);

    attrClear10 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrClear10 = (u16)(*attrClear10 & ~0x10);

    attrSet100 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrSet100 = (u16)(*attrSet100 | 0x100);

    attrSet200 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrSet200 = (u16)(*attrSet200 | 0x200);

    attrSet400 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrSet400 = (u16)(*attrSet400 | 0x400);

    attrSet800 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrSet800 = (u16)(*attrSet800 | 0x800);

    attrSet1000 = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrSet1000 = (u16)(*attrSet1000 | 0x1000);

    attrSetSplit = (u16 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x12);
    *attrSetSplit = (*attrSetSplit & ~0xc0) | 0x40;

    *(u8 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x51) = (u8)rows;
    *(u8 *)((u8 *)*(void **)gCur3DSpriteEngine + 0x52) = (u8)(0x10 - rows);
}

#pragma cplusplus on
/* Map-clear effect finish callback: drop the 3D sprite bank's OBJ priority and
 * clear the split row display and blend level left behind by the fade. */
extern "C" void Reset3DSpriteBankSplit(void) {
    extern void *gCur3DSpriteEngine;
    u16 *volatile oamAttr;
    oamAttr = (u16 *)((s8 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) + DS3D_BANK_OAMATTR);
    *oamAttr = (u16)(*oamAttr & ~DS3D_BANK_OAMATTR_PRIORITY);
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_ROWS_ABOVE) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_ROWS_BELOW) = 0;
    M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine, void **, 0), u8 *, DS3D_BANK_BLEND) = 0;
}
#pragma cplusplus off

/* Creates the map-clear WIN result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearWinObject(void) {
    void LoadCompressedSpriteAssetsFromNarc(void *,void *,s32,s32,s32);
    s32 CreateEffectSpriteObject();
    void LoadCompressedSpriteGraphics(void *,s32,s32);
    void *GetLocalizedFileName(void *);
    extern M2C_UNK sMapClearWinGfxName;
    extern M2C_UNK sMapClearWinAssetName;
    s32 object;

    object = CreateEffectSpriteObject();
    LoadCompressedSpriteGraphics(GetLocalizedFileName(&sMapClearWinGfxName), 0x6B80, 0xB);
    LoadCompressedSpriteAssetsFromNarc((void *)object, GetLocalizedFileName(&sMapClearWinAssetName), 0x6B80, 0xB, 0);
    return object;
}

/* Creates the map-clear LOSE result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearLoseObject(void) {
    void LoadCompressedSpriteAssetsFromNarc(void *,void *,s32,s32,s32);
    s32 CreateEffectSpriteObject();
    void LoadCompressedSpriteGraphics(void *,s32,s32);
    void *GetLocalizedFileName(void *);
    extern M2C_UNK sMapClearLoseGfxName;
    extern M2C_UNK sMapClearLoseAssetName;
    s32 object;

    object = CreateEffectSpriteObject();
    LoadCompressedSpriteGraphics(GetLocalizedFileName(&sMapClearLoseGfxName), 0x6B80, 0xB);
    LoadCompressedSpriteAssetsFromNarc((void *)object, GetLocalizedFileName(&sMapClearLoseAssetName), 0x6B80, 0xB, 0);
    return object;
}

/* Creates the map-clear DRAW result object and loads its localized sprite
 * graphics and its assets, returning the object. */
s32 CreateMapClearDrawObject(void) {
    extern M2C_UNK sMapClearDrawGfxName;
    extern M2C_UNK sMapClearDrawAssetName;
    s32 object;

    object = CreateEffectSpriteObject();
    LoadCompressedSpriteGraphics(GetLocalizedFileName(&sMapClearDrawGfxName), 0x6B80, 0xB);
    LoadCompressedSpriteAssetsFromNarc((void *)object, GetLocalizedFileName(&sMapClearDrawAssetName), 0x6B80, 0xB, 0);
    return object;
}

