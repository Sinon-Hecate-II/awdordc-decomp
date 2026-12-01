#include "common.h"
#pragma thumb on
/* Finish the wireless task and publish its result and state. */
extern s32 gWhState[],gWhPacketInfo[]; extern s32 func_ov001_0216f3a8(void); extern void func_ov001_0216e56c(void),func_ov001_021713a8(void); void func_ov001_0216f78c(void) { s32 result=func_ov001_0216f3a8(); gWhState[30]=result;func_ov001_0216e56c();if(result==1)gWhState[14]=6;else gWhState[14]=7;gWhPacketInfo[3]=-1;func_ov001_021713a8(); }
