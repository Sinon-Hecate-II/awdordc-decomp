/* Split from main_020D166C.c; original range 0x020D18E8–0x020D1F2C. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6, flags:2; } UnitKindD1690;
typedef struct { u16 hp:7, flags:9; } UnitHpD1690;
static inline u8 PlayerStatusIndex(void *p) { return M2C_FIELD(p,s32 *,0x6810); }

/* Preview the battle between the unit under the cursor and `defenderId`,
 * moving the attacker onto `destination` first; do nothing when there is no
 * defender. */
void RunBattleIfTarget(s32 attackerId, s32 defenderId, s16 *destination);

#pragma opt_strength_reduction off
void func_020d1690(s32 arg0, s32 arg1, void *arg2);
#pragma opt_strength_reduction reset
/* Percentage damage bonus of a defending battle side.  The game grants none:
 * the participant's owner is looked up, but the bonus is always 0. */
s32 GetDefenderBonus(BattleUnit *side) {
    M2C_UNK GetUnitOwner(s32);
    GetUnitOwner((s32)side->unit);
    return 0;
}

/* Credit `player` with one more enemy unit destroyed: bump the player record's
 * saturating destroyed-enemy total (the battle code also passes the destroyed
 * unit's kind, which this counter does not use). */
void AddPlayerUnitDestroyed(s32 player) {
    extern void **gCurrentMap;
    u8 *record = (u8 *)*gCurrentMap + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
    if ((u32)M2C_FIELD(record, u16 *, PLAYER_REC_UNITS_DESTROYED) < 0xffff) M2C_FIELD(record, u16 *, PLAYER_REC_UNITS_DESTROYED)++;
}

/* Whether player `player` is still in the battle: their record must have control
 * (not PLAYER_CONTROL_NONE) and no defeat turn yet. */
s32 IsPlayerActive(s32 player){extern void **gCurrentMap;u8 result;u8 *p=(u8 *)*gCurrentMap+MAP_PLAYER_STATES+player*MAP_PLAYER_STRIDE;if(!p[PLAYER_REC_CTRL])return 0;if(M2C_FIELD(p,u16 *,PLAYER_REC_DEFEAT_TURN)==0)result=1;else result=0;return result;}

/* Whether player `player` takes part in the battle: its record has a control
 * kind other than PLAYER_CONTROL_NONE. */
u8 IsPlayerPresent(s32 player) {
    extern void **gCurrentMap;
    return ((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE)[PLAYER_CONTROL_OFF] != PLAYER_CONTROL_NONE;
}

/* Whether player `player` is controlled by a human. */
s32 IsPlayerHuman(s32 player) {
    extern void **gCurrentMap;
    return (u8)(((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE)[PLAYER_CONTROL_OFF] == PLAYER_CONTROL_HUMAN);
}

/* Whether player `player` is a computer-controlled player. */
u8 IsPlayerCpu(s32 player){extern void **gCurrentMap;return ((u8 *)*gCurrentMap+player*MAP_PLAYER_STRIDE)[PLAYER_CONTROL_OFF]==PLAYER_CONTROL_CPU;}

/* Whether this console controls player `playerId`: every player in a
 * single-player battle (not a link battle), any human player in a link battle,
 * and a CPU player when this console is the link session's host (it runs the
 * AI for the CPU players on its side). */
s32 IsPlayerLocallyControlled(s32 playerId) {
    s32 IsLocalSessionHost();
    extern M2C_UNK gMapData;

    if (M2C_FIELD(&gMapData, u8 *, MAPDATA_LINK_BATTLE) == 0) return 1;
    if (IsPlayerHuman(playerId)) return 1;
    if (IsLocalSessionHost() && IsPlayerCpu(playerId)) return 1;
    return 0;
}

/* True when player `player` has an army variant to show: it has an army and a
 * non-zero army variant (the CO-power level its army is displaying). */
u8 IsPlayerArmyVariantSet(s32 player) {
    s32 GetPlayerArmyVariantIfSet(s32);
    u8 set;

    if (GetPlayerArmyVariantIfSet(player) != 0) {
        set = 1;
    } else {
        set = 0;
    }
    return set;
}

/* Return 1 when the turn after the current player's begins a new day.  It scans
 * for the next active player (1..MAX_PLAYERS-1, wrapping) past the current one;
 * when that scan passes the end of the roster the turn order starts over, so the
 * next player's index is below the current one. */
u8 WillNextTurnStartNewDay(void) {
    extern void **gCurrentMap;
    u16 nextPlayer = M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER);
    do { nextPlayer++; if (nextPlayer == MAX_PLAYERS) nextPlayer = 1; } while (!IsPlayerActive(nextPlayer));
    return nextPlayer < M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER);
}

