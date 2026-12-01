#include "common.h"
#pragma thumb on
/* Store the room-protocol error code in its shared state. */
extern u32 gRoomState[]; void Ov001_SetRoomError(s32 error) { gRoomState[4]=error; }
