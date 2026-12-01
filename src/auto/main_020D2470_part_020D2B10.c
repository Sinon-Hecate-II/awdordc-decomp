/* Split from main_020D2470.c; original range 0x020D2B10–0x020D2E3C. */
#include "common.h"
#include "battle_map.h"
#include "ov000_ai.h"
typedef struct { u8 kind:6; u8 flags:2; } SelectionKind;
typedef struct { SelectionKind kind; u8 pad[3]; u16 flags; u8 tail[8]; } SelectionUnit;

#pragma optimization_level 3
void func_020d2470(void);
#pragma optimization_level reset
/* Whether the player records of a and b share an army, i.e. are on the same team. */
u8 IsSameTeam(s32 a, s32 b);

/* Whether two map unit records belong to the same team: their owners share an
 * army. */
u8 AreUnitsOnSameTeam(s32 unit, s32 other);

/* Whether the units with the given ids belong to the same team: a unit id stores
 * its owner group in bits 6..7, which plus one is the player number. */
void AreUnitIdsOnSameTeam(s32 unitId, s32 otherUnitId);

/* Whether unit `unitId` belongs to the map's current player's team: the player
 * its owner group names (1-based) is on the same side as the current player. */
u8 IsUnitOnCurrentTeam(s32 unitId);

/* Whether the terrain cell `terrain` belongs to a player on the same team as the
 * unit/owner group `owner`: the cell's owner is in bits
 * MAP_PROPERTY_TILE_OWNER_SHIFT and up, 0 when the property is unowned. */
s32 IsTerrainOnUnitTeam(s32 owner, s32 terrain);

/* Whether the property at tile (x, y) belongs to a player on `player`'s team:
 * the cell's terrain owner bits (owner << MAP_PROPERTY_TILE_OWNER_SHIFT) are 0
 * when the property is unowned, otherwise the owner is compared with `player`
 * through IsSameTeam. */
s32 IsPropertyOwnedByTeam(s32 player, s32 x, s32 y);

/* Whether a map unit of `kind` that carries units should show its cargo marker:
 * only while fog of war is on or the weather is snow, and only for a unit whose
 * owner's side does not carry the SIDE_TEAM_B bit, when the kind has cargo slots. */
s32 Map_ShowsCargoForUnit(s32 kind, s32 currentPlayer, s32 player);

/* After a player is defeated, give every other player of an army that still has
 * an active player back their turn: clear the defeat turn of any player sharing
 * an active player's army. */
void RestorePlayersOfActiveArmies(void);

/* Clear the defeat turn (PLAYER_REC_DEFEAT_TURN) of every player that has a
 * controller, so all present players count as still in the battle. */
void ClearPresentPlayerDefeatTurns(void);

/* Whether a player has been routed by losing its units: 1 when the player is not
 * active, or when it has no units left while either it still owns units in its
 * per-kind counts or none of the marked unit kinds are left on the field. */
s32 IsPlayerRouted(M2C_UNK player);

/* Whether `player` has no units left on the map: 1 when every record of the
 * player's unit group (ids base+1 .. base+MAP_UNIT_GROUP_SCAN) has kind 0, 0 as
 * soon as one slot holds a unit. */
s32 PlayerHasNoUnits(s32 player);

#pragma opt_common_subs off
#pragma opt_strength_reduction off
s32 func_020d2a6c(s32 arg0);
#pragma opt_common_subs reset
#pragma opt_strength_reduction reset
/* Pay `cost` out of a player's funds: count it in the human player's battle
 * records, subtract it from the player's funds and add it to the cumulative
 * funds-spent stat (capped at PLAYER_FUNDS_SPENT_MAX). */
void PayPlayerFunds(s32 player,s32 cost) {
extern s32 *gCurrentMap; s32 IsPlayerHuman(s32); void AddRecordFunds(s32,s32);
if(IsPlayerHuman(M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)))AddRecordFunds(11,cost);
*((s32 *)((u8 *)*gCurrentMap+MAP_PLAYER_STATES+player*MAP_PLAYER_STRIDE))-=cost;
*((s32 *)((u8 *)*gCurrentMap+MAP_PLAYER_STATES+player*MAP_PLAYER_STRIDE)+1)+=cost;
if(*((s32 *)((u8 *)*gCurrentMap+MAP_PLAYER_STATES+player*MAP_PLAYER_STRIDE)+1)>PLAYER_FUNDS_SPENT_MAX)
*((s32 *)((u8 *)*gCurrentMap+MAP_PLAYER_STATES+player*MAP_PLAYER_STRIDE)+1)=PLAYER_FUNDS_SPENT_MAX;
}

