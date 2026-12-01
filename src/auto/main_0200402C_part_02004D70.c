/* Split from main_0200402C.c; original range 0x02004D70–0x02004E20. */
#include "common.h"
#include "gx.h"
typedef struct { u32 a,b,c,d,e,f,g,h; } FuncCopy8;

typedef struct { u32 x, y, z; } FuncCopyV3;

/* Build the camera's look-at matrix from its eye position `eye`, up vector `up`
 * and `target` point, and load it onto the geometry engine's position matrix
 * stack when `loadToGx` is set.  The matrix goes to `mtx`, or to a local one
 * when the caller passes NULL. */
void G3X_SetCamera(s32 *eye, s32 *up, s32 *target, s32 loadToGx, s32 *mtx);

/* Queue a Z-axis rotation onto the geometry engine's current matrix: the
 * caller passes the fixed-point (20.12) sine and cosine of the angle. */
void GX_MatrixRotateZ(s32 sine, s32 cosine);

/* Copy `size` bytes of palette data to the main engine's BG palette RAM at
 * `offset`: through the GX DMA channel when one is owned and the copy is larger
 * than 28 bytes, on the CPU otherwise. */
void GX_LoadBGPltt(M2C_UNK src, s32 offset, u32 size);

/* Copy palette data to sub-engine BG palette RAM, using DMA for transfers over 28 bytes when a GX DMA channel is available. */
void GX_LoadSubBGPltt(M2C_UNK src, s32 offset, u32 size);

