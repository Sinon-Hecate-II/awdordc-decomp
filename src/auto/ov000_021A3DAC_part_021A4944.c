/* Split from ov000_021A3DAC.c; original range 0x021A4944–0x021A4980. */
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
s32 TryBuildKind24Unit(void);

/* AI turn-plan step 10: record the AI's infantry and mech total, then try to
 * build a transport, a kind-24 unit, a kind-25 unit and a kind-13 unit, in that
 * order.  Returns 1 once one build has been committed, 0 when none was. */
u8 TryBuildSpecialistUnits(void);

/* Whether any of the optional unit kinds named by `buildFlags` (AI_BUILD_FLAG_*)
 * is enabled in the AI settings' build-flags byte. */
u8 HasAiBuildFlag(s32 buildFlags);

/* Whether the AI may build either of its optional unit kinds (24 or 25): one of
 * their two build flags is set in the AI settings' build-flags byte. */
u8 HasAiOptionalUnitBuildFlag(void);

s32 func_ov000_021a43e8(s32 kind);

/* Kind-10 build rule: walk the acting player's units; for every non-foot,
 * combat-flagged kind count the direct (class 0) and indirect (class 1) ones.
 * Reject the turn's build plan when direct units outnumber indirect ones 3:1
 * (returns 0), otherwise accept (1). */
s32 IsIndirectUnitRatioOk(void);

/* Kind-26 build rule: walk the acting player's units; for every non-foot,
 * combat-flagged kind count the direct (attack class 0) and indirect (class 1)
 * ones.  Reject the turn's build plan when direct units outnumber indirect ones
 * (returns 0), otherwise accept (1). */
s32 IsSubmarineRatioOk(void);

/* Kind-11 build rule: walk the acting player's units; for every non-foot,
 * combat-flagged kind except kind 26 (submarine) count the direct (class 0)
 * and indirect (class 1) ones.  Reject the turn's build plan when direct units
 * outnumber indirect ones 2:1 (returns 0), otherwise accept (1). */
s32 IsDirectUnitRatioOk(void);

s32 IsKind12UnitRatioOk(void);

/* Army-composition gate for the AI's unit-kind chooser: report whether a unit of
 * `kind` already has enough of its category in the current army (1 = skip it).
 * The indirect (10), submarine (26), 11 and 12 kinds each have their own ratio
 * rule; every other kind reports satisfied. */
s32 IsUnitKindRatioSatisfied(s32 mode, s32 kind);

/* Army-composition gate for an AI target group building an indirect-attack unit:
 * the group's direct units may be at most three times its indirect units. */
u8 IsGroupIndirectUnitRatioOk(s32 groupIndex);

/* Army-composition gate for an AI target group building a kind-26 (submarine)
 * unit: the group may build one only while its direct units do not outnumber
 * its indirect units. */
u8 IsGroupSubmarineRatioOk(s32 groupIndex);

/* Army-composition gate for an AI target group building a direct-attack unit:
 * the group's direct units may be at most twice its indirect units other than
 * the kind-26 ones already counted among them (or twice all of its indirect
 * units when every indirect unit is kind 26). */
s32 IsGroupDirectUnitRatioOk(s32 groupIndex);

#pragma opt_propagation off
/* Count kind-26 units as half an indirect unit when any other indirect units
 * are present. If every indirect unit is kind 26, retain the full count.
 * Direct units may not exceed twice the adjusted indirect count. The three
 * symbols are field aliases in the same eight-byte-stride group storage. */
s32 AiGroupDirectCountWithinLimit(s32 groupIndex) {
    extern u8 gAiGroupDirectUnits[];
    extern u8 gAiGroupIndirectUnits[];
    extern u8 gAiGroupKind26Units[];
    s32 offset = groupIndex * AI_GROUP_STRIDE;
    s32 indirect = gAiGroupIndirectUnits[offset];
    s32 kind26 = gAiGroupKind26Units[offset];
    s32 otherIndirect = indirect - kind26;
    s32 direct = gAiGroupDirectUnits[offset];
    if (otherIndirect != 0) {
        indirect = otherIndirect + (kind26 >> 1);
    }
    return direct <= indirect * 2;
}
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

