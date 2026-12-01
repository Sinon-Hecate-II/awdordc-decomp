/* Split from ov000_021959CC.c; original range 0x021959CC–0x02195EA4. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 kind:6; u8 flags:2; } UnitKind959;

#pragma opt_propagation off
s32 func_ov000_021959cc(s32 x,s32 y,s32 data,s32 radius){
s32 IsCellTerrainExcludedForPlayer(s32,s32,s32);s32 IsUnitOnCurrentTeam(s32);s32 GetAttackDamage(M2C_UNK,M2C_UNK,s32);
extern void **gCurrentMap;
s32 sy;
s32 left;
s32 bottom;
s32 i,dy,top,right,ny;
void *base;
s32 d;
left=x-radius;if(left<0)left=0;
top=y-radius;if(top<0)top=0;
base=*gCurrentMap;right=M2C_FIELD(base,u16 *,0x5144)-1;
if(x+radius<right)right=x+radius;
bottom=M2C_FIELD(base,u16 *,0x5146)-1;if(y+radius<bottom)bottom=y+radius;
for(;top<=bottom;top++)for(i=left;i<=right;i++){
dy=y-top;ny=top-y;sy=top;
d=0;if(x-i>0)d+=x-i;else d+=i-x;
if(dy>0)d+=dy;else d+=ny;
if(d>=0&&d<=radius){
base=*gCurrentMap;
if(IsCellTerrainExcludedForPlayer(M2C_FIELD(base,u16 *,0x52a4),(s16)i,(s16)sy)!=0)continue;
base=*gCurrentMap;
d=*((u8 *)base+i+M2C_FIELD((u8 *)base+((u32)top<<1),u16 *,0x3758));
if(!d)continue;
if(IsUnitOnCurrentTeam(d)!=0)continue;
base=*gCurrentMap;
d=*((u8 *)base+i+M2C_FIELD((u8 *)base+((u32)top<<1),u16 *,0x3758));
if(GetAttackDamage(data,((UnitKind959 *)((u8 *)base+d*14+0x59a4))->kind,0)>=30)return 1;
}
}
return 0;
}
#pragma opt_propagation reset
#pragma opt_strength_reduction off
s32 func_ov000_02195b80(s16 *out) {
    s32 IsPropertyTerrain(s32);
    s32 FloodFillUnitRange(u8, u8, u32, s32, s32);
    void SelectMapLayer(void *);
    void BuildUnitMoveRange(void *);
    s32 IsAllyUnitAtCell(s16, s16);
    s32 IsValidMoveCell(s16, s16);
    s32 GetUnitAttackRangeMax(void *);
    extern void **gCurrentMap;
    extern u8 gUnitKindFlags[];
    extern s8 gTerrainPropertyType[];
    extern void *gAiUnitTypeTuning;
    UnitKind959 *acting;
    s32 kind;
    u8 kindFlags;
    s32 y, x, targetX = -1, bestCost = 0x7fff, occupied = 0, targetY = -1;
    u8 *map;
    acting = M2C_FIELD(*gCurrentMap, UnitKind959 **, MAP_CURSOR_UNIT);
    kind = acting->kind;
    kindFlags = gUnitKindFlags[kind * 0x70];
    if (kindFlags & 0x20) return 0;
    FloodFillUnitRange(M2C_FIELD(acting, u8 *, MAP_UNIT_X), M2C_FIELD(acting, u8 *, MAP_UNIT_Y), kind, 110, 0);
    SelectMapLayer((u8 *)*gCurrentMap + 0x2338);
    BuildUnitMoveRange(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT));
    SelectMapLayer((u8 *)*gCurrentMap + 0x1e30);
    for (y = 0; y < M2C_FIELD(*gCurrentMap, u16 *, MAP_HEIGHT); y++) {
        for (x = 0; x < M2C_FIELD(*gCurrentMap, u16 *, MAP_WIDTH); x++) {
            u16 rowOffset;
            u8 terrain;
            s32 range;
            u8 *cell;
            if (M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, MAP_GRID)[x] < 0) continue;
            map = (u8 *)*gCurrentMap;
            rowOffset = M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            terrain = M2C_FIELD(map + x + rowOffset, u8 *, MAP_CELL_TERRAIN);
            if (!IsPropertyTerrain(terrain & MAP_TERRAIN_KIND_MASK)) continue;
            map = (u8 *)*gCurrentMap;
            rowOffset = M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            terrain = M2C_FIELD(map + x + rowOffset, u8 *, MAP_CELL_TERRAIN);
            if (gTerrainPropertyType[terrain & MAP_TERRAIN_KIND_MASK] != 0) continue;
            if (M2C_FIELD(map, u16 *, MAP_CURRENT_OWNER) != (terrain & MAP_TERRAIN_OWNER_MASK)) continue;
            range = GetUnitAttackRangeMax(M2C_FIELD(map, void **, MAP_CURSOR_UNIT));
            if (!func_ov000_021959cc((s16)x, (s16)y, M2C_FIELD(*gCurrentMap, UnitKind959 **, MAP_CURSOR_UNIT)->kind, (u8)range)) continue;
            map = (u8 *)*gCurrentMap;
            rowOffset = M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
            cell = map + x + rowOffset;
            if (M2C_FIELD(cell, u8 *, 0x2d48) >= ((u8 *)gAiUnitTypeTuning)[2]) continue;
            if (M2C_FIELD(cell, s8 *, 0x2338) >= 0) {
                if (IsAllyUnitAtCell((s16)x, (s16)y)) continue;
                if (!IsValidMoveCell((s16)x, (s16)y)) continue;
                if (occupied && bestCost < M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, MAP_GRID)[x]) continue;
                occupied = 1;
            } else {
                if (occupied || bestCost < M2C_FIELD(map + y * 4, s8 **, MAP_GRID)[x]) continue;
            }
            targetX = x;
            targetY = y;
            bestCost = M2C_FIELD((u8 *)*gCurrentMap + y * 4, s8 **, MAP_GRID)[x];
        }
    }
    if (bestCost == 0x7fff) return 0;
    out[0] = targetX;
    out[1] = targetY;
    return 1;
}
#pragma opt_strength_reduction reset

/* Chooses the selected AI unit's step-4 destination: an indirect unit looks for a
 * tile to attack from (func_ov000_02195b80), anything else for a property to head
 * to; a destination the unit may not end its move on is dropped, otherwise the
 * move is planned to it. */
