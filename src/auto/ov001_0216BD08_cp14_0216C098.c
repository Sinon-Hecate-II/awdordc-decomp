#include "common.h"
#pragma thumb on
/* Scramble and compare a wireless token, then check its sequence number. */
extern char gBuiltinWifiKey[]; extern s32 Ov001StringLength(const char *); extern void Ov001_ScrambleToken(void *,s32,const char *,s32);extern s32 Ov001CompareBytes(const void *,const void *,s32);extern u16 Ov001SwapEndian16(u16); s32 func_ov001_0216c098(u16 *a,u16 *b) { s32 result=0; s32 len=Ov001StringLength(gBuiltinWifiKey); Ov001_ScrambleToken(b,8,gBuiltinWifiKey,len);if(Ov001CompareBytes(a,b,6)!=0)result--;else {s32 x=Ov001SwapEndian16(a[3]);if(x+1!=Ov001SwapEndian16(b[3]))result-=2;}return result; }
