/* Split from main_0207F460.c; original range 0x0207FAFC–0x02080358. */
#include "common.h"
#include "ds3dsprite.h"
static inline void Window7fafc(s32 *dst,s32 start,s32 end) { *dst=(start&511)|((end&511)<<16); }

/* The current tile offset of one animated terrain kind, in pixels. */
typedef struct {
    s16 x;
    s16 y;
} TerrainAnimOffset;

/* One frame of a terrain kind's animation: how many frames it lasts and the tile
 * offset it shows.  Lists of these end with a zero duration. */
typedef struct {
    u8 duration;
    s8 x;
    s8 y;
} TerrainAnimFrame;

#define TERRAIN_ANIM_KIND_COUNT 6 /* animated kinds in gTerrainAnimFrames */



s32 TerrainByteToTileId(s32 id);

/* Total number of frames the terrain kind's TerrainAnimFrame list lasts: the sum
 * of its entries' durations, ending at the zero-duration terminator. */
s32 TerrainAnimTotalFrames(u8 *frameList);

/* Index of the frame the terrain kind's frame list shows on this game frame: walk
 * its entries' durations until the frame counter's position falls inside one. */
s32 GetTerrainAnimFrame(u8 *frameList);

#pragma scheduling off
/* Refresh the current tile offsets of the six animated terrain kinds: for each
 * kind with a frame list, pick the frame gFrameCounter falls in and copy that
 * frame's x/y offset out. */
void UpdateTerrainAnimOffsets(void);
#pragma scheduling reset
/* The packed x/y tile offset of animated terrain kind `animKind` (x in the low
 * half of the word, y in the high half), refreshed every frame by
 * UpdateTerrainAnimOffsets. */
s32 GetTerrainAnimOffset(s32 animKind);

/* Install `handler` as the HBlank (scanline) interrupt handler, enable that
 * interrupt, and queue the sprite task that turns the engine's HBlank IRQ on. */
void InstallHBlankIrqHandler(s32 handler);

/* Turn the HBlank (scanline) interrupt back off by queueing the sprite task that
 * clears the main sprite bank's HBlank enable and masks the interrupt; the
 * counterpart of InstallHBlankIrqHandler. */
void StopHBlankIrq(void);

/* Turn the HBlank (scanline) interrupt on in the main sprite bank; queued as a
 * sprite task by InstallHBlankIrqHandler so the change happens at a safe point. */
void EnableHBlankIrqTask(void);

/* Disable the HBlank (scanline) interrupt: clear the main sprite bank's HBlank
 * enable and mask the interrupt in the IRQ controller. */
void DisableHBlankIrqTask(void);

