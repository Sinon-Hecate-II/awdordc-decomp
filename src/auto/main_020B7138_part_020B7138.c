/* Split from main_020B7138.c; original range 0x020B7138–0x020B7464. */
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
void CreateGasStormEffect(s32 orderX, s32 orderY, s32 targetX, s32 targetY, s32 orderSlot, M2C_UNK parent) {
    void *CreateSpriteObject(M2C_UNK *, s32);
    extern M2C_UNK gGasStormEffectClass;
    void *task;

    task = CreateSpriteObject(&gGasStormEffectClass, parent);
    M2C_FIELD(task, s32 *, 0x34) = orderX;
    M2C_FIELD(task, s32 *, 0x38) = orderY;
    M2C_FIELD(task, s32 *, 0x3C) = targetX;
    M2C_FIELD(task, s32 *, 0x40) = targetY;
    M2C_FIELD(task, s32 *, 0x44) = orderSlot;
}

/* Rasterize a mode-selected line into the path grid, install its endpoint as
 * the next path cell, and spawn the entities along it. */
void UpdateBeamEffect(void *task) {
    M2C_UNK PinMapCellCorners(u32, u32);
    M2C_UNK PanMapViewToTile(u32, u32);
    M2C_UNK PlaySoundAtTile(M2C_UNK, u32, u32);
    s32 LoadEffectSpriteSheet(M2C_UNK *, M2C_UNK);
    M2C_UNK ApplyPendingDamageToTargets(s32, s32, M2C_UNK);
    extern void **gCurrentMap;
    extern M2C_UNK data_02128f94;
    u32 y;
    u32 mode;
    s32 spawnIndex;
    void *temp_r0;
    u32 x;

    x = M2C_FIELD(task, u32 *, 0x5C);
    y = M2C_FIELD(task, u32 *, 0x60);
    mode = M2C_FIELD(task, u32 *, 0x64);
    spawnIndex = M2C_FIELD(task, s32 *, 0x58);
    PlaySoundAtTile(0x104, x, y);
    switch (mode) {
    default:
        break;
    case 1:
    case 3:
loop_8:
        if (y < (u32) M2C_FIELD(*gCurrentMap, u16 *, 0x5146)) {
            PinMapCellCorners(x, y);
            y += 1;
            goto loop_8;
        }
        break;
    case 0:
loop_11:
        if ((x != 0) && (y < (u32) M2C_FIELD(*gCurrentMap, u16 *, 0x5146))) {
            PinMapCellCorners(x, y);
            x -= 1;
            y += 1;
            goto loop_11;
        }
        break;
    case 2:
loop_15:
        temp_r0 = *gCurrentMap;
        if ((x < (u32) M2C_FIELD(temp_r0, u16 *, 0x5144)) && (y < (u32) M2C_FIELD(temp_r0, u16 *, 0x5146))) {
            PinMapCellCorners(x, y);
            x += 1;
            y += 1;
            goto loop_15;
        }
        break;
    }
    PanMapViewToTile(x, y);
    ApplyPendingDamageToTargets(spawnIndex, LoadEffectSpriteSheet(&data_02128f94, 8), 8);
}

/* Spawns the beam attack effect on a tile: a beam sprite whose task extends it
 * in the facing direction, plus a charge sprite and the cursor move. */
void SpawnBeamEffect(s32 tileX, s32 tileY, u32 facing, s32 order, void *parent) {
 M2C_UNK PanMapViewToTile(u32,u32); M2C_UNK CreateMapViewScrollHold(void *); M2C_UNK PlaySoundAtTile(M2C_UNK,u32,u32);
 u32 GetFacingOffset(u32);
 void *CreateEffectMapSprite(M2C_UNK *,s32,s32,s32,s32,s32,void *);
 void ResetEffectSpritePool(void); s32 GetEffectSpritePoolOffset(void);
 extern M2C_UNK sBeam04Color,sBeam04Sprite,sBeamChargeSprite;
 s32 beamColor,chargeColor; u32 facingTile; s32 offsetX,offsetY; void *beam,*charge;
 facingTile=GetFacingOffset(facing); offsetX=0; offsetY=0;
 ResetEffectSpritePool(); beamColor=LoadEffectSpriteSheet(&sBeam04Color,0);
 switch(facing) {case 0:offsetX=-132;offsetY=132;break;case 1:offsetY=176;break;case 2:offsetX=132;offsetY=offsetX;break;case 3:offsetY=172;break;default:break;}
 beam=CreateEffectMapSprite(&sBeam04Sprite,offsetX+tileX*16,offsetY+tileY*16,48,beamColor,0,parent);
 if(beam) {
 ((SpriteTile *)beam)->tile=(u16)(facingTile+0x4000);
 M2C_FIELD(beam,s32 *,0x58)=order; M2C_FIELD(beam,s32 *,0x5c)=tileX; M2C_FIELD(beam,s32 *,0x60)=tileY; M2C_FIELD(beam,u32 *,0x64)=facing; M2C_FIELD(beam,void (**)(void *),0x68)=UpdateBeamEffect; parent=beam;
 }
 chargeColor=GetEffectSpritePoolOffset();
 switch(facing) {case 0:offsetX=-12;offsetY=12;break;case 1:offsetX=0;offsetY=16;break;case 2:offsetX=12;offsetY=offsetX;break;case 3:offsetX=0;offsetY=12;break;default:break;}
 charge=CreateEffectMapSprite(&sBeamChargeSprite,offsetX+tileX*16,offsetY+tileY*16,32,chargeColor,1,parent);
 if(charge) {PlaySoundAtTile(0x103,tileX,tileY+2); ((SpriteTile *)charge)->tile=(u16)facingTile;}
 PanMapViewToTile(tileX,tileY+2);CreateMapViewScrollHold(charge);
}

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

