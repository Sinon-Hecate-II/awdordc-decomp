#include "common.h"
#pragma thumb on
/* Build the wireless status report and call the installed status callback. */
extern M2C_UNK gWhState; extern s32 func_ov001_0217135c(s32 *); void func_ov001_021713a8(void) { s32 report[3]; func_ov001_0217135c(report); M2C_FIELD(&gWhState,void (**)(s32 *),0x7c)(report); }
