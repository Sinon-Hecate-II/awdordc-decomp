/* Split from main_02003058.c; original range 0x02003058–0x020031CC. */
#include "common.h"
#include "gx.h"

extern u16 data_0212dbc2;

/* Read the geometry engine's matrix stack level into *level.  Returns -1 when
 * the stack underflowed, its state then being unreliable, 0 otherwise. */
s32 GX_GetMatrixStackLevel(s32 *level);
/* Read the geometry engine's matrix stack overflow flag into *overflow.  Returns
 * -1 when the stack underflowed, its state then being unreliable, 0 otherwise. */
s32 GX_GetMatrixStackOverflow(s32 *overflow);
void G3X_ClearFifoWords(void *arg0);

/* Give the requested banks to the main engine's OBJ area when it is built from
 * banks C and D (C takes slot 0, D slot 1) and release the banks the area no
 * longer uses.  Banks the area gives up are added to the pending release mask. */
void GX_SetBankForObjCD(s32 banks){extern M2C_UNK gVramBankState;M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_PENDING)=(M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_PENDING)|M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_OBJ_CD))&~banks;M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_OBJ_CD)=banks;switch(banks){case 0:break;case VRAM_BANK_C|VRAM_BANK_D:REG_VRAM_D_CR=VRAM_CR_MAIN_OBJ(1);REG_VRAM_C_CR=VRAM_CR_MAIN_OBJ(0);break;case VRAM_BANK_C:REG_VRAM_C_CR=VRAM_CR_MAIN_OBJ(0);break;case VRAM_BANK_D:REG_VRAM_D_CR=VRAM_CR_MAIN_OBJ(0);break;}GX_ReleaseBanks(M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_PENDING));}

/* Assign the VRAM banks one display purpose may use: record them in the
 * allocator's +0x12 slot, map the banks to the main engine's background extended
 * palette (bank C) or to the sub engine's background (banks H and I), and hand
 * the banks the purpose no longer uses back to the allocator. */
void GX_SetBankForSubBG(s32 banks){
extern M2C_UNK gVramBankState;
M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_PENDING)=(M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_PENDING)|M2C_FIELD(&gVramBankState,u16 *,0x12))&~banks;
M2C_FIELD(&gVramBankState,u16 *,0x12)=banks;
switch(banks){
case 0:break;
case VRAM_BANK_C:REG_VRAM_C_CR=VRAM_CR_MAIN_BG_PALETTE(0);break;
case VRAM_BANK_H|VRAM_BANK_I:REG_VRAM_I_CR=VRAM_CR_MAIN_BG(0);
case VRAM_BANK_H:REG_VRAM_H_CR=VRAM_CR_MAIN_BG(0);break;
}
GX_ReleaseBanks(M2C_FIELD(&gVramBankState,u16 *,VRAM_BANKS_PENDING));
}

/* Give the requested VRAM banks to the sub engine's OBJ (sprite) area: record
 * the new grant, add the banks it replaces to the pending releases, then map the
 * banks the grant can hold (bank I in the sub OBJ area, bank D in the main
 * engine's background extended palette) and hand the released banks back to the
 * allocator. */
void GX_SetBankForSubOBJ(s32 banks);

/* Give the requested bank (bank H) to the sub engine's background extended
 * palette: record the new grant and add the old one to the pending releases,
 * switch DISPCNT_SUB's background-palette bit on for bank H (off when no bank is
 * requested), then hand the released banks back to the allocator. */
void GX_SetBankForBGExtPlttSub(u32 banks);

/* Give the requested bank (bank I) to the sub engine's OBJ (sprite) extended
 * palette: record the new grant and add the old one to the pending releases,
 * switch DISPCNT_SUB's OBJ-palette bit on for bank I (off when no bank is
 * requested), then hand the released banks back to the allocator. */
void GX_SetBankForOBJExtPlttSub(u32 banks);

/* Release the VRAM bank grant of one display purpose: clear the grant word,
 * add its banks to the allocator's pending-release mask and set their control
 * registers back to the unassigned value.  Returns the banks that were held. */
