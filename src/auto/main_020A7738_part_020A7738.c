/* Split from main_020A7738.c; original range 0x020A7738–0x020A7B0C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_unit_entry.h"
static inline s32 A8240InBounds(s32 x, s32 y) {
extern void **gCurrentMap;
if (x>=0 && y>=0 && x<M2C_FIELD(*gCurrentMap,u16 *,0x5144) && y<M2C_FIELD(*gCurrentMap,u16 *,0x5146)) return 1;
return 0;
}
extern const DisplayUnitKindList gUnitKindMenuList;

/* Score of a unit that moves from its own tile to (a,b): the power of its kind, the
 * player's terrain effect and the terrain penalty of the destination.  A player
 * without a terrain category (weather-type 2) only gets the destination penalty. */
s32 GetUnitMoveScore(s32 arg0,s32 a,s32 b,u8 mode) {
M2C_UNK GetUnitOwner(); u8 GetUnitKindByte0(s32); s32 GetUnitTerrainBonus(void *,u8,u8);
extern void **gCurrentMap;
u8 *p=(u8 *)arg0;
s32 power,terrain,result,player;
GetUnitOwner(p);
power=GetUnitKindByte0((u32)(p[0]<<26)>>26);
terrain=GetUnitTerrainBonus(p,p[1],p[2]);
result=GetUnitTerrainPenalty(p,a,b);
result+=power+terrain;
if(p){if(!p)player=0;else player=((s32)p-(s32)((u8 *)*gCurrentMap+0x59a4))/14;player=(player>>6)+1;}else player=0;
if (((u32)(M2C_FIELD((u8 *)*gCurrentMap+player*0x8c,s32 *,0x6810)<<24)>>24)!=10 && mode==2) result=terrain+1;
if(result<1)result=1;
return result;
}

/* GetUnitMoveScore with the weather as the terrain-effect mode. */
void GetUnitMoveScoreWeather(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2) {
    M2C_UNK GetUnitMoveScore(M2C_UNK, M2C_UNK, M2C_UNK, u8);
    extern void **gCurrentMap;
    GetUnitMoveScore(arg0, arg1, arg2, M2C_FIELD(*gCurrentMap, u8 *, 0x5158));
}

/* Damage-free move penalty of entering the destination terrain: infantry and mech
 * (kinds 1 and 2) lose 3 points when the destination takes their movement type 4. */
s32 GetUnitTerrainPenalty(u8 *arg0, M2C_UNK arg1, M2C_UNK arg2) {
 s32 IsTerrainKindAtTile(M2C_UNK, M2C_UNK, M2C_UNK);
 s32 penalty;
 u32 kind;
 penalty = 0;
 if (IsTerrainKindAtTile(arg1, arg2, 4) != 0) {
  kind = (u32)(*arg0 << 26) >> 26;
  switch (kind) {
  case 1:
  case 2: penalty += 3; break;
  }
 }
 return penalty;
}

/* Return the unit's health from the seven low bits of its packed status word. */
u32 GetUnitHealth(void *unit) {
    return (u32) (M2C_FIELD(unit, u16 *, MAP_UNIT_HEALTH) << 0x19) >> 0x19;
}

/* Ammo of a battle-map unit: the four bits above its health in the packed
 * health/ammo/capture word (MAP_UNIT_AMMO). */
u32 Main_GetUnitAmmo(void *unit) {
    return (u32) (M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO) << 0x15) >> 0x1C;
}

/* Maximum ammo for the unit record's kind (the kind's entry in the per-kind max
 * ammo table). */
s32 GetUnitMaxAmmo(u8 *unit) {
    M2C_UNK GetUnitKindMaxAmmo(u32);
    return GetUnitKindMaxAmmo((u32) (*unit << 0x1A) >> 0x1A);
}

/* Return the unit's fuel from the seven low bits of its fuel byte. */
u32 GetUnitFuel(void *unit) {
    return (u32) (M2C_FIELD(unit, u8 *, MAP_UNIT_FUEL) << 0x19) >> 0x19;
}

/* Maximum fuel of the unit's kind: take the kind from the unit's first byte
 * (MAP_UNIT_KIND, its low six bits) and look up the kind's record. */
