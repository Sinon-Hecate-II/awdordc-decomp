/* Split from ov000_021A686C.c; original range 0x021A7084–0x021A7610. */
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
s32 func_ov000_021a7084(s32 a,s32 b) {
 extern u8 gUnitKindFlags[];
 extern void *gAiSettings;
 s32 v,t; s32 Divide(s32,s32);
 if(a==3 && IsFootUnitKind(b))a=1;
 if(a==6 && IsFootUnitKind(b))a=7;
 if(IsFootUnitKind(b))v=GetAttackDamage(a,b,1)>>1;
 else if(b==22){t=GetAttackDamage(a,b,1);v=GetSubmergedAttackDamage(a,b,1)+(t>>1);}
 else v=GetAttackDamage(a,b,1);
 if((gUnitKindFlags[a*112]&7) && (gUnitKindFlags[b*112]&32))v>>=1;
 if((gUnitKindFlags[a*112]&32) && (gUnitKindFlags[b*112]&32))v<<=1;
 if(a==23 && (gUnitKindFlags[b*112]&32) && b!=22)v=0;
 if(a==23 && b==18)v=0;
 if(a==21)v=0;
 if(a==22 && b==20)v<<=1;
 if((gUnitKindFlags[b*112]&16) && a!=12){v<<=1;if(a==14 || a==16)v<<=1;}
 if(a==6 && (gUnitKindFlags[b*112]&16)){
 if((gAiState[6]==2 || gAiState[6]==4) && CountPlayerUnitsOfKindNotInAiState(6,5))v>>=1;
 if(gAiState[6]==3)v<<=1;
 }
 if(a==23 && (gUnitKindFlags[b*112]&16)){
 if((gAiState[6]==1 || gAiState[6]==3) && CountPlayerUnitsOfKindTotal(23))v>>=1;
 if(gAiState[6]==4)v<<=1;
 }
 v=ScaleAiDamageByRange(v,a,1); t=M2C_FIELD((s32)gAiSettings+(a-1)*12,u8 *,20); t*=v; return Divide(t,100);
}
#pragma opt_propagation off
u8 func_ov000_021a72c0(u32 arg0){
s32 CanBuildUnitKind(u16);
extern int *gCurrentMap;extern s8 gUnitKindBuildable[];extern void *gAiSettings;
u8 result=0;
if(arg0>=27)return result;
if(gUnitKindBuildable[arg0]==-1)return result;
if(((u8*)gAiSettings+(arg0-1)*12)[20]==0)return result;
result=CanBuildUnitKind(*(u16*)((u8*)*gCurrentMap+0x52a4))!=0;
return result;
}
#pragma opt_propagation reset
s32 func_ov000_021a7348(void) {
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(s32,s32);
    s32 IsCellOwnedByUnitPlayer(s16);
    extern s32 *gCurrentMap;
    extern void *gAiCommandState;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    extern u8 gMovementCostTable[];

    s32 r5 = 0;
    s32 r6 = 0;
    s32 r7 = 0;
    s32 idx;
    s32 player;
    void *mapBase;
    u16 start;
    u8 *unit;
    u32 kind;
    u8 attr;
    u16 hp;
    u32 owner;
    u8 *map;
    u32 row;
    u8 terrain;
    u8 kindAttr;
    u8 x, y;
    u8 ownerAttr;
    s8 *costBase;
    s8 *costTable;
    u8 t2;
    s8 cost;
    u8 attr2;
    s32 doCost;
    u16 tmpMode;
    u32 modeVal;
    u16 tmpUnit;

    tmpMode = *(u16 *)((u8 *)gAiCommandState + 10);
    modeVal = tmpMode << 26;
    modeVal = modeVal >> 29;
    if (!(modeVal & 4)) {
        return 0;
    }

    for (player = 1; player < 5; player++) {
        if (IsPlayerActive(player) == 0) {
            continue;
        }
        if (IsSameTeam(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),player) == 1) {
            s32 limit;
            s32 firstIdx;
            u8 *firstUnit;
            start = gPlayerUnitIdBase[player];
            firstIdx=start+1;
            limit=start+0x33;
            if(firstIdx < limit) {
            firstUnit=(u8 *)*gCurrentMap+0x59a4+firstIdx*14;
            do {
                kind = (u32)(firstUnit[0] << 26) >> 26;
                if (kind == 0) {
                    continue;
                }
                if (kind == 6) {
                    owner = (u32)(firstUnit[11] << 28) >> 28;
                    if (owner != 5) {
                        r5--;
                    }
                }
                attr = gUnitKindStats[kind * 0x70 + 0x15];
                if (kind == 0x17) {
                    r6--;
                }
                if (attr & 1) {
                    hp = *(u16 *)(firstUnit + 6);
                    r7 -= ((u32)(hp << 25) >> 25);
                }
            } while(firstUnit+=14,++firstIdx < limit);
            }
        } else {
            start = gPlayerUnitIdBase[player];
            for (idx = start + 1; idx < gPlayerUnitIdBase[player] + 0x33; idx++) {
                unit = (u8 *)*gCurrentMap + 0x59a4 + idx * 14;
                kind = (u32)(unit[0] << 26) >> 26;
                if (kind == 0) {
                    continue;
                }
                kindAttr = gUnitKindStats[kind * 0x70 + 0x13];
                if (!(kindAttr & 0x10)) {
                    continue;
                }
                x = unit[1];
                y = unit[2];
                map = (u8 *)*gCurrentMap;
                row = *(u16 *)(map + y * 2 + 0x3758);
                terrain = *(u8 *)(map + x + row + 0x1000 + 0x420) & 0x1f;
                if (terrain == 0x12 && IsCellOwnedByUnitPlayer(idx) == 1) continue;
                {
                    map=(u8 *)*gCurrentMap;
                    x=unit[1]; y=unit[2];
                    row=*(u16 *)(map+y*2+0x3758);
                    ownerAttr = gUnitKindStats[0xa22];
                    costBase = *(s8 **)(gMovementCostTable + 0x64);
                    costTable = costBase + ownerAttr * 32;
                    t2 = *(u8 *)(map + x + row + 0x1000 + 0x420) & 0x1f;
                    cost = costTable[t2];
                    if (cost > 0) {
                        r6++;
                    } else {
                        r5++;
                    }
                    kind = (u32)(unit[0] << 26) >> 26;
                    if (kind != 0x13) {
                        attr2 = gUnitKindStats[kind * 0x70 + 0x16];
                        if (attr2 & 3) {
                            hp = *(u16 *)(unit + 6);
                            r7 += ((u32)(hp << 25) >> 25);
                        }
                    }
                }
            }
        }
    }

    if (r5 < 0 && r6 < 0) {
        return 0;
    }
    if (r5 > r6) {
        if (r7 > 0) return 3; else return 1;
    } else if (r5 < r6) {
        if (r7 > 0) return 4; else return 2;
    }
    return 0;
}

