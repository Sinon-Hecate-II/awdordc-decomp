/* Split from main_02002060.c; original range 0x02002060–0x020021C0. */
#include "common.h"
#include "gx.h"
#include "hw_div.h"

/* Start the ARM9 hardware divider on the fixed-point quotient
 * (numeratorHigh << 32) / denominator that the matrix code reads back through
 * Div_GetResultRounded: select the 64-bit numerator mode, load the numerator
 * (low word 0, high word numeratorHigh), the denominator, and clear the
 * unused second denominator word. */
void Div_Start64By32(s32 numeratorHigh, s32 denominator) {
    M2C_FIELD((void *)DIV_REG_BASE, s16 *, 0) = DIV_CNT_64BIT;
    M2C_FIELD((void *)DIV_REG_BASE, s32 *, DIV_NUMER_LOW) = 0;
    M2C_FIELD((void *)DIV_REG_BASE, s32 *, DIV_NUMER_HIGH) = numeratorHigh;
    M2C_FIELD((void *)DIV_REG_BASE, s32 *, DIV_DENOM_LOW) = denominator;
    M2C_FIELD((void *)DIV_REG_BASE, s32 *, DIV_DENOM_HIGH) = 0;
}

/* Signed 32-bit quotient from the ARM9's hardware divider. */
s32 HardwareDivide(s32 numerator, s32 denominator) {
    REG_DIVCNT = 0;
    REG_DIV_NUMER = numerator;
    REG_DIV_DENOM = (u32)denominator;
    while (REG_DIVCNT & DIVCNT_BUSY) {}
    return REG_DIV_RESULT;
}

/* Signed 32-bit remainder from the ARM9's hardware divider. */
s32 HardwareDivideRemainder(s32 numerator, s32 denominator) {
    REG_DIVCNT = 0;
    REG_DIV_NUMER = numerator;
    REG_DIV_DENOM = (u32)denominator;
    while (REG_DIVCNT & DIVCNT_BUSY) {}
    return REG_DIVREM_RESULT;
}

/* Dot product of two 20.12 fixed-point 3-vectors, rounded back to 20.12. */
s32 Vec3DotProduct(s32 *a, s32 *b) {
    return ((s64)a[0] * b[0] + (s64)a[1] * b[1] + (s64)a[2] * b[2] + 0x800) >> 12;
}

/* Cross product of two 12-bit fixed-point 3-vectors, rounded back to 12-bit
 * fixed point. */
void Vec3CrossProduct(s32 *a, s32 *b, s32 *out) {
    s32 x = ((s64) a[1] * b[2] - (s64) a[2] * b[1] + 0x800) >> 12;
    s32 y = ((s64) a[2] * b[0] - (s64) a[0] * b[2] + 0x800) >> 12;
    s32 z = ((s64) a[0] * b[1] - (s64) a[1] * b[0] + 0x800) >> 12;
    out[0] = x; out[1] = y; out[2] = z;
}

typedef volatile unsigned int vu32;
void Vec3Normalize(s32 *a, s32 *b);

/* Empty function (a bare `bx lr`) called from the system/display init paths --
 * after GX_SetVBlankIrq(0) in Ov001_InitCore and after InitTimerQueue in the
 * graphics init func_020e4378. It does nothing in this build; purpose not
 * recoverable -- kept as a placeholder. */
void func_020022d8(void);

/* Initializes the DS display: powers the engines on, resets the VRAM bank
 * allocator, takes a 3D/GX resource id, clears the display control and status,
 * loads the initial main/sub display register blocks (or clears them when none
 * is installed, gGxInitTables+4 == -1) and sets both engines' BG2/BG3 affine
 * matrices to identity (0x100 = 1.0 in 8.8 fixed point). */
void GX_InitDisplay(void);

/* Enable or disable the H-blank interrupt (DISPSTAT bit 4); return the bit's
 * previous state. */
s32 GX_SetHBlankIrq(s32 enable);

/* Enable (enable != 0) or disable the VBlank interrupt and return whether it was
 * enabled before the call. */
s32 GX_SetVBlankIrq(s32 enable);

/* Save the main display's 2D mode, turn that mode off in DISPCNT and mark the
 * display as configured off. */
void GX_TurnOffDisplay(void);

/* Turn the main display on: mark it configured, then put the saved display mode
 * back into DISPCNT, or the normal graphics mode when none was saved. */
void GX_TurnOnDisplay(void);

/* Set the main display's mode: rewrite DISPCNT's video-mode and BG0-enable bits
 * from videoMode/bg0Enable and its display-mode bits from displayMode, keeping
 * the rest.  The mode is forced off while the display is off, and the display-on
 * flag follows it down when the mode becomes 0. */
void GX_ConfigureDisplay(u32 displayMode, u32 videoMode, u32 bg0Enable);

/* Set the sub screen's background mode (the low three bits of DISPCNT_SUB). */
void GX_SetSubBgMode(s32 bgMode);

/* Write master brightness `level` to the master-brightness register of a display
 * engine: 0 switches the effect off, a positive level brightens towards white
 * and a negative one dims towards black, by its magnitude. */
void GX_SetMasterBrightness(s16 *reg, s32 level);

/* Reset the VRAM bank allocator: clear every bank-assignment field of
 * gVramBankState and put the hardware bank control registers (VRAM A..I at
 * 0x04000240) back to 0x00. */
void GX_ResetBankState(void);

/* Releases every VRAM bank selected in the VRAM_BANK_* mask: the bank's control
 * register goes back to 0x80, the unassigned value. */
void GX_ReleaseBanks(s32 banks);

/* Assigns the requested VRAM banks to the main engine's background, each bank
 * of a run getting the next 32 KiB offset; releases the banks the background
 * no longer uses and records the new assignment. */
void GX_SetBankForBG(s32 banks);

/* Assign the requested banks to the main engine's OBJ (sprite) area: each bank
 * of a run gets the next 32 KiB offset, the banks the sprites no longer use are
 * released and the new assignment is recorded. */
void GX_SetBankForOBJ(s32 banks);

void GX_SetBankForBGExtPalette(s32 mode);

/* Give the requested banks to the main engine's OBJ (sprite) extended palette:
 * each bank of the run is mapped into the palette area and DISPCNT's OBJ
 * extended-palette bit is switched on (off when no banks are requested); the
 * banks the palette no longer uses are released. */
void GX_SetBankForObjExtPalette(u32 banks);

/* Assign the requested VRAM banks to the 3D texture area: each bank of a run
   gets the next 32 KiB slot, 3D is switched on, and the banks the textures no
   longer use are released. */
void GX_SetBankForTex(s32 banks);

/* Assign the requested VRAM banks to the extended palette of the main engine's
 * OBJ (sprite) characters: a run gets the next 16 KiB slot of banks E/F/G, the
 * banks the palette no longer uses are released and the new assignment is
 * recorded. */
void GX_SetBankForOBJExtPltt(s32 banks);

/* Assign VRAM banks A/B/C/D to the 3D texture extended palette: a two-bank run
 * takes the top two palette slots, a single bank the last one, the palette is
 * switched on and the banks it no longer uses are released. */
void GX_SetBankForTexExtPltt(u32 banks);

