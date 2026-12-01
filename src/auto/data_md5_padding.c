/* MD5 padding starts with a set high bit, followed by three alignment bytes. */
#include "common.h"
u8 gMD5PaddingStart[4] = {0x80, 0, 0, 0};
