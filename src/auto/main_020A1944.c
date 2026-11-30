/* 39 functions from 0x020A1944 to 0x020A28F4 (main), found by ds-decomp. */
#include "common.h"
#include "battle_map.h"
typedef struct { u16 id:8; u16 index:4; u16 mode:4; } SaveInitEntry;

/* The grade (1..4) for a winning player's total battle rating: 1 below 200, then
 * from BATTLE_RATING_GRADE2_MIN, 3 from BATTLE_RATING_GRADE3_MIN and 4 from
 * BATTLE_RATING_GRADE4_MIN up. */
s32 GetRatingRank(s32 totalRating) {
    if (totalRating < BATTLE_RATING_GRADE2_MIN) {
        return 1;
    }
    if (totalRating < BATTLE_RATING_GRADE3_MIN) {
        return 2;
    }
    if (totalRating < BATTLE_RATING_GRADE4_MIN) {
        return 3;
    }
    return 4;
}

/* Fills the battle-results block after a battle ends: stores the winning player
 * and their speed, power and technique ratings, their total and its rank, then
 * rebuilds the win/lose/draw player lists and the per-player property
 * statistics, and clears the block's reveal flags. */
void BattleResults_ComputeRatings(void) {
    s32 GetWinningPlayer(void);
    s32 GetSpeedRating(s32);
    s32 GetPowerRating(s32);
    s32 GetTechniqueRating(s32);
    s32 GetTotalRating(s32);
    void BattleResults_BuildPlayerLists(void);
    void BattleResults_ComputePlayerStats(void);
    extern M2C_UNK gBattleResults;
    s32 bit, flags, clearMask;

    M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_WINNER) = GetWinningPlayer();
    M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_SPEED) = GetSpeedRating(M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_WINNER));
    M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_POWER) = GetPowerRating(M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_WINNER));
    M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_TECHNIQUE) = GetTechniqueRating(M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_WINNER));
    M2C_FIELD(&gBattleResults, u16 *, BATTLE_RESULTS_TOTAL) = GetTotalRating(M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_WINNER));
    M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_RANK) = GetRatingRank(M2C_FIELD(&gBattleResults, u16 *, BATTLE_RESULTS_TOTAL));
    BattleResults_BuildPlayerLists();
    BattleResults_ComputePlayerStats();
    bit = 0; flags = M2C_FIELD(&gBattleResults, s32 *, BATTLE_RESULTS_FLAGS);
    do { clearMask = -1 ^ (1 << bit); bit++; flags &= clearMask; } while (bit < 15);
    M2C_FIELD(&gBattleResults, s32 *, BATTLE_RESULTS_FLAGS) = flags;
}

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
s32 GetTotalRating(s32 winner) {
    extern M2C_UNK gBattleResults;
    s32 total;

    total = M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_TECHNIQUE) + (M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_SPEED) + M2C_FIELD(&gBattleResults, u8 *, BATTLE_RESULTS_POWER));
    if (total >= BATTLE_RESULTS_TOTAL_LIMIT) {
        total = BATTLE_RESULTS_TOTAL_MAX;
    }
    return total;
}

/* The battle-results speed rating (0..150) for a player: 100 plus one point per
   percent of the map's turn limit still unused, or 100 minus a third of that per
   percent of the limit overshot, clamped to 0..150.  Returns 0 when the player is
   not active or the map sets no turn limit. */
s32 GetSpeedRating(s32 player) {
 s32 MapData_GetTurnLimit(u16); s32 IsPlayerActive(s32); s32 Divide(s32,s32);
 extern s32 *gCurrentMap;
 s32 base, result, difference;
 u16 current;
 base = MapData_GetTurnLimit(M2C_FIELD(*gCurrentMap, u16 *, MAP_ID));
 if (IsPlayerActive(player) == 0) return 0;
 if (base == 0) return 0;
 current = M2C_FIELD(*gCurrentMap, u16 *, MAP_TURN);
 difference = base - current;
 if (difference < 0) difference = -difference;
 if (current <= base) result = Divide(difference * 100, base) + 100;
 else result = 100 - Divide(difference * 100, base * 3);
 if (result < 0) result = 0;
 if (result > 150) result = 150;
 return result;
}

