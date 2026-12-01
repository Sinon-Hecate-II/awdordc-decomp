/* Split from main_020A1944.c; original range 0x020A1A0C–0x020A1D74. */
#include "common.h"
#include "battle_map.h"
typedef struct { u16 id:8; u16 index:4; u16 mode:4; } SaveInitEntry;

/* The grade (1..4) for a winning player's total battle rating: 1 below 200, then
 * from BATTLE_RATING_GRADE2_MIN, 3 from BATTLE_RATING_GRADE3_MIN and 4 from
 * BATTLE_RATING_GRADE4_MIN up. */
s32 GetRatingRank(s32 totalRating);

/* Fills the battle-results block after a battle ends: stores the winning player
 * and their speed, power and technique ratings, their total and its rank, then
 * rebuilds the win/lose/draw player lists and the per-player property
 * statistics, and clears the block's reveal flags. */
void BattleResults_ComputeRatings(void);

#pragma peephole off
void BattleResults_BuildPlayerLists(void) {
    extern M2C_UNK gBattleResults;
    u8 *ctr;
    u8 *arr;
    s32 j;
    s32 i;
    u8 *p;

    p = (u8 *)&gBattleResults;
    for (i = 0; i < 4; i++, p++) {
        p[0] = 0;
        p[4] = 0;
        p[8] = 0;
    }
    ctr = (u8 *)&gBattleResults;
    arr = (u8 *)&gBattleResults;
    ctr[12] = 0;
    ctr[13] = 0;
    ctr[14] = 0;
    for (j = 1; j < 5; j++) {
        if (!IsPlayerPresent(j)) continue;
        switch (GetPlayerResult(j)) {
        case 1: {
            u8 idx = ctr[12];
            ctr[12] = idx + 1;
            arr[idx] = j;
            break;
        }
        case 2: {
            u8 idx = ctr[13];
            ctr[13] = idx + 1;
            arr[idx + 4] = j;
            break;
        }
        case 3: {
            u8 idx = ctr[14];
            ctr[14] = idx + 1;
            arr[idx + 8] = j;
            break;
        }
        default:
            break;
        }
    }
}
#pragma push
#pragma opt_strength_reduction off
#pragma opt_common_subs off
void BattleResults_ComputePlayerStats(void){
extern s32 *gCurrentMap;extern u8 gCoPlayerSlots[],gCoState[];
s32 i,j,offset;register s32 y=0;u8 *out;u8 *base;s32 x;void **map2;u8 *rec,*attr; s32 cell,terrain;void **map;
out=gCoPlayerSlots;map=(void **)gCurrentMap;
for(j=1,offset=0x8c;j<5;j++,offset+=0x8c,out+=12){
M2C_FIELD(out,u16 *,12)=(u32)(M2C_FIELD((u8 *)*map+offset,s32 *,0x6810)<<24)>>24;
out[23]=M2C_FIELD((u8 *)*map+offset,u8 *,0x67c1);
for(i=0;i<8;i++)out[14+i]=0;
out[22]=0;
}
{map2=(void **)gCurrentMap;
for(y=0;y<M2C_FIELD(*map2,u16 *,0x5146);y++){
for(x=0;x<M2C_FIELD((base=*map2),u16 *,0x5144);x++){
cell=base[x+M2C_FIELD(base+y*2,u16 *,0x3758)+0x508];
if(cell){
rec=gCoState+(cell>>6)*12;
rec[34]++;
attr=(u8 *)*map2+0x59a4+cell*14;
if(attr[12])rec[34]++;
if(attr[13])rec[34]++;
}
base=*map2;
terrain=base[x+M2C_FIELD(base+y*2,u16 *,0x3758)+0x1420];
switch(terrain&31){case 16:{u8 *p=gCoState+(terrain>>5)*12;p[14]++;break;}
case 17:{u8 *p=gCoState+(terrain>>5)*12;p[15]++;break;}
case 18:{u8 *p=gCoState+(terrain>>5)*12;p[16]++;break;}
case 19:{u8 *p=gCoState+(terrain>>5)*12;p[17]++;break;}
case 20:{u8 *p=gCoState+(terrain>>5)*12;p[20]++;break;}
case 21:{u8 *p=gCoState+(terrain>>5)*12;p[21]++;break;}
case 22:{u8 *p=gCoState+(terrain>>5)*12;p[18]++;break;}
case 23:{u8 *p=gCoState+(terrain>>5)*12;p[19]++;break;}}
}
}}
}
#pragma pop
/* The winning player's total battle rating: speed, power and technique added
 * together, saturating at BATTLE_RESULTS_TOTAL_MAX.  Only the winning player's
 * ratings are stored, so the player argument is unused. */
