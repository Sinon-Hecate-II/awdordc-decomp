/* Split from ov000_021A947C.c; original range 0x021A9D8C–0x021AA3FC. */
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

s32 func_ov000_021a9c90(s32 x,s32 y);

/* Whether the cell (x, y) holds a unit of the current team that the player can
 * see: the cell must be set in the first team's sight bitmap and hold a visible
 * unit id, and IsUnitInSight then rules out a submerged submarine the player
 * cannot spot. */
u8 IsAllyUnitAtCell(u32 x, s32 y) {
    extern void **gCurrentMap;
    s32 IsUnitInSight(u16);
    void *map = *gCurrentMap;
    u32 cell = x + M2C_FIELD(map + y * 2, u16 *, MAP_ROW_OFFSETS);
    s32 unitId;
    if ((u8)(M2C_FIELD(map + (cell >> 3), u8 *, MAP_CELL_BITMAP_TEAM_A) & (1 << (cell & 7))) == 0) return 0;
    unitId = M2C_FIELD(map + cell, u8 *, MAP_CELL_VISIBLE_UNIT);
    if (unitId != 0) return IsUnitInSight((u16)(unitId & 0xFFFF)) != 0;
    return 0;
}

/* Score moving the selected unit onto tile (x, y): the cell's AI influence plus the
 * weighted direct and indirect threat there, with bonus bits for a cell no ally's
 * direct (bit 0) or indirect (bit 1) attack range covers. */
u32 CellMoveScore(s32 x, s32 y, s32 directWeight, s32 indirectWeight) {
    extern void **gCurrentMap;
    extern u8 gAiInfluenceMap[], gUnitKindFlags[], data_ov000_021dfb04[], gAiRangeBitmap[], data_ov000_021dfa60[], gAiIndirectRangeBitmap[];
    void *base = *gCurrentMap;
    u32 row = M2C_FIELD(base + y * 2, u16 *, MAP_ROW_OFFSETS);
    u8 *cell = (u8 *) base + (x + row);
    s32 indirectThreat = M2C_FIELD(cell, u8 *, MAP_CELL_THREAT_INDIRECT);
    void *unit = M2C_FIELD(base, void **, MAP_CURSOR_UNIT);
    s32 unitByte = M2C_FIELD(unit, u8 *, MAP_UNIT_KIND);
    s32 kind = (u32) (unitByte << 26) >> 26;
    s32 width = M2C_FIELD(base, u16 *, MAP_WIDTH);
    u32 index = y * width + x;
    u8 flags = gUnitKindFlags[kind * 112];
    u32 score = (gAiInfluenceMap[index] + ((directWeight * M2C_FIELD(cell, u8 *, MAP_CELL_THREAT_DIRECT) + indirectWeight * indirectThreat) << 8)) << 2;
    if (flags & 7) {
        s32 notCovered = (u8) (data_ov000_021dfb04[index >> 3] & (1 << (index & 7))) == 0 ? 1 : 0;
        s32 outOfRange = (u8) ((1 << (index & 7)) & gAiRangeBitmap[index >> 3]) != 0 ? 0 : 2;
        score |= outOfRange | notCovered;
    }
    if (flags & 16) {
        s32 notCovered = (u8) (data_ov000_021dfa60[index >> 3] & (1 << (index & 7))) == 0 ? 1 : 0;
        s32 outOfRange = (u8) ((1 << (index & 7)) & gAiIndirectRangeBitmap[index >> 3]) != 0 ? 0 : 2;
        score |= outOfRange | notCovered;
    }
    return score;
}

/* Returns the id of the best unit the current player can still be ordered to
 * move: the highest-valued unit that has not acted, is at full health, is not
 * the unit already selected, and passes the terrain, commander and cost checks.
 * Returns 0 when there is none. */
s32 FindBestSelectableUnit(void) {
 extern void **gCurrentMap; extern u16 gMapConfig; extern u16 gPlayerUnitIdBase[]; extern s32 (**gAiSettings)(s32,s32);
 s32 GetPlayerCoZoneBonusIndex(u16); s32 IsPlayerSelectionEnabled(u16); void *GetPlayerSelectedUnit(u16); s32 IsUnitSelected(void *); s32 CanUnitKindEnterTerrain(s32,s32,s32,s32); s32 IsCoZoneKindSelectable(s32,s32); s32 GetUnitActionCost(s32,s32); s32 GetUnitKindBuildCost(s32); s32 AiSettings_DefaultUnitFilter(s32,s32);
 s32 commander; u8 *best; s32 id; u8 *unit; s32 offset;
 GetPlayerCoZoneBonusIndex(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER));
 best=0;
 if(((u32)(gMapConfig<<18)>>31)==0)return 0;
 if(((u32)(M2C_FIELD((u8 *)*gCurrentMap+M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)*140,s32 *,0x6810)<<24)>>24)==0)return 0;
 if(!IsPlayerSelectionEnabled(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)))return 0;
 if(GetPlayerSelectedUnit(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)))return 0;
 commander=GetPlayerCoZoneBonusIndex(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER));
 id=gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+1;
 if(id<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+51){
 offset=id*14; do {
 unit=(u8 *)*gCurrentMap+MAP_UNIT_RECORDS+offset;
 if(((u32)(unit[0]<<26)>>26)==0)goto next;
 if(M2C_FIELD(unit,u16 *,4)&9)continue;
 if(((u32)(M2C_FIELD(unit,u16 *,6)<<25)>>25)!=100)continue;
 if(IsUnitSelected(unit))continue;
 if(((u32)(unit[11]<<28)>>28)==5 || ((u32)(unit[11]<<28)>>28)==6 || ((u32)(unit[11]<<28)>>28)==8)continue;
 if(!CanUnitKindEnterTerrain(unit[1],unit[2],M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER),(u32)(unit[0]<<26)>>26))continue;
 if(!IsCoZoneKindSelectable(commander,(u32)(unit[0]<<26)>>26))continue;
 {u8 *map=*gCurrentMap; s32 player=M2C_FIELD(map,u16 *,MAP_CURRENT_PLAYER);
 if(GetUnitActionCost(player,(u32)(unit[0]<<26)>>26)>M2C_FIELD(map+player*140,s32 *,0x67a4))continue;}
 if(*gAiSettings==0){if(AiSettings_DefaultUnitFilter(commander,(u32)(unit[0]<<26)>>26)){goto select;}goto next;}
 else {if((*gAiSettings)(commander,(u32)(unit[0]<<26)>>26))goto select;goto next;}
 select:
 if(best && GetUnitKindBuildCost((u32)(best[0]<<26)>>26)>=GetUnitKindBuildCost((u32)(unit[0]<<26)>>26))continue;
 best=unit;
 next:;
 }while((++id,offset+=14,id)<gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)]+51);
 }
 if(best){if(!best)return 0;return ((s32)best-(s32)((u8 *)*gCurrentMap+MAP_UNIT_RECORDS))/14;}
 return 0;
}

