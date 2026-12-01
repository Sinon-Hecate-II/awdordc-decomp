/* Split from ov002_021E5D5C.c; original range 0x021E6CDC–0x021E6D04. */
#include "common.h"
extern u8 data_ov002_021f2dfc[],data_ov002_021f2e14[],data_ov002_021f2e2c[],data_ov002_021f2e34[];
void *LoadDecompressedFile(void *,s32);
extern u8 gDemoBattle[],data_ov002_021f2d94[],data_ov002_021f2da0[],data_ov002_021f2dac[],data_ov002_021f2db8[],gUnitViews[],data_ov002_021f2dc4[],data_ov002_021f2dcc[],data_ov002_021f2dd4[],data_ov002_021f2de8[],gPlayerSettings[];extern s32 gCur3DSpriteEngine;
void *GetLocalizedFileName(void *);u8 *LoadFileToBuffer(void *,s32);void *HeapAllocBlock(s32);


M2C_UNK LoadCountryBattleResources(M2C_UNK arg0);

/* Loads the battle scene's country graphics: makes "/battle" the current file
 * directory, then draws both sides' countries and builds the per-country battle
 * graphics resources for `state`. */
void LoadBattleCountryGraphics(void *state) {
    s32 SetFileDirectory(char *);
    void SetupCountryGraphics(void *);
    M2C_UNK LoadCountryBattleResources(M2C_UNK);
    extern char sBattleDirectory[];

    SetFileDirectory(sBattleDirectory);
    SetupCountryGraphics(state);
    LoadCountryBattleResources(state);
}