s32 GetTotalRating(s32 winner);

/* The battle-results speed rating (0..150) for a player: 100 plus one point per
   percent of the map's turn limit still unused, or 100 minus a third of that per
   percent of the limit overshot, clamped to 0..150.  Returns 0 when the player is
   not active or the map sets no turn limit. */
s32 GetSpeedRating(s32 player);

/* The power battle rating (0..150) for a winning player: 100 plus twice the
 * average damage per attack. In the team mode (gMapConfig mode 0) the figures
 * of every player on the same army are summed, otherwise only the player's own
 * record is used. */
s32 GetPowerRating(s32 player);

s32 GetTechniqueRating(s32 player);

/* Fill the four player slots (MapSettings.players) of a map-settings record, the
 * current one when NULL, with the CO, army and team of the four players, after
 * resetting the rest of the record to its defaults.  A link session keeps the
 * slots the other consoles sent, and a map that sets no player control mode
 * (IsCampaignBattleRules) keeps the saved slots. */
void MapSettings_SavePlayers(u16 *settings);

/* Applies a map-settings block (the current one when NULL) to the per-player
 * tables: each of the four slots gets the saved CO id if that CO is unlocked,
 * its army id and team.  In a link session the slots take the default COs and
 * their own slot number, all on the same team. */
void ApplyMapSettingsToPlayers(u16 *settings);

/* CO id currently assigned to player slot `player` (1..4); written by
 * SetPlayerCoId, saved into and restored from the map settings. */
s32 GetPlayerCoId(s32 player);

/* Assign CO `coId` to player slot `player` (0 = random). */
void SetPlayerCoId(s32 player, s32 coId);

/* Assign which of the four players is player slot `slot` (read back by
 * GetPlayerIdForSlot). */
void SetPlayerIdForSlot(s32 slot, s8 id);

/* Set the army id (colour/nation) of player slot `player`; read back by
 * GetPlayerArmyId and saved into the map settings. */
void SetPlayerArmyId(s32 player, s32 armyId);

/* Set the owner group (army group 0..3) player slot `player`'s units belong to
 * (read back by GetPlayerOwnerGroup). */
void SetPlayerOwnerGroup(s32 player, s8 ownerGroup);

/* Store the CO power meter points a player slot starts the battle with. */
void SetInitialCoPowerMeter(s32 player, s16 points);

/* Player id (which of the four players) assigned to player slot `slot`; written
 * by SetPlayerIdForSlot and swapped when players or teams are rearranged. */
u8 GetPlayerIdForSlot(s32 slot);

/* Army id (colour/nation) assigned to player slot `player`; written by
 * SetPlayerArmyId, saved into and restored from the map settings. */
s32 GetPlayerArmyId(s32 player);

/* The owner group (army group 0..3) a player slot's units belong to, written by
 * SetPlayerOwnerGroup and copied into the map's player record when a battle starts. */
u8 GetPlayerOwnerGroup(s32 player);

/* A player slot's initial CO power meter points, restored into the slot's map
 * player record by InitMapPlayers when a battle starts. */
u16 GetInitialCoPowerMeter(s32 player);

/* Set the team (0 = none, 1 or 2) of player slot `player`; read back by
 * GetPlayerTeam and saved into the map settings. */
void SetPlayerTeam(s32 player, s32 team);

/* The team (0 = none, 1 or 2) of player slot `player`; written by
 * SetPlayerTeam, saved into and restored from the map settings. */
s32 GetPlayerTeam(s32 player);

/* Resets the per-turn combat fields of every active player - the flat terrain
 * defense bonus and the army movement-cost row beside it - then recounts the
 * players' derived data. */
void ResetPlayerTurnBonuses(void);