/* The power battle rating (0..150) for a winning player: 100 plus twice the
 * average damage per attack. In the team mode (gMapConfig mode 0) the figures
 * of every player on the same army are summed, otherwise only the player's own
 * record is used. */
s32 GetPowerRating(s32 player) {
    extern s32 *gCurrentMap;
    extern u16 gMapConfig;
    s32 IsPlayerActive(s32);
    s32 UnsignedDivide(s32, s32);
    s32 damageDealt, attacks, battles, i, result;
    void *p, *q;

    if (!IsPlayerActive(player)) return 0;
    if ((u32)(gMapConfig << 29) >> 29 == 0) {
        damageDealt = 0;
        attacks = 0;
        battles = 0;
        for (i = 1, p = (u8 *)*gCurrentMap + MAP_PLAYER_STRIDE; i < 5; p = (u8 *)p + MAP_PLAYER_STRIDE, i++) {
            if (!M2C_FIELD(p, u8 *, PLAYER_CONTROL_OFF)) continue;
            q = (u8 *)*gCurrentMap + i * MAP_PLAYER_STRIDE;
            {
                u32 team = M2C_FIELD((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE, u8 *, PLAYER_ARMY_OFF);
                if (team != M2C_FIELD(q, u8 *, PLAYER_ARMY_OFF)) continue;
            }
            if (damageDealt + M2C_FIELD(q, s32 *, PLAYER_DAMAGE_DEALT_OFF) >= 0xfffffff || attacks + M2C_FIELD(q, s32 *, PLAYER_ATTACK_COUNT_OFF) >= 0xfffffff) continue;
            damageDealt += M2C_FIELD(q, s32 *, PLAYER_DAMAGE_DEALT_OFF);
            attacks += M2C_FIELD(q, s32 *, PLAYER_ATTACK_COUNT_OFF);
            battles += M2C_FIELD(q, s32 *, PLAYER_BATTLE_COUNT_OFF);
        }
    } else {
        p = (u8 *)*gCurrentMap + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
        damageDealt = M2C_FIELD(p, s32 *, PLAYER_REC_DAMAGE_DEALT);
        attacks = M2C_FIELD(p, s32 *, PLAYER_REC_ATTACK_COUNT);
        battles = M2C_FIELD(p, s32 *, PLAYER_REC_BATTLE_COUNT);
    }
    if (!attacks) return 0;
    result = UnsignedDivide((battles * 100 + damageDealt) * 2, attacks) - 100;
    if (result >= 100) result = ((result - 100) >> 1) + 100;
    if (result < 0) result = 0;
    if (result > 150) result = 150;
    return result;
}

s32 GetTechniqueRating(s32 player) {
    extern s32 *gCurrentMap;
    extern s8 gProductionSiteTerrain[];
    s32 IsPlayerActive(s32); u32 CountPlayerUnitsBuilt(s32);u32 CountPlayerUnitsLost(s32);
    s32 Divide(s32,s32);
    u32 own,enemy,other,buildings,extra,delta;
    s32 i,offset,playerOffset,clear,x,y,result;
    void *q; register void *base;
    if(!IsPlayerActive(player))return 0;
    playerOffset=player*140;
    own=0;enemy=0;extra=0;other=0;buildings=0;
    for(i=1,offset=140;i<5;i++,offset+=140) {
        base=(void *)*gCurrentMap;q=(u8 *)base+offset;
        if(M2C_FIELD(q,u8 *,0x67c2)) {
            if(M2C_FIELD((u8 *)(playerOffset+(u32)base),u8 *,0x67ca)==M2C_FIELD(q,u8 *,0x67ca)) {
                own+=CountPlayerUnitsBuilt(i);
                extra+=CountPlayerUnitsLost(i);
                q=(u8 *)*gCurrentMap+offset;
                buildings+=M2C_FIELD(q,u16 *,0x67c6);
                other+=M2C_FIELD(q,u16 *,0x67c4);
            } else enemy+=CountPlayerUnitsBuilt(i);
        }
    }
    base=(void *)*gCurrentMap;
    clear=1;
    for(y=0;y<M2C_FIELD(base,u16 *,0x5146);y++){
        register u8 *row;
        for(x=0;x<M2C_FIELD(base,u16 *,0x5144);x++){
            row=(u8 *)base+M2C_FIELD(base,u16 *,0x3758+y*2)+x;
            if(gProductionSiteTerrain[M2C_FIELD(row,u8 *,0x1420)&31]!=0)clear=0;
        }
    }
    delta=clear;
    if(clear){if(own>enemy)delta=own-enemy;else delta=0;}
    if(own+extra==0)return 0;
    other=enemy-(other+buildings);
    other=enemy-other;
    result=Divide(((other+delta)*500)>>2,own+extra);
    if(result>=100)result=((result-100)>>1)+100;
    if(result<0)result=0;
    if(result>150)result=150;
    return result;
}

/* Fill the four player slots (MapSettings.players) of a map-settings record, the
 * current one when NULL, with the CO, army and team of the four players, after
 * resetting the rest of the record to its defaults.  A link session keeps the
 * slots the other consoles sent, and a map that sets no player control mode
 * (IsCampaignBattleRules) keeps the saved slots. */
void MapSettings_SavePlayers(u16 *settings) {
    s32 IsLinkSessionActive(void); s32 IsCampaignBattleRules(void);
    u16 *GetMapSettings(void); void MapSettings_SetDefaults(u16 *); void MapSettings_Capture(u16 *);
    s32 GetPlayerCoId(s32); s32 GetPlayerArmyId(s32); s32 GetPlayerTeam(s32);
    u16 *p;
    s32 i;
    u16 value;
    p = settings;
    if (p == 0) p = GetMapSettings();
    if (IsLinkSessionActive() != 0) return;
    if (IsCampaignBattleRules() != 0) return;
    MapSettings_SetDefaults(p);
    MapSettings_Capture(p);
    i = 0;
    do {
        *p = (*p & ~MAP_SETTINGS_PLAYER_CO) | (u8)(u16)GetPlayerCoId(i + 1);
        *p = (*p & ~MAP_SETTINGS_PLAYER_ARMY) | ((u32)((u16)GetPlayerArmyId(i + 1) << 28) >> 20);
        value = GetPlayerTeam(i + 1); i++;
        *p = (*p & ~MAP_SETTINGS_PLAYER_TEAM) | ((u32)(value << 28) >> 16);
        p++;
    } while (i < 4);
}

/* Applies a map-settings block (the current one when NULL) to the per-player
 * tables: each of the four slots gets the saved CO id if that CO is unlocked,
 * its army id and team.  In a link session the slots take the default COs and
 * their own slot number, all on the same team. */
void ApplyMapSettingsToPlayers(u16 *settings) {
u16 *GetMapSettings(void);
s32 IsCampaignBattleRules(void);
void MapSettings_Apply(u16 *);
s32 IsLinkSessionActive(void);
u32 IsCoUnlocked(s32);
void SetPlayerCoId(s32,s32);
void SetPlayerArmyId(s32,s32);
void SetPlayerTeam(s32,s32);
extern M2C_UNK gDefaultPlayerCoIds;
u16 *entries;
s32 i;
u16 rawEntry;
s32 savedCoId;
s32 coId;
s32 armyId;
s32 team;
s32 idx;
s32 slot;
if(settings==0){
entries=GetMapSettings(); settings=entries;
}
entries=settings;
if(IsCampaignBattleRules()!=0) return;
MapSettings_Apply(entries);
for(idx=1;idx<5;idx++){
SetPlayerCoId(idx,0);
SetPlayerArmyId(idx,idx);
SetPlayerTeam(idx,0);
}
entries=settings; i=0;
do {
rawEntry=*entries; coId=0; slot=i+1;
savedCoId=((SaveInitEntry *)entries)->id;
armyId=((SaveInitEntry *)entries)->index;
team=((SaveInitEntry *)entries)->mode;
if(IsCoUnlocked(savedCoId)) coId=((SaveInitEntry *)entries)->id;
if(IsLinkSessionActive()){
coId=M2C_FIELD(&gDefaultPlayerCoIds,u8 *,slot); armyId=slot; team=0;
}
SetPlayerCoId(slot,coId);
SetPlayerArmyId(slot,armyId);
SetPlayerTeam(slot,team);
i++;entries++;
}while(i<4);
}

/* CO id currently assigned to player slot `player` (1..4); written by
 * SetPlayerCoId, saved into and restored from the map settings. */
s32 GetPlayerCoId(s32 player) {
    extern M2C_UNK gPlayerCoIds;
    return M2C_FIELD(&gPlayerCoIds, u8 *, player);
}

/* Assign CO `coId` to player slot `player` (0 = random). */
void SetPlayerCoId(s32 player, s32 coId) {
    extern M2C_UNK gPlayerCoIds;
    M2C_FIELD(&gPlayerCoIds, s8 *, player) = coId;
}

/* Assign which of the four players is player slot `slot` (read back by
 * GetPlayerIdForSlot). */
void SetPlayerIdForSlot(s32 slot, s8 id) {
    extern M2C_UNK gPlayerIdBySlot;
    M2C_FIELD(&gPlayerIdBySlot, s8 *, slot) = id;
}

/* Set the army id (colour/nation) of player slot `player`; read back by
 * GetPlayerArmyId and saved into the map settings. */
void SetPlayerArmyId(s32 player, s32 armyId) {
    extern M2C_UNK gPlayerArmyIds;
    M2C_FIELD(&gPlayerArmyIds, s8 *, player) = armyId;
}

/* Set the owner group (army group 0..3) player slot `player`'s units belong to
 * (read back by GetPlayerOwnerGroup). */
void SetPlayerOwnerGroup(s32 player, s8 ownerGroup) {
    extern M2C_UNK gPlayerOwnerGroups;
    M2C_FIELD(&gPlayerOwnerGroups, s8 *, player) = ownerGroup;
}

/* Store the CO power meter points a player slot starts the battle with. */
void SetInitialCoPowerMeter(s32 player, s16 points) {
    extern M2C_UNK gInitialCoPowerMeter;
    M2C_FIELD(&gInitialCoPowerMeter, s16 *, player * 2) = points;
}

/* Player id (which of the four players) assigned to player slot `slot`; written
 * by SetPlayerIdForSlot and swapped when players or teams are rearranged. */
u8 GetPlayerIdForSlot(s32 slot) {
    extern M2C_UNK gPlayerIdBySlot;
    return M2C_FIELD(&gPlayerIdBySlot, u8 *, slot);
}

/* Army id (colour/nation) assigned to player slot `player`; written by
 * SetPlayerArmyId, saved into and restored from the map settings. */
s32 GetPlayerArmyId(s32 player) {
    extern M2C_UNK gPlayerArmyIds;
    return M2C_FIELD(&gPlayerArmyIds, u8 *, player);
}

/* The owner group (army group 0..3) a player slot's units belong to, written by
 * SetPlayerOwnerGroup and copied into the map's player record when a battle starts. */
u8 GetPlayerOwnerGroup(s32 player) {
    extern M2C_UNK gPlayerOwnerGroups;
    return M2C_FIELD(&gPlayerOwnerGroups, u8 *, player);
}

/* A player slot's initial CO power meter points, restored into the slot's map
 * player record by InitMapPlayers when a battle starts. */
u16 GetInitialCoPowerMeter(s32 player) {
    extern M2C_UNK gInitialCoPowerMeter;
    return M2C_FIELD(&gInitialCoPowerMeter, u16 *, player * 2);
}

/* Set the team (0 = none, 1 or 2) of player slot `player`; read back by
 * GetPlayerTeam and saved into the map settings. */
void SetPlayerTeam(s32 player, s32 team) {
    extern M2C_UNK gPlayerTeams;
    M2C_FIELD(&gPlayerTeams, s8 *, player) = team;
}

/* The team (0 = none, 1 or 2) of player slot `player`; written by
 * SetPlayerTeam, saved into and restored from the map settings. */
s32 GetPlayerTeam(s32 player) {
    extern M2C_UNK gPlayerTeams;
    return M2C_FIELD(&gPlayerTeams, u8 *, player);
}

/* Resets the per-turn combat fields of every active player - the flat terrain
 * defense bonus and the army movement-cost row beside it - then recounts the
 * players' derived data. */
void ResetPlayerTurnBonuses(void) {
    s32 IsPlayerActive(s32);
    M2C_UNK func_020d2470();
    extern s32 *gCurrentMap;
    s32 player;
    s32 playerOffset;

    player = 1;
    playerOffset = MAP_PLAYER_STRIDE;
    do {
        if (IsPlayerActive(player) != 0) {
            M2C_FIELD(*gCurrentMap + playerOffset, s8 *, MAP_PLAYER_STATES + PLAYER_REC_MOVE_COST_ROW) = 0;
            M2C_FIELD(*gCurrentMap + playerOffset, s8 *, MAP_PLAYER_STATES + PLAYER_REC_DEFENSE_BONUS) = 0;
        }
        player++;
        playerOffset += MAP_PLAYER_STRIDE;
    } while (player < MAX_PLAYERS);
    func_020d2470();
}

#pragma opt_propagation off
/* Builds the stat block `out` for the battle-map unit `unit` standing at tile
 * (x, y).  It starts empty and then applies the bonuses of the commander that
 * owns the unit, which count only for unit kinds the commander may deploy; a
 * unit that cannot attack loses its attack stat.  Returns 0 for an off-map
 * tile, 1 otherwise. */
s32 BuildUnitStatBlock(void *out, void *unit, s32 x, s32 y) {
    s32 GetUnitOwner(void *);
    u8 *GetPlayerSelectedUnit(s32);
    s32 GetPlayerCoZoneBonusIndex(s32);
    s32 GetMoveRangeCommanderId(M2C_UNK, M2C_UNK, M2C_UNK);
    s32 GetUnitKindMaxAttackRange(s32);
    extern CommanderBonus gCommanderBonusTable[];
    UnitStatBlock *stats = (UnitStatBlock *)out;
    s32 owner;
    u32 kind;
    s32 commander;

    stats->stat[0] = 0;
    stats->stat[1] = 0;
    stats->stat[2] = 0;
    stats->stat[3] = 0;
    stats->stat[4] = 0;
    stats->stat[5] = 0;
    stats->stat[6] = 0;
    stats->value8 = 0;
    stats->valueA = 0;

    if (x < 0 || y < 0) { return 0; }

    owner = GetUnitOwner(unit);
    if (GetPlayerSelectedUnit(owner) == (u8 *)unit) {
        commander = GetPlayerCoZoneBonusIndex(owner);
    } else {
        commander = GetMoveRangeCommanderId(owner, x, y);
    }

    kind = M2C_FIELD(unit, u8 *, 0x0) << 26;
kind = kind >> 26;
    if (commander != -1) {

    stats->value8 = stats->value8 + 10;
    stats->valueA = stats->valueA + 10;

    {
        CommanderBonus *bonus = &gCommanderBonusTable[commander];
        if (bonus->canDeploy[kind] != 0) {
            stats->stat[0] = stats->stat[0] + bonus->base.stat[0];
            stats->stat[1] = stats->stat[1] + bonus->base.stat[1];
            stats->stat[2] = stats->stat[2] + bonus->base.stat[2];
            stats->stat[3] = stats->stat[3] + bonus->base.stat[3];
            stats->stat[4] = stats->stat[4] + bonus->base.stat[4];
            stats->stat[5] = stats->stat[5] + bonus->base.stat[5];
            stats->stat[6] = stats->stat[6] + bonus->base.stat[6];
            stats->value8 = stats->value8 + bonus->base.value8;
            stats->valueA = stats->valueA + bonus->base.valueA;
        }
    }

    if (GetUnitKindMaxAttackRange(kind) == 0) {
        stats->value8 = 0;
    }
    if (GetUnitKindMaxAttackRange(kind) < 2) {
        stats->stat[6] = 0;
    }
    }
    return 1;
}
#pragma opt_propagation reset
/* The move range a commander's CO zone grants: the commander's base zone move
 * range (CO_ZONE_BASE_MOVE of its zone record) plus the charged power level. */
s32 GetCommanderMoveRange(s32 commander, s32 powerLevel) {
    extern s8 gCoZoneBaseMoveRange;

    return powerLevel + M2C_FIELD(&gCoZoneBaseMoveRange, s8 *, commander * CO_ZONE_RECORD_STRIDE);
}

/* The damage-percentage bonus the stat block of battle-map `unit` at tile (x, y)
 * grants its owner: zero for an off-map tile or a unit with no commander bonus. */
s32 GetUnitStatDamageBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;
    BuildUnitStatBlock(&data, unit, x, y);
    return data.value8;
}