void GetUnitMaxFuel(u8 *unit) {
    M2C_UNK GetUnitKindMaxFuel(u32);
    GetUnitKindMaxFuel((u32) (*unit << 0x1A) >> 0x1A);
}

/* Owner group (0..3) of a battle-map unit: the top two bits of its kind byte
 * (MAP_UNIT_OWNER_MASK), the group its creating player stamped on it. */
u32 GetUnitOwnerGroup(u8 *unit) {
    return (u32) (*unit << 0x18) >> 0x1E;
}

/* A unit's maximum damage variance: its max-luck bonus (terrain, CO effects) plus
 * the base 10 the luck roll can add to the damage. */
s32 GetUnitMaxLuck(void *unit) {
    s32 GetUnitMaxLuckBonus(void *, u8, u8);
    return GetUnitMaxLuckBonus(unit, M2C_FIELD(unit, u8 *, 1), M2C_FIELD(unit, u8 *, 2)) + 0xA;
}

/* Lower bound of a unit's damage-variance (luck) roll: the min stat of its stat
 * block at the unit's own tile (MAP_UNIT_X / MAP_UNIT_Y). */
s32 GetUnitMinLuck(void *unit) {
    s32 GetUnitDamageVarianceMin(void *, u8, u8);
    s32 result = 0;
    result += GetUnitDamageVarianceMin(unit, M2C_FIELD(unit, u8 *, MAP_UNIT_X), M2C_FIELD(unit, u8 *, MAP_UNIT_Y));
    return result;
}

/* Damage percentage one weapon of attacker kind `attackerKind` deals to a target:
 * the `weaponIndex` (0 primary, 1 secondary) block of the kind's damage table,
 * indexed by the target's kind/row.  When the target is a submerged submarine
 * (`targetFlags` nonzero) its dedicated damage row is used instead. */
s32 GetWeaponDamagePercent(s32 attackerKind, s32 targetKind, s32 weaponIndex, s32 targetFlags) {
 s32 GetSubmergedDamageRow(s32, s32);
 extern u8 gUnitKindDamageTable[];
 s32 damageRow;
 damageRow = targetKind;
 if (targetFlags != 0) damageRow = GetSubmergedDamageRow(damageRow, (u8)targetFlags);
 return *(damageRow + (gUnitKindDamageTable + attackerKind * 0x70 + (weaponIndex << 5)));
}

/* Damage percentage of one weapon of attacker kind `attackerKind` against
 * `target`, a map-order target id mapped to its damage-table row: the
 * `weaponIndex` (0 primary, 1 secondary) block of the kind's damage table. */
u8 GetKindWeaponDamagePercent(s32 attackerKind, s32 target, s32 weaponIndex) {
 s32 GetDamageTargetIndex(s32);
 extern u8 gUnitKindDamageTable[];
 return *(GetDamageTargetIndex(target) + (gUnitKindDamageTable + attackerKind * 0x70 + (weaponIndex << 5)));
}

/* The damage percent of the better of a unit kind's two weapons against a target
 * kind, for the given target flags. */
s32 GetBestWeaponDamagePercent(s32 attackerKind, s32 targetKind, s32 targetFlags) {
    s32 GetWeaponDamagePercent(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK);
    s32 secondaryPercent;
    s32 bestPercent;

    bestPercent = GetWeaponDamagePercent(attackerKind, targetKind, 0, targetFlags);
    secondaryPercent = GetWeaponDamagePercent(attackerKind, targetKind, 1, targetFlags);
    if (bestPercent <= secondaryPercent) {
        bestPercent = secondaryPercent;
    }
    return bestPercent;
}

/* Estimate the damage a unit kind deals: the higher of its two weapons' damage
 * percentages, scaled by 100 + the kind's damage bonus, never below 1.  Returns
 * 0 when neither weapon can damage the target. */
