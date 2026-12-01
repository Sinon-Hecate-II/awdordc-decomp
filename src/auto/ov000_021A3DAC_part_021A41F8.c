/* Split from ov000_021A3DAC.c; original range 0x021A41F8–0x021A4944. */
#include "common.h"
#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"
static inline void *GetCandidateMapState(void) { extern void **gCurrentMap; return *gCurrentMap; }

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 PlanUnitKind24Action(void);
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Decide whether the AI builds a kind-24 unit now: the build flag must be set and
 * the unit affordable, an existing kind-24 action wins, and otherwise a target
 * must exist with enough ready combat units waiting for the empty kind-24 units. */
s32 TryBuildKind24Unit(void){
s32 GetUnitBuildCost(u16,s32);u8 HasAiBuildFlag(s32);s32 PlanUnitKind24Action(void);
s32 FindAiBuildTargetCandidate(s32);s32 FindAiTargetOfType(s32);u8 CountPlayerUnitsOfKind(s32);
s32 CountReadyCombatUnits(void);s32 CountReadyCaptureUnits(void);s32 CountEmptyUnitsOfKind(s32);
void CommitAiAction(s32);
extern void **gCurrentMap;extern M2C_UNK gAiCommand;
void *map;u16 playerId;s32 availableUnits,targetIndex,readyCombat,kind25Empty,kind24Empty,capacity;
if(!HasAiBuildFlag(AI_BUILD_FLAG_UNIT_24))return 0;
map=*gCurrentMap;playerId=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER);
if(GetUnitBuildCost(playerId,24)*10>M2C_FIELD((u8 *)map+playerId*MAP_PLAYER_STRIDE,s32 *,PLAYER_FUNDS_OFF))return 0;
if(PlanUnitKind24Action()==1)return 1;
targetIndex=FindAiBuildTargetCandidate(3);if(targetIndex==-1){targetIndex=FindAiTargetOfType(3);if(targetIndex==-1)return 0;}
availableUnits=CountPlayerUnitsOfKind(24);readyCombat=CountReadyCombatUnits();
if(!readyCombat){if(CountReadyCaptureUnits()<=1)return 0;}
if(availableUnits){kind24Empty=CountEmptyUnitsOfKind(24)+1;kind25Empty=CountEmptyUnitsOfKind(25);capacity=CountReadyCaptureUnits()-kind25Empty*2;if(capacity<0)capacity=0;if(readyCombat+capacity<kind24Empty*4)return 0;}
M2C_FIELD(&gAiCommand,u8 *,AI_COMMAND_UNIT)=24;CommitAiAction(targetIndex);return 1;
}

/* AI turn-plan step 10: record the AI's infantry and mech total, then try to
 * build a transport, a kind-24 unit, a kind-25 unit and a kind-13 unit, in that
 * order.  Returns 1 once one build has been committed, 0 when none was. */
u8 TryBuildSpecialistUnits(void) {
    s32 TryBuildTransport();
    s32 TryBuildUnitKind13();
    s32 TryBuildUnitKind25();
    s32 TryBuildKind24Unit();
    u8 CountPlayerUnitsOfKind(s32);
    extern void *gAiState;
    u8 built;
    u8 mechCount;

    M2C_FIELD(gAiState, u8 *, AI_STATE_INFANTRY_MECH) = CountPlayerUnitsOfKind(UNIT_KIND_INFANTRY);
    mechCount = CountPlayerUnitsOfKind(UNIT_KIND_MECH);
    M2C_FIELD(gAiState, u8 *, AI_STATE_INFANTRY_MECH) += mechCount;
    if (TryBuildTransport() == 1) {
        return 1U;
    }
    if (TryBuildKind24Unit() == 1) {
        return 1U;
    }
    if (TryBuildUnitKind25() == 1) {
        return 1U;
    }
    if (TryBuildUnitKind13() == 1) {
        built = 1;
    } else {
        built = 0;
    }
    return built;
}

/* Whether any of the optional unit kinds named by `buildFlags` (AI_BUILD_FLAG_*)
 * is enabled in the AI settings' build-flags byte. */
u8 HasAiBuildFlag(s32 buildFlags) {
    extern void *gAiSettings;
    u8 enabled;

    if (M2C_FIELD(gAiSettings, u8 *, AI_SETTING_BUILD_FLAGS) & buildFlags) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    return enabled;
}

/* Whether the AI may build either of its optional unit kinds (24 or 25): one of
 * their two build flags is set in the AI settings' build-flags byte. */
u8 HasAiOptionalUnitBuildFlag(void) {
    extern void *gAiSettings;
    u8 set;

    if (M2C_FIELD(gAiSettings, u8 *, AI_SETTING_BUILD_FLAGS) & (AI_BUILD_FLAG_UNIT_24 | AI_BUILD_FLAG_UNIT_25)) {
        set = 1;
    } else {
        set = 0;
    }
    return set;
}

s32 func_ov000_021a43e8(s32 kind) {
    s32 IsFootUnitKind(s32);

    return IsFootUnitKind(kind) != 0 || kind == 4;
}