/* Add `amount` to `player`'s funds, saturating at PLAYER_FUNDS_MAX. */
void AddPlayerFunds(s32 player, s32 amount) {
    extern s32 *gCurrentMap;
    s32 off;
    s32 *base;
    s32 *funds;

    off = player * MAP_PLAYER_STRIDE;
    base = *gCurrentMap;
    funds = (s32 *)((u8 *)base + PLAYER_FUNDS_OFF + off);
    *funds += amount;
    base = *gCurrentMap;
    funds = (s32 *)((u8 *)base + PLAYER_FUNDS_OFF + off);
    if (*funds > PLAYER_FUNDS_MAX) {
        *funds = PLAYER_FUNDS_MAX;
    }
}

#pragma push
#pragma opt_propagation off
/* Index of `player`'s CO-zone bonus record in the power state it is in now: the
 * player's army id and whether its CO power is active, as GetCoZoneBonusIndex
 * takes them. */
s32 GetPlayerCoZoneBonusIndex(s32 player) {
    extern s32 *gCurrentMap;
    s32 GetCoZoneBonusIndex(s32, s32);
    PlayerRecordSprite *rec;

    rec = (PlayerRecordSprite *)(*gCurrentMap + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE);
    return GetCoZoneBonusIndex(rec->sprite.armyId, rec->sprite.powerActive);
}
#pragma pop
/* Returns how many of a player's CO power meters are fully charged: 0 when CO
 * powers are disabled, the player has no CO power, or the meter is not full; 1
 * when the single CO power is ready; 2 when the dual power is ready too. */
s32 GetCoPowerMeterLevel(s32 player) {
    extern M2C_UNK gMapData;
    s32 GetPlayerArmyVariantIfSet(s32);
    s32 GetCoPowerMeterCost(s32, s32);
    s32 GetCoPowerMeterPoints(s32);
    s32 meter;
    s32 level = 0;

    if ((((u32)M2C_FIELD(&gMapData, u16 *, MAPDATA_RULES) << 19) >> 31) == 0) return 0;
    if (GetPlayerArmyVariantIfSet(player)) return 0;
    if (!GetCoPowerMeterCost(player, 2)) return 0;
    meter = GetCoPowerMeterPoints(player);
    if (meter >= GetCoPowerMeterCost(player, 1)) level++;
    meter = GetCoPowerMeterPoints(player);
    if (meter >= GetCoPowerMeterCost(player, 2)) level++;
    return level;
}

/* The move range the player's CO zone grants their units: the base move range of
   the player's commander plus the number of charged CO power meters. */
s32 GetPlayerCoZoneMoveRange(s32 player) {
    M2C_UNK GetCommanderMoveRange(s32, s32);
    s32 commander;

    commander = GetPlayerCoZoneBonusIndex(player);
    return GetCommanderMoveRange(commander, GetCoPowerMeterLevel(player));
}

/* Build cost of unit kind `unitKind` for `player`: the unit-kind table's
 * price, scaled by a whole-price percentage (100/100, so no rounding). */
s32 GetUnitBuildCost(player, unitKind)
    u16 player;
    s32 unitKind;
{
    s32 GetUnitKindBuildCost(s32);
    s32 Divide(s32, s32);
    s32 cost;

    cost = GetUnitKindBuildCost(unitKind);
    return Divide(cost * 0x64, 0x64);
}

/* The build cost of unit kind `unitKind` for `player` in tenths: the price
 * times ten, the unit costs the funds the production menu displays. */
s32 GetUnitBuildCostTimes10(s32 player, s32 unitKind) {
    s32 GetUnitBuildCost(s32, s32);

    return GetUnitBuildCost(player, unitKind) * 0xA;
}

/* Return the unit action charge: five times its build cost. */
s32 GetUnitActionCost(void) {
    s32 GetUnitBuildCost();
    return GetUnitBuildCost() * 5;
}

/* Re-enable `player`'s unit selection while it has no unit selected; if one is
 * already selected, leave it alone. */
void EnablePlayerSelectionIfNoneSelected(s32 player) {
    s32 HasPlayerSelectedUnit();
    void EnablePlayerSelection(s32);
    if (HasPlayerSelectedUnit(player) != 0) {
        return;
    }
    EnablePlayerSelection(player);
}

/* Clear the two auxiliary bits (8..9) of player `player`'s PLAYER_REC_SPRITE
 * word. */
void ClearPlayerSpriteAuxBits(s32 player) {
    void SetPlayerSpriteAuxBits(s32, u32);
    SetPlayerSpriteAuxBits(player, 0);
}

/* Pay `player` its per-turn property income, once the battle has started. */
void PayPlayerIncome(s32 player) {
    extern s32 *gCurrentMap;
    void AddPlayerFunds(s32, s32);
    s32 base = *gCurrentMap;
    s32 turn = M2C_FIELD(base, u16 *, MAP_TURN);

    if (turn <= 0) {
        return;
    }
    AddPlayerFunds(player, M2C_FIELD(base + player * MAP_PLAYER_STRIDE, s32 *, PLAYER_INCOME_OFF));
}

/* Find the first free unit record in `player`'s group of the battle map: the
 * records after the group's base id up to MAP_UNIT_GROUP_SCAN, whose kind byte
 * is 0.  Returns the record, or 0 when the group has no free record left. */
