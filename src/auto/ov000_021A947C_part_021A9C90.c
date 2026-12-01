/* Split from ov000_021A947C.c; original range 0x021A9C90–0x021A9D8C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
static inline s32 unit_blocks_action(s32 unit) {
 extern void **gCurrentMap;
 s32 GetPlayerArmyVariant(s32);
 if (((u32)(M2C_FIELD((u8 *)*gCurrentMap + unit*0x8c, s32 *, 0x6810)<<24)>>24)==3 && GetPlayerArmyVariant(unit)) return 1;
 return 0;
}

#pragma push
#pragma opt_propagation off
/* Fog-of-war visibility test used by targeting and threat marking: tells whether a
 * unit of the given kind, belonging to the given player, standing at (x,y) is visible.
 * Units are visible with fog off, when the cell holds a friendly unit, or when an
 * orthogonal neighbour does; the unit kind and the cell's terrain can also hide it. */
s32 IsUnitVisibleAtCell(s32 player, s32 unitKind, s32 x, s32 y);
#pragma pop
/* Estimated damage an attack of `attackerKind` deals to `targetKind` under the
 * map's current weather for the current player; `applyBonus` also counts the
 * CO-zone bonus.  GetSubmergedAttackDamage is the same estimate for the alternate
 * damage row. */
s32 GetAttackDamage(s32 attackerKind, s32 targetKind, s32 applyBonus);

/* Damage estimate of `attackerKind` against a submerged target of `targetKind`:
 * the same estimate as GetAttackDamage but with the damage row used for a
 * submerged target. */
void GetSubmergedAttackDamage(M2C_UNK attackerKind, M2C_UNK targetKind, s32 applyBonus);

/* The higher of the unit's two weapon damage percentages against a target kind:
 * the primary weapon only while the unit still has ammo, the secondary always. */
s32 GetUnitMaxWeaponDamagePercent(void *unit, M2C_UNK targetKind);

/* Return the best weapon damage percentage for one unit kind against another. */
s32 GetUnitDamagePercent(s32 attackerKind, s32 targetKind);

/* Movement range of a unit of `unitKind` for the player the map view belongs
 * to, using the weather the AI plans movement with; no CO-zone bonus. */
s32 GetUnitMoveRange(u16 player, s32 unitKind);

/* Highest attack range of a unit of `unitKind` for the player the map view
 * belongs to, using the weather the AI plans with; no CO-zone bonus. */
s32 GetUnitMaxAttackRange(u16 player, s32 unitKind);

/* Whether the map cell at (x, y) is a capturable property: its terrain kind is a
 * property kind (silos count too, though their property-flag table entry is 0). */
s32 IsPropertyCell(s32 x, s32 y);

/* Whether `kind` is one of the infantry-class foot kinds: Infantry, Mech or Bike. */
s32 IsFootUnitKind(s32 kind);

/* Whether `kind` is a kind that can capture a property: Infantry or Mech. */
s32 IsCaptureKind(s32 kind);

/* Attack class (UNIT_ATTACK_*) of unit kind `kind`, from the kind's maximum
 * attack range: direct for range 1, indirect for longer ranges, none for range 0. */
s32 GetUnitAttackClass(s32 kind);

/* Attack class (UNIT_ATTACK_*) of a unit kind: UNIT_KIND_UNARMED always counts as
 * unarmed; otherwise the kind's maximum attack range decides - 1 is direct, more
 * is indirect and 0 cannot attack. */
s32 GetKindAttackClass(s32 unitKind);

/* Whether a unit of kind `carrierKind` may load (carry) a unit of kind `cargoKind`:
 * look up the carrier kind's load class, then the cargo kind's row of the load mask
 * at that class. */
s32 CanKindCarryKind(s32 carrierKind, s32 cargoKind);

/* Whether `unit` can attack a unit of `targetKind`: its kind must have cargo
 * slots, must be able to hit that kind, and its last cargo slot must be empty. */
u8 CanUnitAttackKind(u8 *unit, s32 targetKind);

/* Returns 1 for a unit the AI can ignore as a threat: it cannot attack (kind 25
 * is treated as unarmed) and carries no unit in its first cargo slot. */
s32 IsUnitUnarmedAndEmpty(u8 *unit);

/* Returns 1 if the unit's terrain unit table permits passing through the given map cell. */
u8 CanUnitKindStandAt(s32 unitKind, s32 mapX, s32 mapY);

