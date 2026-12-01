/* Split from ov000_021A2FE8.c; original range 0x021A3854–0x021A3C84. */
#include "common.h"

typedef struct {
    u8 pad[8];
    u16 low : 14;
    u16 state : 2;
    u8 tail[4];
} UnkState_021a36e4;
#include "ov000_unit_entry.h"
#include "battle_map.h"
#include "ov000_ai.h"

#pragma push
#pragma opt_strength_reduction off
/* Plan a transport (unit kind 19) action: pick a target, reject the map when an
 * enemy threatens it, and commit once enough capture units are waiting for the
 * empty transports. */
s32 PlanTransportAction(void);
#pragma pop

/* Decide whether the AI builds a transport now: the unit must be affordable and
   before the tuning block's last transport turn, an existing transport move wins,
   and otherwise the transport count must be below its share of the infantry. */
s32 TryBuildTransport(void);

/* Decide whether the AI builds a kind-13 unit now: the unit must be affordable and
   it must be before the tuning block's last kind-13 turn, a kind-13 action must
   exist, and otherwise the kind-13/transport count must be below its share of the
   AI's infantry and mech units. */
s32 TryBuildUnitKind13(void);

/* Whether unit kind 24 can enter terrain type `terrain`: look up the kind's
 * movement type, then that type's row in the army's movement-cost table, and
 * require a positive cost. */
u8 IsKind24TerrainPassable(s32 terrain);

#pragma push
#pragma opt_strength_reduction off
/* Walks the movement grid of the current map and, for every reachable cell whose
 * terrain unit kind 24 can cross, gives its still-negative (out-of-range)
 * orthogonal neighbours the given grid marker. */
void MarkAdjacentCellsForKind24(s32 marker);
#pragma pop
/* Counts the current player's units of `kind` that are empty (carry no unit), in
   the 0x33-unit group that starts after the player's first unit id. */
s32 CountEmptyUnitsOfKind(s32 kind);

/* Counts the current player's capture-capable units that are still ready to act
 * this turn. */
s32 CountReadyCaptureUnits(void);

/* Counts the current player's non-capture units (of the 0x33-unit group that
 * starts after the player's first id) that are still ready to act this turn. */
s32 CountReadyCombatUnits(void);

#pragma push
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 PlanUnitKind25Action(void) {
extern void **gCurrentMap;
extern u8 gAiTargetCandidates[];
extern M2C_UNK gUnitKindStats;
extern M2C_UNK gAiCommand;
s32 FindAiTargetByCaptureDistance(s32);
s32 IsCurrentPlayerUnit(s16);
void CommitAiAction(s32);
UnkStruct_ov000_021A860C *unit;
u32 uid;
s32 c7,c8,y,x,c18,c14,initial,flag,id,i;
s8 c11;
void *base;
u8 *record;
initial=(u8)(CountPlayerUnitsOfKind(24)+CountPlayerUnitsOfKind(25));
retry:
id=FindAiTargetByCaptureDistance(3);
if(id==-1){ResetAiTargetCandidates();return 0;}
record=gAiTargetCandidates+12*id;
FloodFillUnitRange(record[0],record[1],2,110,0);
for(i=0;i<GetUnitMoveRange(M2C_FIELD(*gCurrentMap,u16*,0x52a4),24);i++)
MarkAdjacentCellsForKind24((u8)(i+111));
c7=0;c8=0;c11=0;c18=0;y=0;c14=0;flag=0;
base=*gCurrentMap;
{ s32 h=M2C_FIELD(base,u16*,0x5146); }
for(;y<M2C_FIELD(base,u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(base,u16*,0x5144);){
if(M2C_FIELD(base+y*4,s8**,0x52e8)[x]<0)goto next;
if(M2C_FIELD(base+y*4,s8**,0x52e8)[x]<=110){
if(GetTerrainPropertyFlagsAt(x,y)==1)goto mark;
{
base=*gCurrentMap;
i=M2C_FIELD(base+x+M2C_FIELD(base+y*2,u16*,0x3758),u8*,0x1420);
if((i&31)!=18 || M2C_FIELD(base,u16*,0x52a6)!=(i&224))goto no_mark;
mark: flag=1;
}}
no_mark:
base=*gCurrentMap;
uid=M2C_FIELD(base+x+M2C_FIELD(base+y*2,u16*,0x3758),u8*,0);
if(!uid)goto next;
unit=(UnkStruct_ov000_021A860C *)(base+0x59a4)+uid;
if(!IsUnitOnCurrentTeam(uid)){
if(!IsFootUnitKind(unit->unk0))goto next;
if(!(M2C_FIELD((u8*)&gUnitKindStats+unit->unk0*112,u8*,19)&7))goto next;
base=*gCurrentMap;
if(M2C_FIELD(base+y*4,s8**,0x52e8)[x]>110)goto next;
goto reject;
}else if(IsCurrentPlayerUnit((s16)uid)==1){
base=*gCurrentMap;
if(M2C_FIELD(base+y*4,s8**,0x52e8)[x]<=110){
if(((UnkState_021a36e4*)unit)->state==2){
if(IsCaptureKind(unit->unk0))c8=(s8)(c8+1);
else c7=(s8)(c7+1);
}else if(IsCaptureKind(unit->unk0))c18=(s8)(c18+1);
}
if(unit->unk0==24 && unit->unkC[0]==0)c11=(s8)(c11+1);
if(unit->unk0==25 && unit->unkC[0]==0)c14=(s8)(c14+1);
}
next:
x++;
base=*gCurrentMap;
}}
if(!flag)c8=(s8)(c8+c18);
c11=(s8)(c11-(c7>>2));
if(c11<0)c11=0;
if(c8>=((c14+1+c11)<<2)){
M2C_FIELD(&gAiCommand,u8*,6)=25;
CommitAiAction(id);return 1;
}
if(c8 && !initial){
M2C_FIELD(&gAiCommand,u8*,6)=25;
CommitAiAction(id);ResetAiTargetCandidates();return 1;
}
reject:
record[3]=253;goto retry;
}
#pragma pop
/* Decide whether the AI builds a kind-25 unit now: the build flag must be set and
 * the unit affordable, an existing kind-25 action wins, and otherwise a target
 * must exist with enough ready capture units waiting for the empty units. */
s32 TryBuildUnitKind25(void);

