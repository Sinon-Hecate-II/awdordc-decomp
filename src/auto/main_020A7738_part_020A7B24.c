/* Split from main_020A7738.c; original range 0x020A7B24–0x020A8050. */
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
s32 GetUnitMoveScore(s32 arg0,s32 a,s32 b,u8 mode);

/* GetUnitMoveScore with the weather as the terrain-effect mode. */
void GetUnitMoveScoreWeather(M2C_UNK arg0, M2C_UNK arg1, M2C_UNK arg2);

/* Damage-free move penalty of entering the destination terrain: infantry and mech
 * (kinds 1 and 2) lose 3 points when the destination takes their movement type 4. */
s32 GetUnitTerrainPenalty(u8 *arg0, M2C_UNK arg1, M2C_UNK arg2);

/* Return the unit's health from the seven low bits of its packed status word. */
u32 GetUnitHealth(void *unit);

/* Ammo of a battle-map unit: the four bits above its health in the packed
 * health/ammo/capture word (MAP_UNIT_AMMO). */
u32 Main_GetUnitAmmo(void *unit);

/* Maximum ammo for the unit record's kind (the kind's entry in the per-kind max
 * ammo table). */
s32 GetUnitMaxAmmo(u8 *unit);

/* Return the unit's fuel from the seven low bits of its fuel byte. */
u32 GetUnitFuel(void *unit);

/* Maximum fuel of the unit's kind: take the kind from the unit's first byte
 * (MAP_UNIT_KIND, its low six bits) and look up the kind's record. */
void GetUnitMaxFuel(u8 *unit);

/* Owner group (0..3) of a battle-map unit: the top two bits of its kind byte
 * (MAP_UNIT_OWNER_MASK), the group its creating player stamped on it. */
u32 GetUnitOwnerGroup(u8 *unit);

/* A unit's maximum damage variance: its max-luck bonus (terrain, CO effects) plus
 * the base 10 the luck roll can add to the damage. */
s32 GetUnitMaxLuck(void *unit);

/* Lower bound of a unit's damage-variance (luck) roll: the min stat of its stat
 * block at the unit's own tile (MAP_UNIT_X / MAP_UNIT_Y). */
s32 GetUnitMinLuck(void *unit);

/* Damage percentage one weapon of attacker kind `attackerKind` deals to a target:
 * the `weaponIndex` (0 primary, 1 secondary) block of the kind's damage table,
 * indexed by the target's kind/row.  When the target is a submerged submarine
 * (`targetFlags` nonzero) its dedicated damage row is used instead. */
s32 GetWeaponDamagePercent(s32 attackerKind, s32 targetKind, s32 weaponIndex, s32 targetFlags);

/* Damage percentage of one weapon of attacker kind `attackerKind` against
 * `target`, a map-order target id mapped to its damage-table row: the
 * `weaponIndex` (0 primary, 1 secondary) block of the kind's damage table. */
u8 GetKindWeaponDamagePercent(s32 attackerKind, s32 target, s32 weaponIndex);

/* The damage percent of the better of a unit kind's two weapons against a target
 * kind, for the given target flags. */
s32 GetBestWeaponDamagePercent(s32 attackerKind, s32 targetKind, s32 targetFlags);

/* Estimate the damage a unit kind deals: the higher of its two weapons' damage
 * percentages, scaled by 100 + the kind's damage bonus, never below 1.  Returns
 * 0 when neither weapon can damage the target. */
s32 GetEstimatedDamage(s32 kind, s32 row, s32 altRow, s32 weather, s32 player, s32 bonusType, u8 applyBonus);
/* Percentage bonus a unit kind's damage estimate gets: the owner's attack
 * properties (5 percent each), the sandstorm penalty that every army but the
 * weather-immune one takes, and the army's CO-zone attack bonus for the kind. */
s32 GetKindDamageBonus(s32 kind, s32 weather, s32 player, s32 bonusType, u8 applyBonus);

/* Byte 0 of a unit kind entry: the kind's first stat byte (gUnitKindTable). */
u8 GetUnitKindByte0(s32 arg0);

/* Base movement range of a unit kind: byte 0 of the kind's stat record in the
 * per-kind table (one 0x70-byte record per kind). */
u8 GetUnitKindMoveRange(s32 kind) {
    extern u8 gUnitKindMoveRange[];
    return gUnitKindMoveRange[kind * 0x70];
}

