#include "common.h"
#pragma thumb on
/* Release wireless heap memory through the installed free callback. */
extern M2C_UNK gWhState; void func_ov001_02171168(void *p) { M2C_FIELD(&gWhState,void (**)(void *),12)(p); }
