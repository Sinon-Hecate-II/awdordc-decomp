/* Split from main_020D166C.c; original range 0x020D1F2C–0x020D2168. */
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
s32 GetDefenderBonus(BattleUnit *side);

/* Credit `player` with one more enemy unit destroyed: bump the player record's
 * saturating destroyed-enemy total (the battle code also passes the destroyed
 * unit's kind, which this counter does not use). */
void AddPlayerUnitDestroyed(s32 player);

/* Whether player `player` is still in the battle: their record must have control
 * (not PLAYER_CONTROL_NONE) and no defeat turn yet. */
s32 IsPlayerActive(s32 player);

/* Whether player `player` takes part in the battle: its record has a control
 * kind other than PLAYER_CONTROL_NONE. */
u8 IsPlayerPresent(s32 player);

/* Whether player `player` is controlled by a human. */
s32 IsPlayerHuman(s32 player);

/* Whether player `player` is a computer-controlled player. */
u8 IsPlayerCpu(s32 player);

/* Whether this console controls player `playerId`: every player in a
 * single-player battle (not a link battle), any human player in a link battle,
 * and a CPU player when this console is the link session's host (it runs the
 * AI for the CPU players on its side). */
s32 IsPlayerLocallyControlled(s32 playerId);

/* True when player `player` has an army variant to show: it has an army and a
 * non-zero army variant (the CO-power level its army is displaying). */
u8 IsPlayerArmyVariantSet(s32 player);

/* Return 1 when the turn after the current player's begins a new day.  It scans
 * for the next active player (1..MAX_PLAYERS-1, wrapping) past the current one;
 * when that scan passes the end of the roster the turn order starts over, so the
 * next player's index is below the current one. */
u8 WillNextTurnStartNewDay(void);

/* Whether any player slot from 1 to MAX_PLAYERS-1 holds a human player still in
 * the battle; the turn/record code uses it to tell a human turn from a CPU-only one. */
s32 HasActiveHumanPlayer(void);

/* Whether any human player slot (1..MAX_PLAYERS-1) has given up the battle. */
s32 HasHumanPlayerGivenUp(void);

/* End of turn: move the current-player marker on to the next player still in
 * the battle, rolling the map turn over when it wraps past player 4 (counting
 * the turn in the records when a human is playing), then reset the new current
 * player's turn timer. */
void AdvancePlayerTurn(void);

/* Rewind the unit-slot allocation cursor so the next free-slot search starts at
 * unit slot 0. */
void ResetUnitSlotCursor(void);

/* Set up the new current player's phase: point the view at that player, set the
 * owner bits and unit-group base, make it the active player, split the players
 * into teams, then clear its team's sight bitmap and rebuild the map's cell
 * units and unit visibility. */
void BeginPlayerPhase(void);

/* Start the current player's turn: rewind the unit-slot allocation cursor, reset
 * the player's unit-sprite state, re-enable picking units while none is selected,
 * pay out the income of the properties the player owns, put the map cursor back on
 * the tile the player left it on and reload the player's palettes. */
void InitPlayerTurnState(void);

/* Load the palettes a player's turn draws with: UI palette row 3 and the current
 * player's army colour palette. */
void LoadPlayerPalettes(void);

/* Updates, for each of the four playable slots (i = 1..4), the cached display state (idle/busy flags etc.) that drives sprite selection for that slot. */
void func_020d1dc8(void);

#pragma push
#pragma opt_common_subs off
#pragma scheduling off
void InitMapPlayers(void) {
    extern void **gCurrentMap;
    extern M2C_UNK gMapData;
    s32 GetCurrentMapPlayerCount(void);
    s32 SetPlayerTeam(s32, s32);
    s32 GetPlayerTeam(s32, s32);
    s32 GetPlayerIdForSlot(s32);
    s32 SetPlayerRecordArmyId(s32, s32);
    s32 GetPlayerCoId(s32);
    s32 GetInitialCoPowerMeter(s32);
    void SetCoPowerMeterPoints(s32, s32);
    s32 GetPlayerArmyId(s32);
    s32 GetPlayerOwnerGroup(s32);
    s32 IsCampaignBattleRules(void);
    void InitPlayerStatesNoOp(void);
    void func_020d1dc8(void);
    s32 AddPlayerUnitKind(s32, s32);


    {
        s32 r5 = 4 - GetCurrentMapPlayerCount();
        if (r5 >= 1) {
            do {
                SetPlayerTeam(5 - r5, 0);
                r5--;
            } while (r5 >= 1);
        }
    }

    {
        u8 *p = (u8 *)*gCurrentMap + 0x67a4;
        p[0xaa] = (u8)GetPlayerTeam(1, (s32)*gCurrentMap + 0x3a4);
        p = (u8 *)*gCurrentMap + 0x67a4;
        p[0x136] = (u8)GetPlayerTeam(2, (s32)*gCurrentMap + 0x3a4);
        p = (u8 *)*gCurrentMap + 0x67a4;
        p[0x1c2] = (u8)GetPlayerTeam(3, (s32)*gCurrentMap + 0x3a4);
        p = (u8 *)*gCurrentMap + 0x67a4;
        p[0x24e] = (u8)GetPlayerTeam(4, (s32)*gCurrentMap + 0x3a4);
    }

    {
        s32 r8;
        s32 r9;
        r8 = 1;
        r9 = 0x8c;
        for (; r8 < 5; r8++, r9 += 0x8c) {
            u8 *r10 = (u8 *)*gCurrentMap + 0x67a4 + r9;

            r10[0x1d] = (u8)GetPlayerIdForSlot(r8);

            if (((u8 *)*gCurrentMap)[r9 + 0x67c2] == 0) {
                SetPlayerRecordArmyId(r8, 0);
            } else {
                SetPlayerRecordArmyId(r8, GetPlayerCoId(r8));
            }

            SetCoPowerMeterPoints(r8, GetInitialCoPowerMeter(r8));

            r10 = (u8 *)*gCurrentMap + 0x67a4 + r9;
            r10[0x26] = (u8)GetPlayerArmyId(r8);

            r10 = (u8 *)*gCurrentMap + 0x67a4 + r9;
            r10[0x32] = (u8)GetPlayerOwnerGroup(r8);

            if (IsCampaignBattleRules() != 0) {
                ((u8 *)*gCurrentMap)[r9 + 0x67ce] = 2;
            } else {
                u16 val = M2C_FIELD(&gMapData, u16 *, 0xc);
                ((u8 *)*gCurrentMap)[r9 + 0x67ce] = (u8)(((u32)val << 26) >> 29);
            }
        }
    }

    InitPlayerStatesNoOp();
    func_020d1dc8();

    {
        u32 val = M2C_FIELD(&gMapData, u16 *, 0xc);
        if (((u32)(val << 18) >> 31) == 0) {
            val &= -4097;
            M2C_FIELD(&gMapData, u16 *, 0xc) = (u16)val;
        }
    }

    {
        s32 r4;
        u8 *units;
        s32 low6;
        s32 r5v;
        r5v = 1;
        r4 = 0xe;
        for (; r5v < 256; r5v++, r4 += 0xe) {
            units = (u8 *)((s32)*gCurrentMap + 0x59a4);
            low6 = ((u32)(units[r4] << 26)) >> 26;
            if (low6 != 0) {
                AddPlayerUnitKind((r5v >> 6) + 1, low6);
            }
        }
    }

    return;
}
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

