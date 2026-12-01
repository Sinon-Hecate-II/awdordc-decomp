/* Split from itcm_01FF8000.c; original range 0x01FF8930–0x01FF8DDC. */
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
void func_01ff8930(s32 x, s32 y, s32 xoffs, s32 yoffs, u16 attr, u16 *src) {
    extern void *gCur3DSpriteEngine;
    u16 *dst;
    s32 count;
    s32 ypos, lo, hi;
    s32 c, b, a;
    u32 shift;
    u16 *base;
    void *engine;
    u8 n;
    s32 tileMask = 0x3ff;
    s32 topLimit = -64;

    count = *src++;
    engine = gCur3DSpriteEngine;
    base = M2C_FIELD(engine, u16 * volatile *, 0x34);
    n = M2C_FIELD(engine, volatile u8 *, 0x48);
    dst = base + n * 4;
    if (!count) {
        return;
    }
    ypos = y + (s8)yoffs;
    lo = attr & tileMask;
    hi = attr & 0xfc00;
    do {
        if (M2C_FIELD((engine = gCur3DSpriteEngine), u8 *, 0x48) >= 0x80) return;
        a = src[0];
        if (ypos + (s8)a <= topLimit || ypos + (s8)a > 0xc0) {
            src += 3;
            count--;
            continue;
        }
        dst[0] = ((a | yoffs) & 0xff00) + ((M2C_FIELD(engine, s16 *, 0x3e) + (y + (a + yoffs))) & 255);
        b = src[1];
        count--;
        dst[1] = ((b | xoffs) & 0xfe00) + ((M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x3c) + (x + (b + xoffs))) & ((u32)topLimit >> 23));
        c = src[2];
        src += 3;
        shift = (u32)(*(u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0) << 17) >> 30;
        dst[2] = (c & 0xfc00) + ((lo + (((c & tileMask) >> shift) & tileMask)) & tileMask) + hi;
        dst += 4;
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x48)++;
    } while (count);
}
#pragma optimization_level 4
void func_01ff8a8c(s32 x, s32 y, u32 attr, volatile u16 *src) {
    extern void *gCur3DSpriteEngine;
    extern u8 data_02101f94[];
    u16 *dst;
    s32 count;
    s32 hi, xmask, lo, mask = 0x3ff;
    u16 *base;
    void *engine;
    u8 n;
    s32 i;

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

        volatile s16 *engineYOffset;
        s32 c, b, a, xFlags, yFlags;
        u8 orient0;
        s32 orient1;
        s32 index;
        s32 field3e;
        s32 field3c;
        s16 part;
        s32 shift;
        s32 val;

if(M2C_FIELD(gCur3DSpriteEngine,u8 *,0x48)>=128)return;
        engine = gCur3DSpriteEngine;
        engineYOffset = (volatile s16 *)((u8 *)engine + 0x3e);
        field3e = *engineYOffset;

        orient0 = (src[1] >> 14) & 255;
        a = src[0];
        orient1 = a >> 14;
        yFlags = a | y;
        dst[0] = (yFlags & 0xff00) + ((field3e + (a + y)) & 0xff);

        b = src[1];
        
        index = orient0 + ((u8)orient1 << 2);

        part = b & xmask;
        if (part & 0x100) {
            part |= 0xfe00;
        }
        part = -part;
        xFlags = (b | x) & 0xfe00;
        part = part - data_02101f94[index * 2];

        engine = gCur3DSpriteEngine;
        field3c = M2C_FIELD(engine, s16 *, 0x3c);
        val = field3c + (x + part);
        dst[1] = xFlags + (val & xmask);

        if (src[1] & 0x1000) {
            dst[1] = dst[1] & ~0x1000;
        } else {
            dst[1] = dst[1] | 0x1000;
        }

        c = src[2];
        src += 3;

        engine = gCur3DSpriteEngine;
        shift = (u32)((*(u16 *)M2C_FIELD(engine, void **, 0)) << 17) >> 30;
        engine = gCur3DSpriteEngine;
        {
            s32 loval = (c & mask) >> shift;
            loval = loval & mask;
            loval = (lo + loval) & mask;
            dst[2] = (c & 0xfc00) + loval + hi;
        }

        dst += 4;
        engine = gCur3DSpriteEngine;
        M2C_FIELD(engine, u8 *, 0x48)++;
    } while (--count);
}

