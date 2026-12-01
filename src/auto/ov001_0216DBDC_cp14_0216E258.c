#include "common.h"
#pragma thumb on
/* Allocate a positive-sized wireless buffer under the cleanup mutex. */
extern M2C_UNK gWhCleanupMutex,gWhState; extern void LockMutex(void *),UnlockMutex(void *); void *func_ov001_0216e258(s32 unused,s32 bytes) { if(bytes>0) { void *p; LockMutex(&gWhCleanupMutex); p=M2C_FIELD(&gWhState,void *(**)(s32),4)(bytes); UnlockMutex(&gWhCleanupMutex); return p; } return 0; }
