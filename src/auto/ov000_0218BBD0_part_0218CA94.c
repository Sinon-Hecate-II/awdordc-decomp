/* Split from ov000_0218BBD0.c; original range 0x0218CA94–0x0218CBC0. */
#include "common.h"
#include "battle_map.h"

typedef struct { u8 kind:6; u8 flags:2; u8 pad[5]; u16 health:7; u16 flags2:4; u16 value:5; u8 bytes8[3]; u8 state:4; u8 stateFlags:4; u8 tail[2]; } Unit0218C4;

#pragma opt_if-conversion reset
#pragma opt_instruction_scheduling reset
#pragma opt_lifetimes reset
#pragma opt_common_subs reset
#pragma opt_propagation reset
#pragma opt_peephole reset
#pragma opt_strength_reduction off
#pragma opt_if-conversion off
int SelectIndirectAttackAction(void *arg0);
#pragma opt_if-conversion reset
s32 SelectMovingIndirectAttackAction(s32 arg0);
#pragma opt_strength_reduction reset
/* Perform the attack the AI unit under the cursor picked: a direct unit fires at an
 * adjacent target, an indirect one moves to a firing tile when it can or fires from
 * where it stands (argument 0 = really act, not just check). */
void RunAiAttackAction(void) {
extern void **gCurrentMap;
switch(GetUnitAttackClass((u32)(*M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT)<<26)>>26)){
case UNIT_ATTACK_DIRECT: SelectDirectAttackAction(0); return;
case UNIT_ATTACK_INDIRECT: if(IsMobileIndirectUnitKind((u32)(*M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT)<<26)>>26))SelectMovingIndirectAttackAction(0);else SelectIndirectAttackAction(0);return;
}}

/* Whether the AI unit under the cursor has an attack action it can take: a
 * direct-combat action, or for an indirect unit the moving or static fire
 * action.  The selectors are asked to check only (argument 1 = dry run). */
s32 AiUnitHasAttackTarget(void) {
extern void **gCurrentMap;
u32 kind=(u32)(*M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT)<<26)>>26;
if(kind==6)return 0;
switch(GetUnitAttackClass(kind)){
case UNIT_ATTACK_DIRECT: return SelectDirectAttackAction(1);
case UNIT_ATTACK_INDIRECT: if(IsMobileIndirectUnitKind((u32)(*M2C_FIELD(*gCurrentMap,u8 **,MAP_CURSOR_UNIT)<<26)>>26))return SelectMovingIndirectAttackAction(1);else return SelectIndirectAttackAction(1);
default:return 0;
}}

