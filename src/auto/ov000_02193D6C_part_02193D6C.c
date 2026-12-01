/* Split from ov000_02193D6C.c; original range 0x02193D6C–0x02194370. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
#include "ov000_unit_entry.h"
typedef struct { u16 x:6; u16 y:6; u16 unk:2; u16 state:2; } Position_02194090;
#include "ov000_unit_entry.h"
extern void **gCurrentMap;
extern void *gAiCommandState;
extern u16 gPlayerUnitIdBase[];
extern M2C_UNK gUnitKindStats;
#define MAP (*gCurrentMap)
#define SEL M2C_FIELD(MAP,u8**,0x52d0)
#define KIND(p) ((u32)((p)[0]<<26)>>26)
#define INFO ((u8*)&gUnitKindStats)
#define ROW(y) M2C_FIELD(MAP+(y)*2,u16*,0x3758)
#define CELL(x,y,off) M2C_FIELD(MAP+(x)+ROW(y),u8*,off)
#define COST(x,y,off) M2C_FIELD(MAP+(x)+ROW(y),s8*,off)
#define PATH(x,y) M2C_FIELD(MAP+(y)*4,s8**,0x52e8)[x]

#pragma opt_strength_reduction off
/* AI destination scan for the Rig (kind 13): pick a plain or shoal cell to build
 * a temporary airfield (plain) or temporary port (shoal) on, preferring the cell
 * farthest from the AI's other builders and properties that is least exposed to
 * enemy threat, then move the AI's cursor there. */
