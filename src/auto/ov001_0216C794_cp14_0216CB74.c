#include "common.h"
#pragma thumb on
/* Compute the low byte of the complemented CRC32 of a message. */
extern u32 data_ov001_02191ac0[]; extern u32 Ov001_Crc32Update(u32,void *,s32,s32,u32 *); u8 func_ov001_0216cb74(void *p,s32 bytes) { return (u8)(Ov001_Crc32Update(~0U,p,bytes,0,data_ov001_02191ac0)^~0U); }
