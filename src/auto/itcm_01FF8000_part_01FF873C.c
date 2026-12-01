/* Split from itcm_01FF8000.c; original range 0x01FF873C–0x01FF8930. */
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
void Upload3DSpriteOam(void) {
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern void *g3DSpriteEngineMain;
    void MI_CpuCopy32(void *, void *, s32);
    void Write3DSpriteOamEntries(s32, s32);
    void Reset3DSpriteOam(void);
    void *saved = gCur3DSpriteEngine;
    void *engine;
    void *dest;
    s32 i = 0;
    u8 isMain;
    do {
        engine = i == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        isMain = engine == g3DSpriteEngineMain;
        gCur3DSpriteEngine = engine;
        if (isMain == 1) {
            dest = (void *)DS3D_OAM_MAIN;
        } else {
            dest = (void *)DS3D_OAM_SUB;
        }
        MI_CpuCopy32(M2C_FIELD(engine, void **, DS3D_ENGINE_OAM), dest, DS3D_OAM_BYTES);
        Write3DSpriteOamEntries(M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_COUNT), 0);
        Reset3DSpriteOam();
        i++;
    } while (i < 2);
    gCur3DSpriteEngine = saved;
}

/* Blank the OAM entries the last OAM upload added, on both 3D sprite engines
 * (main engine first).  Writing the engine's last range again with no queued
 * quads fills that range with disabled entries.  The engine that was current
 * when the function was called is current again afterwards. */
void ClearLast3DSpriteOamEntries(void) {
    extern void *gCur3DSpriteEngine;
    extern void *g3DSpriteEngineSub;
    extern void *g3DSpriteEngineMain;
    void Write3DSpriteOamEntries(s32, s32);
    void *saved = gCur3DSpriteEngine;
    void *engine;
    s32 i = 0;
    do {
        engine = i == 0 ? g3DSpriteEngineMain : g3DSpriteEngineSub;
        gCur3DSpriteEngine = engine;
        Write3DSpriteOamEntries(M2C_FIELD(engine, u8 *, DS3D_ENGINE_LAST_OAM_START),
                                M2C_FIELD(engine, u8 *, DS3D_ENGINE_LAST_OAM_COUNT));
        i++;
    } while (i < 2);
    gCur3DSpriteEngine = saved;
}

/* Draw a run of sprites from src into the current 3D sprite engine bank. */
void AppendSpriteDescToOam(s32 x, s32 y, s32 attr, u16 *src) {
    extern void *gCur3DSpriteEngine;
    u16 *dst;
    s32 count;
    s32 lo, hi, mask = 0x3ff, xmask;
    s32 a, b, c, shift, ay, ax, ah, bh, ch, cl;
    u16 *base;
    void *engine;
    u8 n;

    count = *src++;
    engine = gCur3DSpriteEngine;
    base = M2C_FIELD(engine, u16 * volatile *, 0x34);
    n = M2C_FIELD(engine, volatile u8 *, 0x48);
    dst = base + n * 4;
    if (!count) {
        return;
    }
    hi = attr & 0xfc00;
    lo = attr & mask;
    xmask = mask - 0x200;
    do {
        if (M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x48) >= 128) {
            return;
        }
        a = src[0];
        dst[0] = ((a | y) & 0xff00) + ((M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x3e) + (a + y)) & 255);
        b = src[1];
        dst[1] = ((b | x) & 0xfe00) + ((M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x3c) + (b + x)) & xmask);
        c = src[2];
        src += 3;
        shift = (u32)(*(u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) << 17) >> 30;
        dst[2] = (c & 0xfc00) + ((lo + (((c & mask) >> shift) & mask)) & mask) + hi;
        dst += 4;
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x48)++;
    } while (--count);
}

#pragma optimization_level 2
void func_01ff8930(s32 x, s32 y, s32 xoffs, s32 yoffs, u16 attr, u16 *src);
#pragma optimization_level 4
void func_01ff8a8c(s32 x, s32 y, u32 attr, volatile u16 *src);

void func_01ff8c0c(s32 p0, s32 p1, s32 p2, s32 p3, u16 p4, u16 *p5);

/* Set the four affine matrix parameters (PA, PB, PC, PD) of the sprite quad in
 * OAM slot `slot`: the parameters are the fourth halfword of the four OAM
 * entries the slot's parameter block covers. */
void SetSpriteQuad(s32 slot, s16 pa, s16 pb, s16 pc, s16 pd);

/* Returns the 3D sprite quad template for a width x height sprite among the
 * fixed OAM size classes (8 to 64 pixels per side), or NULL when the size has
 * no template.  A template is a SpriteQuadTemplate: one quad and its three OAM
 * attribute words. */
void *GetSpriteDescForSize(s32 width, s32 height);

