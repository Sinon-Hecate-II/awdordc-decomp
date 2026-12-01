/* Split from ov000_021A686C.c; original range 0x021A6940–0x021A6AC0. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Pick the property (type-2) target candidate to aim a newly built kind-14
 * unit at: among tiles whose direct and indirect threat are both below 40, the
 * one the most enemy units can reach, then the one closest to an enemy. */
s32 FindPropertyTargetCandidate(void);

s32 func_ov000_021a6940(void) {
 s32 func_ov000_021a4e08(u8,u8,s32);
 extern s32 *gCurrentMap;
 extern u8 *gAiState;
 extern M2C_UNK data_ov000_021e00ac;
 u8 *p;
 s32 i;
 register s32 base;
 u8 y;
 s32 result;
 s8 v;
 u8 x;
 s32 best;
 best=0;result=-1;p=(u8 *)&data_ov000_021e00ac;
 BuildInfluenceMap();
 i=0;
 if((s32)*gAiState>0) do {
 if(p[3]<252 && p[2]==3) {
 y=p[1];base=*gCurrentMap;x=p[0];
 v=M2C_FIELD(M2C_FIELD(base+y*2,u16 *,0x3758)+(base+x),s8 *,0x2338);
 if(best < v && func_ov000_021a4e08(x,y,23)<60){best=v;result=i;}
 }
 ++i;p+=12;
 }while(i<*gAiState);
 return result;
}

s32 func_ov000_021a6a00(void) {
 s32 func_ov000_021a4e08(u8,u8,s32);
 extern s32 *gCurrentMap;
 extern u8 *gAiState;
 extern M2C_UNK gAiTargetCandidates;
 u8 *p;
 s32 i;
 s32 result;
 s32 v;
 s32 best=126;
 p=(u8 *)&gAiTargetCandidates;
 result = best - 127;
 BuildIndirectThreatMap();
 for(i=0; i<*gAiState; ++i,p+=12) {
 if(p[3] < 252 && p[2] == 3) {
 u8 y, x;
 y=p[1]; v=*gCurrentMap; x=p[0];
 v=M2C_FIELD(M2C_FIELD(v+y*2, u16 *, 0x3758)+(v+x), s8 *, 0x2338);
 if((s32)best >= v && func_ov000_021a4e08(x, y, 23) < 40) {
 best=v; result=i;
 }
 }
 }
 return result;
}

#pragma opt_strength_reduction off
/* Choose the type-3 AI target candidate with the lowest danger score, after
 * flood-filling a kind-23 unit's range from it and rejecting it while a
 * healthy enemy kind-23 unit is on the map. */
s32 FindBestTargetCandidate(void);
#pragma opt_strength_reduction on
/* Choose the type-3 AI target candidate closest to an enemy: among the tiles
 * whose direct and indirect threat adds up to less than 40, keep the one with the
 * lowest enemy distance (the first one on a tie). */
s32 FindNearestTargetCandidate(void);

extern unsigned char *gAiState;
extern int gAiTargetCandidates;
extern int *gCurrentMap;
/* Choose the type-1 (base) AI target candidate with the lowest map grid value:
 * among the candidates where a kind-7 unit would take less than 60 damage, keep
 * the cheapest tile (the first one on a tie). */
s32 FindBaseTargetCandidate(void);

/* True when the AI target-candidate list holds an entry of the given type; the
 * wildcard AI_CANDIDATE_TYPE_ANY matches any entry. */
s32 HasAiTargetOfType(s32 type);

/* Return the index of a unit kind's representative in the AI's nine-entry
 * threat-class table, or AI_THREAT_CLASS_NONE for a kind the AI does not model. */
s32 GetUnitThreatClass(u32 kind);

/* Scale an AI damage value by how much of the unit's range it can use: indirect
   units by their attack-range window and minimum range, direct units by their
   movement range, with the AI's per-kind adjustments applied afterwards. */
s32 ScaleAiDamageByRange(s32 value,s32 kind,s32 bonus);

#pragma push
#pragma opt_strength_reduction off
s32 func_ov000_021a7084(s32 a,s32 b);
#pragma opt_propagation off
u8 func_ov000_021a72c0(u32 arg0);
#pragma opt_propagation reset
s32 func_ov000_021a7348(void);