s32 GX_ReleaseBankForPurpose(M2C_UNK *grant);

/* Release the main engine's background extended-palette VRAM bank: switch the
 * palette off in DISPCNT and give its bank grant back to the allocator. */
void GX_ReleaseBankForBGExtPalette(void);

/* Release the main engine's OBJ (sprite) extended-palette VRAM bank through the
 * pending-release path: switch the palette off in DISPCNT and give its bank back
 * to the allocator. */
void GX_ReleaseBankForObjExtPalette(void);

/* Release the main engine's texture VRAM bank grant and return the banks it held. */
s32 GX_ReleaseBankForTex(void);

/* Give the main engine's OBJ (sprite) extended-palette VRAM bank back to the
 * allocator through the pending-release path. */
void GX_ReleaseBankForOBJExtPltt(void);

/* Give the sub engine's background VRAM bank grant back to the allocator through
 * the pending-release path. */
void GX_ReleaseBankForSubBG(void);

/* Give the sub engine's OBJ (sprite) VRAM bank grant back to the allocator
 * through the pending-release path. */
void GX_ReleaseBankForSubOBJ(void);

/* Release the sub engine's background extended-palette VRAM bank: switch the
 * palette off in DISPCNT_SUB and give its bank back to the allocator. */
void GX_ReleaseBankForBGExtPlttSub(void);

/* Release the sub engine's OBJ (sprite) extended-palette VRAM bank: switch the
 * palette off in DISPCNT_SUB and give its bank back to the allocator. */
void GX_ReleaseBankForOBJExtPlttSub(void);

/* Release the VRAM grant kept in *grant: clear the grant and set each bank's
   control register back to 0x80, then give the banks back to the allocator. */
s32 GX_ReleaseBankGrant(M2C_UNK *grant);

/* Give the main engine's background VRAM bank grant back to the allocator
 * (the grant path resets the bank's control register). */
void GX_ReleaseBankGrantForBG(void);

/* Release the main engine's OBJ (sprite) VRAM bank grant: give the banks the
 * OBJ area held back to the allocator, resetting their control registers. */
void GX_ReleaseBankGrantForOBJ(void);

/* Release the main engine's background extended-palette VRAM bank: switch the
 * palette off in DISPCNT and give its bank grant back to the allocator. */
void GX_ReleaseBankGrantForBGExtPalette(void);

/* Release the main engine's OBJ (sprite) extended-palette VRAM bank grant:
 * switch the extended palette off in DISPCNT, then give the bank back to the
 * VRAM allocator. */
void GX_ReleaseBankGrantForObjExtPalette(void);

/* Release the main engine's texture VRAM bank grant (gVramBankGrantTex) through
 * GX_ReleaseBankGrant, which hands the banks back to the allocator. */
void GX_ReleaseBankGrantForTex(void);

/* Release the main engine's OBJ (sprite) extended-palette VRAM bank grant:
 * reset the bank's control register and hand it back to the allocator. */
void GX_ReleaseBankGrantForOBJExtPltt(void);

/* Release the 3D texture extended-palette VRAM bank grant: reset the control
 * registers of the banks it held and give them back to the allocator. */
void GX_ReleaseBankGrantForTexExtPltt(void);

/* Release the OBJ area's bank grant for the area built from banks C and D: give
 * the banks back to the allocator, resetting their control registers. */
void GX_ReleaseBankGrantForObjCD(void);

/* Release every VRAM bank on the pending-release mask (the first word of
 * gVramBankState), i.e. the banks given up by all the purposes so far, and
 * return them so the second VRAM init pass can give them back. */
s32 GX_ReleaseBankGrantForAll(void);

/* Release the sub engine's background VRAM bank grant (gVramBankGrantSubBG)
 * through GX_ReleaseBankGrant, which hands the banks back to the allocator. */
void GX_ReleaseBankGrantForSubBG(void);

/* Release the sub engine's OBJ (sprite) VRAM bank grant (gVramBankGrantSubOBJ)
 * through GX_ReleaseBankGrant, which hands the banks back to the allocator. */
