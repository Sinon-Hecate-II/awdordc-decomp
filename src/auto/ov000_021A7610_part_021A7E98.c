/* Split from ov000_021A7610.c; original range 0x021A7E98–0x021A7F1C. */
#include "common.h"
#include "ov000_ai.h"
#include "battle_map.h"
#include "ov000_unit_entry.h"
#include "ov000_unit_entry.h"
#pragma optimization_level 0
static inline s32 AiWeightedCount(s32 value,s32 kind) { extern u16 gAiFriendlyKindHealth[]; return gAiFriendlyKindHealth[kind]*value; }
#pragma optimization_level reset
#pragma optimization_level 0
static inline s32 AiProduct(s32 factor, s32 value) { return factor * value; }
#pragma optimization_level reset
#pragma optimization_level 0
static inline s32 AiScale(s32 value,s32 kind) {
 extern u16 gAiFriendlyKindHealth[];
 s32 ScaleAiDamageByRange(s32,s32,s32);
 value=AiProduct(gAiFriendlyKindHealth[kind],value);
 return ScaleAiDamageByRange(value,kind,0);
}
#pragma optimization_level reset
#pragma push
#pragma optimization_level 0
static inline s32 AiBoundMin(s32 a,s32 b) { if(a<b)return a;return b; }
static inline s32 AiPointDistance(s32 x,s32 y,s32 x2,s32 y2) {
s32 d=0;
s32 dx=x2-x,dy=y2-y;
if(dx<=0)dx=x-x2;
if(dy<=0)dy=y-y2;
d+=dx;d+=dy;
return d;
}
#pragma pop
typedef struct { s32 money; s32 unk4; s32 income; u8 pad[128]; } AiPlayer;

void RecountAiUnitKindHealth(void);

/* Whether the AI should build a Carrier (unit kind 21): the player must be able
 * to afford one while a funds shortfall is being reserved, the kind must be
 * buildable this turn and the player must not already have one.  When it should,
 * the nearest target candidate is returned, otherwise -1. */
s32 FindCarrierTargetCandidate(s32 reserveFunds) {
    s32 GetUnitBuildCost(u16, M2C_UNK);
    s32 FindNearestTargetCandidate();
    s32 func_ov000_021a72c0(M2C_UNK);
    s32 CountPlayerUnitsOfKindTotal(M2C_UNK);
    extern void **gCurrentMap;
    register void *map;
    u16 player;

    if (reserveFunds) {
        map = *gCurrentMap;
        player = M2C_FIELD(map, u16 *, MAP_CURRENT_PLAYER);
        if ((s32) (GetUnitBuildCost(player, UNIT_KIND_CARRIER) * 0xA) > M2C_FIELD(((player * MAP_PLAYER_STRIDE) + map), s32 *, PLAYER_FUNDS_OFF)) {
            return -1;
        }
    }
    if (func_ov000_021a72c0(UNIT_KIND_CARRIER) == 0) {
        return -1;
    }
    if (CountPlayerUnitsOfKindTotal(UNIT_KIND_CARRIER) != 0) {
        return -1;
    }
    return FindNearestTargetCandidate();
}

s32 SelectScoredUnitForTarget(s32 arg0);

/* Picks the best affordable unit kind to build against one AI target candidate:
 * scans the per-kind scores, rejects unaffordable kinds, then retries once with
 * the affordable half of the army's income; on success records the kind in
 * gAiCommand and returns the candidate index, otherwise -1. */
s32 SelectUnitForTargetCandidate(s32 candidateIndex);
void func_ov000_021a7610(void);

#pragma push
#pragma opt_strength_reduction off
void ScoreUnitKindsForTargetCandidate(s32 index);
#pragma pop