/* Whether any player slot from 1 to MAX_PLAYERS-1 holds a human player still in
 * the battle; the turn/record code uses it to tell a human turn from a CPU-only one. */
s32 HasActiveHumanPlayer(void) {
    s32 IsPlayerActive(s32);
    s32 found;
    s32 player;

    player = 1;
    found = 0;
    do {
        if ((IsPlayerActive(player) != 0) && (IsPlayerHuman(player) != 0)) {
            found = 1;
        }
        player += 1;
    } while (player < MAX_PLAYERS);
    return found;
}

/* Whether any human player slot (1..MAX_PLAYERS-1) has given up the battle. */
s32 HasHumanPlayerGivenUp(void) {
    s32 IsPlayerHuman(s32);
    s32 HasPlayerGivenUp(s32);
    s32 player;

    player = 1;
loop_1:
    if ((IsPlayerHuman(player) != 0) && (HasPlayerGivenUp(player) != 0)) {
        return 1;
    }
    player += 1;
    if (player >= MAX_PLAYERS) {
        return 0;
    }
    goto loop_1;
}

/* End of turn: move the current-player marker on to the next player still in
 * the battle, rolling the map turn over when it wraps past player 4 (counting
 * the turn in the records when a human is playing), then reset the new current
 * player's turn timer. */
void AdvancePlayerTurn(void) {
    void AdvanceMapTurn(void);
    void AddRecordValue(s32, s32);
    extern void **gCurrentMap;
    s32 humanTurn = HasActiveHumanPlayer();
    s32 player1 = 1;
    u8 *p;

    do {
        M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)++;
        if (M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER) == 5) {
            AdvanceMapTurn();
            M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER) = player1;
            if (humanTurn) AddRecordValue(player1, player1);
        }
    } while (!IsPlayerActive(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER)));

    p = *gCurrentMap;
    M2C_FIELD(p + M2C_FIELD(p, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE, s32 *, MAP_PLAYER_STATES + PLAYER_REC_TURN_TIME) = 0;
}

/* Rewind the unit-slot allocation cursor so the next free-slot search starts at
 * unit slot 0. */
void ResetUnitSlotCursor(void) {
    extern void **gCurrentMap;
    M2C_FIELD(*gCurrentMap, s16 *, MAP_UNIT_SLOT_CURSOR) = 0;
}

/* Set up the new current player's phase: point the view at that player, set the
 * owner bits and unit-group base, make it the active player, split the players
 * into teams, then clear its team's sight bitmap and rebuild the map's cell
 * units and unit visibility. */
void BeginPlayerPhase(void){
extern void **gCurrentMap;extern u16 gPlayerUnitIdBase[];
void SetupPlayerTeams(void);void FillTeamSightBitmap(s32);void RefreshMapUnitDisplay(void);void RefreshUnitVisibility(void);
M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_OWNER)=M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)<<5;
M2C_FIELD(*gCurrentMap,u16 *,MAP_UNIT_GROUP_BASE)=gPlayerUnitIdBase[M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER)];
M2C_FIELD(*gCurrentMap,u16 *,MAP_ACTIVE_PLAYER)=M2C_FIELD(*gCurrentMap,u16 *,MAP_CURRENT_PLAYER);
SetupPlayerTeams();FillTeamSightBitmap((u8)M2C_FIELD(*gCurrentMap,u16 *,MAP_TEAM_A_PLAYER));RefreshMapUnitDisplay();RefreshUnitVisibility();
}

/* Start the current player's turn: rewind the unit-slot allocation cursor, reset
 * the player's unit-sprite state, re-enable picking units while none is selected,
 * pay out the income of the properties the player owns, put the map cursor back on
 * the tile the player left it on and reload the player's palettes. */
