#include "common.h"
#pragma thumb on
/* Read the wireless state word at offset 0x2c; its specific meaning remains under review. */
extern s32 gWhState[]; s32 func_ov001_0216e24c(void) { return gWhState[11]; }
