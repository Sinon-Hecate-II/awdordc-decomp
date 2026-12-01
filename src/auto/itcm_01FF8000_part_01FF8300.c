/* Split from itcm_01FF8000.c; original range 0x01FF8300–0x01FF8624. */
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
s32 LoadCardImage(void) {
    s32 ReadCardRange(u32, void *, s32);
    void func_0200673c(void);
    void func_02006748(void);
    void DC_Sync(void);
    void func_02006810(void);
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    u32 cardBase, block0Src;
    void *block0Dst;
    s32 block0Size;
    u32 block1Src;
    void *block1Dst;
    s32 block1Size, irqState, skip;

    cardBase = *(u32 *)0x27ffc2c;
    if (cardBase >= CARD_SECURE_AREA_END)
        ReadCardRange(cardBase, (void *)MB_WINDOW_HEADER_START, MB_WINDOW_HEADER_SIZE);
    block0Src = *(u32 *)0x27ffe20;
    block0Dst = *(void **)0x27ffe28;
    block0Size = *(s32 *)0x27ffe2c;
    block1Src = *(s32 *)0x27ffe30;
    block1Dst = *(void **)0x27ffe38;
    block1Size = *(s32 *)0x27ffe3c;
    irqState = OS_DisableInterrupts();
    func_02006748();
    func_0200673c();
    OS_RestoreInterrupts(irqState);
    func_02006810();
    DC_Sync();
    block0Src += cardBase;
    if (block0Src < CARD_SECURE_AREA_END) {
        skip = CARD_SECURE_AREA_END - block0Src;
        block0Dst = (u8 *)block0Dst + skip;
        block0Size -= skip;
        block0Src = CARD_SECURE_AREA_END;
    }
    ReadCardRange(block0Src, block0Dst, block0Size);
    return ReadCardRange(block1Src + cardBase, block1Dst, block1Size);
}

#pragma opt_strength_reduction off
/* Reads `size` bytes of the card at `addr` into `dst` through the card's read
 * command, one page at a time: each command fetches CARD_PAGE_SIZE bytes into the
 * data port and the words are copied out as they become ready.  The read starts
 * a little before the data so that the partial first word of a page is skipped.
 * Returns the address the last command ended at. */
int ReadCardRange(unsigned int addr, void *dst, int size)
{
    unsigned int control;
    unsigned int status;
    unsigned int addressHigh;
    unsigned int value;
    int offset;

    volatile unsigned char *regs;
    volatile unsigned int *romdata;

    control = (*(unsigned int *)CARD_HEADER_CONTROL & ~0x07000000U) | 0xA1000000U;
    offset = -(int)(addr & (CARD_PAGE_SIZE - 1));

    while (*(volatile unsigned int *)CARD_REG_ROMCTRL & 0x80000000U) {}

    regs = (volatile unsigned char *)CARD_REG_COMMAND;
    regs[0] = 0x80;

    addr += offset;

    if (offset >= size)
        return addr;

    romdata = (volatile unsigned int *)CARD_REG_DATA;

    addressHigh = addr >> 8;

    do {
        regs[7] = CARD_READ_OPCODE;
        regs[8] = (unsigned char)(addr >> 24);
        regs[9] = (unsigned char)(addr >> 16);
        regs[10] = (unsigned char)addressHigh;
        regs[11] = (unsigned char)addr;
        regs[12] = 0;
        regs[13] = 0;
        regs[14] = 0;

        *(volatile unsigned int *)(regs + 3) = control;

        do {
            status = *(volatile unsigned int *)(regs + 3);

            if (status & 0x00800000U) {
                value = *romdata;

                if (offset >= 0 && offset < size)
                    *(unsigned int *)((unsigned int)dst + offset) = value;

                offset += 4;
            }
        } while (status & 0x80000000U);

        addressHigh += 2;
        addr += CARD_PAGE_SIZE;

    } while (offset < size);

    return addr;
}
#pragma opt_strength_reduction reset
/* Start a DMA transfer on `channel` with interrupts held off: store the source,
 * destination and control words in the channel's three registers. */
