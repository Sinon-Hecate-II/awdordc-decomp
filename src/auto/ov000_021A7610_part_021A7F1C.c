/* Split from ov000_021A7610.c; original range 0x021A7F1C–0x021A8438. */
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

s32 SelectScoredUnitForTarget(s32 arg0) {
s32 FindAiTargetOfType(s32);s32 EvaluateCaptureTargetCandidate(void);s32 IsFootUnitKind(u8);s32 GetUnitAttackClass(u8);
s32 IsUnitKindRatioSatisfied(s32,s32);s32 FindAiTargetCandidate(u8);s32 IsGroupUnitRatioOk(s8,s32);
void ResetRejectedAiTargetCandidates(void);s32 func_ov000_021a4e08(u32,u32,s32);s32 GetUnitBuildCost(u16,s32);
s32 CanReservePurchaseFunds(s32);s32 CountPlayerUnitsOfKindNotInAiState(s32,s32);
extern u8 gUnitKindInfo[],gUnitKindStats[],gUnitKindTargetClass[],gAiTargetCandidates[],gAiCommand[];
extern u32 gUnitKindScores[];extern void **gCurrentMap;extern u8 *gAiState;
s32 mode,flag,low,best,i,index,other,cost,limit;u8 chosen;u32 score,v; s32 shortfall;u8 *attr,*entry,*map,*state;u16 price,player;
if(FindAiTargetOfType(4)==-1)return -1;
mode=EvaluateCaptureTargetCandidate();flag=mode&256;
retry:
low=(u8)mode;best=0;score=0;limit=low-1;
for(i=1,attr=gUnitKindInfo;i<27;i++,attr+=112){
if(score>=gUnitKindScores[i])continue;
if(flag){
if(IsFootUnitKind((u8)i)){if(limit<5)goto regular;}else goto regular;goto next;
}else if(low && (attr[19]&7)){
if(!GetUnitAttackClass((u8)i) && !IsFootUnitKind((u8)i) && i!=6)continue;
if(i==10 || i==26)continue;
if(IsFootUnitKind((u8)i) && limit>=5)continue;
v=gUnitKindScores[i];
if(score<=v>>1){best=i;score=v>>1;}
continue;
}
regular:
if(GetUnitAttackClass((u8)i)==1 && (attr[19]&7) && IsUnitKindRatioSatisfied(mode,i)==1)continue;
score=gUnitKindScores[i];best=i;
next:;
}
if(!best)return -1;
attr=gUnitKindStats+best*112;chosen=best;
again:
index=FindAiTargetCandidate(gUnitKindTargetClass[best]);
if(index==-1)goto reject;
if((attr[19]&7) && GetUnitAttackClass(chosen)==1){
entry=gAiTargetCandidates+index*12;
if(IsGroupUnitRatioOk((s8)entry[4],best)){entry[3]=254;goto again;}
ResetRejectedAiTargetCandidates();
}else if((u8)(gUnitKindTargetClass[best]+254)<=1){
entry=gAiTargetCandidates+index*12;
if(func_ov000_021a4e08(entry[0],entry[1],best)>=90){entry[3]=255;goto again;}
ResetRejectedAiTargetCandidates();
}
cost=GetUnitBuildCost(*(u16 *)((u8 *)*gCurrentMap+0x52a4),best)*10;
map=*gCurrentMap;price=(u16)cost;
if(((AiPlayer *)(map+0x67a4)+*(u16 *)(map+0x52a4))->money<price){
if(arg0==1 && CanReservePurchaseFunds(price)==1){
map=*gCurrentMap;state=gAiState;
*(s32 *)(state+20)=price-(((AiPlayer *)(map+0x67a4)+*(u16 *)(map+0x52a4))->income-*(s32 *)(state+16));
}
goto reject;
}
if(CountPlayerUnitsOfKindNotInAiState(best,5)){
other=FindCarrierTargetCandidate((u8)(*(s32 *)(gAiState+20)!=0));
if(other!=-1){
if(!*(s32 *)(gAiState+20)){
map=*gCurrentMap;player=*(u16 *)(map+0x52a4);
if(GetUnitBuildCost(player,21)*10>((AiPlayer *)(map+0x67a4)+player)->money){
if(arg0==1 && CanReservePurchaseFunds(GetUnitBuildCost(*(u16 *)((u8 *)*gCurrentMap+0x52a4),21)*10)==1){
map=*gCurrentMap;state=gAiState;player=*(u16 *)(map+0x52a4);
*(s32 *)(state+20)=GetUnitBuildCost(player,21)*10-(((AiPlayer *)(map+0x67a4)+player)->income-*(s32 *)(state+16));goto retry;
}
goto reserve;
}}
gAiCommand[6]=21;return other;
}}
reserve:
shortfall=*(s32 *)(gAiState+20);
if(shortfall && gAiState[5]){
gAiState[5]--;
if(CountPlayerUnitsOfKindNotInAiState(best,5)){
map=*gCurrentMap;
if(price>((AiPlayer *)(map+0x67a4)+*(u16 *)(map+0x52a4))->money-*(s32 *)(gAiState+20))goto reject;
}
gAiState[5]=0;
}else{
map=*gCurrentMap;
if(price>((AiPlayer *)(map+0x67a4)+*(u16 *)(map+0x52a4))->money-shortfall)goto reject;
}
gAiCommand[6]=best;return index;
reject:
gUnitKindScores[best]=0;ResetRejectedAiTargetCandidates();goto retry;
}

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