/* Copy palette data into main-engine OBJ palette RAM, using DMA for transfers over 28 bytes when a GX DMA channel is available. */
void GX_LoadOBJPltt(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of palette data to the sub engine's OBJ palette RAM at
 * `offset`: through the GX DMA channel when one is owned and the copy is larger
 * than 28 bytes, on the CPU otherwise. */
void GX_LoadSubOBJPltt(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of 3D-sprite OAM data from `src` into the main engine's OAM
   at `offset`: through the GX DMA channel when one is owned and the copy is
   larger than 48 bytes, on the CPU otherwise. */
void GX_LoadOAM(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of 3D-sprite OAM data from `src` into the sub engine's OAM
 * at `offset`: through the GX DMA channel when one is owned and the copy is
 * larger than 48 bytes, on the CPU otherwise. */
void GX_LoadOAMSub(M2C_UNK src, s32 offset, u32 size);

#pragma push
#pragma opt_propagation off
/* Copy `size` bytes of 3D-sprite OBJ character data from `src` into the main
 * engine's OBJ VRAM at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadOBJ(M2C_UNK src, s32 offset, u32 size);
#pragma pop
#pragma push
#pragma opt_propagation off
/* Copy `size` bytes of 3D-sprite OBJ character data into the sub engine's OBJ
 * VRAM at `offset`: through the GX DMA channel when one is owned and the copy is
 * larger than 48 bytes, on the CPU otherwise. */
void GX_LoadOBJSub(M2C_UNK src, s32 offset, u32 size);
#pragma pop

/* Copy `size` bytes of background-map data into the sub screen's BG0 map at
 * `offset`: through the GX DMA channel when one is free and the copy is larger
 * than 28 bytes, on the CPU otherwise. */
void GX_LoadBG0ScrSub(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background-map data into the main screen's BG1 map at
 * `offset`: through the GX DMA channel when one is owned and the copy is larger
 * than 28 bytes, on the CPU otherwise. */
void GX_LoadBG1Scr(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background-map data into the sub screen's BG1 map at
 * `offset`: through the GX DMA channel when one is owned and the copy is larger
 * than 28 bytes, on the CPU otherwise. */
void GX_LoadBG1ScrSub(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background-map data into the main screen's BG2 map at
 * `offset`: through the GX DMA channel when one is owned and the copy is larger
 * than 28 bytes, on the CPU otherwise. */
void GX_LoadBG2Scr(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of BG3 map data from `src` into BG3's screen area at `offset`.
 * The copy runs through the GX DMA channel when one is owned and on the CPU
 * otherwise. */
void GX_LoadBG3Scr(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background character (tile) data into the main screen's
 * BG0 character area at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadBG0Char(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background character (tile) data into the sub screen's
 * BG0 character area at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadBG0CharSub(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background character (tile) data into the main screen's
 * BG1 character area at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadBG1Char(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background character (tile) data into the sub screen's
 * BG1 character area at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadBG1CharSub(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background character (tile) data into the main screen's
 * BG2 character area at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadBG2Char(M2C_UNK src, s32 offset, u32 size);

/* Copy `size` bytes of background character (tile) data into the main screen's
 * BG3 character area at `offset`: through the GX DMA channel when one is owned
 * and the copy is larger than 48 bytes, on the CPU otherwise. */
void GX_LoadBG3Char(M2C_UNK src, s32 offset, u32 size);

/* Begins a main-engine background extended-palette load: releases the palette's
 * bank grant, records it, and stores the VRAM base and offset the load copies
 * into, chosen from the banks the release gave back. */
void GX_BeginLoadBGExtPltt(void);

/* Copy `size` bytes of extended background-palette data from `src` into the
 * main-engine BG extended palette area at `offset`.  GX_BeginLoadBGExtPltt put
 * the area's VRAM base and running offset in gGxExtPlttLoad; the copy runs
 * through the GX DMA channel when one is owned and on the CPU otherwise. */
void GX_LoadBGExtPltt(M2C_UNK src, M2C_UNK offset, M2C_UNK size);

/* End a main-engine BG extended-palette load: wait for the DMA copy to finish,
 * hand the palette's bank grant back to the VRAM allocator and clear the load
 * state (grant, VRAM base and running offset). */
void GX_EndLoadBGExtPltt(void);

/* Begin a main-engine OBJ extended-palette load: release the palette's bank
 * grant and record it, then store the VRAM base the load copies into, chosen from
 * the bank the release gave back (bank F or bank G). */
void GX_BeginLoadOBJExtPltt(void);

/* Copy `size` bytes of extended OBJ-palette data from `src` into the main-engine
 * OBJ extended palette area at `offset`.  GX_BeginLoadOBJExtPltt put the area's
 * VRAM base in gGxExtPlttLoad; the copy runs through the GX DMA channel when one
 * is owned and on the CPU otherwise. */
void GX_LoadOBJExtPltt(M2C_UNK src, M2C_UNK offset, M2C_UNK size);

/* End a main-engine OBJ extended-palette load: wait for the DMA copy to finish,
 * hand the palette's bank grant back to the VRAM allocator and clear the load
 * state (grant and VRAM base). */
void GX_EndLoadOBJExtPltt(void);

/* Begin a sub-engine background extended-palette load: release the palette's
 * bank grant and record it in the load state. */
void GX_BeginLoadBGExtPlttSub(void);

/* Copy `size` bytes of extended background-palette data from `src` into the
 * sub-engine BG extended palette area at `offset`.  The copy runs through the GX
 * DMA channel when one is owned and on the CPU otherwise. */
void GX_LoadBGExtPlttSub(M2C_UNK src, M2C_UNK offset, M2C_UNK size);

/* End a sub-engine BG extended-palette load: wait for the DMA copy to finish,
 * hand the palette's bank grant back to the VRAM allocator and clear it. */
void GX_EndLoadBGExtPlttSub(void);

/* Begin a sub-engine OBJ extended-palette load: release the palette's bank grant
 * and record it in the load state. */
void GX_BeginLoadOBJExtPlttSub(void);

/* Copy `size` bytes of extended OBJ-palette data from `src` into the sub-engine
 * OBJ extended palette area at `offset`.  The copy runs through the GX DMA
 * channel when one is owned and on the CPU otherwise. */
void GX_LoadOBJExtPlttSub(M2C_UNK src, M2C_UNK offset, M2C_UNK size);

/* End a sub-engine OBJ extended-palette load: wait for the DMA copy to finish,
 * hand the palette's bank grant back to the VRAM allocator and clear it. */
void GX_EndLoadOBJExtPlttSub(void);

void GX_BeginLoadTex(void);

/* Copy `size` bytes from `src` to the texture-bank region at byte `offset`.
   The region may span two physical banks (base2 != 0); a block that crosses the
   split is written to both, with the large head done by DMA when available. */
void LoadTextureBankBlock(M2C_UNK src, u32 offset, u32 size);

/* Finish a 3D texture-bank load: wait for the async copy on the GX DMA channel,
 * hand the texture area's VRAM bank back with the grant GX_BeginLoadTex took,
 * and clear the area's recorded base, second base, split offset and grant. */
void GX_EndLoadTex(void);

void GX_BeginLoadTexPltt(void);

/* Copy `size` bytes of texture-palette data from `src` into the main-engine 3D
 * texture palette at byte `offset`.  The palette-load begin left the area's
 * VRAM base in gGxTexLoad; the copy runs through the GX DMA channel when one is
 * owned and on the CPU otherwise. */
void GX_LoadTexPltt(M2C_UNK src, M2C_UNK offset, M2C_UNK size) {
    M2C_UNK DmaCopyAsync(M2C_UNK, M2C_UNK, s32, s32, void (*)(s32), s32);
    M2C_UNK MIi_CpuCopy32(M2C_UNK, s32, u32);
    extern s32 gGxDmaChannel;
    extern M2C_UNK gGxTexLoad;
    s32 paletteBase = M2C_FIELD(&gGxTexLoad, s32 *, GX_TEXLOAD_TEXPLTT_BASE);
    if (gGxDmaChannel != -1) {
        DmaCopyAsync(gGxDmaChannel, src, paletteBase + (s32)offset, size, 0, 0);
        return;
    }
    MIi_CpuCopy32(src, paletteBase + (s32)offset, (u32)size);
}

/* End a main-engine 3D texture-palette load: wait for the DMA copy to finish,
 * hand the palette's bank grant back to the VRAM allocator and clear the load
 * state (grant and VRAM base). */
void GX_EndLoadTexPltt(void) {
    M2C_UNK DmaWaitChannel(s32);
    M2C_UNK GX_SetBankForOBJExtPltt(M2C_UNK);
    extern s32 gGxDmaChannel;
    extern M2C_UNK gGxTexLoad;
    if (gGxDmaChannel != -1) {
        DmaWaitChannel(gGxDmaChannel);
    }
    GX_SetBankForOBJExtPltt(M2C_FIELD(&gGxTexLoad, M2C_UNK *, GX_TEXLOAD_TEXPLTT_GRANT));
    M2C_FIELD(&gGxTexLoad, M2C_UNK *, GX_TEXLOAD_TEXPLTT_GRANT) = 0;
    M2C_FIELD(&gGxTexLoad, M2C_UNK *, GX_TEXLOAD_TEXPLTT_BASE) = 0;
}

typedef u32 Block3[3];
#pragma opt_common_subs off
void GX_SendMatrix4x3(FuncCopyV3 *src, FuncCopyV3 *dst);
#pragma opt_common_subs reset
void GX_SendMatrix4x4(void *arg0, void *arg1);

#pragma scheduling off
void OS_WaitIrq(s32 arg0,u32 mask);
#pragma scheduling reset
/* Empty function (a bare `bx lr`) in the OS IRQ section, between OS_WaitIrq and
 * OSi_StopIrqCallback. No caller or table references it in this build, so its
 * purpose is not recoverable -- kept as a placeholder. */
void func_02004ed4(void);

void OSi_StopIrqCallback(s32 arg0);

/* Stop DMA channel 0: unregister its shared IRQ callback and disable its
 * interrupt request. */
void OS_StopDma0(void);

/* Stop DMA channel 1: unregister its shared IRQ callback and disable its
 * interrupt request. */
void OS_StopDma1(void);

/* Stop DMA channel 2: unregister its shared IRQ callback and disable its
 * interrupt request. */
void OS_StopDma2(void);

/* Stop DMA channel 3: unregister its shared IRQ callback and disable its
 * interrupt request. */
void OS_StopDma3(void);

/* Stop timer 0: unregister its shared IRQ callback and disable its interrupt
 * request. */
void OS_StopTimer0(void);

/* Stop timer 1: unregister its shared IRQ callback and disable its interrupt
 * request. */
void OS_StopTimer1(void);

/* Stop timer 2: unregister its shared IRQ callback and disable its interrupt
 * request. */
void OS_StopTimer2(void);

/* Stop timer 3: unregister its shared IRQ callback and disable its interrupt
 * request. */
void OS_StopTimer3(void);

/* Clear the IRQ wait queue at boot: OS_WaitIrq parks the current thread on it,
 * and an interrupt handler wakes the threads whose event bit it signalled. */
void OS_InitIrqThreadQueue(void);