/* Kind-10 build rule: walk the acting player's units; for every non-foot,
 * combat-flagged kind count the direct (class 0) and indirect (class 1) ones.
 * Reject the turn's build plan when direct units outnumber indirect ones 3:1
 * (returns 0), otherwise accept (1). */
s32 IsIndirectUnitRatioOk(void) {
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    u8 *units;
    s32 direct;
    s32 indirect;
    s32 i;
    s32 idx;
    void *base = *gCurrentMap;
    u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, 0x52A4)];

    direct = 0;
    indirect = 0;
    for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(base, u16 *, 0x52A4)] + 0x33; i++) {
        units = (u8 *)base + 0x59a4;
        idx = i * 14;
        if ((u32)(units[idx] << 26) >> 26) {
            if (!func_ov000_021a43e8((u32)(units[idx] << 26) >> 26)) {
                if (gUnitKindStats[((u32)(units[idx] << 26) >> 26) * 112 + 19] & 7) {
                    if (GetUnitAttackClass((u32)(units[idx] << 26) >> 26) == 0) direct++;
                    if (GetUnitAttackClass((u32)(units[idx] << 26) >> 26) == 1) indirect++;
                }
            }
        }
        base = *gCurrentMap;
    }
    if (direct > indirect * 3) return 0;
    return 1;
}

/* Kind-26 build rule: walk the acting player's units; for every non-foot,
 * combat-flagged kind count the direct (attack class 0) and indirect (class 1)
 * ones.  Reject the turn's build plan when direct units outnumber indirect ones
 * (returns 0), otherwise accept (1). */
s32 IsSubmarineRatioOk(void) {
    s32 func_ov000_021a43e8(s32);
    s32 GetUnitAttackClass(s32);
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    s32 direct = 0;
    s32 indirect = 0;
    s32 i;
    void *base = *gCurrentMap;
    u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];

    for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN; i++) {
        u8 *entry = (u8 *)*gCurrentMap + MAP_UNIT_RECORDS + i * MAP_UNIT_STRIDE;
        if (((u32)(entry[0] << 26) >> 26) != 0 && !func_ov000_021a43e8((u32)(entry[0] << 26) >> 26)) {
            if (gUnitKindStats[((u32)(entry[0] << 26) >> 26) * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_FLAGS] & 7) {
                if (GetUnitAttackClass((u32)(entry[0] << 26) >> 26) == UNIT_ATTACK_DIRECT) direct++;
                if (GetUnitAttackClass((u32)(entry[0] << 26) >> 26) == UNIT_ATTACK_INDIRECT) indirect++;
            }
        }
    }
    if (direct > indirect) return 0;
    return 1;
}

/* Kind-11 build rule: walk the acting player's units; for every non-foot,
 * combat-flagged kind except kind 26 (submarine) count the direct (class 0)
 * and indirect (class 1) ones.  Reject the turn's build plan when direct units
 * outnumber indirect ones 2:1 (returns 0), otherwise accept (1). */
s32 IsDirectUnitRatioOk(void) {
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    s32 direct = 0;
    s32 indirect = 0;
    s32 i;
    void *base = *gCurrentMap;
    u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, 0x52A4)];

    for (i = start + 1; i < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, 0x52A4)] + 0x33; i++) {
        u8 *entry = (u8 *)*gCurrentMap + 0x59a4 + i * 14;
        if (((u32)(entry[0] << 26) >> 26) != 0 && !func_ov000_021a43e8((u32)(entry[0] << 26) >> 26)) {
            if (gUnitKindStats[((u32)(entry[0] << 26) >> 26) * 112 + 19] & 7 && ((u32)(entry[0] << 26) >> 26) != 26) {
                if (GetUnitAttackClass((u32)(entry[0] << 26) >> 26) == 0) direct++;
                if (GetUnitAttackClass((u32)(entry[0] << 26) >> 26) == 1) indirect++;
            }
        }
    }
    if (direct > (indirect << 1)) return 0;
    return 1;
}

