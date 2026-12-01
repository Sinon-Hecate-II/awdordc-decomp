/* Split from ov000_0218E584.c; original range 0x0218F37C–0x0218F468. */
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

void func_ov000_0218f0ec(void);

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