void DmaStartTransferLocked(s32 channel, s32 src, s32 dst, s32 control) {
 s32 OS_DisableInterrupts(void);
 void OS_RestoreInterrupts(s32);
 s32 state = OS_DisableInterrupts();
 volatile u32 *regs = (volatile u32 *)DMA_CHANNEL_BASE(channel);
 regs[0] = src;
 regs[1] = dst;
 regs[2] = control;
 OS_RestoreInterrupts(state);
}

/* Start a DMA transfer on `channel` with interrupts held off, then flush the
 * channel-0 registers: the two reads of DMA0's source register let the queued
 * register writes settle, and channel 0 is left with the idle transfer. */
void DmaStartTransferLockedFlushed(s32 channel, s32 src, s32 dst, s32 control) {
    s32 OS_DisableInterrupts(void);
    void OS_RestoreInterrupts(s32);
    s32 state = OS_DisableInterrupts();
    volatile u32 *regs = (volatile u32 *)DMA_CHANNEL_BASE(channel);
    regs[0] = src;
    regs[1] = dst;
    regs[2] = control;
    (void)*(volatile u32 *)DMA_CHANNEL_BASE(0);
    (void)*(volatile u32 *)DMA_CHANNEL_BASE(0);
    if (channel == 0) {
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = DMA_CTRL_IDLE_CH0;
    }
    OS_RestoreInterrupts(state);
}

/* Start a DMA transfer on `channel` without touching the interrupt state: store the
 * source, destination and control words in the channel's three registers. */
void DmaStartTransfer(s32 channel, s32 src, s32 dst, s32 control) {
 volatile u32 *regs=(volatile u32 *)DMA_CHANNEL_BASE(channel);
 regs[0]=src;regs[1]=dst;regs[2]=control;
}

#pragma optimization_level 2
/* Starts a DMA transfer on `channel` and flushes channel 0's registers: channel 0
 * is left in its idle state, and the two reads of DMA0's source register let the
 * queued register writes settle. */
void DmaStartTransferFlushed(s32 channel, s32 src, s32 dst, s32 control) {
    volatile u32 *regs = (volatile u32 *)DMA_CHANNEL_BASE(channel);
    regs[0] = src;
    regs[1] = dst;
    regs[2] = control;
    (void)*(volatile u32 *)DMA_CHANNEL_BASE(0);
    (void)*(volatile u32 *)DMA_CHANNEL_BASE(0);
    if (channel == 0) {
        regs[0] = 0;
        regs[1] = 0;
        regs[2] = DMA_CTRL_IDLE_CH0;
    }
    (void)*(volatile u32 *)DMA_CHANNEL_BASE(0);
    (void)*(volatile u32 *)DMA_CHANNEL_BASE(0);
}
/* Adds `offset` (a VRAM tile/palette offset) to every 16-bit tile index of a
 * tilemap holding `size` bytes. */
void OffsetTileIndices(u16 *tiles, s32 size, s32 offset) {
    u16 count = size >> 1;
    u16 *dst;
    u16 value;

    if (!count) return;
    do {
        dst = tiles;
        value = *tiles++;
        *dst = value + offset;
        count--;
    } while (count);
}

/* Reset the current 3D sprite engine's OAM shadow: no entries are in use and no
 * quads are queued, and the whole OAM is filled with disabled entries. */
void Reset3DSpriteOam(void) {
    M2C_UNK MI_CpuFill32(u32, void *, u32);
    extern void *gCur3DSpriteEngine;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_COUNT) = 0;
    M2C_FIELD(gCur3DSpriteEngine, u8 *, DS3D_ENGINE_INDEX) = 0;
    MI_CpuFill32(DS3D_OAM_DISABLED, M2C_FIELD(gCur3DSpriteEngine, void **, DS3D_ENGINE_OAM), DS3D_OAM_BYTES);
}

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
void SetSpriteQuad(s32 slot, s16 pa, s16 pb, s16 pc, s16 pd);

/* Returns the 3D sprite quad template for a width x height sprite among the
 * fixed OAM size classes (8 to 64 pixels per side), or NULL when the size has
 * no template.  A template is a SpriteQuadTemplate: one quad and its three OAM
 * attribute words. */
void *GetSpriteDescForSize(s32 width, s32 height);

