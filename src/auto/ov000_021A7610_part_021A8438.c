/* Split from ov000_021A7610.c; original range 0x021A8438–0x021A860C. */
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
s32 FindCarrierTargetCandidate(s32 reserveFunds);

s32 SelectScoredUnitForTarget(s32 arg0);

/* Picks the best affordable unit kind to build against one AI target candidate:
 * scans the per-kind scores, rejects unaffordable kinds, then retries once with
 * the affordable half of the army's income; on success records the kind in
 * gAiCommand and returns the candidate index, otherwise -1. */
s32 SelectUnitForTargetCandidate(s32 candidateIndex) {
 extern u8 gAiTargetCandidates[],gUnitKindInfo[],gUnitKindTargetClass[],gUnitKindStats[],gAiCommand[];
 extern u8 *gAiCommandState; extern u32 gUnitKindScores[];extern void **gCurrentMap;
 s32 GetUnitAttackClass(u8);s32 GetUnitBuildCost(u16,s32);s32 func_ov000_021a4e08(u32,u32,s32);
 u8 *candidate=gAiTargetCandidates+candidateIndex*12;
 u32 bestScore; s32 retried=0; s32 bestKind,kind;u8 *kindInfo;u8 *map;AiPlayer *player;s32 buildCost;u32 indirect;s32 cost,money,offset;
 if(candidate[2]==3 && (((u32)(*(u16 *)(gAiCommandState+10)<<29)>>29)&2))return -1;
 for(;;) {
 bestKind=0;bestScore=0;
 for(kind=1,kindInfo=gUnitKindInfo;kind<27;kind++,kindInfo+=112) {
 if(bestScore<gUnitKindScores[kind]) {
 if(GetUnitAttackClass((u8)kind)==1 && (kindInfo[19]&7))continue;
 bestScore=gUnitKindScores[kind];bestKind=kind;
 }}
 if(bestKind==0)return -1;
 if(candidate[2]!=gUnitKindTargetClass[bestKind])goto reject;
 cost=GetUnitBuildCost(*(u16 *)((u8 *)*gCurrentMap+MAP_CURRENT_PLAYER),bestKind)*10;
 buildCost=(u16)cost;map=*gCurrentMap;player=(AiPlayer *)(map+MAP_PLAYER_STATES)+*(u16 *)(map+MAP_CURRENT_PLAYER);
 money=player->money;
 if(money<buildCost)goto reject;
 if(!retried || (indirect=gUnitKindStats[bestKind*112+19]&16)!=0) {
 if(func_ov000_021a4e08(candidate[0],candidate[1],bestKind)<70)goto accept;
 if(gUnitKindStats[bestKind*112+19]&16)goto reject;
 if(bestKind==22)goto reject;
 retried=1;continue;
 } else {
 if(indirect!=0)goto reject;
 if(buildCost>(player->income>>1) && buildCost>(money>>1))goto reject;
 }
 accept:gAiCommand[AI_COMMAND_UNIT]=bestKind;return candidateIndex;
 reject:gUnitKindScores[bestKind]=0;
 }
}
void func_ov000_021a7610(void);

#pragma push
#pragma opt_strength_reduction off
void ScoreUnitKindsForTargetCandidate(s32 index);
#pragma pop
