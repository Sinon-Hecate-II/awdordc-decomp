/* Split from ov000_021A2FE8.c; original range 0x021A2FE8–0x021A3854. */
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
s32 PlanTransportAction(void) {
 extern void **gCurrentMap;
 extern u8 gAiTargetCandidates[];
 extern M2C_UNK gAiCommand;
 void CommitAiAction(s32);
 s32 FindAiTargetByCaptureDistance(s32);
 s32 IsCurrentPlayerUnit(s16);
 s32 candidateIndex;
 u32 unitId;
 UnkStruct_ov000_021A860C *unit;
 u8 emptyTransports, captureUnits;
 s32 x,y;
 u8 *candidate;
 void *map;
 if(HasAiTargetOfType(3)==1)return 0;
retry:
 candidateIndex=FindAiTargetByCaptureDistance(2);
 if(candidateIndex==-1){ResetAiTargetCandidates();return 0;}
 candidate=gAiTargetCandidates+candidateIndex*12;
 {
 s32 unused=0;
 FloodFillUnitRange(candidate[0],candidate[1],2,110,0);
 }
 captureUnits=0;emptyTransports=0;
 map=*gCurrentMap;
 for(y=0;y<M2C_FIELD(map,u16*,MAP_HEIGHT);y++){
 for(x=0;x<M2C_FIELD(map,u16*,MAP_WIDTH);x++){
 if(M2C_FIELD((u8*)map+y*4,s8**,MAP_GRID)[x]>=0){
 unitId=M2C_FIELD((u8*)map+x+M2C_FIELD((u8*)map+y*2,u16*,MAP_ROW_OFFSETS),u8*,0);
 if(unitId){
 if(GetTerrainPropertyFlagsAt(x,y)==1)goto reject;
 unit=(UnkStruct_ov000_021A860C *)((u8*)*gCurrentMap+MAP_UNIT_RECORDS)+unitId;
 if(!IsUnitOnCurrentTeam(unitId)){
 if(!IsFootUnitKind(unit->unk0)){
 if(!GetUnitKindMaxAttackRange(unit->unk0))goto next;
 goto reject;
 }
 }else if(IsCurrentPlayerUnit((s16)unitId)==1){
 if(unit->unk0==19 && unit->unkC[0]==0)emptyTransports++;
 if(IsCaptureKind(unit->unk0))captureUnits++;
 }
 }
 }
next:
 map=*gCurrentMap;
 }
 }
 if((emptyTransports+1)*3>captureUnits)goto reject;
 M2C_FIELD(&gAiCommand,u8*,6)=19;
 CommitAiAction(candidateIndex);
 ResetAiTargetCandidates();return 1;
reject:
 candidate[3]=253;
 goto retry;
}
#pragma pop

/* Decide whether the AI builds a transport now: the unit must be affordable and
   before the tuning block's last transport turn, an existing transport move wins,
   and otherwise the transport count must be below its share of the infantry. */
s32 TryBuildTransport(void){
s32 Divide(s32,s32);s32 GetUnitBuildCost(u16,s32);
void CommitAiAction(s32);s32 PlanTransportAction(void);s32 FindAiTargetByCaptureDistance(s32);s32 FindAiTargetOfType(s32);s32 CountPlayerUnitsOfKind(s32);
extern void **gCurrentMap;extern void *gAiCommandState;extern void *gAiState;extern void *gAiSettings;extern M2C_UNK gAiCommand;
void *map=*gCurrentMap;u16 playerId=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER);s32 targetIndex,unused,transportCount;u8 unitCount;
if(GetUnitBuildCost(playerId,UNIT_KIND_TRANSPORT)*10>M2C_FIELD((u8 *)map+playerId*MAP_PLAYER_STRIDE,s32 *,PLAYER_FUNDS_OFF))return 0;
if(M2C_FIELD(gAiCommandState,u8 *,AI_COMMAND_STATE_TARGET_AREAS)==1){unitCount=M2C_FIELD(gAiSettings,u8 *,AI_SETTING_TRANSPORT_LAST_TURN);if(unitCount && M2C_FIELD(*gCurrentMap,u16 *,MAP_TURN)>unitCount)return 0;}
if(PlanTransportAction()==1)return 1;targetIndex=FindAiTargetByCaptureDistance(2);if(targetIndex==-1){targetIndex=FindAiTargetOfType(2);if(targetIndex==-1)return 0;}
transportCount=CountPlayerUnitsOfKind(UNIT_KIND_TRANSPORT);
unitCount=M2C_FIELD(gAiState,u8 *,AI_STATE_INFANTRY_MECH);if(!unitCount)return 0;
if(Divide(transportCount*100,unitCount)<M2C_FIELD(gAiSettings,u8 *,AI_SETTING_TRANSPORT_PERCENT)){
M2C_FIELD(&gAiCommand,u8 *,AI_COMMAND_UNIT)=UNIT_KIND_TRANSPORT;
}else{return 0;}
CommitAiAction(targetIndex);return 1;
}