/* Count combat units by attack class and kinds 6, 12 and 26. Allow the ratio when kind 6 is no more than twice kind 12; otherwise require direct units not to exceed twice the adjusted indirect count. */
s32 IsKind12UnitRatioOk(void) {
    s32 func_ov000_021a43e8(s32);
    s32 GetUnitAttackClass(s32);
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    extern u8 gUnitKindStats[];
    u8 *entries;
    s32 direct = 0;
    s32 indirect = 0;
    s32 kind26 = 0;
    s32 kind6 = 0;
    s32 kind12 = 0;
    s32 i;
    s32 idx;
    void *base = *gCurrentMap;
    u16 start = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];

    i = start + 1;
    if (i < start + MAP_UNIT_GROUP_SCAN) {
        idx = i * MAP_UNIT_STRIDE;
        do {
            entries = (u8 *)base + MAP_UNIT_RECORDS;
            if (((u32)((entries[idx]) << 0x1A) >> 0x1A) != 0) {
                if (func_ov000_021a43e8(((u32)((entries[idx]) << 0x1A) >> 0x1A)) == 0) {
                    if (gUnitKindStats[((u32)((entries[idx]) << 0x1A) >> 0x1A) * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_FLAGS] & 7) {
                        if (((u32)((entries[idx]) << 0x1A) >> 0x1A) == 0x1A) {
                            kind26 += 1;
                        } else {
                            if (GetUnitAttackClass(((u32)((entries[idx]) << 0x1A) >> 0x1A)) == UNIT_ATTACK_DIRECT) {
                                direct += 1;
                            }
                            if (GetUnitAttackClass(((u32)((entries[idx]) << 0x1A) >> 0x1A)) == UNIT_ATTACK_INDIRECT) {
                                indirect += 1;
                            }
                        }
                        if (((u32)((entries[idx]) << 0x1A) >> 0x1A) == 6) {
                            kind6 += 1;
                        }
                        if (((u32)((entries[idx]) << 0x1A) >> 0x1A) == 0xC) {
                            kind12 += 1;
                        }
                    }
                }
            }
            i += 1;
            idx += 0xE;
            base = *gCurrentMap;
        } while (i < gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN);
    }
    if (kind6 <= (kind12 << 1)) {
        return 1;
    }
    if (indirect != 0) {
        indirect += kind26 >> 1;
    }
    if (direct > (indirect << 1)) {
        return 0;
    }
    return 1;
}

/* Army-composition gate for the AI's unit-kind chooser: report whether a unit of
 * `kind` already has enough of its category in the current army (1 = skip it).
 * The indirect (10), submarine (26), 11 and 12 kinds each have their own ratio
 * rule; every other kind reports satisfied. */
s32 IsUnitKindRatioSatisfied(s32 mode, s32 kind) {
    s32 IsIndirectUnitRatioOk();
    s32 IsSubmarineRatioOk();
    s32 IsDirectUnitRatioOk();
    s32 IsKind12UnitRatioOk();

    switch (kind) {
    case 10:
        return IsIndirectUnitRatioOk();
    case 26:
        return IsSubmarineRatioOk();
    case 11:
        return IsDirectUnitRatioOk();
    case 12:
        return IsKind12UnitRatioOk();
    }
    return 1;
}

/* Army-composition gate for an AI target group building an indirect-attack unit:
 * the group's direct units may be at most three times its indirect units. */
u8 IsGroupIndirectUnitRatioOk(s32 groupIndex) {
    extern u8 gAiGroupDirectUnits[];
    extern u8 gAiGroupIndirectUnits[];
    u8 ok;

    if (gAiGroupDirectUnits[groupIndex * AI_GROUP_STRIDE] <= gAiGroupIndirectUnits[groupIndex * AI_GROUP_STRIDE] * 3) {
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

/* Army-composition gate for an AI target group building a kind-26 (submarine)
 * unit: the group may build one only while its direct units do not outnumber
 * its indirect units. */
u8 IsGroupSubmarineRatioOk(s32 groupIndex) {
    extern u8 gAiGroupDirectUnits[];
    extern u8 gAiGroupIndirectUnits[];
    s32 indirect;
    s32 direct;
    u8 ok;

    direct = gAiGroupDirectUnits[groupIndex * AI_GROUP_STRIDE];
    indirect = gAiGroupIndirectUnits[groupIndex * AI_GROUP_STRIDE];
    if (direct <= indirect) {
        ok = 1;
    } else {
        ok = 0;
    }
    return ok;
}

/* Army-composition gate for an AI target group building a direct-attack unit:
 * the group's direct units may be at most twice its indirect units other than
 * the kind-26 ones already counted among them (or twice all of its indirect
 * units when every indirect unit is kind 26). */
s32 IsGroupDirectUnitRatioOk(s32 groupIndex) {
    extern u8 gAiGroupDirectUnits[];
    extern u8 gAiGroupIndirectUnits[];
    extern u8 gAiGroupKind26Units[];
    u8 *direct;
    s32 indirectLimit;
    s32 otherIndirect;

    indirectLimit = gAiGroupIndirectUnits[groupIndex * AI_GROUP_STRIDE];
    otherIndirect = indirectLimit - gAiGroupKind26Units[groupIndex * AI_GROUP_STRIDE];
    direct = gAiGroupDirectUnits;
    if (otherIndirect != 0) {
        indirectLimit = otherIndirect;
    }
    if (direct[groupIndex * AI_GROUP_STRIDE] > (indirectLimit << 1)) {
        return 0;
    }
    return 1;
}

#pragma opt_propagation off
s32 AiGroupDirectCountWithinLimit(s32 arg0);
#pragma opt_propagation reset
/* Check whether AI target group `groupIndex` may build `unitKind` given the
 * direct and indirect units already committed to that group: kinds 10, 26, 11
 * and 12 each have their own composition rule, every other kind is allowed. */
s32 IsGroupUnitRatioOk(s32 groupIndex, s32 unitKind);

/* Decide whether the AI may reserve money (AI_STATE_SHORTFALL) for a purchase it
 * cannot afford yet: nothing may be reserved already, the price must sit inside
 * the army-adjusted income window, and funds plus one income, minus the army
 * value, must cover the price. */
u8 CanReservePurchaseFunds(s32 price);