void GX_ReleaseBankGrantForSubOBJ(void);

/* Release the sub engine's background extended-palette VRAM bank: switch the
 * palette off in DISPCNT_SUB and give its bank back to the allocator. */
void GX_ReleaseBankGrantForBGExtPlttSub(void);

/* Release the sub engine's OBJ (sprite) extended-palette VRAM bank: switch the
 * palette off in DISPCNT_SUB and give its bank back to the allocator. */
void GX_ReleaseBankGrantForOBJExtPlttSub(void);

/* Address of BG0's map data in the main engine's background VRAM: the display's
 * VRAM bank plus BG0's screen base block (in 2 KiB units). */
s32 GX_GetBG0ScrPtr(void);

/* Address of BG0's map data in the sub engine's background VRAM: the sub
 * engine's VRAM base plus BG0's screen base block (in 2 KiB units). */
s32 GX_GetBG0ScrPtrSub(void);

/* Address of BG1's map data in the main engine's background VRAM: the display's
 * VRAM base (DISPCNT bits 27..29) plus BG1's screen base block. */
s32 GX_GetBG1ScrPtr(void);

/* Address of BG1's map data in the sub engine's background VRAM: the sub
 * engine's VRAM base plus BG1's screen base block. */
s32 GX_GetBG1ScrPtrSub(void);

/* Address of BG2's map data in the main engine's background VRAM: the display's
 * VRAM base plus BG2's screen base block.  In mode 5 a direct-layout (linear)
 * BG2 maps its 16 KiB blocks from the start of VRAM instead.  Modes 0..4 use the
 * screen base block; mode 6 has no map. */
s32 GX_GetBG2ScrPtr(void);

/* Address of BG3's map data in the main engine's background VRAM: the display's
 * VRAM base plus BG3's screen base block.  In the bitmap modes a direct-layout
 * (linear) BG3 maps its 16 KiB blocks from the start of VRAM instead.  Returns 0
 * in mode 6, where BG3 has no map. */
s32 GX_GetBG3ScrPtr(void);

/* Return the main-engine BG0 character base address: the display's background
 * VRAM bank plus BG0's character base block (in 16 KiB units). */
s32 GX_GetBG0CharPtr(void);

/* Address of BG0's character data in the sub engine's background VRAM: the sub
 * engine's VRAM base plus BG0's character base block. */
s32 GX_GetBG0CharPtrSub(void);

/* Return the main-engine BG1 character base address: the display's background
 * VRAM bank plus BG1's character base block (in 16 KiB units). */
s32 GX_GetBG1CharPtr(void);

/* Address of BG1's character data in the sub engine's background VRAM: the sub
 * engine's VRAM base plus BG1's character base block (in 16 KiB units). */
s32 GX_GetBG1CharPtrSub(void);

/* Return the main-engine BG2 character/bitmap base address.  BG2 is a character
 * background in modes 0..4; from mode 5 on it uses its bitmap unless BG2CNT bit 7
 * makes it map VRAM directly, in which case it has no character base and this
 * returns zero. */
s32 GX_GetBG2CharPtr(void);

/* Return the main-engine BG3 character/bitmap base address, or zero when BG3 is unavailable in the current display mode. */
s32 GX_GetBG3CharPtr(void);

/* Fill a blend-state record for plain alpha blending: BLDCNT (the target-plane
 * masks and the alpha effect bit) and BLDALPHA (the two blend coefficients). */
void GX_SetAlphaBlend(s32 *record, s32 targetA, s32 targetB, s32 eva, s32 evb);

/* Set a screen's brightness blend on its blend-control registers: `targets` are
 * the BLDCNT layer target bits, and a positive `brightness` lightens the screen
 * (BLDY) while a negative one darkens it by its absolute value. */
void GX_SetBlendControl(void *regs, s32 targets, s32 brightness);

/* Write a blend-state record: BLDCNT (the two target-plane masks and the effect
 * bits, which pick the decrease effect when the blend level is negative, with the
 * level's magnitude in BLDY) and BLDALPHA (the two coefficients). */
