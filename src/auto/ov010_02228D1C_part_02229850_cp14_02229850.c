/* Ov010Online_IsSendQueueEmpty: independently compiled from the existing reviewed source draft. */
#include "common.h"
#include "online_link.h"
typedef struct QueueNode { struct QueueNode *next; u32 unk4; u8 kind; u8 low:4; u8 high:4; u16 value; s32 size; } QueueNode;
extern struct QueueNode *data_ov010_0222ef88;
#pragma optimization_level 2
#pragma opt_dead_code off
#pragma opt_common_subs on
#pragma opt_propagation off
#pragma opt_dead_assignments reset
s32 Ov010Online_IsSendQueueEmpty(void) {
    s32 IsOnlineSessionFlagSet(M2C_UNK);
    extern u16 gOv010OnlineSession;
    s32 result;
    u16 savedIme;
    if (IsOnlineSessionFlagSet(3) == 0) return 1;
    result = 0;
    savedIme = *(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = 0;
    if (M2C_FIELD(&gOv010OnlineSession, s32 *, ONLINE_SESSION_QUEUE) == 0) result = 1;
    (void)*(volatile u16 *)0x04000208;
    *(volatile u16 *)0x04000208 = savedIme;
    return result;
}
