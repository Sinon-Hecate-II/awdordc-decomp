/* 7 functions from 0x0218E584 to 0x0218F468 (ov000), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct UnitKind18e584 { u8 kind:6; u8 flags:2; } UnitKind18e584;


#pragma opt_strength_reduction off
void SelectAiActionTargetInPlace(void) {
M2C_UNK FloodFillUnitRange(s32,s32,s32,s32,s32);
void SetMapCursor(u32,u32,u32,u32,u32);
u8 CanUnitAttackKind();
s32 IsCaptureTargetAt(void*,s32,s32);
s32 IsCaptureTargetAtAlt(void*,s32,s32);
u8 func_ov000_0217a8a0(s16,s16,s32);
void PlanMoveDestination(s32,s32);
void ClearUnitMoveTarget(void);
extern void **gCurrentMap;
extern void *gAiCommandState,*gAiUnitTypeTuning;
extern s8 gTerrainPropertyType[];
s32 bestX,bestY,x,y,best,score,cost;
u8 *selected,*unit;
u16 row;
u8 id;
func_ov000_0218df00();

selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
FloodFillUnitRange(selected[1],selected[2],((UnitKind18e584*)selected)->kind,0x6e,1);
bestY=-1;bestX=bestY;best=bestY+0x8000;

for(y=0;y<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5144);x++){
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
if(cost<0)goto next;
row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
id=(((u8*)*gCurrentMap)+x)[row];
if(id){
if(M2C_FIELD(((u8*)*gCurrentMap),u16*,0x52a8)!=(id&0xc0))goto next;
unit=((u8*)*gCurrentMap)+0x59a4+id*14;
if((((UnitKind18e584*)unit)->kind)!=0x15)goto next;
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if((((UnitKind18e584*)selected)->kind)==0x11)
if(cost<=best){bestX=x;bestY=y;best=score;}
if(cost>((u8*)gAiCommandState)[5])goto next;
if(!CanUnitAttackKind(unit))goto next;
SetMapCursor((s16)x,(s16)y,7,0,0);
}else{
if(!IsCaptureTargetAt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y)){

if(!IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y))goto next;
}
if(!func_ov000_0217a8a0(x,y,((u8*)gAiCommandState)[5]))goto next;

row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
if(M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2d48)>=((u8*)gAiUnitTypeTuning)[2])goto next;
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
score=cost;
if(gTerrainPropertyType[M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x1420)&31])score=cost+((u8*)gAiCommandState)[5];
if(cost<=((u8*)gAiCommandState)[5]){
if(func_ov000_02178778((s16)x,(s16)y)==1)goto next;

row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
if(M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2840)>((u8*)gAiUnitTypeTuning)[1] || M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2d48)>((u8*)gAiUnitTypeTuning)[2])goto next;
if(IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y)==1)score=0;
}
if(score<=best){bestX=x;bestY=y;best=score;}
}
next:
}
}
if(bestX==-1)return;
ClearUnitMoveTarget();

if(M2C_FIELD(((u8*)*gCurrentMap)+bestY*4,s8**,0x52e8)[bestX]<=((u8*)gAiCommandState)[5] && ((u8*)*gCurrentMap)[M2C_FIELD(((u8*)*gCurrentMap)+bestY*2,u16*,0x3758)+bestX]==0){
SetMapCursor((s16)bestX,(s16)bestY,2,0,0);return;
}
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if(IsCaptureTargetAt(selected,selected[1],selected[2])==1 && (M2C_FIELD(gAiCommandState,u16*,8)&0x80)){
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
SetMapCursor(selected[1],selected[2],2,0,0);return;
}
PlanMoveDestination(bestX,bestY);
}
#pragma opt_strength_reduction off
void SelectAiActionTargetAfterMove(void) {
M2C_UNK FloodFillUnitRange(s32,s32,s32,s32,s32);
void SetMapCursor(u32,u32,u32,u32,u32);
u8 CanUnitAttackKind();
s32 IsCaptureTargetAt(void*,s32,s32);
s32 IsCaptureTargetAtAlt(void*,s32,s32);
u8 func_ov000_0217a8a0(s16,s16,s32);
void PlanMoveDestination(s32,s32);
void ClearUnitMoveTarget(void);
extern void **gCurrentMap;
extern void *gAiCommandState,*gAiUnitTypeTuning;
extern s8 gTerrainPropertyType[];
s32 bestY,y,best,score,x,cost,bestX;
s16 buf[2];
u8 *selected,*unit;
u16 row;
u8 id;
s32 FindBestAdjacentTile(s32,s32,s16 *);
void MarkAdjacentCells(s8);
extern u8 gUnitKindStats[];

bestX=-1;bestY=bestX;best=bestX+0x8000;
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
FloodFillUnitRange(selected[1],selected[2],((UnitKind18e584*)selected)->kind,0x6e,1);
MarkAdjacentCells(0x6f);

for(y=0;y<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5146);y++){
for(x=0;x<M2C_FIELD(((u8*)*gCurrentMap),u16*,0x5144);x++){
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
if(cost<0)goto next;
row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
id=(((u8*)*gCurrentMap)+x)[row];
if(id){
if(M2C_FIELD(((u8*)*gCurrentMap),u16*,0x52a8)!=(id&0xc0))goto next;
unit=((u8*)*gCurrentMap)+0x59a4+id*14;
switch(((UnitKind18e584*)unit)->kind){
case 13:
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if(!gUnitKindStats[((UnitKind18e584*)selected)->kind*112+0x6a])goto next;
if(!(M2C_FIELD(unit,u16*,4)&1))goto next;
if(!FindBestAdjacentTile(x,y,buf))goto next;
if(M2C_FIELD(((u8*)*gCurrentMap)+buf[0]+M2C_FIELD(((u8*)*gCurrentMap)+buf[1]*2,u16*,0x3758),u8*,0x2d48)>=((u8*)gAiUnitTypeTuning)[2])goto next;
SetMapCursor(buf[0],buf[1],2,0,0);goto next;
case 21:break;case 23:goto case23;default:goto next;
}
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if((((UnitKind18e584*)selected)->kind)==0x11)
if(cost<=best){bestX=x;bestY=y;best=score;}
case23:
if(cost>((u8*)gAiCommandState)[5])goto next;
selected=M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0);
if(!CanUnitAttackKind(unit,((UnitKind18e584*)selected)->kind))goto next;
SetMapCursor((s16)x,(s16)y,7,0,0);
}else{
if(!IsCaptureTargetAt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y)){

if(!IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,y))goto next;
}
if(!func_ov000_0217a8a0(x,y,((u8*)gAiCommandState)[5]))goto next;

row=M2C_FIELD(((u8*)*gCurrentMap)+y*2,u16*,0x3758);
if(M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x2d48)>=((u8*)gAiUnitTypeTuning)[2])goto next;
cost=M2C_FIELD(((u8*)*gCurrentMap)+y*4,s8**,0x52e8)[x];
score=cost;
if(gTerrainPropertyType[M2C_FIELD(((u8*)*gCurrentMap)+x+row,u8*,0x1420)&31])score=cost+((u8*)gAiCommandState)[5];
if(IsCaptureTargetAtAlt(M2C_FIELD(((u8*)*gCurrentMap),u8**,0x52d0),x,(short)y)==1)score=0;
if(score<=best){bestX=x;bestY=y;best=score;}
}
next:
}
}
if(best==0x7fff)return;
ClearUnitMoveTarget();

if(M2C_FIELD(((u8*)*gCurrentMap)+bestY*4,s8**,0x52e8)[bestX]<=((u8*)gAiCommandState)[5] && ((u8*)*gCurrentMap)[M2C_FIELD(((u8*)*gCurrentMap)+bestY*2,u16*,0x3758)+bestX]==0){
SetMapCursor((s16)bestX,(s16)bestY,2,0,0);return;
}
PlanMoveDestination(bestX,bestY);
}
#pragma opt_strength_reduction reset
/* Choose what the AI's acting unit does: fall back to joining a unit when the
 * unit has no action yet, then find the attack or capture target for the action
 * state in its target word (move-then-act, or act from where it stands). */