/* Returns the id of the current player's selected unit when the battle enables
   CO abilities and the player's CO power is charged and that unit has not yet
   acted or been loaded; 0 when there is no such unit. */
s32 GetCoPowerUnitId(void) {
    extern u16 gMapConfig;
    extern void **gCurrentMap;
    s32 IsPlayerCoPowerReady(u16);
    void *GetPlayerSelectedUnit(u16);
    void *unit;

    if (((u32)(gMapConfig << 18) >> 31) == 0) return 0;
    if (!IsPlayerCoPowerReady(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) return 0;
    unit = GetPlayerSelectedUnit(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER));
    if (M2C_FIELD(unit, u16 *, 4) & (UNIT_FLAG_ACTED | UNIT_FLAG_LOADED)) return 0;
    if (!unit) return 0;
    return ((s32)unit - (s32)((u8 *)*gCurrentMap + MAP_UNIT_RECORDS)) / MAP_UNIT_STRIDE;
}

/* Default AI unit-set filter, used when the AI settings block has no unit picker
   of its own: a unit kind is picked only when the commander's damage row can hit
   it, and only some kinds qualify - 9, 14 and 16 when that row has one weapon,
   7 and 8 as well when it has two, and only 11, 20 and 26 when the row cannot hit
   kind 9 or 14. */
s32 AiSettings_DefaultUnitFilter(s32 commander,s32 unitKind) {
 s32 IsCoZoneKindEnabled(s32,s32); s32 GetCommanderMoveRange(s32,s32);
 if(!IsCoZoneKindEnabled(commander,unitKind))return 0;
 if(IsCoZoneKindEnabled(commander,9)||IsCoZoneKindEnabled(commander,14)){
 if(GetCommanderMoveRange(commander,0)<=1){if(unitKind!=9 && unitKind!=14 && unitKind!=16)return 0;}
 else {if(unitKind!=9 && unitKind!=8 && unitKind!=7 && unitKind!=14 && unitKind!=16)return 0;}
 }else {if(unitKind!=26 && unitKind!=11 && unitKind!=20)return 0;}
 return 1;
}

/* AI settings unit filter: only the fixed unit kinds 7, 8, 9, 11, 14, 16 and 26
 * may be picked.  `commander` is unused (the sibling filter with the same set
 * minus the Tank, kind 7, is AiUnitFilter_ArmorSetNoTank). */
s32 AiUnitFilter_ArmorSet(s32 commander, s32 unitKind) {
    if (unitKind != 9 && unitKind != 8 && unitKind != 7 && unitKind != 14 &&
        unitKind != 16 && unitKind != 26 && unitKind != 11) return 0;
    return 1;
}

/* AI settings unit filter: only the fixed unit kinds 8, 9, 11, 14, 16 and 26 may
 * be picked.  `commander` is unused (the sibling filter with the same set plus
 * the Tank, kind 7, is AiUnitFilter_ArmorSet). */
s32 AiUnitFilter_ArmorSetNoTank(s32 commander, s32 unitKind) {
    if (unitKind != 9 && unitKind != 8 && unitKind != 14 && unitKind != 16 &&
        unitKind != 26 && unitKind != 11) return 0;
    return 1;
}

/* Whether the unit under the cursor is hurt: its health (the low seven bits of
 * MAP_UNIT_HEALTH) is below 50. */
u8 AiCoPowerUnitIsHurt(void) {
    extern void **gCurrentMap;
    u8 result;

    if ((u32) ((u32) (M2C_FIELD(M2C_FIELD(*gCurrentMap, void **, MAP_CURSOR_UNIT), u16 *, MAP_UNIT_HEALTH) << 0x19) >> 0x19) < 0x32U) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}

/* AI settings CO-power condition callback that always agrees: the AI uses its CO
 * power at the first opportunity (the alternate to AiCoPowerUnitIsHurt). */
s32 AiCoPowerAlwaysUse(void) {
    return 1;
}
