#include "common.h"
#pragma thumb off
/* Return the selected VRAM banks to the available mask and release them. */
extern u16 gVramBankState[];extern void GX_ReleaseBanks(u32);void func_02003104(u32 banks) {gVramBankState[0]|=banks; GX_ReleaseBanks(banks); }