void SelectAiActionTarget(void) {
    M2C_UNK func_ov000_0218dda4();
    M2C_UNK SelectJoinTarget();
    void SelectAiActionTargetAfterMove();
    void SelectAiActionTargetInPlace();
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 IsFootUnitKind(u32);
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    void *unit;
    void *acting;

    unit = M2C_FIELD(*gCurrentMap, void **, 0x52D0);
    if (IsCaptureTargetAtAlt(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2)) == 0) {
        SelectJoinTarget();
    }
    acting = M2C_FIELD(*gCurrentMap, void **, 0x52D0);
    if (((u32)(M2C_FIELD(acting, u16 *, 8) << 0x12) >> 0x1E) == 0) return;
    if (IsFootUnitKind((u32)(M2C_FIELD(acting, u8 *, 0) << 0x1A) >> 0x1A) != 0) func_ov000_0218dda4();
    M2C_FIELD(gAiCommandState, u8 *, 7) = (u8)(M2C_FIELD(gAiCommandState, u8 *, 7) | 2);
    switch ((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, 0x52D0), u16 *, 8) << 0x12) >> 0x1E) {
    case MAP_UNIT_ACTION_MOVE: SelectAiActionTargetAfterMove(); break;
    case MAP_UNIT_ACTION_STAY: SelectAiActionTargetInPlace(); break;
    }
}