/* The attack-power stat bonus (+0x0A) of `unit` at tile (x, y): the unit's
 * stat block fills in the CO zone's +10 and the commander's attack-power
 * bonus, which GetUnitAttackPower adds to its 100 base. */
s32 GetUnitAttackPowerStatBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock stats;

    BuildUnitStatBlock(&stats, unit, x, y);
    return stats.valueA;
}

/* The capture-rate bonus the commander of battle-map `unit` at tile (x, y) grants
 * it: the capture stat of the unit's stat block. */
s32 GetUnitCaptureBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;
    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[3];
}

/* The extra veteran levels the stat block of battle-map `unit` at tile (x, y)
 * grants it when it captures a property; zero for a unit without a commander. */
s32 GetUnitVeteranLevelBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;
    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[4];
}

/* The movement bonus the stat block of battle-map `unit` at tile (x, y) grants
 * it: its commander's movement bonus, zero for an off-map tile or a unit with no
 * commander bonus. */
s32 GetUnitMoveBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;

    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[2];
}

/* The attack-range bonus the stat block of battle-map `unit` at tile (x, y)
 * grants it: its commander's range bonus, zero for an off-map tile or a unit with
 * no commander bonus. */
s32 GetUnitAttackRangeBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;

    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[6];
}

/* The terrain bonus the commander of battle-map `unit` at tile (x, y) grants it:
 * the terrain stat of the unit's stat block, added to the unit's terrain
 * penalty in the AI move score. */
