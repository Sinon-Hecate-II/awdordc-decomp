/* Split from itcm_01FF8000.c; original range 0x01FF8DDC–0x01FF8F90. */
#include "common.h"
#include "ds3dsprite.h"
#include "dma.h"
#include "gx.h"

void func_01ff8000(void);

/* Finish a console reboot: wait for the ARM7's boot-ready reply
 * (gArm7BootSync's ARM7_BOOT_SYNC_READY flag), turn interrupts off, reload the
 * card image and hand the console over to the loaded image via func_01ff8218. */
void RebootFromCardImage(void);

void func_01ff82e4(u32 r0, void *r1, u32 r2);

/* Load a card image into memory: re-read the 0x160-byte image header from card
 * offset 0x027FFC2C when that holds a card address, reset the card and its DMA
 * around the transfer, then load the two blocks the header describes (each a
 * source offset relative to the header, a destination pointer and a size).  A
 * block that starts below CARD_SECURE_AREA_END skips the unreadable part.
 * Returns the address the second read ended at. */
s32 LoadCardImage(void);

#pragma opt_strength_reduction off
/* Reads `size` bytes of the card at `addr` into `dst` through the card's read
 * command, one page at a time: each command fetches CARD_PAGE_SIZE bytes into the
 * data port and the words are copied out as they become ready.  The read starts
 * a little before the data so that the partial first word of a page is skipped.
 * Returns the address the last command ended at. */
int ReadCardRange(unsigned int addr, void *dst, int size);
#pragma opt_strength_reduction reset
/* Start a DMA transfer on `channel` with interrupts held off: store the source,
 * destination and control words in the channel's three registers. */
void DmaStartTransferLocked(s32 channel, s32 src, s32 dst, s32 control);

/* Start a DMA transfer on `channel` with interrupts held off, then flush the
 * channel-0 registers: the two reads of DMA0's source register let the queued
 * register writes settle, and channel 0 is left with the idle transfer. */
void DmaStartTransferLockedFlushed(s32 channel, s32 src, s32 dst, s32 control);

/* Start a DMA transfer on `channel` without touching the interrupt state: store the
 * source, destination and control words in the channel's three registers. */
void DmaStartTransfer(s32 channel, s32 src, s32 dst, s32 control);

#pragma optimization_level 2
/* Starts a DMA transfer on `channel` and flushes channel 0's registers: channel 0
 * is left in its idle state, and the two reads of DMA0's source register let the
 * queued register writes settle. */
void DmaStartTransferFlushed(s32 channel, s32 src, s32 dst, s32 control);
/* Adds `offset` (a VRAM tile/palette offset) to every 16-bit tile index of a
 * tilemap holding `size` bytes. */
void OffsetTileIndices(u16 *tiles, s32 size, s32 offset);

/* Reset the current 3D sprite engine's OAM shadow: no entries are in use and no
 * quads are queued, and the whole OAM is filled with disabled entries. */
void Reset3DSpriteOam(void);

void Write3DSpriteOamEntries(s32 start, s32 end);

/* Upload both 3D sprite engines' OAM to the hardware, main engine first: copy
 * the engine's 0x400-byte OAM shadow to its OAM window, write the quads queued
 * since the last frame and clear the engine for the next one.  The engine that
 * was current when the function was called is current again afterwards. */
void Upload3DSpriteOam(void);

/* Blank the OAM entries the last OAM upload added, on both 3D sprite engines
 * (main engine first).  Writing the engine's last range again with no queued
 * quads fills that range with disabled entries.  The engine that was current
 * when the function was called is current again afterwards. */
void ClearLast3DSpriteOamEntries(void);

/* Draw a run of sprites from src into the current 3D sprite engine bank. */
void AppendSpriteDescToOam(s32 x, s32 y, s32 attr, u16 *src);

#pragma optimization_level 2
void func_01ff8930(s32 x, s32 y, s32 xoffs, s32 yoffs, u16 attr, u16 *src);
#pragma optimization_level 4
void func_01ff8a8c(s32 x, s32 y, u32 attr, volatile u16 *src);

void func_01ff8c0c(s32 p0, s32 p1, s32 p2, s32 p3, u16 p4, u16 *p5);

/* Set the four affine matrix parameters (PA, PB, PC, PD) of the sprite quad in
 * OAM slot `slot`: the parameters are the fourth halfword of the four OAM
 * entries the slot's parameter block covers. */
void SetSpriteQuad(s32 slot, s16 pa, s16 pb, s16 pc, s16 pd) {
    extern void *gCur3DSpriteEngine;
    s32 n = slot * 16;
    ((s16 *)DS3D_ENGINE(gCur3DSpriteEngine)->oamEntries)[n + 3] = pa;
    ((s16 *)DS3D_ENGINE(gCur3DSpriteEngine)->oamEntries)[n + 7] = pb;
    ((s16 *)DS3D_ENGINE(gCur3DSpriteEngine)->oamEntries)[n + 11] = pc;
    ((s16 *)DS3D_ENGINE(gCur3DSpriteEngine)->oamEntries)[n + 15] = pd;
}

/* Returns the 3D sprite quad template for a width x height sprite among the
 * fixed OAM size classes (8 to 64 pixels per side), or NULL when the size has
 * no template.  A template is a SpriteQuadTemplate: one quad and its three OAM
 * attribute words. */
void *GetSpriteDescForSize(s32 width, s32 height) {
    extern u8 gSpriteDesc8x8[8];
    extern u8 gSpriteDesc8x16[8];
    extern u8 gSpriteDesc8x32[8];
    extern u8 gSpriteDesc16x8[8];
    extern u8 gSpriteDesc16x16[8];
    extern u8 gSpriteDesc16x32[8];
    extern u8 gSpriteDesc32x8[8];
    extern u8 gSpriteDesc32x16[8];
    extern u8 gSpriteDesc32x32[8];
    extern u8 gSpriteDesc32x64[8];
    extern u8 gSpriteDesc64x32[8];
    extern u8 gSpriteDesc64x64[8];

    switch (width) {
    case 0x08:
        switch (height) {
        case 0x08: return gSpriteDesc8x8;
        case 0x10: return gSpriteDesc8x16;
        case 0x20: return gSpriteDesc8x32;
        }
        break;
    case 0x10:
        switch (height) {
        case 0x08: return gSpriteDesc16x8;
        case 0x10: return gSpriteDesc16x16;
        case 0x20: return gSpriteDesc16x32;
        }
        break;
    case 0x20:
        switch (height) {
        case 0x08: return gSpriteDesc32x8;
        case 0x10: return gSpriteDesc32x16;
        case 0x20: return gSpriteDesc32x32;
        case 0x40: return gSpriteDesc32x64;
        }
        break;
    case 0x40:
        switch (height) {
        case 0x20: return gSpriteDesc64x32;
        case 0x40: return gSpriteDesc64x64;
        }
        break;
    }
    return 0;
}

