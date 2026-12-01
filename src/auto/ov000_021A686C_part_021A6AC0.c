/* Split from ov000_021A686C.c; original range 0x021A6AC0–0x021A7084. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Pick the property (type-2) target candidate to aim a newly built kind-14
 * unit at: among tiles whose direct and indirect threat are both below 40, the
 * one the most enemy units can reach, then the one closest to an enemy. */
s32 FindPropertyTargetCandidate(void);

s32 func_ov000_021a6940(void);

s32 func_ov000_021a6a00(void);

#pragma opt_strength_reduction off
/* Choose the type-3 AI target candidate with the lowest danger score, after
 * flood-filling a kind-23 unit's range from it and rejecting it while a
 * healthy enemy kind-23 unit is on the map. */
s32 FindBestTargetCandidate(void) {
  void FloodFillUnitRange(s32,s32,s32,s32,s32);
  void BuildRangeThreatMap(void);
  s32 IsUnitOnCurrentTeam(s32);
  extern s32 *gCurrentMap;
  extern u8 *gAiState;
  extern M2C_UNK gAiTargetCandidates;
  extern u8 gUnitKindStats[];
  u8 *p;
  s32 base;
  u8 *unit;
  s32 i;
  s32 v;
  s32 best;
  s32 result;
  s32 id;
  s32 row;
  s32 col;
  best=126;
  result=-1;
  p=(u8 *)&gAiTargetCandidates;
  BuildRangeThreatMap();
  i=0;
  if((s32)*gAiState>0) do {
  if(p[AI_CANDIDATE_STATUS]<AI_CANDIDATE_REJECTED && p[AI_CANDIDATE_TYPE]==3) {
  col=p[AI_CANDIDATE_X];base=*gCurrentMap;row=p[AI_CANDIDATE_Y];
  v=M2C_FIELD(M2C_FIELD(base+row*2,u16 *,MAP_ROW_OFFSETS)+(base+col),s8 *,MAP_CELL_SCORE);
  if(best>=v) {
  FloodFillUnitRange(col,row,23,gUnitKindStats[23*UNIT_KIND_STATS_SIZE+UNIT_KIND_STATS_MOVE]+1,0x20);
  base=*gCurrentMap;
  for(row=0;row<M2C_FIELD(base,u16 *,MAP_HEIGHT);row++) {
  for(col=0;col<M2C_FIELD(base,u16 *,MAP_WIDTH);col++,base=*gCurrentMap) {
  if(M2C_FIELD(base+row*4,s8 **,MAP_GRID)[col]<0)continue;
  id=M2C_FIELD(M2C_FIELD(base+row*2,u16 *,MAP_ROW_OFFSETS)+(base+col),u8 *,0);
  unit=(u8 *)(base+MAP_UNIT_RECORDS)+id*MAP_UNIT_STRIDE;
  if(((u32)(M2C_FIELD(unit,u8 *,0)<<26)>>26)!=23)continue;
  if(IsUnitOnCurrentTeam(id)!=0)continue;
  if(((u32)(M2C_FIELD(unit,u16 *,6)<<25)>>25)>=50)goto next;
  }
  }
  result=i;best=v;
  }
  }
  next: i++;p+=AI_CANDIDATE_STRIDE;
  } while(i<*gAiState);
  return result;
}
#pragma opt_strength_reduction on
/* Choose the type-3 AI target candidate closest to an enemy: among the tiles
 * whose direct and indirect threat adds up to less than 40, keep the one with the
 * lowest enemy distance (the first one on a tie). */
s32 FindNearestTargetCandidate(void) {
    extern s32 *gCurrentMap;
    extern u8 *gAiState;
    extern M2C_UNK gAiTargetCandidates;
    u8 *p;
    s32 best;
    s32 result;
    s32 i;

    best = 32767;
    result = -1;
    p = (u8 *)&gAiTargetCandidates;
    BuildPlayerInfluenceMaps();
    for (i = 0; i < *gAiState; i++, p += AI_CANDIDATE_STRIDE) {
        if (p[AI_CANDIDATE_STATUS] < AI_CANDIDATE_REJECTED && p[AI_CANDIDATE_TYPE] == 3 && best >= p[AI_PROPERTY_CANDIDATE_ENEMY_DISTANCE]) {
            s32 base = *gCurrentMap;
            s32 off = base + p[AI_CANDIDATE_X];
            off += M2C_FIELD(base + p[AI_CANDIDATE_Y] * 2, u16 *, MAP_ROW_OFFSETS);
            if (M2C_FIELD(off, u8 *, MAP_CELL_THREAT_DIRECT) + M2C_FIELD(off, u8 *, MAP_CELL_THREAT_INDIRECT) < 40) {
                best = p[AI_PROPERTY_CANDIDATE_ENEMY_DISTANCE];
                result = i;
            }
        }
    }
    return result;
}

