/* Split from main_020B7138.c; original range 0x020B7BBC–0x020B7C4C. */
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
void func_020b7bbc(void) {
void *CreateAnimatedSpriteObject(M2C_UNK); void func_020b78c4(void *); void Reset3DSpriteBankDisplayMain(void);
extern M2C_UNK data_02128ffc,data_02129004;
void *p; void *resource;
p=CreateAnimatedSpriteObject(7);
LoadCompressedSpriteGraphics(GetLocalizedFileName(&data_02128ffc),0x6B80,11);
LoadCompressedSpriteAssetsFromNarc(p,GetLocalizedFileName(&data_02129004),0x6B80,11,0);
M2C_FIELD(p,s32 *,0x44)|=0x380000;
M2C_FIELD(p,void (**)(void *),0x6C)=func_020b78c4;
M2C_FIELD(p,void (**)(void),0x70)=Reset3DSpriteBankDisplayMain;
PlaySoundEffect(0x127);
}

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

