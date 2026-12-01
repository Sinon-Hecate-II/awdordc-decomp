/* Split from ov000_021862E8.c; original range 0x021862E8–0x0218639C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"

/* Build the AI's danger map against the target unit: clear the influence/score
 * layer, then fold in the attack ranges of every active player that is not on the
 * current player's team.  The player being processed is saved and restored. */
void MarkEnemyThreatsToUnit(s32 target) {
void FillMapLayer(s32); void SelectMapLayer(void *);
s32 IsPlayerActive(s32); s32 IsSameTeam(u16,s32); void MarkPlayerThreatsToUnit(u8,s32);
extern void **gCurrentMap;
u16 savedPlayer; s32 player; void *base;
base=*gCurrentMap; savedPlayer=M2C_FIELD(base,u16 *,MAP_ACTIVE_PLAYER);
SelectMapLayer(base+MAP_CELL_SCORE); FillMapLayer(-1); SelectMapLayer(*gCurrentMap+MAP_CELL_ORDER);
for(player=1;player<MAX_PLAYERS;player++){if(IsPlayerActive(player)!=0 && IsSameTeam(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER),player)==0)MarkPlayerThreatsToUnit(player,target);}
M2C_FIELD(*gCurrentMap,u16 *,MAP_ACTIVE_PLAYER)=savedPlayer;
}

#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void func_ov000_0218639c(void);
#pragma pop
void BuildAiRangeLayer(u8 arg0,u8 arg1);

#pragma opt_strength_reduction on
/* Prepare the AI's threat map for the unit record `unitRecord`: mark the enemy
 * units that can reach it, then rebuild the AI range layer around its tile. */
void MarkUnitThreatMap(void *unitRecord);

/* Whether the enemy unit is a worthwhile attack target for the AI's selected
 * ground unit: skip loaded units and units that have neither acted nor had a
 * move planned (bit 7 of the fuel byte); a unit whose capture completes this
 * turn, or the player's currently selected unit, always counts; otherwise only
 * indirect attackers that are not air kinds are considered. */
u8 IsAiAttackTarget(void *unit);

void func_ov000_02186a18(void);

/* Whether a unit of kind `unitKind` may enter map cell (x, y): the cell must be
 * on the map, hold no ally, and its terrain must be enterable by the kind's
 * movement type (a negative move cost means the terrain is impassable). */
s32 IsCellEnterableByUnitKind(s32 x, s32 y, s32 unitKind);

s32 CountAdjacentAccessibleCells(s32 x, s32 y);

