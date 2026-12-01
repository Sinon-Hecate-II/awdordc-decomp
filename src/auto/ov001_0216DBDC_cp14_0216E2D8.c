#include "common.h"
#pragma thumb on
/* Remove one queued wireless event under the interrupt lock, wrapping the four-slot ring. */
extern s32 gWhState[],gWhEventRing[]; extern u32 OS_DisableInterrupts(void); extern void OS_RestoreInterrupts(u32); s32 WhPopEvent(void) { u32 saved=OS_DisableInterrupts(); s32 r,read=gWhState[27]; if(gWhState[26]==read) r=0; else { r=gWhEventRing[read]; gWhState[27]=read+1; if(gWhState[27]>=4) gWhState[27]=0; } OS_RestoreInterrupts(saved);return r; }