/* Decide whether the AI builds a kind-13 unit now: the unit must be affordable and
   it must be before the tuning block's last kind-13 turn, a kind-13 action must
   exist, and otherwise the kind-13/transport count must be below its share of the
   AI's infantry and mech units. */
s32 TryBuildUnitKind13(void){
s32 Divide(s32,s32);s32 GetUnitBuildCost(u16,s32);
void CommitAiAction(s32);s32 FindBestCaptureTargetCandidate(s32);s32 CountPlayerUnitsOfKind(s32);
extern void **gCurrentMap;extern void *gAiState;extern void *gAiSettings;extern M2C_UNK gAiCommand;
void *map=*gCurrentMap;u16 playerId=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER);s32 targetIndex,kind13Count,groupCount;u8 lastTurn;
if(GetUnitBuildCost(playerId,13)*10>M2C_FIELD((u8 *)map+playerId*MAP_PLAYER_STRIDE,s32 *,PLAYER_FUNDS_OFF))return 0;
lastTurn=M2C_FIELD(gAiSettings,u8 *,AI_SETTING_UNIT13_LAST_TURN);
if(lastTurn && M2C_FIELD(*gCurrentMap,u16 *,MAP_TURN)>lastTurn)return 0;
targetIndex=FindBestCaptureTargetCandidate(1);if(targetIndex==-1)return 0;
kind13Count=CountPlayerUnitsOfKind(13);groupCount=kind13Count+CountPlayerUnitsOfKind(UNIT_KIND_TRANSPORT);
lastTurn=M2C_FIELD(gAiState,u8 *,AI_STATE_INFANTRY_MECH);if(!lastTurn)return 0;
if(Divide(groupCount*100,lastTurn)<M2C_FIELD(gAiSettings,u8 *,AI_SETTING_UNIT13_PERCENT)){
M2C_FIELD(&gAiCommand,u8 *,AI_COMMAND_UNIT)=13;
}else{return 0;}
CommitAiAction(targetIndex);return 1;
}

/* Whether unit kind 24 can enter terrain type `terrain`: look up the kind's
 * movement type, then that type's row in the army's movement-cost table, and
 * require a positive cost. */
u8 IsKind24TerrainPassable(s32 terrain) {
    extern M2C_UNK gUnitKindStats;
    extern M2C_UNK gMovementCostTable;
    u8 result;
    u32 row = M2C_FIELD(&gUnitKindStats, u8 *, 24 * UNIT_KIND_STATS_SIZE + UNIT_KIND_STATS_MOVETYPE);
    s8 *table = M2C_FIELD(&gMovementCostTable, s8 **, ARMY_DATA_MOVE_COSTS) + row * 32;
    if (table[terrain & MAP_TERRAIN_KIND_MASK] > 0) result = 1; else result = 0;
    return result;
}

#pragma push
#pragma opt_strength_reduction off
/* Walks the movement grid of the current map and, for every reachable cell whose
 * terrain unit kind 24 can cross, gives its still-negative (out-of-range)
 * orthogonal neighbours the given grid marker. */