void func_01ff8c0c(s32 p0, s32 p1, s32 p2, s32 p3, u16 p4, u16 *p5) {
    extern void *gCur3DSpriteEngine;
    extern u8 data_02101f94[];
    u16 *dst;
    s32 count;
    s32 hi, lo;
    s32 mask = 0x3ff;
    u16 *base;
    u8 n;
    s32 ypos;
    s32 limit = -64;

    count = *p5++;
    base = M2C_FIELD(gCur3DSpriteEngine, u16 * volatile *, 0x34);
    n = M2C_FIELD(gCur3DSpriteEngine, volatile u8 *, 0x48);
    dst = base + n * 4;
    if (!count) return;
    ypos = p1 + (s8)p3;
    lo = p4 & mask;
    hi = p4 & 0xfc00;
    do {
        u16 a;
        s32 b, c;
        u8 orient0, orient1;
        s32 index;
        s32 field3e;
        s16 part;
        s32 shift, val;
        void *engine = gCur3DSpriteEngine;
        if (M2C_FIELD(engine, u8 *, 0x48) >= 0x80) return;
        a = p5[0];
        if (ypos + (s8)a <= limit || ypos + (s8)a > 0xc0) {
            p5 += 3;
            count--;
            continue;
        }
        field3e = M2C_FIELD(engine, s16 *, 0x3e);
        orient1 = (a >> 14) & 255;
        b = ((volatile u16 *)p5)[1];
        dst[0] = ((a | p3) & 0xff00) + ((field3e + (p1 + (a + p3))) & 0xff);
        orient0 = (b >> 14) & 255;
        index = orient0 + (orient1 << 2);
        b = ((volatile u16 *)p5)[1];
        part = b & ((u32)limit >> 23);
        if (part & 0x100) part |= 0xfe00;
        part = -part;
        part = part - data_02101f94[index * 2];
        val = M2C_FIELD(gCur3DSpriteEngine, s16 *, 0x3c) + (p0 + (p2 + part));
        dst[1] = ((b | p2) & 0xfe00) + (val & ((u32)limit >> 23));
        count--;
        if (((volatile u16 *)p5)[1] & 0x1000) dst[1] = dst[1] & ~0x1000;
        else dst[1] = dst[1] | 0x1000;
        c = p5[2];
        p5 += 3;
        shift = ((u32)(*(u16 *)M2C_FIELD(gCur3DSpriteEngine, void **, 0)) << 17) >> 30;
        {
            s32 loval = (c & mask) >> shift;
            loval = loval & mask;
            loval = (lo + loval) & mask;
            dst[2] = (c & 0xfc00) + loval + hi;
        }
        dst += 4;
        M2C_FIELD(gCur3DSpriteEngine, u8 *, 0x48)++;
    } while (count);
}

/* Set the four affine matrix parameters (PA, PB, PC, PD) of the sprite quad in
 * OAM slot `slot`: the parameters are the fourth halfword of the four OAM
 * entries the slot's parameter block covers. */
void SetSpriteQuad(s32 slot, s16 pa, s16 pb, s16 pc, s16 pd);

/* Returns the 3D sprite quad template for a width x height sprite among the
 * fixed OAM size classes (8 to 64 pixels per side), or NULL when the size has
 * no template.  A template is a SpriteQuadTemplate: one quad and its three OAM
 * attribute words. */
void *GetSpriteDescForSize(s32 width, s32 height);

