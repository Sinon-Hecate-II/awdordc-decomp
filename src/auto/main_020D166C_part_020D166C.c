/* Split from main_020D166C.c; original range 0x020D166C–0x020D1690. */
#include "common.h"
#include "battle_map.h"
typedef struct { u8 kind:6, flags:2; } UnitKindD1690;
typedef struct { u16 hp:7, flags:9; } UnitHpD1690;
static inline u8 PlayerStatusIndex(void *p) { return M2C_FIELD(p,s32 *,0x6810); }

/* Preview the battle between the unit under the cursor and `defenderId`,
 * moving the attacker onto `destination` first; do nothing when there is no
 * defender. */
void RunBattleIfTarget(s32 attackerId, s32 defenderId, s16 *destination) {
    void RunBattle(s16, s16, s16 *);
    if (!defenderId) return;
    RunBattle((s16)attackerId, (s16)defenderId, destination);
}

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