#pragma opt_propagation off
/* Builds the stat block `out` for the battle-map unit `unit` standing at tile
 * (x, y).  It starts empty and then applies the bonuses of the commander that
 * owns the unit, which count only for unit kinds the commander may deploy; a
 * unit that cannot attack loses its attack stat.  Returns 0 for an off-map
 * tile, 1 otherwise. */
s32 BuildUnitStatBlock(void *out, void *unit, s32 x, s32 y);
#pragma opt_propagation reset
/* The move range a commander's CO zone grants: the commander's base zone move
 * range (CO_ZONE_BASE_MOVE of its zone record) plus the charged power level. */
s32 GetCommanderMoveRange(s32 commander, s32 powerLevel);

/* The damage-percentage bonus the stat block of battle-map `unit` at tile (x, y)
 * grants its owner: zero for an off-map tile or a unit with no commander bonus. */
s32 GetUnitStatDamageBonus(void *unit, s32 x, s32 y);

/* The attack-power stat bonus (+0x0A) of `unit` at tile (x, y): the unit's
 * stat block fills in the CO zone's +10 and the commander's attack-power
 * bonus, which GetUnitAttackPower adds to its 100 base. */
s32 GetUnitAttackPowerStatBonus(void *unit, s32 x, s32 y);

/* The capture-rate bonus the commander of battle-map `unit` at tile (x, y) grants
 * it: the capture stat of the unit's stat block. */
s32 GetUnitCaptureBonus(void *unit, s32 x, s32 y);

/* The extra veteran levels the stat block of battle-map `unit` at tile (x, y)
 * grants it when it captures a property; zero for a unit without a commander. */
s32 GetUnitVeteranLevelBonus(void *unit, s32 x, s32 y);

/* The movement bonus the stat block of battle-map `unit` at tile (x, y) grants
 * it: its commander's movement bonus, zero for an off-map tile or a unit with no
 * commander bonus. */
s32 GetUnitMoveBonus(void *unit, s32 x, s32 y);

/* The attack-range bonus the stat block of battle-map `unit` at tile (x, y)
 * grants it: its commander's range bonus, zero for an off-map tile or a unit with
 * no commander bonus. */
s32 GetUnitAttackRangeBonus(void *unit, s32 x, s32 y);

/* The terrain bonus the commander of battle-map `unit` at tile (x, y) grants it:
 * the terrain stat of the unit's stat block, added to the unit's terrain
 * penalty in the AI move score. */
s32 GetUnitTerrainBonus(void *unit, s32 x, s32 y);

/* The bonus the stat block of battle-map `unit` at tile (x, y) adds to the top of
 * its damage-variance (luck) range: RollDamageVariance passes the result plus 10
 * as the range's upper bound. */
s32 GetUnitMaxLuckBonus(void *unit, s32 x, s32 y);

/* Lower bound of the random damage-variance roll the stat block of battle-map
 * `unit` at tile (x, y) allows (RollDamageVariance rolls up to its luck bonus). */
s32 GetUnitDamageVarianceMin(void *unit, s32 x, s32 y);

/* Whether CO-zone bonus record `bonusRow` lets unit kind `kind` be selected for
 * orders: the record's second per-kind flag table at CO_ZONE_KIND_SELECTABLE. */
s8 IsCoZoneKindSelectable(s32 bonusRow, s32 kind);

/* Whether CO-zone bonus record `bonusRow` gives its bonus to unit kind `kind`:
 * the record's per-kind flag table at CO_ZONE_KIND_ENABLED. */
s8 IsCoZoneKindEnabled(s32 bonusRow, s32 kind);

/* Index of `commander`'s CO-zone bonus record in the given power state (0 = CO
 * zone off, 1 = CO power active): (commander - 1) * 2 + powerActive.  Returns -1
 * when the map is not in army mode (MAPCONFIG_ARMY_MODE) or the commander is
 * unset. */
s32 GetCoZoneBonusIndex(s32 commander, s32 powerActive);

/* Whether the CO zone of `commander` boosts unit kind `kind`: the kind is
 * covered only when the commander has a zone-bonus record and that record's
 * per-kind flag is set. */
u8 IsUnitKindInCoZone(s32 kind,s32 commander);

/* Attack bonus the CO zone of `commander` gives unit kind `kind`: only kinds
 * the commander's zone covers and kinds that can attack at all receive it. */
s32 GetCoZoneAttackBonus(s32 kind, s32 commander, s32 powerActive);

