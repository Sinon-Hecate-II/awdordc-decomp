/* Split from ov000_021959CC.c; original range 0x02195EA4–0x021967FC. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind959;

#pragma opt_propagation off
s32 func_ov000_021959cc(s32 x,s32 y,s32 data,s32 radius);
#pragma opt_propagation reset
#pragma opt_strength_reduction off
s32 func_ov000_02195b80(s16 *out);
#pragma opt_strength_reduction reset

/* Chooses the selected AI unit's step-4 destination: an indirect unit looks for a
 * tile to attack from (func_ov000_02195b80), anything else for a property to head
 * to; a destination the unit may not end its move on is dropped, otherwise the
 * move is planned to it. */
void PlanAiStep4Destination(void) {
    s32 GetUnitAttackClass(u32);
    s32 func_ov000_02195b80(s16 *);
    s32 SelectPropertyDestination(s16 *);
    s32 IsMoveDestinationAllowed(s16,s16);
    void PlanMoveDestination(s16,s16);
    extern void **gCurrentMap;
    s16 destination[2];
    if (GetUnitAttackClass((u32)(*M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT)<<26)>>26)==UNIT_ATTACK_INDIRECT) {
        if (func_ov000_02195b80(destination)==0) return;
    } else {
        if (SelectPropertyDestination(destination)==0) return;
    }
    if (IsMoveDestinationAllowed(destination[0],destination[1])==0) return;
    PlanMoveDestination(destination[0],destination[1]);
}

/* Return-to-HQ destination for the selected AI unit (AI state 5): marks the unit's
   movement range and, when the current player has an HQ and the unit can reach it,
   writes the HQ tile to `out` and returns 1; otherwise returns 0.  Kinds whose flag
   0x20 is set are excluded. */
s32 SelectHqDestination(s16 *out) {
    s32 PlayerHasHq(u16);
    s32 FloodFillUnitRange(u8, u8, u32, s32, s32);
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags[];

    u8 *map;
    u8 *unit;
    u16 player;
    u8 *entry;
    s8 *grid;
    s8 gridValue;

    map = (u8 *)*gCurrentMap;
    unit = (u8 *)*(void **)(map + MAP_CURSOR_UNIT);
    if (gUnitKindFlags[((u32)(unit[MAP_UNIT_KIND] << 26) >> 26) * UNIT_KIND_STATS_SIZE] & 0x20) {
        return 0;
    }
    if (PlayerHasHq(*(u16 *)(map + MAP_CURRENT_PLAYER)) == 0) {
        return 0;
    }

    map = (u8 *)*gCurrentMap;
    unit = (u8 *)*(void **)(map + MAP_CURSOR_UNIT);
    FloodFillUnitRange(unit[MAP_UNIT_X], unit[MAP_UNIT_Y], (u32)(unit[MAP_UNIT_KIND] << 26) >> 26, 0x6e, 0);

    map = (u8 *)*gCurrentMap;
    player = *(u16 *)(map + MAP_CURRENT_PLAYER);
    entry = map + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
    grid = *(s8 **)(map + ((u32)(entry[PLAYER_REC_HQ_Y] << 25) >> 23) + MAP_GRID);
    gridValue = grid[entry[PLAYER_REC_HQ_X] & 0x7f];
    if (gridValue < 0) {
        return 0;
    }
    out[0] = (s16)(entry[PLAYER_REC_HQ_X] & 0x7f);

    map = (u8 *)*gCurrentMap;
    player = *(u16 *)(map + MAP_CURRENT_PLAYER);
    entry = map + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
    out[1] = (s16)(entry[PLAYER_REC_HQ_Y] & 0x7f);

    return 1;
}

/* Plan the selected AI unit's return to its HQ: pick a reachable HQ tile and plan
 * the move there. */
