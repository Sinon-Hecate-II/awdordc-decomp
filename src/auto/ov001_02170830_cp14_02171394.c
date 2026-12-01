#include "common.h"
#pragma thumb on
/* Copy the 232-byte shared link-match setup to the caller. */
extern u8 gOv001LinkMatchSetup[]; extern void MemCopy(void *,const void *,s32); s32 Ov001_CopyLinkMatchSetup(void *dest) { MemCopy(dest,gOv001LinkMatchSetup,0xe8); return 1; }
