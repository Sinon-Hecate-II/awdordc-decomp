/* Split from ov000_0218E584.c; original range 0x0218F0EC–0x0218F37C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct UnitKind18e584 { u8 kind:6; u8 flags:2; } UnitKind18e584;


#pragma opt_strength_reduction off
void SelectAiActionTargetInPlace(void);
#pragma opt_strength_reduction off
void SelectAiActionTargetAfterMove(void);
#pragma opt_strength_reduction reset
/* Choose what the AI's acting unit does: fall back to joining a unit when the
 * unit has no action yet, then find the attack or capture target for the action
 * state in its target word (move-then-act, or act from where it stands). */
void SelectAiActionTarget(void);

/* Move-only counterpart of SelectAiActionTarget: when the acting unit has no
 * target yet, fall back to joining a neighbour; then, for units the AI ordered
 * to move, choose the tile the move ends on (an attack or capture target). */
void SelectAiMoveActionTarget(void);

/* AI: builds the cursor unit's move range, scans the map for the reachable
 * enemy it should attack (validated by IsSupplyTargetAt, target flag set, lowest
 * health), resolves a firing tile with FindBestAdjacentTile, then clears the
 * target flag and moves the cursor onto that tile (mode 6). */
void func_ov000_0218ef40(void);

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
void SelectCaptureStayDestination(void);