void PlanHqDestination(void) {
    s32 SelectHqDestination(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 target[2];

    if (SelectHqDestination(target) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(target[0], target[1]) == 0) {
        return;
    }
    PlanMoveDestination(target[0], target[1]);
}

/* Resolve the selected AI unit's attack destination (AI steps 7 and 9): take the
 * unit's assigned AI move target, or its own tile when it has none, and, once the
 * tile is confirmed on the grid, move the position to a firing tile within range
 * of it (FindAttackPosition); write the result to outPos and return 0 when no
 * tile is found. */
s32 SelectAttackDestination(s16 *outPos) {
    void GetAiUnitRange(void);
    void BuildAiUnitThreatRange(void);
    s32 FindAttackPosition(s16 *);
    extern void **gCurrentMap;

    u8 *map;
    void *unit;
    u16 target;
    s8 gridValue;
    s16 position[2];

    GetAiUnitRange();
    BuildAiUnitThreatRange();

    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
    if (((u32)(target << 26) >> 26) == MAP_UNIT_TARGET_NONE) {
        u8 value = *(u8 *)((u8 *)unit + MAP_UNIT_X);
        target = (target & ~MAP_UNIT_TARGET_X_MASK) | (value & MAP_UNIT_TARGET_X_MASK);
        *(u16 *)((u8 *)unit + MAP_UNIT_TARGET) = target;

        map = (u8 *)*gCurrentMap;
        unit = *(void **)(map + MAP_CURSOR_UNIT);
        target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
        {
            u8 value = *(u8 *)((u8 *)unit + MAP_UNIT_Y);
            target = (target & ~MAP_UNIT_TARGET_Y_MASK) | (((u32)value << 26) >> 20);
        }
        *(u16 *)((u8 *)unit + MAP_UNIT_TARGET) = target;
    }

    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
    gridValue = ((s8 **)(map + MAP_GRID))[((u32)(target << 20) >> 26)][((u32)(target << 26) >> 26)];
    if (gridValue < 0) {
        return 0;
    }

    position[0] = (s16)(((u32)(target << 26) >> 26));
    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
    position[1] = (s16)(((u32)(target << 20) >> 26));

    if (FindAttackPosition(position) == 0) {
        return 0;
    }
    outPos[0] = position[0];
    outPos[1] = position[1];
    return 1;
}

/* Plan the selected AI unit's attack-move destination: pick a firing tile for its
 * assigned attack target (SelectAttackDestination), drop it when that tile is not a
 * usable move target, otherwise plan the move to it. */
void PlanReachableAttackDestination(void) {
    s32 SelectAttackDestination(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 target[2];

    if (SelectAttackDestination(target) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(target[0], target[1]) == 0) {
        return;
    }
    PlanMoveDestination(target[0], target[1]);
}

/* For the selected AI unit (state 8): fill in its movement range, set its packed
   MAP_UNIT_TARGET word to its own cell when it holds no target yet, and return the
   target cell - x in bits 0..5, y in bits 6..11 - through outPos when the unit can
   reach it.  Returns 0 when the target cell is unreachable. */
s32 SelectAssignedMoveDestination(s16 *outPos) {
    s32 FloodFillUnitRange(u8, u8, u32, s32, s32);
    extern void **gCurrentMap;

    u8 *map;
    void *unit;
    u16 target;
    s8 gridValue;
    u32 targetX;

    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    FloodFillUnitRange(*(u8 *)((u8 *)unit + MAP_UNIT_X), *(u8 *)((u8 *)unit + MAP_UNIT_Y),
                   (u32)(*(u8 *)((u8 *)unit + MAP_UNIT_KIND) << 26) >> 26, 0x6e, 0);

    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
    if (((u32)(target << 26) >> 26) == MAP_UNIT_TARGET_NONE) {
        u8 v = *(u8 *)((u8 *)unit + MAP_UNIT_X);
        target = (target & ~MAP_UNIT_TARGET_X_MASK) | (v & MAP_UNIT_TARGET_X_MASK);
        *(u16 *)((u8 *)unit + MAP_UNIT_TARGET) = target;

        map = (u8 *)*gCurrentMap;
        unit = *(void **)(map + MAP_CURSOR_UNIT);
        target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
        {
            u8 v = *(u8 *)((u8 *)unit + MAP_UNIT_Y);
            target = (target & ~MAP_UNIT_TARGET_Y_MASK) | (((u32)v << 26) >> 20);
        }
        *(u16 *)((u8 *)unit + MAP_UNIT_TARGET) = target;
    }

    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
    gridValue = ((s8 **)(map + MAP_GRID))[((u32)(target << 20) >> 26)][((u32)(target << 26) >> 26)];
    targetX = (u32)(target << 26) >> 26;
    if (gridValue < 0) {
        return 0;
    }

    outPos[0] = (s16)targetX;

    map = (u8 *)*gCurrentMap;
    unit = *(void **)(map + MAP_CURSOR_UNIT);
    target = *(u16 *)((u8 *)unit + MAP_UNIT_TARGET);
    outPos[1] = (s16)(((u32)target << 20) >> 26);

    return 1;
}

/* Plan the selected AI unit's capture move: take its assigned move target and,
 * when the destination is not rejected, plan the move to it. */
void PlanCaptureMoveDestination(void) {
    s32 SelectAssignedMoveDestination(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 target[2];

    if (SelectAssignedMoveDestination(target) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(target[0], target[1]) == 0) {
        return;
    }
    PlanMoveDestination(target[0], target[1]);
}

/* Returns 1 when an active player on the opposing team has a unit selected. */
s32 HasEnemySelectedUnit(void) {
    s32 GetPlayerSelectedUnit(s32);
    s32 IsPlayerActive(s32);
    s32 IsSameTeam(u16, s32);
    extern void **gCurrentMap;
    s32 player;

    player = 1;
loop_1:
    if ((IsPlayerActive(player) != 0) && (IsSameTeam(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER), player) == 0) && (GetPlayerSelectedUnit(player) != 0)) {
        return 1;
    }
    player += 1;
    if (player >= MAX_PLAYERS) {
        return 0;
    }
    goto loop_1;
}

/* Plan an attack on the enemy HQ: refresh the current unit's move range and
 * threat map, pick a destination next to the enemy HQ, and confirm the unit can
 * attack from there; on success writes the position to outPos and returns 1. */
s32 FindEnemyHqAttackPosition(s16 *outPos) {
    void GetAiUnitRange();
    void BuildAiUnitThreatRange();
    s32 SelectEnemyHqDestination(s16 *);
    s32 FindAttackPosition(s16 *);
    s16 pos[2];

    GetAiUnitRange();
    BuildAiUnitThreatRange();
    if (SelectEnemyHqDestination(pos) == 0) {
        return 0;
    }
    if (FindAttackPosition(pos) == 0) {
        return 0;
    }
    outPos[0] = pos[0];
    outPos[1] = pos[1];
    return 1;
}

/* Plan the selected AI unit's attack on the enemy HQ: find an attack position
 * beside the HQ and, when the destination is not rejected, plan the move to it. */
void PlanEnemyHqAttackDestination(void) {
    s32 FindEnemyHqAttackPosition(s16 *);
    s32 IsMoveDestinationAllowed(s16, s16);
    void PlanMoveDestination(s16, s16);
    s16 target[2];

    if (FindEnemyHqAttackPosition(target) == 0) {
        return;
    }
    if (IsMoveDestinationAllowed(target[0], target[1]) == 0) {
        return;
    }
    PlanMoveDestination(target[0], target[1]);
}

#pragma opt_strength_reduction off
/* Picks the destination the selected AI unit moves to, dispatched on the unit's
   AI state (MAP_UNIT_AI_STATE low nibble); writes the target tile to outPos and
   returns 0 when no destination could be chosen. */
s32 func_ov000_02196430(s16 *outPos) {
    s32 FindEnemyUnitAttackPosition(s16 *);
    s32 HasEnemyPlayer(void);
    s32 FindEnemyHqAttackPositionAlt(s16 *);
    s32 SelectCapturablePropertyDestination(s16 *);
    s32 SelectPropertyDestination(s16 *);
    s32 PlayerHasHq(u16);
    s32 SelectHqDestination(s16 *);
    s32 SelectAttackDestination(s16 *);
    s32 SelectAssignedMoveDestination(s16 *);
    s32 HasEnemySelectedUnit(void);
    s32 FindEnemyHqAttackPosition(s16 *);
    extern void **gCurrentMap;
    struct Nib { unsigned char lo : 4; unsigned char hi : 4; };

    u8 *map;
    u8 *unit;
    u32 aiState;

    map = (u8 *)*gCurrentMap;
    unit = (u8 *)*(void **)(map + MAP_CURSOR_UNIT);
    aiState = ((struct Nib *)(unit + MAP_UNIT_AI_STATE))->lo;

    switch (aiState) {
    case 0:
    case 1:
        if (FindEnemyUnitAttackPosition(outPos) == 0) {
            return 0;
        }
        break;
    case 2:
        if (HasEnemyPlayer() == 1) {
            if (FindEnemyHqAttackPositionAlt(outPos) == 0) {
                return 0;
            }
        } else {
            if (FindEnemyUnitAttackPosition(outPos) == 0) {
                return 0;
            }
        }
        break;
    case 3:
        if (SelectCapturablePropertyDestination(outPos) == 0) {
            return 0;
        }
        break;
    case 4:
        if (SelectPropertyDestination(outPos) == 0) {
            return 0;
        }
        break;
    case 5: {
        u16 player = *(u16 *)(map + MAP_CURRENT_PLAYER);
        if (PlayerHasHq(player) == 1) {
            if (SelectHqDestination(outPos) == 0) {
                return 0;
            }
        } else {
            if (SelectPropertyDestination(outPos) == 0) {
                return 0;
            }
        }
        break;
    }
    case 7:
    case 9:
        if (SelectAttackDestination(outPos) == 0) {
            return 0;
        }
        break;
    case 8:
        if (SelectAssignedMoveDestination(outPos) == 0) {
            return 0;
        }
        break;
    case 6:
        outPos[0] = (s16)unit[MAP_UNIT_X];
        outPos[1] = (s16)(((u8 *)*(void **)(((u8 *)*gCurrentMap) + MAP_CURSOR_UNIT))[MAP_UNIT_Y]);
        break;
    case 10:
        if (HasEnemySelectedUnit() == 1) {
            if (FindEnemyHqAttackPosition(outPos) == 0) {
                return 0;
            }
        } else {
            if (FindEnemyUnitAttackPosition(outPos) == 0) {
                return 0;
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

#pragma opt_strength_reduction off
/* AI: pick the cheapest enemy-owned property the selected unit can attack, find
 * a firing position next to it and plan the move there. */
void SelectPropertyAttackDestination(void) {
extern void **gCurrentMap; extern u8 **gAiCommandState;
s32 GetUnitAttackClass(u32); s32 GetUnitAttackRangeMax(void *);
void GetAiUnitRange(void); void BuildAiUnitThreatRange(void);
s32 IsTerrainOnUnitTeam(s32,u8); s32 func_ov000_0217d000(u32,s32);
s32 FindAttackPosition(s16 *); s32 IsMoveDestinationAllowed(s16,s16); void PlanMoveDestination(s16,s16);
s32 attackLimit; s32 terrain; s32 bestCost=0x7fff; s32 y,x; s16 target[2];
if(GetUnitAttackClass(((UnitKind959 *)M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT))->kind)==1)
attackLimit=GetUnitAttackRangeMax(M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT))+M2C_FIELD(gAiCommandState,u8 *,5);
else attackLimit=0;
GetAiUnitRange(); BuildAiUnitThreatRange();
for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,MAP_HEIGHT);y++){
for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,MAP_WIDTH);x++){
if(M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x]<0)continue;
terrain=M2C_FIELD((u8 *)*gCurrentMap+x+M2C_FIELD((u8 *)*gCurrentMap+y*2,u16 *,MAP_ROW_OFFSETS),u8 *,MAP_CELL_TERRAIN);
if(!(terrain&MAP_TERRAIN_OWNER_MASK))continue;
if(IsTerrainOnUnitTeam(M2C_FIELD(*gCurrentMap,s16 *,MAP_CURSOR_OWNER),(u8)terrain)==1)continue;
if(!func_ov000_0217d000(((UnitKind959 *)M2C_FIELD(*gCurrentMap,void **,MAP_CURSOR_UNIT))->kind,terrain))continue;
if(bestCost<=attackLimit){
if(M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x]>attackLimit)continue;
if(M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x]>=bestCost)goto accept;
continue;
}else if(M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x]>bestCost)continue;
accept:
target[0]=x;target[1]=y;
bestCost=M2C_FIELD((u8 *)*gCurrentMap+y*4,s8 **,MAP_GRID)[x];
}}
if(bestCost==0x7fff)return;
if(!FindAttackPosition(target))return;
if(!IsMoveDestinationAllowed(target[0],target[1]))return;
PlanMoveDestination(target[0],target[1]);
}
#pragma opt_strength_reduction reset
void SelectPortDestination(void);

