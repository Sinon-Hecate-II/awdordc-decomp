/* Split from ov000_021A3DAC.c; original range 0x021A3DAC–0x021A41F8. */
#include "common.h"
#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"
static inline void *GetCandidateMapState(void) { extern void **gCurrentMap; return *gCurrentMap; }

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
s32 PlanUnitKind24Action(void) {
 s32 FindAiBuildTargetCandidate(s32);void ResetAiTargetCandidates(void);
 void FloodFillUnitRange(u8,u8,s32,s32,s32);s32 GetUnitMoveRange(u16,s32);void MarkAdjacentCellsForKind24(u8);
 s32 GetTerrainPropertyFlagsAt(s32,s32);s32 IsUnitOnCurrentTeam(s32);s32 IsFootUnitKind(s32);s32 IsCaptureKind(s32);
 s32 IsCurrentPlayerUnit(s16);s32 IsMidActionStep(s32);void CommitAiAction(s32);
 extern void **gCurrentMap;extern u8 gAiTargetCandidates[];extern u8 gUnitKindStats[];extern M2C_UNK gAiCommand;
 s32 other,armed,transport,flag,index,i;
 u8 *candidate;
 u8 *unit;
 s32 id,capture,y,x,combat,carrier,tile;
 s32 required;
 void *map;
 void **holder;
 for(;;){
 index=FindAiBuildTargetCandidate(3);
 if(index==-1){ResetAiTargetCandidates();return 0;}
 candidate=gAiTargetCandidates+index*12;
 FloodFillUnitRange(candidate[0],candidate[1],2,110,0);
 for(i=0;i<GetUnitMoveRange(M2C_FIELD(*gCurrentMap,u16 *,0x52a4),24);i++)MarkAdjacentCellsForKind24((u8)(i+111));
 combat=0;capture=0;carrier=0;armed=0;y=0;other=0;transport=0;flag=0;map=GetCandidateMapState();
 for(;y<M2C_FIELD(map,u16 *,0x5146);y++){
 for(x=0;x<M2C_FIELD(map,u16 *,0x5144);){
 tile=M2C_FIELD(M2C_FIELD((u8 *)map+y*4,s8 **,0x52e8),s8 *,x);
 if(tile<0)goto nextCell;
 if(tile<=110){
 if(GetTerrainPropertyFlagsAt(x,y)==1)goto foundFlag;
 {
 map=*gCurrentMap;
 {u8 terrain=M2C_FIELD((u8 *)map+x+M2C_FIELD((u8 *)map+y*2+0x3700,u16 *,0x58),u8 *,0x1420);
 if((terrain&31)!=18||M2C_FIELD(map,u16 *,0x52a6)!=(terrain&0xe0))goto checkedFlag;}
 foundFlag:flag=1;
 checkedFlag:;
 }
 }
 map=*gCurrentMap;
 id=M2C_FIELD((u8 *)map+x+M2C_FIELD((u8 *)map+y*2+0x3700,u16 *,0x58),u8 *,0);
 if(!id)goto nextCell;
 unit=(u8 *)map+0x59a4+id*14;
 if(!IsUnitOnCurrentTeam(id)){
 if(!IsFootUnitKind(((UnkStruct_ov000_021A860C *)unit)->unk0))goto nextCell;
 if(!(M2C_FIELD(gUnitKindStats+((UnkStruct_ov000_021A860C *)unit)->unk0*112,u8 *,0x13)&7))goto nextCell;
 goto discard;
 }
 if(IsCurrentPlayerUnit((s16)id)!=1)goto nextCell;
 if(M2C_FIELD(M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,0x52e8),s8 *,x)<=110) {
 if(((u32)(M2C_FIELD(unit,u16 *,8)<<16)>>30)==2){
 if(IsCaptureKind(((UnkStruct_ov000_021A860C *)unit)->unk0))capture=(s8)(capture+1);else combat=(s8)(combat+1);
 } else {
 if(IsCaptureKind(((UnkStruct_ov000_021A860C *)unit)->unk0))other=(s8)(other+1);
 else if(M2C_FIELD(gUnitKindStats+((UnkStruct_ov000_021A860C *)unit)->unk0*112,u8 *,0x13)&7)armed=(s8)(armed+1);
 }
 }
 if((((UnkStruct_ov000_021A860C *)unit)->unk0)==24&&!unit[12]&&!IsMidActionStep(((UnkStruct_ov000_021A860C *)unit)->unkB))transport=(s8)(transport+1);
 if((((UnkStruct_ov000_021A860C *)unit)->unk0)==25&&!unit[12]&&!IsMidActionStep(((UnkStruct_ov000_021A860C *)unit)->unkB))carrier=(s8)(carrier+1);
 nextCell:x++;map=*gCurrentMap;
 }
 }
 if(!flag)capture=(s8)(capture+other);
 capture=(s8)(capture-carrier*2);if(capture<0)capture=0;
 if(!(combat+armed)&&capture<=1)goto discard;
 required=transport+1;
 if(required*4>combat+capture)goto discard;
 M2C_FIELD(&gAiCommand,u8 *,6)=24;CommitAiAction(index);ResetAiTargetCandidates();return 1;
 discard: candidate[3]=253;
 }
}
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

