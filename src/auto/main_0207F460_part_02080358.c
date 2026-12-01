/* Split from main_0207F460.c; original range 0x02080358–0x02080414. */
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
void func_0207fafc(void);
#pragma pop
/* Create the screen-flash 3D sprite (cloned from source when one is given) and
 * set its fade-in, hold and fade-out durations. */
void CreateScreenFlash(s16 fadeInFrames, s16 holdFrames, s16 fadeOutFrames, s32 source) {
    void *CreateSpriteFromClass(M2C_UNK *, M2C_UNK);
    void *CreateSpriteObject(M2C_UNK *, s32);
    extern M2C_UNK gScreenFlashSpriteClass;
    void *sprite;

    if (source != 0) {
        sprite = CreateSpriteObject(&gScreenFlashSpriteClass, source);
    } else {
        sprite = CreateSpriteFromClass(&gScreenFlashSpriteClass, 7);
    }
    M2C_FIELD(sprite, s16 *, DS3D_SPRITE_FLASH_IN_FRAMES) = fadeInFrames;
    M2C_FIELD(sprite, s16 *, DS3D_SPRITE_FLASH_HOLD_FRAMES) = holdFrames;
    M2C_FIELD(sprite, s16 *, DS3D_SPRITE_FLASH_OUT_FRAMES) = fadeOutFrames;
}

/* Screen-flash callback: when the flash has a fade-out, reset the current sprite
 * bank's brightness to normal (0). */
void ResetScreenFlashBrightness(void *sprite) {
    extern void **gCur3DSpriteEngine;
    if (M2C_FIELD(sprite, s16 *, DS3D_SPRITE_FLASH_OUT_FRAMES) == 0) {
        return;
    }
    M2C_FIELD(*gCur3DSpriteEngine, s8 *, DS3D_BANK_BRIGHTNESS) = 0;
}

#pragma push
#pragma optimize_ifs off
/* Screen-flash init callback: reset the fade-in, hold and fade-out frame counters
 * and set the engine's brightness to white (16) when the flash has no fade-in,
 * otherwise to normal (0) so the fade-in callback raises it. */
void InitScreenFlash(void *sprite) {
    extern void **gCur3DSpriteEngine;
    M2C_FIELD(sprite, s32 *, DS3D_SPRITE_FLASH_IN_ELAPSED) = 0;
    M2C_FIELD(sprite, s32 *, DS3D_SPRITE_FLASH_HOLD_ELAPSED) = 0;
    M2C_FIELD(sprite, s32 *, DS3D_SPRITE_FLASH_OUT_ELAPSED) = 0;
    switch (M2C_FIELD(sprite, s16 *, DS3D_SPRITE_FLASH_IN_FRAMES)) {
    case 0:
        M2C_FIELD(*gCur3DSpriteEngine, s8 *, DS3D_BANK_BRIGHTNESS) = 16;
        break;
    default:
        M2C_FIELD(*gCur3DSpriteEngine, s8 *, DS3D_BANK_BRIGHTNESS) = 0;
        break;
    }
}
#pragma pop
