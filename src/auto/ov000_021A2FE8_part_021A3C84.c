/* Split from ov000_021A2FE8.c; original range 0x021A3C84–0x021A3DAC. */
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
s32 PlanUnitKind25Action(void);
#pragma pop
/* Decide whether the AI builds a kind-25 unit now: the build flag must be set and
 * the unit affordable, an existing kind-25 action wins, and otherwise a target
 * must exist with enough ready capture units waiting for the empty units. */
s32 TryBuildUnitKind25(void){
 s32 GetUnitBuildCost(u16,s32);s32 HasAiBuildFlag(s32);s32 PlanUnitKind25Action(void);
 s32 FindAiTargetByCaptureDistance(s32);s32 FindAiTargetOfType(s32);s32 CountPlayerUnitsOfKind(s32);void CommitAiAction(s32);
 extern void **gCurrentMap;extern M2C_UNK gAiCommand;
 void *map;u16 playerId;s32 targetIndex,kind24Count,kind25Count,readyCapture,x,y,z;
 if(!HasAiBuildFlag(AI_BUILD_FLAG_UNIT_25))return 0;
 map=*gCurrentMap;playerId=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER);
 if(GetUnitBuildCost(playerId,25)*10>M2C_FIELD((u8 *)map+playerId*MAP_PLAYER_STRIDE,s32 *,PLAYER_FUNDS_OFF))return 0;
 if(PlanUnitKind25Action()==1)return 1;
 targetIndex=FindAiTargetByCaptureDistance(3);if(targetIndex==-1){targetIndex=FindAiTargetOfType(3);if(targetIndex==-1)return 0;}
 kind24Count=CountPlayerUnitsOfKind(24);kind25Count=CountPlayerUnitsOfKind(25);
 readyCapture=CountReadyCaptureUnits();if(!readyCapture)return 0;
 if(kind24Count+kind25Count){x=CountEmptyUnitsOfKind(24);y=CountEmptyUnitsOfKind(25)+1;z=x-(CountReadyCombatUnits()>>2);if(z<0)z=0;if(readyCapture<(y+z)*4)return 0;}
 M2C_FIELD(&gAiCommand,u8 *,AI_COMMAND_UNIT)=25;CommitAiAction(targetIndex);return 1;
}