#pragma push
#pragma opt_dead_code off
void func_0207fafc(void) {
extern void **gCur3DSpriteEngine;
extern s32 data_027e012c;
extern s32 data_027e0128;
extern s32 data_027e0124;
extern s32 data_027e0120;
extern u16 data_027e0108;
extern u16 data_027e010c;
extern u16 data_027e0100;
extern u16 data_027e0114;
extern u16 data_027e0118;
extern u16 data_027e00fc;
extern u16 data_027e0110;
extern u16 data_027e0104;
extern s32 data_027e011c;
s32 Is3DSpriteWholeLayer(u8,s32);
void GX_SetAlphaBlend(s32*,s32,s32,s32,s32);void GX_SetBlendState(s32*,s32,s32,s32,s32,s32);
extern void *g3DSpriteBankMain; extern u8 data_027e00f8;
void *engine=gCur3DSpriteEngine;
data_027e012c=(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<27)>>31)?1:0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<26)>>31)?2:0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<25)>>31)?4:0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<24)>>31)?8:0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<23)>>31)?16:0);
data_027e0128=(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<22)>>31)?1:0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<21)>>31)?2:0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<20)>>31)?4:0);
data_027e0124=((M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,66)<<16)&(511<<16))|(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,58)&511);
data_027e0120=((M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,68)<<16)&(511<<16))|(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,60)&511);
{s32 a=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,8),b=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,8),c=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,8),d=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,8),e=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,8); data_027e0108=((u32)(e<<16)>>30<<14)|(*(volatile u16*)0x400000a&64)|((u32)(d<<24)>>31<<7)|((u32)(c<<19)>>27<<8)|((u32)(b<<26)>>28<<2)|((u32)(a<<30)>>30);}
if(Is3DSpriteWholeLayer((u8)((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,0)<<29)>>29),2)==1){{s32 a=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10),b=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10),c=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10),d=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10),e=M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10); data_027e010c=((u32)(e<<16)>>30<<14)|(*(volatile u16*)0x400000c&64)|((u32)(d<<24)>>31<<7)|((u32)(c<<19)>>27<<8)|((u32)(b<<26)>>28<<2)|((u32)(a<<30)>>30);}}
else{data_027e010c=((*(volatile u16*)0x400000a&64)|((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10)<<16)>>30<<14)|((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10)<<19)>>27<<8)|((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10)<<26)>>28<<2)|((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10)<<18)>>31<<13)|((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,10)<<30)>>30));engine=gCur3DSpriteEngine;
data_027e0100=(u16)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),s16 *,20);
data_027e0114=(u16)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),s16 *,22);
data_027e0118=(u16)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),s16 *,24);
data_027e00fc=(u16)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),s16 *,26);
data_027e0110=(u16)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),s32 *,28);
data_027e0104=(u16)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),s32 *,32);
}
switch((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18)<<24)>>30){
default:case 0:data_027e011c=0;break;
case 1:GX_SetAlphaBlend(&data_027e011c,(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 31) >> 31) ? 1 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 30) >> 31) ? 2 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 29) >> 31) ? 4 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 28) >> 31) ? 8 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 27) >> 31) ? 16 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 26) >> 31) ? 32 : 0),(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 23) >> 31) ? 1 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 22) >> 31) ? 2 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 21) >> 31) ? 4 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 20) >> 31) ? 8 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 19) >> 31) ? 16 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 18) >> 31) ? 32 : 0),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x51),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x52));break;
case 2:GX_SetBlendState(&data_027e011c,(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 31) >> 31) ? 1 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 30) >> 31) ? 2 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 29) >> 31) ? 4 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 28) >> 31) ? 8 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 27) >> 31) ? 16 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 26) >> 31) ? 32 : 0),(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 23) >> 31) ? 1 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 22) >> 31) ? 2 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 21) >> 31) ? 4 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 20) >> 31) ? 8 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 19) >> 31) ? 16 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 18) >> 31) ? 32 : 0),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x51),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x52),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x53));break;
case 3:GX_SetBlendState(&data_027e011c,(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 31) >> 31) ? 1 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 30) >> 31) ? 2 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 29) >> 31) ? 4 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 28) >> 31) ? 8 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 27) >> 31) ? 16 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 26) >> 31) ? 32 : 0),(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 23) >> 31) ? 1 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 22) >> 31) ? 2 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 21) >> 31) ? 4 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 20) >> 31) ? 8 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 19) >> 31) ? 16 : 0)|(((u32)(M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u16 *,18) << 18) >> 31) ? 32 : 0),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x51),M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x52),-(s32)M2C_FIELD(M2C_FIELD(gCur3DSpriteEngine,void *volatile *,0),u8 *,0x53));break;
}
data_027e00f8=(u32)(M2C_FIELD(g3DSpriteBankMain,u16 *,2)<<29)>>29;
}
#pragma pop
/* Create the screen-flash 3D sprite (cloned from source when one is given) and
 * set its fade-in, hold and fade-out durations. */
void CreateScreenFlash(s16 fadeInFrames, s16 holdFrames, s16 fadeOutFrames, s32 source);

/* Screen-flash callback: when the flash has a fade-out, reset the current sprite
 * bank's brightness to normal (0). */
void ResetScreenFlashBrightness(void *sprite);

#pragma push
#pragma optimize_ifs off
/* Screen-flash init callback: reset the fade-in, hold and fade-out frame counters
 * and set the engine's brightness to white (16) when the flash has no fade-in,
 * otherwise to normal (0) so the fade-in callback raises it. */
void InitScreenFlash(void *sprite);
#pragma pop