s32 FindFreeUnitRecord(s32 player) {
    extern u16 gPlayerUnitIdBase[];
    extern s32 *gCurrentMap;
    s32 val;
    s32 end;
    s32 i;
    u8 *base;
    u8 *p;

    val = gPlayerUnitIdBase[player];
    i = val + 1;
    end = val + MAP_UNIT_GROUP_SCAN;
    if (i < end) {
        base = (u8 *)*gCurrentMap + MAP_UNIT_RECORDS;
        p = base + i * MAP_UNIT_STRIDE;
        do {
            if (((u32)(*p << 26) >> 26) == 0) {
                return (s32)(base + i * MAP_UNIT_STRIDE);
            }
            i++;
            p += MAP_UNIT_STRIDE;
        } while (i < end);
    }
    return 0;
}

#pragma opt_common_subs on
void *func_020d2e3c(u16 arg0);
#pragma opt_common_subs reset
/* Number of units the given player has alive, from its player record. */
u8 GetPlayerUnitCount(s32 player);

/* How many units of kind `unitKind` player `player` has built so far (the
 * per-kind tallies at PLAYER_REC_UNITS_BUILT, which the results screen shows
 * instead of the loss tallies). */
u8 GetPlayerUnitKindBuiltCount(s32 player, s32 unitKind);

/* Sum the player's per-kind units-built tallies across all unit kinds. */
s32 CountPlayerUnitsBuilt(s32 player);

/* How many of player `player`'s units of kind `unitKind` have been destroyed
 * (the per-kind tallies at PLAYER_REC_UNITS_LOST). */
u8 GetPlayerUnitKindLossCount(s32 player, s32 unitKind);

/* Sum the player's destroyed-unit tallies across all unit kinds. */
s32 CountPlayerUnitsLost(s32 player);

/* Bump `player`'s live unit count, saturating at 255. */
void IncrementPlayerUnitCount(s32 player);

/* Drop `player`'s live unit count, stopping at 0; returns the new count. */
s32 DecrementPlayerUnitCount(s32 player);

/* Add a newly created unit of `kind` to `player`'s tallies: bump the player's
 * live unit count and the per-kind built count. */
void AddPlayerUnitKind(s32 player, s32 kind);

/* Record that `player` has lost a unit of `kind`: drop the player's live unit
 * count and bump the per-kind loss tally (the counterpart of AddPlayerUnitKind,
 * called from RemoveMapUnit when a unit is destroyed rather than withdrawn). */
void AddPlayerUnitLost(s32 player, s32 kind);

/* Dispatch thunk: forward `player` unchanged to DecrementPlayerUnitCount, dropping
 * the unit count after a unit merge removes the source unit. */
void DecrementPlayerUnitCountThunk(s32 player);

/* Set whether `player` has given up: store its record's PLAYER_REC_GAVE_UP flag. */
void SetPlayerGaveUp(s32 player, u8 gaveUp);

/* Whether `player` has given up (its record's PLAYER_REC_GAVE_UP flag is set). */
u8 HasPlayerGivenUp(s32 player);

/* Whether `player` is still in the battle but has given up. */
u8 HasActivePlayerGivenUp(s32 player);

/* Set whether `player` is lost: its HQ was captured (PLAYER_REC_LOST of the
 * player record). */
void SetPlayerLost(s32 player, u8 lost);

/* Whether the player's HQ has been captured: its record's lost flag is set. */
u8 HasPlayerLost(s32 player);

/* Return whether the player remains undefeated under the map's HQ-loss rule. */
u8 IsPlayerHqIntact(s32 player);

/* Return whether the player is still fighting under the map's unit-loss
 * (rout) rule; without that rule, every player always is. */
u8 IsPlayerStillFighting(s32 player);

/* Whether a human player `player` is still fighting: a non-human player always
 * is, and a human one is unless the battle rules make the unit-loss defeat apply
 * to humans (bit 0x10 of MAP_BATTLE_RULES) and their army has been routed. */
u8 IsHumanPlayerStillFighting(s32 player);

/* Stop accumulating the battle's turn time: clear gMapData's turn-timer flag.
 * A second, byte-identical copy of DisableBattleTurnTimer, run at the end of
 * InitPlayerStates when a battle starts. */
void DisableBattleTurnTimer2(void);

/* Start accumulating the current player's battle time each frame. */
void EnableBattleTurnTimer(void);

/* Disable the battle's turn timer: stop accumulating the current player's battle
 * time each frame (EnableBattleTurnTimer starts it again). */
void DisableBattleTurnTimer(void);

/* Adds one frame to the current player's accumulated battle time while the
 * battle's turn timer is running and the player can act: pausing for a menu or
 * touch lock, or while a battle effect plays, does not count.  The counter
 * saturates instead of wrapping. */
void UpdatePlayerBattleTime(void);

