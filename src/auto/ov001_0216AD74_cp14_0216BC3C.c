#include "common.h"
#pragma thumb on
/* Change the pending room request type and invoke the registered callback when it changes; -1 clears it. */
extern s32 gWhNetConfig[]; extern s32 Ov001_InvokeRoomCallback(s32); s32 Ov001_SetRoomRequestType(s32 request) { if(request==-1) { gWhNetConfig[1]=request; return 0; } if(gWhNetConfig[1]!=request) { gWhNetConfig[1]=request; return Ov001_InvokeRoomCallback(request); } return 0; }