void SelectAiRigBuildDestination(s32 force) {
    s32 GetCaptureTurnsLeft(void *);
    s32 IsAllyUnitAtCell(s16, s16);
    u8 IsPlainOrShoalTerrain(s32, s32);
    s32 func_ov000_02193a40(s32, s32, s32);
    UnkStruct_ov000_021A860C *unit = (UnkStruct_ov000_021A860C *)SEL;
    s32 bestX, bestY, bestScore, bestCost;
    s32 score, cost, x, y;
    s16 rowY;
    void *map;
    if (unit->unk0 != UNIT_KIND_RIG) return;
    if (!((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO) << 21) >> 28)) return;
    if (unit->unkC[0]) return;                     /* the Rig must carry nothing to build */
    if (!CanSaveHiddenTerrainMap()) return;
    if (!force && GetCaptureTurnsLeft(SEL) >= 5) return;
    unit = (UnkStruct_ov000_021A860C *)SEL;
    if ((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 16) >> 27)
        SetMapCursor(unit->unk1[0], unit->unk1[1], 24, 0, 0);
    BuildUnitMoveRange(SEL);
    bestY = 9999;
    bestX = bestY;
    bestScore = -1;
    bestCost = 0x7fff;
    map = MAP;
    for (y = 0; y < M2C_FIELD(map, u16 *, MAP_HEIGHT); ++y) {
        x = 0;
        if (x < M2C_FIELD(map, u16 *, MAP_WIDTH)) {
            rowY = (s16)y;
            do {
                if (M2C_FIELD(map + y * 4, s8 **, MAP_GRID)[x] >= 0 &&
                    !IsAllyUnitAtCell((s16)x, rowY) && IsPlainOrShoalTerrain(x, y)) {
                    u8 terrain = CELL(x, y, MAP_CELL_TERRAIN) & MAP_TERRAIN_KIND_MASK;
                    /* The terrain predicate above admits only plain and shoal. */
                    switch (terrain) {
                    case MAP_TERRAIN_PLAIN:
                        if (!(((u32)(M2C_FIELD(gAiCommandState, u16 *, AI_COMMAND_STATE_MODE) << 26) >> 29) & 2)) break;
                        score = func_ov000_02193a40(x, y, 1);
                        goto choose;
                    case MAP_TERRAIN_SHOAL:
                        if (!(((u32)(M2C_FIELD(gAiCommandState, u16 *, AI_COMMAND_STATE_MODE) << 26) >> 29) & 4)) break;
                        score = func_ov000_02193a40(x, y, 0);
                    default:
                    choose:
                        if (!force && score <= 5) break;
                        if (bestScore <= score) {
                            u8 *cell;
                            map = MAP;
                            cell = (u8 *)map + x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
                            cost = M2C_FIELD(cell, u8 *, MAP_CELL_THREAT_DIRECT) + M2C_FIELD(cell, u8 *, MAP_CELL_THREAT_INDIRECT);
                            if (bestScore == score) {
                                if (bestCost < cost) break;
                                if (bestCost == cost && M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_TIEBREAK) < 50) break;
                            }
                            bestX = x;
                            bestY = y;
                            bestScore = score;
                            bestCost = cost;
                        }
                        break;
                    }
                }
                map = MAP;
            } while (++x < M2C_FIELD(map, u16 *, MAP_WIDTH));
        }
    }
    if (bestScore == -1) return;
    ClearUnitMoveTarget();
    SetMapCursor((s16)bestX, (s16)bestY, 24, 0, 0);
}
#pragma opt_strength_reduction reset
/* Scan reachable cells for a current-player unit that can attack the highlighted unit and move the cursor to it. */
void SelectAttackingUnit(void) {
#pragma opt_strength_reduction off
 u8 *unit;
 s32 foundX=-1, foundY=-1, foundKind=0, cellX,cellY;
 u8 *map;
 BuildUnitMoveRange(SEL);
 for(cellY=0;cellY<M2C_FIELD(MAP,u16*,0x5146);cellY++){
  for(cellX=0;cellX<M2C_FIELD(MAP,u16*,0x5144);cellX++){
   map=MAP;
   if((*(s8 **)(map+0x52e8+cellY*4))[cellX]<0)continue;
   if(!map[cellX+*(u16*)(map+0x3758+cellY*2)])continue;
   if(!IsCurrentPlayerUnit(map[cellX+*(u16*)(map+0x3758+cellY*2)+0x508]))continue;
   map=MAP;
   unit=map+0x59a4+14*(s16)map[cellX+*(u16*)(map+0x3758+cellY*2)];
   if(!(INFO[((UnkStruct_ov000_021A860C*)unit)->unk0*0x70+0x13]&0x20))continue;
   if(IsMidActionStep(((UnkStruct_ov000_021A860C*)unit)->unkB))continue;
   if(!CanUnitAttackKind(unit,((UnkStruct_ov000_021A860C*)SEL)->unk0))continue;
   if(foundKind!=0 && foundKind!=24){
    if(foundKind!=25)continue;
    if(((UnkStruct_ov000_021A860C*)unit)->unk0==24)continue;
   }
   foundX=cellX;foundY=cellY;foundKind=((UnkStruct_ov000_021A860C*)unit)->unk0;
  }
 }
 if(foundX==-1)return;
 ((Position_02194090 *)(SEL+8))->state=0;
 if(((UnkStruct_ov000_021A860C*)SEL)->unkB==2 || ((UnkStruct_ov000_021A860C*)SEL)->unkB==5){
  ((UnkStruct_ov000_021A860C*)SEL)->unkB=0;
  ((Position_02194090 *)(SEL+8))->x=63;
  ((Position_02194090 *)(SEL+8))->y=63;
 }
 map=MAP;
 unit=map+0x59a4+14*map[foundX+*(u16*)(map+0x3758+foundY*2)];
 ((Position_02194090 *)(unit+8))->x=(u16)foundX;
 ((Position_02194090 *)(unit+8))->y=(u16)foundY;
 ClearUnitMoveTarget();
 SetMapCursor((s16)foundX,(s16)foundY,7,0,0);
}

#pragma push
#pragma opt_strength_reduction off
void PlanProductionSiteDestination(void);
#pragma pop
