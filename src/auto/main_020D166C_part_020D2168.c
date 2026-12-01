/* Split from main_020D166C.c; original range 0x020D2168–0x020D2470. */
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
void InitMapPlayers(void);
#pragma pop
/* No-op: intentionally empty hook called during per-player battle initialization. */
void InitPlayerStatesNoOp(void) {

}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_strength_reduction off
/* Initializes the per-player state of players 1..4 for a battle: starting
 * funds (from the match settings), flags, commander meter, selected unit and
 * the per-unit-kind counters, then builds the derived per-player data. */
void InitPlayerStates(void){
extern void **gCurrentMap;extern M2C_UNK gMapData;
void SetPlayerArmyVariant(s32,s32);void SetPlayerSpriteSet(s32,s32);void SetPlayerSpriteAuxBits(s32,s32);void SetCoPowerMeterPoints(s32,s32);void SetPlayerSelectedUnit(s32,s32);void SetPlayerGaveUp(s32,u8);void SetPlayerLost(s32,s32);void EnablePlayerSelectionIfNoneSelected(s32);void DisableBattleTurnTimer2(void);
s32 playerOffset; s32 player;
s32 unitKind;player=1;playerOffset=140;
do{
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x67a4)=M2C_FIELD(&gMapData,s32*,20);
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x67a8)=0;
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x67b0)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67bc)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67bd)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67c0)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u16*,0x67be)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u16*,0x67c4)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u16*,0x67c6)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67c1)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67c2)=0;
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67c3)=0;
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x6818)=0;
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x681c)=0;
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x6820)=0;
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x6824)=0;
M2C_FIELD((*gCurrentMap+0x67a4)+playerOffset,u32*,0x6c)&=~255;
SetPlayerArmyVariant(player,0);SetPlayerSpriteSet(player,0);SetPlayerSpriteAuxBits(player,0);
M2C_FIELD((*gCurrentMap+0x67a4)+playerOffset,u32*,0x6c)&=~0x3c000;
SetCoPowerMeterPoints(player,0);SetPlayerSelectedUnit(player,0);
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67ca)=player;M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67cb)=0;
SetPlayerGaveUp(player,0);SetPlayerLost(player,0);
M2C_FIELD((*gCurrentMap+playerOffset),u8*,0x67d5)=0;
unitKind=0;do{M2C_FIELD((void *)(unitKind+((s32)playerOffset+(s32)*gCurrentMap)),u8*,0x67d7)=0;M2C_FIELD((void *)(unitKind+((s32)playerOffset+(s32)*gCurrentMap)),u8*,0x67f2)=0;unitKind++;}while(unitKind<27);
EnablePlayerSelectionIfNoneSelected(player);
M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x6828)=0;M2C_FIELD((*gCurrentMap+playerOffset),s32*,0x682c)=0;
player++;playerOffset+=140;
}while(player<5);DisableBattleTurnTimer2();
}
#pragma pop
/* Whether player `player` still has a headquarters: the record's HQ tile x byte
 * marks "no HQ" with bit 7, so the player has one while that bit is clear. */
s32 PlayerHasHq(s32 player) {
    extern void **gCurrentMap;
    return (u8)((((u8 *)*gCurrentMap + player * MAP_PLAYER_STRIDE)[PLAYER_HQ_X_OFF] & 0x80) == 0);
}

