#include "common.h"
#pragma thumb on
/* Return the last room-protocol error code. */
extern s32 gRoomState[]; s32 func_ov001_0216b924(void) { return gRoomState[4]; }
