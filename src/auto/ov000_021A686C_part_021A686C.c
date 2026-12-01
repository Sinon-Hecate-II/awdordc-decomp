/* Split from ov000_021A686C.c; original range 0x021A686C–0x021A6940. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Pick the property (type-2) target candidate to aim a newly built kind-14
 * unit at: among tiles whose direct and indirect threat are both below 40, the
 * one the most enemy units can reach, then the one closest to an enemy. */
s32 FindPropertyTargetCandidate(void) {
 extern s32 *gCurrentMap;
 extern u8 *gAiState;
 extern M2C_UNK gAiTargetCandidates;
 u8 *p; s32 i,reach,bestdistance,result;
 reach=0;i=0;bestdistance=32767;result=-1;p=(u8 *)&gAiTargetCandidates;
 for(;i<*gAiState;i++,p+=AI_CANDIDATE_STRIDE) {
 if(p[AI_CANDIDATE_STATUS]<AI_CANDIDATE_REJECTED && p[AI_CANDIDATE_TYPE]==2) {
 s32 base=*gCurrentMap;
 s32 off=base+p[AI_CANDIDATE_X];
 off+=M2C_FIELD(base+p[AI_CANDIDATE_Y]*2,u16 *,MAP_ROW_OFFSETS);
 if(M2C_FIELD(off,u8 *,MAP_CELL_THREAT_DIRECT)<40 && M2C_FIELD(off,u8 *,MAP_CELL_THREAT_INDIRECT)<40) {
 u8 enemies=p[AI_PROPERTY_CANDIDATE_ENEMY_COUNT];
 if(reach<=enemies && (reach!=enemies || bestdistance>=p[AI_PROPERTY_CANDIDATE_ENEMY_DISTANCE])) {bestdistance=p[AI_PROPERTY_CANDIDATE_ENEMY_DISTANCE];reach=enemies;result=i;}
 }
 }
 }
 return result;
}

s32 func_ov000_021a6940(void);

s32 func_ov000_021a6a00(void);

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

