#ifndef AI_TARGET_RECORDS_H
#define AI_TARGET_RECORDS_H
#include "common.h"

/* Eight-byte target group shared by the AI's build and capture planners.
 * The last byte has not been identified; it is retained for the DS layout. */
typedef struct AiTargetGroupRecord {
    s8 score;
    u8 claimed;
    u8 propertyCount;
    u8 flags;
    u8 directCommitted;
    u8 indirectCommitted;
    u8 submarineCommitted; /* Kind 26; also included in indirectCommitted. */
    u8 unknown07;
} AiTargetGroupRecord;

/* Physical allocation size, not a verified gameplay limit. */
#define AI_TARGET_GROUP_STORAGE_COUNT 99
extern AiTargetGroupRecord gAiTargetGroups[AI_TARGET_GROUP_STORAGE_COUNT];
typedef char AiTargetGroupSizeCheck[(sizeof(AiTargetGroupRecord) == 8) ? 1 : -1];
#endif