s32 GetUnitTerrainBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;
    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[5];
}

/* The bonus the stat block of battle-map `unit` at tile (x, y) adds to the top of
 * its damage-variance (luck) range: RollDamageVariance passes the result plus 10
 * as the range's upper bound. */
s32 GetUnitMaxLuckBonus(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;

    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[0];
}

/* Lower bound of the random damage-variance roll the stat block of battle-map
 * `unit` at tile (x, y) allows (RollDamageVariance rolls up to its luck bonus). */
s32 GetUnitDamageVarianceMin(void *unit, s32 x, s32 y) {
    s32 BuildUnitStatBlock(void *, void *, s32, s32);
    UnitStatBlock data;
    BuildUnitStatBlock(&data, unit, x, y);
    return data.stat[1];
}

/* Whether CO-zone bonus record `bonusRow` lets unit kind `kind` be selected for
 * orders: the record's second per-kind flag table at CO_ZONE_KIND_SELECTABLE. */
s8 IsCoZoneKindSelectable(s32 bonusRow, s32 kind) {
    extern M2C_UNK gCoZoneKindSelectable;
    return *(s8 *)(kind + (bonusRow * CO_ZONE_RECORD_STRIDE + (s32)&gCoZoneKindSelectable));
}

/* Whether CO-zone bonus record `bonusRow` gives its bonus to unit kind `kind`:
 * the record's per-kind flag table at CO_ZONE_KIND_ENABLED. */