/* Move-only counterpart of SelectAiActionTarget: when the acting unit has no
 * target yet, fall back to joining a neighbour; then, for units the AI ordered
 * to move, choose the tile the move ends on (an attack or capture target). */
void SelectAiMoveActionTarget(void) {
    M2C_UNK func_ov000_0218dda4();
    M2C_UNK SelectJoinTarget();
    void SelectAiActionTargetAfterMove();
    s32 IsCaptureTargetAtAlt(void *, s32, s32);
    s32 IsFootUnitKind(u32);
    extern void **gCurrentMap;
    extern void *gAiCommandState;
    u8 *unit;
    u8 *acting;

    unit = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
    if (IsCaptureTargetAtAlt(unit, M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y)) == 0) {
        SelectJoinTarget();
    }
    acting = M2C_FIELD(*gCurrentMap, u8 **, MAP_CURSOR_UNIT);
    if (((u32) (M2C_FIELD(acting, u16 *, MAP_UNIT_ACTION) << 0x12) >> 0x1E) != MAP_UNIT_ACTION_MOVE) {
        return;
    }
    if (IsFootUnitKind((u32) (M2C_FIELD(acting, u8 *, MAP_UNIT_KIND) << 0x1A) >> 0x1A) != 0) {
        func_ov000_0218dda4();
    }
    M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_FLAGS) = (u8) (M2C_FIELD(gAiCommandState, u8 *, AI_COMMAND_STATE_FLAGS) | 2);
    SelectAiActionTargetAfterMove();
}

/* AI: builds the cursor unit's move range, scans the map for the reachable
 * enemy it should attack (validated by IsSupplyTargetAt, target flag set, lowest
 * health), resolves a firing tile with FindBestAdjacentTile, then clears the
 * target flag and moves the cursor onto that tile (mode 6). */
void func_ov000_0218ef40(void) {
    s32 IsSupplyTargetAt(s32, s32);
    s32 FindBestAdjacentTile(s32, s32, s16 *);
    void SetMapCursor(u32, u32, u32, u32, u32);
    void BuildUnitMoveRange(void *);
    void MarkAdjacentCells(s8);
    extern void **gCurrentMap;

    s8 *gridRow;
    void *map;
    void *unit;
    void *bestUnit = 0;
    s32 cursorX = (s32)bestUnit - 1;
    s32 cursorY = cursorX;
    s32 bestHealth = 0x64;
    s32 x;
    s32 y;
    s16 pos[2];
    u16 rowOffset;
    u8 unitId;
    u32 kind;
    u16 flags;
    u8 health;
    s32 ok;

    map=*gCurrentMap;
    BuildUnitMoveRange(*(void **)((u8 *)map + 0x52D0));
    MarkAdjacentCells(0x6f);

    map=*gCurrentMap;
    y=0;
    if ((s32)*(u16 *)((u8 *)map + 0x5146) <= 0) goto outer_done;
outer_top:
    x = 0;
    if ((s32)*(u16 *)((u8 *)map + 0x5144) <= 0) goto width_done;
inner_top:
    gridRow = *(s8 **)((void **)((u8 *)map + 0x52E8) + y);
    if (gridRow[x] < 0) goto next_cell;
    rowOffset = *(u16 *)((u8 *)map + 0x3758 + y * 2);
    unitId = *((u8 *)map + x + rowOffset);
    unit = (void *)((u8 *)map + 0x59A4 + unitId * 14);
    kind = (u32)(*((u8 *)unit)<<26)>>26;
    if (kind == 0) goto next_cell;
    if (unit == *(void **)((u8 *)map + 0x52D0)) goto next_cell;
    ok = IsSupplyTargetAt(x, y);
    if (ok == 0) goto next_cell;
    flags = *(u16 *)((u8 *)unit + 8);
    if ((((u32)flags << 18) >> 30) != 1) goto next_cell;
    health = *((u8 *)unit + 10);
    if (bestHealth < (s32)((u32)(health<<25)>>25)) goto next_cell;
    ok = FindBestAdjacentTile(x, y, pos);
    if (ok == 0) goto next_cell;
    cursorX = pos[0];
    cursorY = pos[1];
    bestUnit = unit;
    bestHealth = (u32)(*((u8 *)unit+10)<<25)>>25;
next_cell:
    map=*gCurrentMap;
    x++;
    if (x < *(u16 *)((u8 *)map + 0x5144)) goto inner_top;
width_done:
    y++;
    if (y < *(u16 *)((u8 *)map + 0x5146)) goto outer_top;
outer_done:
    if (cursorX == -1) return;
    {
        u16 tmp = *(u16 *)((u8 *)bestUnit + 8);
        tmp = tmp & ~0x3000;
        *(u16 *)((u8 *)bestUnit + 8) = tmp;
        SetMapCursor((s16)cursorX, (s16)cursorY, 6, 0, 0);
    }
}

