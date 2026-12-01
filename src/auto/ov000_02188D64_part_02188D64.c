/* Split from ov000_02188D64.c; original range 0x02188D64–0x02189248. */
#include "common.h"
#include "battle_map.h"
#include "ov000_unit_entry.h"


/* Picks the carried unit the cursor's unit will command (a foot unit, else the
 * non-transport one), opens the action handler for that unit's action state,
 * then restores the carry order. */
void SelectCarriedUnitAction(void) {
    extern void **gCurrentMap;
    extern u8 *gAiCommandState;
    s32 IsFootUnitKind(s32);
    s32 HasEnemyPlayer(void);
    s32 PlayerHasHq(u16);
    void AiPrioritiseFootUnitProduction(void);
    void AiPrioritiseAttackUnitProduction(void);
    void AiPrioritiseEnemyHqProduction(void);
    void AiPrioritisePropertyCapture(void);
    void AiPrioritiseReachPlayerHq(void);
    void AiPrioritiseAssignedMoveTarget(void);
    UnkStruct_ov000_021A860C *sel, *unit;
    u8 id, tmp;

    sel = M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT);
    id = sel->unkC[1];
    if (id && IsFootUnitKind(((UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS))[id].unk0) &&
        !IsFootUnitKind(((UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS))[M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT)->unkC[0]].unk0)) {
        {UnkStruct_ov000_021A860C *p = M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT); tmp = p->unkC[0]; p->unkC[0] = p->unkC[1]; M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT)->unkC[1] = tmp;}
        M2C_FIELD(gAiCommandState, u16 *, 8) |= 64;
    }
    sel = M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT);
    id = sel->unkC[0];
    unit = (UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS + (s16)id * 14);
    if (unit->unk0 == 13 && sel->unkC[1]) {
        sel->unkC[0] = sel->unkC[1];
        M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT)->unkC[1] = id;
        unit = (UnkStruct_ov000_021A860C *)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS + M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT)->unkC[0] * 14);
        M2C_FIELD(gAiCommandState, u16 *, 8) |= 64;
    }
    if (IsFootUnitKind(unit->unk0) || unit->unk0 == 13) AiPrioritiseFootUnitProduction();
    else switch (unit->unkB) {
    case 0: case 1: AiPrioritiseAttackUnitProduction(); break;
    case 2: if (HasEnemyPlayer() == 1) AiPrioritiseEnemyHqProduction(); else AiPrioritiseAttackUnitProduction(); break;
    case 3: case 4: AiPrioritisePropertyCapture(); break;
    case 5: if (PlayerHasHq(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)) == 1) AiPrioritiseReachPlayerHq(); else AiPrioritisePropertyCapture(); break;
    case 7: case 8: case 9: AiPrioritiseAssignedMoveTarget(); break;
    }
    if (M2C_FIELD(gAiCommandState, u16 *, 8) & 64) {
        {UnkStruct_ov000_021A860C *p = M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT); tmp = p->unkC[0]; p->unkC[0] = p->unkC[1]; M2C_FIELD(*gCurrentMap, UnkStruct_ov000_021A860C **, MAP_CURSOR_UNIT)->unkC[1] = tmp;}
        M2C_FIELD(gAiCommandState, u16 *, 8) &= ~64;
    }
}

#pragma opt_common_subs off
#pragma opt_strength_reduction off
/* Finds the cheapest tile orthogonally adjacent to (x,y) that the current
 * player may enter: passable, usable terrain, and either empty or held by one
 * of the player's direct-combat units. Writes its x,y to out and returns 1, or
 * returns 0 when no such tile exists. */
s32 FindAdjacentPassableTile(s32 x,s32 y,s16 *out) {
extern void **gCurrentMap;
extern u8 gUnitKindStats[];
s32 IsUnitProductionTerrain(s32); s32 IsCurrentPlayerUnit(s16); s32 GetUnitAttackClass(s32);
s32 row; s32 negDy,minX,maxY;
register s32 unitId,dy,col,rowIndex,maxX;
s32 dist,kind,cost,zero,adx;
void *base;
out[0]=0x270f;
minX=x-1;
if(minX<0)minX=0;
rowIndex=y-1;
if(rowIndex<0)rowIndex=0;
base=*gCurrentMap;
maxX=M2C_FIELD(base,u16*,MAP_WIDTH)-1;
if(x+1<maxX)maxX=x+1;
maxY=M2C_FIELD(base,u16*,MAP_HEIGHT)-1;
if(y+1<maxY)maxY=y+1;
for(;rowIndex<=maxY;rowIndex++){
col=minX;
if(col<=maxX){
dy=y-rowIndex;negDy=rowIndex-y;row=rowIndex;
do {
dist=0;
adx=x-col;
if(adx>0)dist=adx+dist;else dist=(col-x)+dist;
if(dy>0)dist=dist+dy;else dist=dist+negDy;
if(dist>=1&&dist<=1){
base=*gCurrentMap;
cost=M2C_FIELD(M2C_FIELD(base+rowIndex*4,s8**,MAP_GRID),s8*,col);
if(cost>=0&&cost<=110){
if(IsUnitProductionTerrain(M2C_FIELD(base+col+M2C_FIELD(base+rowIndex*2,u16*,MAP_ROW_OFFSETS),u8*,MAP_CELL_TERRAIN))){
base=*gCurrentMap;
unitId=M2C_FIELD(base+col,u8*,M2C_FIELD(base+rowIndex*2,u16*,MAP_ROW_OFFSETS));
if(unitId){
if(!IsCurrentPlayerUnit((s16)unitId))goto next;

base=*gCurrentMap;
kind=(u32)(M2C_FIELD(base+unitId*MAP_UNIT_STRIDE,u8*,MAP_UNIT_RECORDS)<<26)>>26;
if((gUnitKindStats[kind*112+19]&7)||GetUnitAttackClass(kind)==1)goto next;
}
{
if(out[0]==0x270f||M2C_FIELD(M2C_FIELD(*gCurrentMap+rowIndex*4,s8**,MAP_GRID),s8*,col)<=M2C_FIELD(M2C_FIELD(*gCurrentMap+out[1]*4,s8**,MAP_GRID),s8*,out[0])){
out[0]=col;out[1]=(s16)row;
}
}
}
}
}
next:
col++;
}while(col<=maxX);
}
}
if(out[0]==0x270f)return 0;return 1;
}
#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 func_ov000_02189248(u8 *arg0,s16 *out);
#pragma opt_common_subs off
#pragma opt_strength_reduction on
void func_ov000_021895bc(void);