s8 IsCoZoneKindEnabled(s32 bonusRow, s32 kind) {
    extern M2C_UNK gCoZoneKindEnabled;
    return *(s8 *)(kind + (bonusRow * CO_ZONE_RECORD_STRIDE + (s32)&gCoZoneKindEnabled));
}

/* Index of `commander`'s CO-zone bonus record in the given power state (0 = CO
 * zone off, 1 = CO power active): (commander - 1) * 2 + powerActive.  Returns -1
 * when the map is not in army mode (MAPCONFIG_ARMY_MODE) or the commander is
 * unset. */
s32 GetCoZoneBonusIndex(s32 commander, s32 powerActive) {
    extern u16 gMapConfig;
    s32 power;

    if (((u32) (gMapConfig << 0x12) >> 0x1F) == 0) {
        return -1;
    }
    if (commander == 0) {
        return -1;
    }
    if (powerActive != 0) {
        power = 1;
    } else {
        power = 0;
    }
    return power + ((commander - 1) * 2);
}

/* Whether the CO zone of `commander` boosts unit kind `kind`: the kind is
 * covered only when the commander has a zone-bonus record and that record's
 * per-kind flag is set. */
u8 IsUnitKindInCoZone(s32 kind,s32 commander) {
extern s32 *gCurrentMap;
extern M2C_UNK gCoZoneKindEnabled;
s32 row;
u8 covered;
row=GetCoZoneBonusIndex(((u32)(M2C_FIELD(*gCurrentMap+commander*MAP_PLAYER_STRIDE,s32 *,PLAYER_REC_SPRITE+MAP_PLAYER_STATES)<<24)>>24),0);
if(row==-1)return 0;
if(*(s8 *)(kind+(row*CO_ZONE_RECORD_STRIDE+(s32)&gCoZoneKindEnabled)))covered=1;
else covered=0;
return covered;
}

/* Attack bonus the CO zone of `commander` gives unit kind `kind`: only kinds
 * the commander's zone covers and kinds that can attack at all receive it. */
s32 GetCoZoneAttackBonus(s32 kind, s32 commander, s32 powerActive) {
    extern s32 *gCurrentMap;
    extern M2C_UNK gCoZoneKindEnabled;
    extern s16 gCoZoneAttackPct;
    s32 GetUnitKindMaxAttackRange(s32);
    s32 row;
    s32 result;

    row = GetCoZoneBonusIndex(((u32)(M2C_FIELD(*gCurrentMap + commander * MAP_PLAYER_STRIDE, s32 *, PLAYER_REC_SPRITE + MAP_PLAYER_STATES) << 24) >> 24), powerActive);
    if (row == -1) return 0;
    row *= CO_ZONE_RECORD_STRIDE;
    if (!*(s8 *)(kind + ((s32)&gCoZoneKindEnabled + row))) return 0;
    if (GetUnitKindMaxAttackRange(kind) == 0) result = 0;
    else result = M2C_FIELD(&gCoZoneAttackPct, s16 *, row);
    return result;
}