/* Movement range of a unit of `kind` for player `player`: the kind's base range,
 * plus its CO-zone movement bonus when one applies, less one in rain for an army
 * that the weather does not spare. */
s32 ComputeUnitMoveRange(s32 kind, s32 weather, s32 player, s32 bonusType, u8 applyBonus) {
 s32 GetCoZoneMoveBonus(s32, s32, s32);
 extern u8 gUnitKindMoveRange[];
 extern void **gCurrentMap;
 s32 range;
 range = gUnitKindMoveRange[kind * 0x70];
 if (bonusType != 0 || applyBonus != 0) range += GetCoZoneMoveBonus(kind, player, bonusType);
 if ((u32)(M2C_FIELD((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE, s32 *, MAP_PLAYER_STATES + ARMY_REC_ARMY_ID) << 24) >> 24 != ARMY_WEATHER_IMMUNE && weather == WEATHER_RAIN) range--;
 return range;
}

/* Build cost of a unit kind: the u16 at the start of the kind's record in the
 * per-kind build-cost table (one 0x70-byte record per kind). */
u16 GetUnitKindBuildCost(s32 kind) {
 extern u8 gUnitKindBuildCosts[];
 return *(u16 *)(gUnitKindBuildCosts + kind * 0x70);
}

/* Maximum attack range of a unit kind: byte 0 of the kind's record in the
 * per-kind max-attack-range table (one 0x70-byte record per kind). */
u8 GetUnitKindMaxAttackRange(s32 kind) {
 extern u8 gUnitMaxAttackRange[];
 return gUnitMaxAttackRange[kind * 0x70];
}

/* Thunk forwarding to GetUnitKindMaxAttackRange: the maximum attack range of
 * unit kind `kind`. */
s32 GetUnitKindMaxAttackRangeThunk(s32 kind) {
    return GetUnitKindMaxAttackRange(kind);
}

/* Minimum attack range of a unit kind: byte 0 of the kind's record in the
 * per-kind min-attack-range table (one 0x70-byte record per kind). */
u8 GetUnitKindMinAttackRange(s32 kind) {
 extern u8 gUnitMinAttackRange[];
 return gUnitMinAttackRange[kind * 0x70];
}

/* Highest attack range of a unit of `kind` for player `player`: the kind's base
 * range, plus its CO-zone range bonus when one applies.  `weather` is unused here
 * (unlike the move range). */
s32 ComputeUnitMaxAttackRange(s32 kind, s32 weather, s32 player, s32 bonusType, u8 applyBonus) {
 s32 GetCoZoneRangeBonus(s32, s32, s32);
 extern u8 gUnitMaxAttackRange[];
 s32 range;
 range = gUnitMaxAttackRange[kind * 0x70];
 if (bonusType != 0 || applyBonus != 0) range += GetCoZoneRangeBonus(kind, player, bonusType);
 return range;
}

/* Maximum fuel of a unit kind: byte 0 of the kind's record in the per-kind
 * max-fuel table (one 0x70-byte record per kind). */
s32 GetUnitKindMaxFuel(u32 kind) {
 extern u8 gUnitKindMaxFuel[];
 return gUnitKindMaxFuel[kind * 0x70];
}

/* Maximum ammo of a unit kind: byte 0 of the kind's record in the per-kind
 * max-ammo table (one 0x70-byte record per kind). */
s32 GetUnitKindMaxAmmo(u32 kind) {
 extern u8 gUnitKindMaxAmmo[];
 return gUnitKindMaxAmmo[kind * 0x70];
}

/* The class byte (a unit-kind record's +0x10 field, UNIT_KIND_STATS_CLASS) of
 * unit kind `kind`.  The callers raise or lower it through the wrappers below. */
s32 GetUnitKindClass(kind)
s32 kind;
{
 extern u8 gUnitKindClass[];
 return gUnitKindClass[kind * 0x70];
}

/* Movement type of a unit kind: byte 0 of the kind's record in the per-kind
 * movement-type table (one UNIT_KIND_STATS_SIZE-byte record per kind); the value
 * indexes the terrain movement-cost rows.  The AI unit setup stores it into the
 * entry's move-type field. */
u8 GetUnitKindMoveType(s32 kind) {
    extern u8 gMovementTypeTable[];
    return gMovementTypeTable[kind * 0x70];
}

/* Whether the unit has already acted this turn (its UNIT_FLAG_ACTED bit). */
u8 HasUnitActed(void *unit) {
    u8 acted;

    if (M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS) & UNIT_FLAG_ACTED) {
        acted = 1;
    } else {
        acted = 0;
    }
    return acted;
}

