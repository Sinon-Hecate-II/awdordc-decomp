/* Split from ov011_02225A9C.c; original range 0x02225D98–0x022264E4. */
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
void func_ov011_02225d98(void *state){
s32 Set3DSpriteVramBanks(void *);s32 Apply3DSpriteLayout(void *);s32 Clear3DSpriteLayer(u8);s32 SetFileDirectory(void *);s32 OpenNarcArchive(void *);s32 LoadNarcFileDecompressed(void *,s32);s32 LoadNarcFileToSpriteBuffer(void *,s32,s32);s32 CloseNarcArchive(void);s32 Get3DSpriteLayerSize(u8,s32);s32 OffsetTileIndices(s32,u16,s32);s32 LoadScenePanelPalette(s32);s32 CopySpritePaletteBlock(s32);s32 CreateMainWallpaperSprite(s32,s32,s32);s32 FadePaletteTowardsBlack(s32,s32,s32,s32);s32 LoadNarcFileToBGExtPltt(void *,s32,s32,s32);s32 GetLocalizedFileName(void *);s32 LoadDecompressedFileTo(s32,s32);s32 LoadFileToSpriteBuffer(void *,s32,s32);s32 CreateFrameCallbackTask(void *,s32);s32 PlayMusicTrack(s32);
extern M2C_UNK Ov011_Init3DRendering;extern M2C_UNK Ov011_Swap3DBuffers;
s32 saved;
M2C_FIELD(state,u8 *,0x34)&=~1;Set3DSpriteVramBanks(state);
saved=gCur3DSpriteEngine;gCur3DSpriteEngine=g3DSpriteEngineMain;
Apply3DSpriteLayout(data_ov011_02228a3c);
Priority25d(6,0);Priority25d(8,1);Priority25d(10,2);Priority25d(12,3);
Set25d(0,16);Clear25d(0,32);Set25d(0,64);Set25d(0,128);Set25d(0,256);
Clear25d(18,256);Clear25d(18,512);Set25d(18,1024);Set25d(18,2048);Clear25d(18,4096);
Clear3DSpriteLayer(2);SetFileDirectory(data_ov011_02228b54);OpenNarcArchive(data_ov011_02228b5c);
LoadNarcFileDecompressed(data_ov011_02228b68,M2C_FIELD(gCur3DSpriteEngine,s32 *,20));
LoadNarcFileDecompressed(data_ov011_02228b74,M2C_FIELD(gCur3DSpriteEngine,s32 *,40));
LoadNarcFileToSpriteBuffer(data_ov011_02228b80,32,32);CloseNarcArchive();
OffsetTileIndices(M2C_FIELD(gCur3DSpriteEngine,s32 *,40),(u16)Get3DSpriteLayerSize((u8)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void **,0),Mode25d *,0).mode,2),4096);
M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=4;
Set25d(0,4096);Clear25d(0,0x6000);
LoadScenePanelPalette(31);CopySpritePaletteBlock(30);CreateMainWallpaperSprite(3,15,7);
FadePaletteTowardsBlack(M2C_FIELD(gCur3DSpriteEngine,s32 *,48)+480,0,8,8);
M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=16;M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=8;
gCur3DSpriteEngine=g3DSpriteEngineSub;Apply3DSpriteLayout(data_ov011_02228a30);
Priority25d(6,3);Priority25d(8,0);Priority25d(10,1);Priority25d(12,2);
Set25d(0,16);Clear25d(0,32);Clear25d(0,64);Set25d(0,128);Clear25d(0,256);
Clear3DSpriteLayer(0);SetFileDirectory(data_ov011_02228b8c);OpenNarcArchive(data_ov011_02228b94);
LoadNarcFileDecompressed(data_ov011_02228ba0,M2C_FIELD(gCur3DSpriteEngine,s32 *,12));
LoadNarcFileDecompressed(data_ov011_02228bac,M2C_FIELD(gCur3DSpriteEngine,s32 *,32));
LoadNarcFileToSpriteBuffer(data_ov011_02228bb8,0,32);CloseNarcArchive();
M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=1;
Clear3DSpriteLayer(3);SetFileDirectory(data_ov011_02228bc4);OpenNarcArchive(data_ov011_02228bcc);
LoadNarcFileDecompressed(data_ov011_02228bd8,M2C_FIELD(gCur3DSpriteEngine,s32 *,24));
LoadNarcFileDecompressed(data_ov011_02228be4,M2C_FIELD(gCur3DSpriteEngine,s32 *,44));
LoadNarcFileToBGExtPltt(data_ov011_02228bf0,3,0,512);CloseNarcArchive();
M2C_FIELD(gCur3DSpriteEngine,u8 *,70)|=8;
SetFileDirectory(data_ov011_02228bfc);
LoadDecompressedFileTo(GetLocalizedFileName(data_ov011_02228c04),M2C_FIELD(gCur3DSpriteEngine,s32 *,28));
LoadFileToSpriteBuffer(data_ov011_02228c0c,512,32);
Clear25d(18,1);Clear25d(18,2);Set25d(18,4);Clear25d(18,8);Clear25d(18,16);
Set25d(18,256);Clear25d(18,512);Clear25d(18,1024);Set25d(18,2048);Clear25d(18,4096);
gCur3DSpriteEngine=saved;CreateFrameCallbackTask(&Ov011_Init3DRendering,4);CreateFrameCallbackTask(&Ov011_Swap3DBuffers,10);PlayMusicTrack(0x10011);
}
#pragma opt_common_subs reset
/* Tear down the ov011 ending scene: remove its two per-frame 3D tasks (the
 * hardware setup and the buffer swap) and delete the wallpaper sprites. */
void Ov011_TeardownEndingScene(void);

/* Advance the ov011 intro-menu object's per-frame timers: bump its frame timer
 * and fade timer, and, once the sequence has started (flags bit 0), bump the
 * appear timer that drives the panel fade.  The volatile self-assignment of
 * gCur3DSpriteEngine is the load-and-store the original emitted here. */
void IntroMenu_AdvanceTimers(IntroMenu011 *menu);

/* Load an effect's archive, graphics, screen map and palette into the selected layer. */
void LoadOv011EffectLayer(s32 effectName, s32 layer);