void PlanAiStep4Destination(void);

/* Return-to-HQ destination for the selected AI unit (AI state 5): marks the unit's
   movement range and, when the current player has an HQ and the unit can reach it,
   writes the HQ tile to `out` and returns 1; otherwise returns 0.  Kinds whose flag
   0x20 is set are excluded. */
s32 SelectHqDestination(s16 *out);

/* Plan the selected AI unit's return to its HQ: pick a reachable HQ tile and plan
 * the move there. */
void PlanHqDestination(void);

/* Resolve the selected AI unit's attack destination (AI steps 7 and 9): take the
 * unit's assigned AI move target, or its own tile when it has none, and, once the
 * tile is confirmed on the grid, move the position to a firing tile within range
 * of it (FindAttackPosition); write the result to outPos and return 0 when no
 * tile is found. */
s32 SelectAttackDestination(s16 *outPos);

/* Plan the selected AI unit's attack-move destination: pick a firing tile for its
 * assigned attack target (SelectAttackDestination), drop it when that tile is not a
 * usable move target, otherwise plan the move to it. */
void PlanReachableAttackDestination(void);

/* For the selected AI unit (state 8): fill in its movement range, set its packed
   MAP_UNIT_TARGET word to its own cell when it holds no target yet, and return the
   target cell - x in bits 0..5, y in bits 6..11 - through outPos when the unit can
   reach it.  Returns 0 when the target cell is unreachable. */
s32 SelectAssignedMoveDestination(s16 *outPos);

/* Plan the selected AI unit's capture move: take its assigned move target and,
 * when the destination is not rejected, plan the move to it. */
void PlanCaptureMoveDestination(void);

/* Returns 1 when an active player on the opposing team has a unit selected. */
s32 HasEnemySelectedUnit(void);

/* Plan an attack on the enemy HQ: refresh the current unit's move range and
 * threat map, pick a destination next to the enemy HQ, and confirm the unit can
 * attack from there; on success writes the position to outPos and returns 1. */
s32 FindEnemyHqAttackPosition(s16 *outPos);

/* Plan the selected AI unit's attack on the enemy HQ: find an attack position
 * beside the HQ and, when the destination is not rejected, plan the move to it. */
void PlanEnemyHqAttackDestination(void);

#pragma opt_strength_reduction off
/* Picks the destination the selected AI unit moves to, dispatched on the unit's
   AI state (MAP_UNIT_AI_STATE low nibble); writes the target tile to outPos and
   returns 0 when no destination could be chosen. */
s32 func_ov000_02196430(s16 *outPos);

#pragma opt_strength_reduction off
/* AI: pick the cheapest enemy-owned property the selected unit can attack, find
 * a firing position next to it and plan the move there. */
void SelectPropertyAttackDestination(void);
#pragma opt_strength_reduction reset
void SelectPortDestination(void);