void GX_SetBlendState(void *record, s32 targetA, s32 targetB, s32 eva, s32 evb, s32 level);

/* Set the BLDY blend level and pick the BLDCNT effect from the level's sign: a
 * negative level darkens, a positive one brightens.  The target-plane bits of
 * BLDCNT are preserved. */
void GX_SetBlendY(void *blendCnt, s32 level);

/* Queue a load of the 4x4 matrix at `matrix` onto the geometry engine's matrix
 * stack: send the LOAD_4x4 command, then the matrix's 16 words through the FIFO. */
void GX_LoadMatrix4x4(s32 matrix);

/* Queue the 4x3 position matrix at `matrix` (12 fixed-point words) for loading
 * onto the geometry engine's matrix stack. */
void GX_LoadMatrix4x3(void *matrix);

/* Queue a 4x4 matrix multiply on the geometry engine's current matrix: send
 * the MULT_4x4 command, then the matrix's 16 words through the FIFO. */
void GX_MultMatrix4x4(void *matrix);

/* Queue a 4x3 matrix multiply on the geometry engine's current matrix: send
 * the MULT_4x3 command, then the matrix's 12 words through the FIFO. */
void GX_MultMatrix4x3(void *matrix);

/* Initialize the geometry engine, matrix stacks, render state and lookup tables. */
void G3X_Init(void);

void G3X_ResetMatrixStack(void);
/* NitroSDK G3X_Reset: wait for the geometry engine, clear its stack error and
 * the display's overflow/underflow flags, reset the matrix stacks and put the
 * polygon and texture registers back to their defaults. */
void G3X_Reset(void);

/* Clear the geometry engine's command FIFO: zero the FIFO's words, then wait for
 * the engine to drain what is left (GXSTAT's geometry-busy flag). */
void G3X_ClearFifo(void);


/* Reset the geometry engine's matrix stacks after an overflow: wait until the
 * stack is idle, read its level and its overflow flag, then pop the recorded
 * levels on the projection and position stacks, leaving identity matrices. */
void GX_RestoreMatrixStack(void);


/* Per-frame reset of the geometry engine's matrix stacks: wait until the stack is
 * idle, read its level and its overflow flag, then pop the recorded levels on the
 * projection and position stacks, leaving identity matrices. */
void G3X_ResetMatrixStack(void);


/* Switch the 3D engine's fog on or off. When it is on, set the fog offset and
 * DISP3DCNT's fog fields (blend mode, density and enable bit); when it is off,
 * clear the fog bits. */
void GX_SetFog(s32 enable, s32 fogBlend, s32 fogDensity, s32 fogOffset);

/* Copy 32 16-bit toon-table entries (0x40 bytes) from `table` into the geometry
 * engine's toon table. */
void GX_LoadToonTable(M2C_UNK table);

/* Set what the 3D engine clears the rear buffer to: the background colour with
 * its alpha and polygon id packed into CLEAR_COLOR (and the fog-enable bit when
 * `fogEnable` is set), plus the depth written to the buffer. */
void GX_SetClearColor(s32 color, s32 alpha, s16 depth, s32 polygonId, s32 fogEnable);

/* Zero the geometry engine's lookup tables at start-up: the edge-colour table,
   the fog and toon tables, and the 32-entry shininess table.  The bulk fills go
   through the GX DMA channel when one is set up and through the CPU otherwise. */
void G3X_InitTable(void);

/* Write the main engine's packed BG0 scroll offset: the low half is the
 * horizontal offset, the high half the vertical one. */
void GX_SetBG0Scroll(s32 offset);

/* Builds the orthographic projection matrix for the given top/bottom, left/right
 * and near/far bounds, scaled by the 12.12 factor `scale`, and, when `load` is
 * set, loads it into the geometry engine's projection matrix stack (matrix mode
 * 0).  A NULL `matrix` uses a scratch buffer. */
void GX_SetOrthoProjection(s32 top,s32 bottom,s32 left,s32 right,s32 near,s32 far,s32 scale,s32 load,s32 *matrix);