void func_ov000_0218f0ec(void) {
extern void **gCurrentMap; extern void *gAiCommandState;
s32 IsFootUnitKind(u32); void BuildUnitMoveRange(void *); void MarkAdjacentCells(s8); s32 IsPropertyOwnedByTeam(s32,s32,s32); s32 AreUnitIdsOnSameTeam(s32,s32); s32 WillCaptureCompleteThisTurn(void *); s32 IsCellVisibleToCurrentTeam(s16,s16); s32 FindBestAdjacentTile(s32,s32,s16 *); void AbortAiUnitAction(void); void ClearUnitMoveTarget(void); void SetMapCursor(u32,u32,u32,u32,u32);
u8 *unit; s32 x; s16 out[2]; s32 y;
if(!IsFootUnitKind((u32)(M2C_FIELD(M2C_FIELD(*gCurrentMap,void **,0x52d0),u8 *,0)<<26)>>26))return;
BuildUnitMoveRange(M2C_FIELD(*gCurrentMap,void **,0x52d0));
MarkAdjacentCells(111);
for(y=0;y<M2C_FIELD(*gCurrentMap,u16 *,0x5146);y++){
for(x=0;x<M2C_FIELD(*gCurrentMap,u16 *,0x5144);x++){
u8 *map=*gCurrentMap; s32 tile;
if(M2C_FIELD(M2C_FIELD(map+y*4,s8 **,0x52e8)+x,s8 *,0)<0)continue;
tile=M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0x1420);
if((tile&31)!=15 && (tile&31)!=17 && (tile&31)!=18)continue;
if((tile>>5)!=0){if(!IsPropertyOwnedByTeam(M2C_FIELD(map,u16 *,0x52a4),x,y))continue;}
map=*gCurrentMap;
unit=map+0x59a4+14*M2C_FIELD(map+x+M2C_FIELD(map+y*2,u16 *,0x3758),u8 *,0);
if(!IsFootUnitKind((u32)(unit[0]<<26)>>26))continue;
if(AreUnitIdsOnSameTeam(M2C_FIELD(*gCurrentMap,u8 *,0x52d4),unit?((s32)unit-(s32)((u8 *)*gCurrentMap+0x59a4))/14:0)==1)continue;
if(!WillCaptureCompleteThisTurn(unit))continue;
if(!IsCellVisibleToCurrentTeam((s16)x,(s16)y))continue;
if(!FindBestAdjacentTile(x,y,out))continue;
if((u32)(M2C_FIELD(gAiCommandState,u8 *,7)<<28)>>31){AbortAiUnitAction();return;}
ClearUnitMoveTarget();
{u8 *base=*gCurrentMap; SetMapCursor(out[0],out[1],4,base[x+M2C_FIELD(base+y*2,u16 *,0x3758)],0);}
return;
}
}
}

/* Keeps a capturing unit on its property: when the unit under the AI cursor is
 * a foot unit that is already capturing, mark the property as taken while the
 * capture needs two or more turns, clear the unit's move target and put the
 * cursor on the unit so the capture action runs. */
void SelectCaptureStayDestination(void) {
extern void **gCurrentMap;
s32 IsFootUnitKind(u32);
s32 GetCaptureTurnsLeft(void *);
void ClearUnitMoveTarget(void);
void SetMapCursor(u32,u32,u32,u32,u32);
u8 *unit;
u8 *map;
u8 *property;
unit=M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT);
if(!IsFootUnitKind((u32)(unit[MAP_UNIT_KIND]<<26)>>26))return;
unit=M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT);
if(!((u32)(M2C_FIELD(unit,u16 *,MAP_UNIT_CAPTURE)<<16)>>27))return;
if(GetCaptureTurnsLeft(unit)>=2) {
map=*gCurrentMap;
unit=M2C_FIELD(map,u8 **,MAP_CURSOR_UNIT);
property=map+0x6c60+6*M2C_FIELD(map+(unit[MAP_UNIT_X]+M2C_FIELD(map+2*unit[MAP_UNIT_Y],u16 *,MAP_ROW_OFFSETS)),s8 *,MAP_CELL_PROPERTY_INDEX);
property[MAP_PROPERTY_COUNT]++;
}
ClearUnitMoveTarget();
unit=M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT);
SetMapCursor(unit[MAP_UNIT_X],unit[MAP_UNIT_Y],3,0,0);
}