void InitPlayerTurnState(void) {
    extern void **gCurrentMap;
    void ClearPlayerSpriteAuxBits(s32);  /* clears the player's unit-sprite state bits 8..9 */
    void EnablePlayerSelectionIfNoneSelected(s32);  /* re-enables selection while the player has none */
    void PayPlayerIncome(s32);
    s32 IsPlayerCursorOwner(s32);   /* nonzero when the map cursor belongs to the player */
    void SetMapCursorTargetTile(s16, s16);
    void LoadPlayerPalettes(void);
    u8 *p; /* the player's record at MAP_PLAYER_STATES */

    M2C_FIELD(*gCurrentMap, u16 *, MAP_UNIT_SLOT_CURSOR) = 0;
    ClearPlayerSpriteAuxBits(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER));
    EnablePlayerSelectionIfNoneSelected(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER));
    PayPlayerIncome(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER));
    if (IsPlayerCursorOwner(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER))) {
        p = *gCurrentMap;
        p = p + MAP_PLAYER_STATES + M2C_FIELD(p, u16 *, MAP_CURRENT_PLAYER) * MAP_PLAYER_STRIDE;
        SetMapCursorTargetTile(p[PLAYER_REC_CURSOR_X], p[PLAYER_REC_CURSOR_Y]);
    }
    LoadPlayerPalettes();
}

/* Load the palettes a player's turn draws with: UI palette row 3 and the current
 * player's army colour palette. */
void LoadPlayerPalettes(void) {
    void LoadUiSpritePalette(s32);
    void LoadPlayerArmyPalette(s32);
    extern void **gCurrentMap;
    LoadUiSpritePalette(3);
    LoadPlayerArmyPalette(M2C_FIELD(*gCurrentMap, u16 *, MAP_CURRENT_PLAYER));
}

/* Updates, for each of the four playable slots (i = 1..4), the cached display state (idle/busy flags etc.) that drives sprite selection for that slot. */
void func_020d1dc8(void) {
    extern void **gCurrentMap;
    extern u8 gMovementCostTable[];
    s32 IsCampaignBattleRules(void);
    s32 GetMapPlayerState(u16, s32);
    s32 IsMapEditorMode(void);
    s32 i;
    s32 state, flag, other;
    i = 1;
    do {
        state = 0;
        flag = state;
        other = state;
        if (IsCampaignBattleRules()) state = GetMapPlayerState(M2C_FIELD(*gCurrentMap, u16 *, 0x5142), i);
        if (state == 0) state = gMovementCostTable[((u32)(M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, s32 *, 0x6810) << 24) >> 24) * 0x9c + 0x23];
        if (IsMapEditorMode()) state = i;
        switch (state) {
        case 1:
        case 3:
            flag = 0;
            break;
        case 2:
        case 4:
        case 5:
            flag = 1;
            break;
        }
        switch (M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, u8 *, 0x67ca)) {
        case 1:
        case 3:
            other = 1;
            break;
        case 2:
        case 4:
            other = 0;
            break;
        }
        M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, u8 *, 0x67cb) = state;
        M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, u8 *, 0x67cd) = flag;
        M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, u8 *, 0x67cc) = other;
        if (IsMapEditorMode()) M2C_FIELD((u8 *)*gCurrentMap + i * 0x8c, u8 *, 0x67c3) = 2;
        i++;
    } while (i < 5);
}

#pragma push
#pragma opt_common_subs off
#pragma scheduling off
void InitMapPlayers(void);
#pragma pop
/* No-op: intentionally empty hook called during per-player battle initialization. */
void InitPlayerStatesNoOp(void);

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* Initializes the per-player state of players 1..4 for a battle: starting
 * funds (from the match settings), flags, commander meter, selected unit and
 * the per-unit-kind counters, then builds the derived per-player data. */
void InitPlayerStates(void);
#pragma pop
/* Whether player `player` still has a headquarters: the record's HQ tile x byte
 * marks "no HQ" with bit 7, so the player has one while that bit is clear. */
s32 PlayerHasHq(s32 player);