s32 GetEstimatedDamage(s32 kind, s32 row, s32 altRow, s32 weather, s32 player, s32 bonusType, u8 applyBonus) {
 s32 Divide(s32, s32);
 s32 GetKindDamageBonus(s32, s32, s32, s32, u8);
 register s32 temp_r0;
 s32 damage;
 s32 base;
 s32 percent;
 percent = GetWeaponDamagePercent(kind, row, 0, altRow);
 temp_r0 = GetWeaponDamagePercent(kind, row, 1, altRow);
 base = 100;
 if (percent <= temp_r0) percent = temp_r0;
 if ((int)percent == 0) return 0;
 temp_r0 = GetKindDamageBonus(kind, weather, player, bonusType, applyBonus);
 base += temp_r0;
 damage = Divide(percent * base, 100);
 if (damage <= 1) damage = 1;
 return damage;
}
/* Percentage bonus a unit kind's damage estimate gets: the owner's attack
 * properties (5 percent each), the sandstorm penalty that every army but the
 * weather-immune one takes, and the army's CO-zone attack bonus for the kind. */
s32 GetKindDamageBonus(s32 kind, s32 weather, s32 player, s32 bonusType, u8 applyBonus) {
    u8 IsUnitKindClass6();
    s32 GetPlayerAttackPropertyBonus(s32);
    s32 GetCoZoneAttackBonus(s32, s32, s32);
    extern void **gCurrentMap;
    s32 bonus = 0;

    if (IsUnitKindClass6(kind) != 0) return bonus;
    bonus += GetPlayerAttackPropertyBonus(player);
    if (((u32)(M2C_FIELD((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE, s32 *, MAP_PLAYER_STATES + ARMY_REC_ARMY_ID) << 24) >> 24) != ARMY_WEATHER_IMMUNE && weather == WEATHER_SANDSTORM) bonus -= 30;
    if (applyBonus != 0 || bonusType != 0) bonus += GetCoZoneAttackBonus(kind, player, bonusType);
    return bonus;
}

/* Byte 0 of a unit kind entry: the kind's first stat byte (gUnitKindTable). */
u8 GetUnitKindByte0(s32 arg0);

/* Base movement range of a unit kind: byte 0 of the kind's stat record in the
 * per-kind table (one 0x70-byte record per kind). */
u8 GetUnitKindMoveRange(s32 kind);

/* Movement range of a unit of `kind` for player `player`: the kind's base range,
 * plus its CO-zone movement bonus when one applies, less one in rain for an army
 * that the weather does not spare. */
s32 ComputeUnitMoveRange(s32 kind, s32 weather, s32 player, s32 bonusType, u8 applyBonus);

/* Build cost of a unit kind: the u16 at the start of the kind's record in the
 * per-kind build-cost table (one 0x70-byte record per kind). */
u16 GetUnitKindBuildCost(s32 kind);

/* Maximum attack range of a unit kind: byte 0 of the kind's record in the
 * per-kind max-attack-range table (one 0x70-byte record per kind). */
u8 GetUnitKindMaxAttackRange(s32 kind);

/* Thunk forwarding to GetUnitKindMaxAttackRange: the maximum attack range of
 * unit kind `kind`. */
s32 GetUnitKindMaxAttackRangeThunk(s32 kind);

/* Minimum attack range of a unit kind: byte 0 of the kind's record in the
 * per-kind min-attack-range table (one 0x70-byte record per kind). */
u8 GetUnitKindMinAttackRange(s32 kind);

/* Highest attack range of a unit of `kind` for player `player`: the kind's base
 * range, plus its CO-zone range bonus when one applies.  `weather` is unused here
 * (unlike the move range). */
s32 ComputeUnitMaxAttackRange(s32 kind, s32 weather, s32 player, s32 bonusType, u8 applyBonus);

/* Maximum fuel of a unit kind: byte 0 of the kind's record in the per-kind
 * max-fuel table (one 0x70-byte record per kind). */
s32 GetUnitKindMaxFuel(u32 kind);

/* Maximum ammo of a unit kind: byte 0 of the kind's record in the per-kind
 * max-ammo table (one 0x70-byte record per kind). */
s32 GetUnitKindMaxAmmo(u32 kind);

/* The class byte (a unit-kind record's +0x10 field, UNIT_KIND_STATS_CLASS) of
 * unit kind `kind`.  The callers raise or lower it through the wrappers below. */
s32 GetUnitKindClass();

/* Movement type of a unit kind: byte 0 of the kind's record in the per-kind
 * movement-type table (one UNIT_KIND_STATS_SIZE-byte record per kind); the value
 * indexes the terrain movement-cost rows.  The AI unit setup stores it into the
 * entry's move-type field. */
u8 GetUnitKindMoveType(s32 kind);

/* Whether the unit has already acted this turn (its UNIT_FLAG_ACTED bit). */
u8 HasUnitActed(void *unit);

/* Nonzero when the unit has capture points: it is part-way through capturing the
 * property it stands on (MAP_UNIT_CAPTURE; 20 points completes the capture). */
u8 UnitHasCapturePoints(void *unit);

/* Nonzero when the unit carries another unit: its first carried-unit slot
 * (MAP_UNIT_CARRIED) holds a unit id. */
u8 UnitHasCargo(void *unit);

/* Whether `unit` is the unit the player that owns it has currently selected. */
u8 IsUnitSelected(u8 *unit);

/* Whether the unit is being carried in a transport (its UNIT_FLAG_CARRIED bit): it
 * stands on no map cell while it is. */
u8 IsUnitCarried(void *unit);

/* Whether the unit is a submerged submarine: its UNIT_FLAG_SUBMERGED bit is set,
 * so it is hidden from the other side. */
u8 IsUnitSubmerged(void *unit);

/* Nonzero when the unit is flagged for repair/resupply: UNIT_FLAG_REPAIR is set
 * on its MAP_UNIT_FLAGS word (it drives the unit's repair status icon). */
u8 IsUnitMarkedForRepair(void *unit);

/* Nonzero when the unit carries team B's sight bit (UNIT_FLAG_VISIBLE_TEAM_B):
 * the fog pass leaves it set on a submerged unit a team-B player can see. */
u8 IsUnitVisibleToTeamB(void *unit);

/* Whether a unit's fuel has fallen to half its kind's maximum or below; a kind
 * with no fuel (maximum 0) is never low. */
u8 IsUnitLowOnFuel(void *unit);

/* Status check: the unit's kind carries ammo at all and the unit has spent its
 * way down to at most half of its kind's maximum, so the low-ammo icon shows. */
u8 IsUnitLowOnAmmo(void *unit);

/* Whether `unit`'s kind is a supply unit (a rig or carrier, the kinds whose
 * Supply command resupplies and repairs its neighbours). */
u8 IsSupplyUnitKind(u8 *unit);

/* If `unit` is the unit its player has selected, drops that selection: the
 * selected-unit slot is cleared and, when `clearState` is set, the selection
 * state is cleared too; a human player's selection is counted in the records. */
void ClearPlayerSelectedUnit(s32 unit,s32 clearState);

/* Set a unit's capture points to `points` (0 stops its capture): replace the
 * five MAP_UNIT_CAPTURE bits with the low five bits of `points`. */
void SetUnitCapturePoints(void *unit, u32 points);

/* Capture points a battle-map unit has accumulated: the five bits above its
 * ammo in the packed health/ammo/capture word (MAP_UNIT_CAPTURE). */
u32 GetUnitCapturePoints(void *unit);

/* Mark enemy units in the scanned area, and mark the moving unit when
 * a scanned unit belongs to an opposing team. */
void MarkEnemyUnitsInArea(void *unit, s32 x, s32 y, s32 mode);

#pragma push
#pragma peephole on
void MarkUnitMovePath(void *p,s16 *xy,s32 unused,s8 *dir);
#pragma pop
/* Whether `other` is a unit that `unit` may affect (an enemy): 0 when there is no
 * other unit, otherwise 1 when the two belong to different teams.  A null `unit`
 * counts as affecting any valid other unit. */
u8 IsEnemyUnit(s32 unit, s32 other);

/* Whether `unit` and `other` both exist and belong to different teams.  Unlike
 * IsEnemyUnit, a null `unit` does not count as affecting any unit. */
u8 AreUnitsEnemies(s32 unit, s32 other);

/* Unit-presence guard used by IsEnemyUnit/AreUnitsEnemies; this build stubs it
 * to always report that the unit is not present. */
s32 IsUnitPresent(void);

/* Nonzero when the unit is present (the guard IsUnitPresent, stubbed to false in
 * this build) and has accumulated capture points. */
u8 IsUnitCapturing(void *unit);

/* True when `unit` still has primary-weapon ammo and its kind carries a primary
 * weapon at all (the Flare, Rig and Carrier do not). */
u8 CanUnitUsePrimaryWeapon(void *unit);

/* Builds the MOVE_DIR_* step list that slides a unit from its current tile by
 * (dx, dy) tiles, horizontally first and then vertically, stopping at the map
 * edge or at an occupied cell.  The list ends with MOVE_DIR_NONE. */
void BuildMovePath(u8 *unit, s32 dx, s32 dy, u8 *out);

#pragma optimize_for_size on
void ApplyMovePath(u8 *p,s8 *dir);
#pragma optimize_for_size reset
/* Intentionally empty move-path stub; nothing in this build calls it. */
void ApplyMovePathNoOp(void);

/* Whether a unit stands on the map cell (x, y): the cell's unit id is nonzero. */
u8 IsCellUnitOccupied(s32 x, s32 y);

/* Whether the map tile (x, y) has no unit on it: the tile's unit id is zero. */
u8 IsCellUnitEmpty(s32 x, s32 y);

/* Whether the unit kind has class 3.  The kind arrives in r0 from the caller's
 * old-style call, so the accessor takes it implicitly. */
u8 IsUnitKindClass3(void);

/* Whether the unit kind has class 4.  Like IsUnitKindClass3, the kind arrives in
 * r0 from the caller's old-style call. */
u8 IsUnitKindClass4(void);

/* Whether the unit kind given is of class 3 or 4.  The class accessors take the
 * kind word implicitly (it is still in r0), so it is passed through unchanged. */
s32 IsUnitKindClass3Or4(void *kind);

/* Whether the unit kind has class 6: the kinds exempt from the attack/damage
 * bonuses and passed over by scripted damage (DamageUnitAtTile).  Like the other
 * class checks, the kind arrives in r0 from the caller's old-style call. */
u8 IsUnitKindClass6(void);

/* Whether a unit kind gets no terrain defense from the tile it stands on:
 * unit-kind classes 3, 4 and 6 are exempt, every other kind takes cover. */
s32 UnitKindTakesNoTerrainDefense(s32 kind);

/* Predicate over a unit kind used by the cursor, move-range and path-attack
 * checks; this build stubs it to always return 0. */
s32 func_020a85b8(s32 unitKind);

/* Whether unit kind `unitKind` spends no fuel for its moves.  No kind is exempt
 * in this build, so this always reports 0. */
s32 UnitKindPaysNoFuel(s32 unitKind);

/* Whether `unitKind` is the indirect kind that may move and fire in the same
 * turn; the AI plans these differently from the indirect kinds that fire in
 * place. */
u8 IsMobileIndirectUnitKind(s32 unitKind);

/* Whether a unit kind is the Carrier: the transport whose carried units are
 * named by the unit record's unkC[] chain (UNIT_KIND_CARRIER). */
u8 IsCarrierUnitKind(s32 kind);

/* Whether a unit kind is the Carrier (UNIT_KIND_CARRIER); the second,
 * byte-identical copy of IsCarrierUnitKind used by the unit-status panel. */
u8 IsUnitKindCarrier(s32 kind);

/* True for the unit kinds that resupply adjacent units: the Rig and the Carrier. */
s32 UnitKindCanSupply(s32 unitKind);

/* True for the unit kinds that carry no primary weapon: the Flare, Rig and Carrier. */
s32 UnitKindLacksPrimaryWeapon(u32 unitKind);

/* Unit kind at display slot `index` of gUnitKindMenuList, in the order the unit
 * list and the CO-zone panel draw them; 0 for the entry that ends the list. */
u8 GetDisplayUnitKind(u32 index);

/* Per-unit-kind term of the AI fuel/refuel estimate, called with a player index
 * and a unit kind; this build stubs it to always return 0. */
s32 func_020a86bc(s32 player, s32 unitKind);

/* Funds one property pays its owner per turn: the map's income setting when the
 * property's terrain kind is one the income table marks (city, base, HQ, port and
 * the other kinds that pay), otherwise nothing.  Every property kind pays the
 * same, whatever the owner. */
s32 GetPropertyIncome(s32 owner, s32 kind);

/* Fuel cost multiplier applied to a player's units.  Days of Ruin has no fuel-rate
 * modifiers, so it is always 1. */
s32 GetPlayerFuelRate(void);

