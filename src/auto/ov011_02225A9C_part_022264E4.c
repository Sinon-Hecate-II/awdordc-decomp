/* Split from ov011_02225A9C.c; original range 0x022264E4–0x02226658. */
#include "common.h"
#include "ds3dsprite.h"
#include "intro_menu.h"
extern s32 gCur3DSpriteEngine;
extern s32 g3DSpriteEngineMain,g3DSpriteEngineSub;
extern u8 data_ov011_02228a3c[],data_ov011_02228b54[],data_ov011_02228b5c[],data_ov011_02228b68[],data_ov011_02228b74[],data_ov011_02228b80[],data_ov011_02228a30[],data_ov011_02228b8c[],data_ov011_02228b94[],data_ov011_02228ba0[],data_ov011_02228bac[],data_ov011_02228bb8[],data_ov011_02228bc4[],data_ov011_02228bcc[],data_ov011_02228bd8[],data_ov011_02228be4[],data_ov011_02228bf0[],data_ov011_02228bfc[],data_ov011_02228c04[],data_ov011_02228c0c[];
static inline void Clear25d(s32 offset,u32 mask){u16 * volatile p=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+offset);*p= *p & ~mask;}
static inline void Set25d(s32 offset,u32 mask){u16 * volatile p=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+offset);*p= *p | mask;}
static inline void Priority25d(s32 offset,s32 n){u16 *p=(u16 *)(M2C_FIELD(gCur3DSpriteEngine,s32 *,0)+offset);*p=(*p&~3)|n;}
static inline void Set25dBlendMode(s32 mode) {
    u16 *volatile p = (u16 *)(M2C_FIELD(gCur3DSpriteEngine, s32 *, 0) + 0x12);
    *p = (*p & ~0xC0) | (mode << 6);
}
typedef struct Mode25d {u16 mode:3;u16 rest:13;} Mode25d;

/* Per-frame update of one ending background panel (effect layer name "ed_bg%02d"
   loaded onto layer 2): on the panel's start frame record its x/y and load the
   layer, then for 620 frames slide the layer's offset and fade it in over the
   first 120 frames and out from frame 500, on the current 3D sprite screen. */
void UpdateOv011BackgroundPanel(void *panel,s32 startX,s32 startY,s32 index);

#pragma opt_common_subs off
void func_ov011_02225d98(void *state);
#pragma opt_common_subs reset
/* Tear down the ov011 ending scene: remove its two per-frame 3D tasks (the
 * hardware setup and the buffer swap) and delete the wallpaper sprites. */
void Ov011_TeardownEndingScene(void) {
    M2C_UNK DeleteFrameCallbackTask(M2C_UNK *);
    M2C_UNK DeleteWallpaperSpritesOnAllEngines();
    extern M2C_UNK Ov011_Init3DRendering;
    extern M2C_UNK Ov011_Swap3DBuffers;
    DeleteFrameCallbackTask(&Ov011_Init3DRendering);
    DeleteFrameCallbackTask(&Ov011_Swap3DBuffers);
    DeleteWallpaperSpritesOnAllEngines();
}

/* Advance the ov011 intro-menu object's per-frame timers: bump its frame timer
 * and fade timer, and, once the sequence has started (flags bit 0), bump the
 * appear timer that drives the panel fade.  The volatile self-assignment of
 * gCur3DSpriteEngine is the load-and-store the original emitted here. */
void IntroMenu_AdvanceTimers(IntroMenu011 *menu) {
    menu->timer++;
    menu->fadeTimer++;
    if (((u32)(menu->flags << 31) >> 31) == 0) return;
    *(volatile s32 *)&gCur3DSpriteEngine = *(volatile s32 *)&gCur3DSpriteEngine;
    menu->appearTimer++;
}

/* Load an effect's archive, graphics, screen map and palette into the selected layer. */
void LoadOv011EffectLayer(s32 effectName, s32 layer) {
    s32 Clear3DSpriteLayer(u8);
    s32 SetFileDirectory(void *);
    s32 StringCopy(void *, s32);
    s32 StringAppend(void *, void *);
    s32 OpenNarcArchive(void *);
    s32 CloseNarcArchive(void);
    s32 LoadNarcFileDecompressed(void *, s32);
    s32 QueueNarcFileToBGExtPltt(void *, s32, s32, s32);
    extern s32 gCur3DSpriteEngine;
    extern M2C_UNK sOv011EffectArchiveExtension, sOv011EffectGraphicsExtension, sOv011EffectScreenExtension, sOv011EffectPaletteExtension, sOv011EffectDirectory;
    u32 archiveName[8], graphicsName[8], screenName[8], paletteName[8];

    StringCopy(archiveName, effectName);
    StringAppend(archiveName, &sOv011EffectArchiveExtension);
    StringCopy(graphicsName, effectName);
    StringAppend(graphicsName, &sOv011EffectGraphicsExtension);
    StringCopy(screenName, effectName);
    StringAppend(screenName, &sOv011EffectScreenExtension);
    StringCopy(paletteName, effectName);
    StringAppend(paletteName, &sOv011EffectPaletteExtension);
    Clear3DSpriteLayer((u8)layer);
    SetFileDirectory(&sOv011EffectDirectory);
    OpenNarcArchive(archiveName);
    LoadNarcFileDecompressed(graphicsName, DS3D_ENGINE(gCur3DSpriteEngine)->layerVram[layer]);
    LoadNarcFileDecompressed(screenName, (s32)DS3D_ENGINE(gCur3DSpriteEngine)->layerTiles[layer]);
    QueueNarcFileToBGExtPltt(paletteName, layer, 0, DS3D_LAYER_PALETTE_BYTES);
    CloseNarcArchive();
    DS3D_ENGINE(gCur3DSpriteEngine)->layerDirty |= 1 << layer;
}