/* Whether the AI may treat destructible map features (properties and terrain) as
   attack targets: true while bit 0 of the current player's per-map player flags is
   clear.  The AI turn start stores the result in its action flags bit 0x04, which
   lets the attack-target scan accept destructible features. */
u8 AiMayAttackMapFeatures(void);

/* Whether a map order belongs to a player on the enemy team: it must be in effect
 * (nonzero value) and no player on the current team may be its owner. */
s32 MapOrder_IsEnemyOwned(void *arg0);

/* True when a player of another team is in the game and owns an HQ: the AI's
 * enemy-directed steps only run against such a player. */
s32 HasEnemyPlayer(void);

s32 func_ov000_021a9c90(s32 x,s32 y) {
 extern void **gCurrentMap; extern void *gAiCommandState;
 s32 count=0,i,xmin=x-1,d,v; register s32 ymin,xmax,ymax;
 if(xmin<0)xmin=0;
 ymin=y-1;
 if(ymin<0)ymin=0;
 xmax=M2C_FIELD(*gCurrentMap,u16 *,0x5144)-1;
 if(x+1<xmax)xmax=x+1;
 ymax=M2C_FIELD(*gCurrentMap,u16 *,0x5146)-1;
 if(y+1<ymax)ymax=y+1;
 for(;ymin<=ymax;ymin++)for(i=xmin;i<=xmax;i++){
 d=0; if(x-i>0)d+=x-i;else d+=i-x; if(y-ymin>0)d+=y-ymin;else d+=ymin-y;
 if(d<1||d>1)continue;
 v=M2C_FIELD(((s8 **)((u8 *)*gCurrentMap+0x52e8))[ymin],s8 *,i);
 if(v>=0 && v<=M2C_FIELD(gAiCommandState,u8 *,5))count++;
 }
 return count;
}

/* Whether the cell (x, y) holds a unit of the current team that the player can
 * see: the cell must be set in the first team's sight bitmap and hold a visible
 * unit id, and IsUnitInSight then rules out a submerged submarine the player
 * cannot spot. */
u8 IsAllyUnitAtCell(u32 x, s32 y);

/* Score moving the selected unit onto tile (x, y): the cell's AI influence plus the
 * weighted direct and indirect threat there, with bonus bits for a cell no ally's
 * direct (bit 0) or indirect (bit 1) attack range covers. */
u32 CellMoveScore(s32 x, s32 y, s32 directWeight, s32 indirectWeight);

/* Returns the id of the best unit the current player can still be ordered to
 * move: the highest-valued unit that has not acted, is at full health, is not
 * the unit already selected, and passes the terrain, commander and cost checks.
 * Returns 0 when there is none. */
s32 FindBestSelectableUnit(void);

/* Returns the id of the current player's selected unit when the battle enables
   CO abilities and the player's CO power is charged and that unit has not yet
   acted or been loaded; 0 when there is no such unit. */
s32 GetCoPowerUnitId(void);

/* Default AI unit-set filter, used when the AI settings block has no unit picker
   of its own: a unit kind is picked only when the commander's damage row can hit
   it, and only some kinds qualify - 9, 14 and 16 when that row has one weapon,
   7 and 8 as well when it has two, and only 11, 20 and 26 when the row cannot hit
   kind 9 or 14. */
s32 AiSettings_DefaultUnitFilter(s32 commander,s32 unitKind);

/* AI settings unit filter: only the fixed unit kinds 7, 8, 9, 11, 14, 16 and 26
 * may be picked.  `commander` is unused (the sibling filter with the same set
 * minus the Tank, kind 7, is AiUnitFilter_ArmorSetNoTank). */
s32 AiUnitFilter_ArmorSet(s32 commander, s32 unitKind);

/* AI settings unit filter: only the fixed unit kinds 8, 9, 11, 14, 16 and 26 may
 * be picked.  `commander` is unused (the sibling filter with the same set plus
 * the Tank, kind 7, is AiUnitFilter_ArmorSet). */
s32 AiUnitFilter_ArmorSetNoTank(s32 commander, s32 unitKind);

/* Whether the unit under the cursor is hurt: its health (the low seven bits of
 * MAP_UNIT_HEALTH) is below 50. */
u8 AiCoPowerUnitIsHurt(void);

/* AI settings CO-power condition callback that always agrees: the AI uses its CO
 * power at the first opportunity (the alternate to AiCoPowerUnitIsHurt). */
s32 AiCoPowerAlwaysUse(void);