/* Nonzero when the unit has capture points: it is part-way through capturing the
 * property it stands on (MAP_UNIT_CAPTURE; 20 points completes the capture). */
u8 UnitHasCapturePoints(void *unit) {
    u8 hasPoints;

    if (((u32) (M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 0x10) >> 0x1B) != 0) {
        hasPoints = 1;
    } else {
        hasPoints = 0;
    }
    return hasPoints;
}

/* Nonzero when the unit carries another unit: its first carried-unit slot
 * (MAP_UNIT_CARRIED) holds a unit id. */
u8 UnitHasCargo(void *unit) {
    u8 hasCargo;

    if (M2C_FIELD(unit, u8 *, MAP_UNIT_CARRIED) != 0) {
        hasCargo = 1;
    } else {
        hasCargo = 0;
    }
    return hasCargo;
}

/* Whether `unit` is the unit the player that owns it has currently selected. */
u8 IsUnitSelected(u8 *unit) {
    s32 GetUnitOwner(u8 *);
    u8 *GetPlayerSelectedUnit(s32);
    u8 selected;

    if (unit == GetPlayerSelectedUnit(GetUnitOwner(unit))) {
        selected = 1;
    } else {
        selected = 0;
    }
    return selected;
}

/* Whether the unit is being carried in a transport (its UNIT_FLAG_CARRIED bit): it
 * stands on no map cell while it is. */
u8 IsUnitCarried(void *unit) {
    u8 carried;

    if (M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS) & UNIT_FLAG_CARRIED) {
        carried = 1;
    } else {
        carried = 0;
    }
    return carried;
}

/* Whether the unit is a submerged submarine: its UNIT_FLAG_SUBMERGED bit is set,
 * so it is hidden from the other side. */
u8 IsUnitSubmerged(void *unit) {
    u8 submerged;

    if (M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS) & UNIT_FLAG_SUBMERGED) {
        submerged = 1;
    } else {
        submerged = 0;
    }
    return submerged;
}

/* Nonzero when the unit is flagged for repair/resupply: UNIT_FLAG_REPAIR is set
 * on its MAP_UNIT_FLAGS word (it drives the unit's repair status icon). */
u8 IsUnitMarkedForRepair(void *unit) {
    u8 marked;

    if (M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS) & UNIT_FLAG_REPAIR) {
        marked = 1;
    } else {
        marked = 0;
    }
    return marked;
}

/* Nonzero when the unit carries team B's sight bit (UNIT_FLAG_VISIBLE_TEAM_B):
 * the fog pass leaves it set on a submerged unit a team-B player can see. */
u8 IsUnitVisibleToTeamB(void *unit) {
    u8 visible;

    if (M2C_FIELD(unit, u16 *, MAP_UNIT_FLAGS) & UNIT_FLAG_VISIBLE_TEAM_B) {
        visible = 1;
    } else {
        visible = 0;
    }
    return visible;
}

/* Whether a unit's fuel has fallen to half its kind's maximum or below; a kind
 * with no fuel (maximum 0) is never low. */
u8 IsUnitLowOnFuel(void *unit) {
 s32 GetUnitKindMaxFuel(u32);
 s32 maxFuel;
 s32 lowFuel;
 maxFuel = GetUnitKindMaxFuel((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26);
 if (maxFuel > 0 && (maxFuel >> 1) >= (s32)((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_FUEL) << 25) >> 25)) lowFuel = 1;
 else lowFuel = 0;
 return lowFuel;
}

/* Status check: the unit's kind carries ammo at all and the unit has spent its
 * way down to at most half of its kind's maximum, so the low-ammo icon shows. */
u8 IsUnitLowOnAmmo(void *unit) {
 s32 maxAmmo;
 s32 result;
 maxAmmo = GetUnitKindMaxAmmo((u32)(M2C_FIELD(unit, u8 *, MAP_UNIT_KIND) << 26) >> 26);
 if (maxAmmo > 0 && (maxAmmo >> 1) >= (s32)((u32)(M2C_FIELD(unit, u16 *, MAP_UNIT_AMMO) << 21) >> 28)) result = 1;
 else result = 0;
 return result;
}