void MarkAdjacentCellsForKind24(s32 marker) {
    extern void **gCurrentMap;
    u8 IsKind24TerrainPassable(s32);
    s32 y, x;
    s8 value;
    void *base = *gCurrentMap;

    y = 0;
    if (y >= M2C_FIELD(base, u16 *, MAP_HEIGHT)) return;
    value = marker;
    do {
        for (x = 0; x < M2C_FIELD(base, u16 *, MAP_WIDTH); x++) {
            s8 *cell = M2C_FIELD((u8 *)base + y * 4, s8 **, MAP_GRID) + x;
            if (*cell >= 0 && marker != *cell &&
                IsKind24TerrainPassable(M2C_FIELD((u8 *)base + x + M2C_FIELD((u8 *)base + y * 2, u16 *, MAP_ROW_OFFSETS), u8 *, MAP_CELL_TERRAIN))) {
                if (x != 0) {
                    cell = M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, MAP_GRID) + x;
                    if (cell[-1] < 0) cell[-1] = value;
                }
                base = *gCurrentMap;
                if (x != M2C_FIELD(base, u16 *, MAP_WIDTH) - 1) {
                    cell = M2C_FIELD((u8 *)base + y * 4, s8 **, MAP_GRID) + x;
                    if (cell[1] < 0) cell[1] = value;
                }
                if (y != 0) {
                    cell = M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, MAP_GRID - 4);
                    if (cell[x] < 0) cell[x] = value;
                }
                base = *gCurrentMap;
                if (y != M2C_FIELD(base, u16 *, MAP_HEIGHT) - 1) {
                    cell = M2C_FIELD((u8 *)base + y * 4, s8 **, MAP_GRID + 4);
                    if (cell[x] < 0) cell[x] = value;
                }
            }
            base = *gCurrentMap;
        }
        y++;
    } while (y < M2C_FIELD(base, u16 *, MAP_HEIGHT));
}
#pragma pop
/* Counts the current player's units of `kind` that are empty (carry no unit), in
   the 0x33-unit group that starts after the player's first unit id. */
s32 CountEmptyUnitsOfKind(s32 kind) {
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s32 count = 0;
    s32 unitId;
    void *base = *gCurrentMap;
    u16 firstUnitId = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];

    for (unitId = firstUnitId + 1;
         unitId < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN;
         unitId++) {
        UnkStruct_ov000_021A860C *unit = &((UnkStruct_ov000_021A860C *)((u8 *)base + MAP_UNIT_RECORDS))[unitId];
        u32 unitKind = unit->unk0;
        if (unitKind != 0 && unitKind == kind && unit->unkC[0] == 0) count++;
    }
    return count;
}

/* Counts the current player's capture-capable units that are still ready to act
 * this turn. */
s32 CountReadyCaptureUnits(void) {
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s32 IsCaptureKind(s32);
    s32 readyCaptures = 0;
    s32 unitId;
    void *base = *gCurrentMap;
    u16 firstUnitId = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];

    for (unitId = firstUnitId + 1;
         unitId < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN;
         unitId++) {
        UnkStruct_ov000_021A860C *unit = &((UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS))[unitId];
        u32 kind = unit->unk0;
        if (kind != 0 && IsCaptureKind(kind) != 0 && ((UnkState_021a36e4 *)unit)->state == UNIT_STATE_READY) readyCaptures++;
    }
    return readyCaptures;
}

/* Counts the current player's non-capture units (of the 0x33-unit group that
 * starts after the player's first id) that are still ready to act this turn. */
s32 CountReadyCombatUnits(void) {
    extern void **gCurrentMap;
    extern u16 gPlayerUnitIdBase[];
    s32 IsCaptureKind(s32);
    s32 readyCombat = 0;
    s32 unitId;
    void *base = *gCurrentMap;
    u16 firstUnitId = gPlayerUnitIdBase[M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER)];

    for (unitId = firstUnitId + 1;
         unitId < gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)] + MAP_UNIT_GROUP_SCAN;
         unitId++) {
        UnkStruct_ov000_021A860C *unit = &((UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS))[unitId];
        u32 kind = unit->unk0;
        if (kind != 0 && IsCaptureKind(kind) == 0 && ((UnkState_021a36e4 *)unit)->state == UNIT_STATE_READY) readyCombat++;
    }
    return readyCombat;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
s32 PlanUnitKind25Action(void);
#pragma pop
/* Decide whether the AI builds a kind-25 unit now: the build flag must be set and
 * the unit affordable, an existing kind-25 action wins, and otherwise a target
 * must exist with enough ready capture units waiting for the empty units. */
s32 TryBuildUnitKind25(void);

