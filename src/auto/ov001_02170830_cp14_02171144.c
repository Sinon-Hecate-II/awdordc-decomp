#include "common.h"
#pragma thumb on
/* Allocate and zero an array through the wireless allocator callback. */
extern M2C_UNK gWhState; extern void *MemSet(void *,s32,s32); void *func_ov001_02171144(s32 n,s32 size) { s32 bytes=n*size; void *p=M2C_FIELD(&gWhState,void *(**)(s32),4)(bytes); if(p) MemSet(p,0,bytes); return p; }