/* Whether `unit`'s kind is a supply unit (a rig or carrier, the kinds whose
 * Supply command resupplies and repairs its neighbours). */
u8 IsSupplyUnitKind(u8 *unit) {
    extern u8 gUnitKindSupplyUnit[];
    u8 result;

    if (gUnitKindSupplyUnit[((u32)(*unit << 26) >> 26) * 0x70]) result = 1;
    else result = 0;
    return result;
}

/* If `unit` is the unit its player has selected, drops that selection: the
 * selected-unit slot is cleared and, when `clearState` is set, the selection
 * state is cleared too; a human player's selection is counted in the records. */
void ClearPlayerSelectedUnit(s32 unit,s32 clearState){
s32 SetCoPowerMeterPoints(s32,s32);void DisablePlayerSelection(s32);s32 IsPlayerHuman(s32);void AddRecordValue(s32,s32);
extern void **gCurrentMap;
s32 player;u8 *map,*record;
if(!unit)return;
if(!unit)player=0;else player=(unit-(s32)((u8 *)*gCurrentMap+MAP_UNIT_RECORDS))/MAP_UNIT_STRIDE;
player=(player>>6)+1;
map=(u8 *)*gCurrentMap;
record=map+MAP_PLAYER_STATES+player*MAP_PLAYER_STRIDE;
if(!((u32)(*(s32 *)(record+PLAYER_REC_SPRITE)<<24)>>24))return;
if(unit!=(s32)(map+MAP_UNIT_RECORDS+record[PLAYER_REC_SELECTED_UNIT]*MAP_UNIT_STRIDE))return;
record[PLAYER_REC_SELECTED_UNIT]=0;
if(clearState){
SetCoPowerMeterPoints(player,0);DisablePlayerSelection(player);
}
if(!IsPlayerHuman(player))return;
AddRecordValue(28,1);
}

/* Set a unit's capture points to `points` (0 stops its capture): replace the
 * five MAP_UNIT_CAPTURE bits with the low five bits of `points`. */
void SetUnitCapturePoints(void *unit, u32 points) {
    u16 value = M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE);
    points = (u16) points;
    M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) = (value & ~MAP_UNIT_CAPTURE_MASK) | ((points << 27) >> 16);
}

/* Capture points a battle-map unit has accumulated: the five bits above its
 * ammo in the packed health/ammo/capture word (MAP_UNIT_CAPTURE). */
u32 GetUnitCapturePoints(void *unit) {
    return (u32) (M2C_FIELD(unit, u16 *, MAP_UNIT_CAPTURE) << 0x10) >> 0x1B;
}

/* Mark enemy units in the scanned area, and mark the moving unit when
 * a scanned unit belongs to an opposing team. */
void MarkEnemyUnitsInArea(void *unit, s32 x, s32 y, s32 mode) {
    extern void **gCurrentMap;
    void InitAreaScan(void *, s32, s32, s32, s32, s32);
    s32 NextAreaTile(void *);
    u8 IsCellUnitOccupied(s32, s32);
    u8 IsEnemyUnit(s32, s32);
    u8 AreUnitsEnemies(s32, s32);
    void SetUnitCapturePoints(void *, u32);
    s32 iter[8];
    void *map;
    void *units;
    s32 unitIndex;

    map = *gCurrentMap;
    InitAreaScan(iter, mode, x, y, M2C_FIELD(map, u16 *, 0x5144),
        M2C_FIELD(map, u16 *, 0x5146));
    for (;;) {
        if (!NextAreaTile(iter)) {
            return;
        }
        if (IsCellUnitOccupied(iter[4], iter[5])) {
            map = *gCurrentMap;
            unitIndex = M2C_FIELD(M2C_FIELD(map + 2 * iter[5], u16 *, MAP_ROW_OFFSETS) +
                (map + iter[4]), u8 *, MAP_CELL_UNIT_ID);
            units = map + MAP_UNIT_RECORDS;
            if (IsEnemyUnit((s32)unit, (s32)(units + unitIndex * MAP_UNIT_STRIDE))) {
                SetUnitCapturePoints(units + unitIndex * MAP_UNIT_STRIDE, 1);
            }
            if (AreUnitsEnemies((s32)unit, (s32)(units + unitIndex * MAP_UNIT_STRIDE))) {
                SetUnitCapturePoints(unit, 1);
            }
        }
    }
}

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