extern unsigned char *gAiState;
extern int gAiTargetCandidates;
extern int *gCurrentMap;
/* Choose the type-1 (base) AI target candidate with the lowest map grid value:
 * among the candidates where a kind-7 unit would take less than 60 damage, keep
 * the cheapest tile (the first one on a tie). */
s32 FindBaseTargetCandidate(void) {
    extern s32 *gCurrentMap;
    extern u8 *gAiState;
    extern M2C_UNK gAiTargetCandidates;
    u8 *p;
    s32 i;
    s32 best;
    s32 result;

    best = 32767;
    result = -1;
    p = (u8 *)&gAiTargetCandidates;
    for (i = 0; i < *gAiState; i++, p += AI_CANDIDATE_STRIDE) {
        if (p[AI_CANDIDATE_STATUS] < AI_CANDIDATE_REJECTED && func_ov000_021a4e08(p[AI_CANDIDATE_X], p[AI_CANDIDATE_Y], 7) < 60 && p[AI_CANDIDATE_TYPE] == 1) {
            s32 value = M2C_FIELD((u8 *)*gCurrentMap + p[AI_CANDIDATE_Y] * 4, s8 **, MAP_GRID)[p[AI_CANDIDATE_X]];
            if (best > value) {
                best = value;
                result = i;
            }
        }
    }
    return result;
}

/* True when the AI target-candidate list holds an entry of the given type; the
 * wildcard AI_CANDIDATE_TYPE_ANY matches any entry. */
s32 HasAiTargetOfType(s32 type) {
    extern u8 *gAiState;
    extern M2C_UNK gAiTargetCandidates;
    u8 *candidate = (u8 *)&gAiTargetCandidates;
    s32 i;
    for (i = 0; i < *gAiState; i++, candidate += AI_CANDIDATE_STRIDE) {
        if (type == AI_CANDIDATE_TYPE_ANY || candidate[AI_CANDIDATE_TYPE] == type) return 1;
    }
    return 0;
}

/* Return the index of a unit kind's representative in the AI's nine-entry
 * threat-class table, or AI_THREAT_CLASS_NONE for a kind the AI does not model. */
s32 GetUnitThreatClass(u32 kind) {
    switch (kind) {
    case 1: case 2: case 3: return 0;
    case 4: case 10: case 11: case 12: case 13: return 1;
    case 6: case 7: case 9: case 26: return 2;
    case 14: case 15: case 16: case 17: return 3;
    case 18: case 19: return 4;
    case 20: case 21: return 5;
    case 23: return 6;
    case 24: case 25: return 7;
    case 22: return 8;
    default: return AI_THREAT_CLASS_NONE;
    }
}

/* Scale an AI damage value by how much of the unit's range it can use: indirect
   units by their attack-range window and minimum range, direct units by their
   movement range, with the AI's per-kind adjustments applied afterwards. */
s32 ScaleAiDamageByRange(s32 value,s32 kind,s32 bonus) {
 s32 ComputeUnitMaxAttackRange(s32,u8,u16,s32,s32);
 s32 ComputeUnitMoveRange(s32,u8,u16,s32,s32);
 s32 IsMobileIndirectUnitKind(s32);
 s32 GetUnitAttackClass(u8);
 extern s32 *gCurrentMap;
 extern u8 gUnitMinAttackRange[];
 extern void *gAiCommandState;
 if(kind==5 && M2C_FIELD(*gCurrentMap,u8 *,MAP_FOG)==0 && M2C_FIELD(gAiCommandState,u8 *,AI_COMMAND_STATE_PLAN_WEATHER)!=2) return 0;
 if(GetUnitAttackClass((u8)kind)==1) {
 if(IsMobileIndirectUnitKind(kind))value<<=1;
 value=(value*(ComputeUnitMaxAttackRange(kind,M2C_FIELD(gAiCommandState,u8 *,AI_COMMAND_STATE_PLAN_WEATHER),M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER),bonus,1)+4-gUnitMinAttackRange[kind*UNIT_KIND_STATS_SIZE]))>>3;
 if(((u32)(M2C_FIELD(gAiCommandState,u16 *,AI_COMMAND_STATE_MODE)<<23)>>29)==1 && kind==11)value=(value*3)>>1;
 } else {
 if((u32)(kind-8)<=1)kind=7;
 value=(value*ComputeUnitMoveRange(kind,M2C_FIELD(gAiCommandState,u8 *,AI_COMMAND_STATE_PLAN_WEATHER),M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER),bonus,1))>>3;
 }
 if(kind==4)value>>=1;
 if(kind==3)value>>=1;
 return value;
}

#pragma push
#pragma opt_strength_reduction off
s32 func_ov000_021a7084(s32 a,s32 b);
#pragma opt_propagation off
u8 func_ov000_021a72c0(u32 arg0);
#pragma opt_propagation reset
s32 func_ov000_021a7348(void);

