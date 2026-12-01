/* Split from main_020D3464.c; original range 0x020D3464–0x020D3830. */
#include "common.h"
#include "battle_map.h"

/* Per-frame turn-timer step of the battle-map state machine, run from the state
   dispatcher. While the map has a turn time limit it counts the current player's
   elapsed turn frames in the states that advance a turn; once the limit is
   reached it ends the turn (returns 1), and beeps once a second during the last
   ten seconds. */
s32 UpdateTurnTimer(void) {
    void IncrementCounter(void *);
    void CreateInputBlockSprite(void);
    void PlaySoundEffect(s32);
    extern M2C_UNK gMapData;
    extern void **gCurrentMap;

    if (M2C_FIELD(&gMapData, u16 *, MAPDATA_TURN_TIME) == 0) {
        return 0;
    }

    {
        void *base = *gCurrentMap;
        s32 step = (s32)M2C_FIELD(base, u16 *, MAP_STATE) - 13;

        switch (step) {
        case 0:
        case 7: {
            u16 player = M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER);
            {
                u8 *rec = (u8 *)base + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
                IncrementCounter(rec + PLAYER_REC_TURN_TIME);
            }
            {
                u16 limit = M2C_FIELD(&gMapData, u16 *, MAPDATA_TURN_TIME);
                void *b = *gCurrentMap;
                u16 p2 = M2C_FIELD(b, u16 *, MAP_CURRENT_PLAYER);
                u32 *elapsed = (u32 *)((u8 *)b + p2 * MAP_PLAYER_STRIDE + PLAYER_TURN_TIME_OFF);
                s32 remaining = (s32)limit - (s32)*elapsed;
                if (remaining <= 0) {
                    CreateInputBlockSprite();
                    b = *gCurrentMap;
                    M2C_FIELD(b, u16 *, MAP_STATE) = 21;
                    return 1;
                }
                if (remaining > 600) {
                    break;
                }
                if (remaining % 60 != 0) {
                    break;
                }
                PlaySoundEffect(0x126);
                break;
            }
        }
        case 10:
        case 11:
        case 12:
        case 13: {
            u16 player = M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER);
            {
                u8 *rec = (u8 *)base + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
                IncrementCounter(rec + PLAYER_REC_TURN_TIME);
            }
            break;
        }
        case 6: {
            u16 player = M2C_FIELD(base, u16 *, MAP_CURRENT_PLAYER);
            {
                u8 *rec = (u8 *)base + MAP_PLAYER_STATES + player * MAP_PLAYER_STRIDE;
                IncrementCounter(rec + PLAYER_REC_TURN_TIME);
            }
            break;
        }
        default:
            break;
        }
    }

    return 0;
}

/* End-turn step: wait until the map's input mode has finished, then clear the
 * sprites of the map's notice class, create the turn-end transition effect and
 * move on to the end-player-turn step. */
void StartEndTurn(void) {
    M2C_UNK UpdateMapMode();
    M2C_UNK DeleteInputBlockSprite();
    M2C_UNK func_020b7bbc();
    extern void **gCurrentMap;
    if (M2C_FIELD(*gCurrentMap, u16 *, MAP_MODE) != 0) {
        UpdateMapMode();
        return;
    }
    DeleteInputBlockSprite();
    func_020b7bbc();
    M2C_FIELD(*gCurrentMap, s16 *, MAP_STATE) = MAP_STATE_END_TURN_STEP;
}

/* End the current player's turn and, in a link/online battle, tell the other
 * players that the turn is over. */
void EndPlayerTurnStep(void) {
    M2C_UNK SendTurnEndPacket();
    M2C_UNK EndPlayerTurn();
    extern M2C_UNK gMapData;
    EndPlayerTurn();
    if (M2C_FIELD(&gMapData, u8 *, MAPDATA_LINK_BATTLE) == 0) {
        return;
    }
    SendTurnEndPacket();
}

s32 HandleOverlayResult(void) {
 M2C_UNK IsAiCommandTaskRunning();
 M2C_UNK GetActiveOverlay();
 M2C_UNK GetLinkPhase();
 void SetLinkResultFlag(M2C_UNK);
 M2C_UNK GetNetErrorCode();
 M2C_UNK GetNetErrorVeneer(M2C_UNK *,M2C_UNK *);
 void SetOnlineSessionFlag(M2C_UNK);
 M2C_UNK GetOverlayEventFlags();
 void CreateInputBlockSprite(void);
 extern M2C_UNK gMapData;
 extern void **gCurrentMap;
 s32 overlayResult,eventFlags,errorCode,errorType;
 /* Poll the active UI overlay (ov009/ov010) for a finished event; while the map
    waits in state 13/14/19/20, record the result and move on to state 23/24. */
 if(M2C_FIELD(&gMapData,u8 *,4)==0) return 0;
 if(IsAiCommandTaskRunning()!=0) return 0;
 if(M2C_FIELD(&gMapData,u8 *,5)!=0 || M2C_FIELD(&gMapData,u8 *,6)!=0) return 0;
 overlayResult=0; eventFlags=0;
 switch(GetActiveOverlay()){
 case 1:
 if(GetLinkPhase()==8 || GetLinkPhase()==9){
 SetLinkResultFlag(1); overlayResult=1;
 } break;
 case 2:
 if(GetNetErrorCode()!=0 ? 1 : overlayResult){
 GetNetErrorVeneer(&errorCode,&errorType);
 switch(errorType){case 0: break; case 1: case 2: case 3: case 4: case 5: case 6: case 7: SetOnlineSessionFlag(6); break;}
 overlayResult=1;
 }
 break;
 }
 if(GetOverlayEventFlags()!=0) eventFlags=1;
 if(overlayResult!=0 || eventFlags!=0){
 switch(M2C_FIELD(*gCurrentMap,u16 *,0x52b0)){
 case 13: case 14: case 19: case 20:
 M2C_FIELD(&gMapData,u8 *,5)=overlayResult;
 M2C_FIELD(&gMapData,u8 *,6)=eventFlags;
 if(overlayResult!=0){
 CreateInputBlockSprite();
 M2C_FIELD(*gCurrentMap,u16 *,0x52b2)=M2C_FIELD(*gCurrentMap,u16 *,0x52b0);
 M2C_FIELD(*gCurrentMap,u16 *,0x52b0)=23;
 } else if(eventFlags!=0){
 CreateInputBlockSprite();
 M2C_FIELD(*gCurrentMap,u16 *,0x52b0)=24;
 }
 return 1;
 }
 }
 return 0;
}

void func_020d3830(void);

/* Open the WFC HTTP connection through the online overlay with the default
 * timeout (0 is passed down to OpenWfcHttpConnection, which substitutes its own
 * default). */
void OpenHttpConnectionDefault(void);

/* Per-frame update of the online match view-hold sprite (its class update slot):
 * for the online overlay, poll the matchmaking request; while it runs return 1 so
 * the hold keeps the map, and once it finishes store the outcome (1 = opponent
 * found) in the map data and let the hold end. */
s32 UpdateOnlineMatchViewHold(void);

/* Overlay-cleanup step: start the map-view hold that follows the just-ended
 * overlay battle. For the local-wireless overlay clear the pending match result;
 * for the online overlay create the matchmaking hold sprite, which polls
 * matchmaking while it holds the map. */
void SetupMapViewHold(s32 owner);

/* Battle-map state-machine step (state 24) that resumes the map after an
 * overlay event rather than a match result: once the cursor mode is back and no
 * text layer is up, clear the event sprites, advance to the result-text state
 * and create the overlay-cleanup sprite. */
void AdvanceAfterOverlayEvent(void);

#pragma optimization_level 2
/* Once the link/online session has ended or matchmaking found no opponent,
 * drop the voice-chat widgets and put the match name label on the battle map. */
void ShowMatchNameLabel(void *owner);
#pragma optimization_level reset
/* Overlay-cleanup step (map state 25): create the overlay-cleanup sprite and
 * move on to wrapping up the battle (MAP_STATE_FINISH). */
void CreateOverlayCleanupSprite(void);

/* MAP_STATE_FINISH step: tail-call alias for BattleFinishStep. */
void BattleFinishStepThunk(void);

/* Per-frame step of the battle-map state machine: run the map view controller's
 * frame callback, give the overlay result, turn timer and busy checks a chance to
 * hold the map for this frame, then run the handler of the current MAP_STATE. */
void StepBattleMap(void);

/* Point the shared target list and the selection queue back at the default entry
 * buffer, then reload the map's tileset and the unit-name graphics. Called when
 * the game state is reset, before the map config is reset. */
void ResetMapListsAndGraphics(void);

/* Reset the map, load its terrain and units, initialize player and AI state, then start the active player's phase. */
void ResetBattleMapAndBeginPhase(void);

/* Set each player's stored map-cursor position (PLAYER_REC_CURSOR_X/Y) after a
 * map loads: the selected unit's tile, else the player's HQ, else the first live
 * unit of the player's group, else the middle of the map. */
void InitPlayerCursorPositions(void);

/* Property-count victory: the active player owning the most properties wins and
 * every other active player is marked defeated (reason PLAYER_DEFEAT_PROPERTIES). */
s32 ResolvePropertyCountVictory(void);

/* True when the battle's active human players are split over different armies:
 * a local (non-link) battle with fog or snow. Clears to the map's first state
 * when the current player's record flag is set. */
s32 HumanPlayersOnDifferentArmies(void);

/* True when no active player is human-controlled: a CPU-only (demo) battle.
   A local battle only counts once a skip button (A/B/Start/X/Y) is held; a
   link/online battle is checked directly. */
s32 IsCpuOnlyBattle(void);

/* End an all-CPU (demo) battle: a link/online battle has no human on this
 * console, so the property count decides the winner; a local demo just opens
 * the battle-end screen. */
void EndCpuOnlyBattle(void);

/* Turn-limit step (map state 1): when a new day begins, end the battle on the
   map's configured day limit, the player holding the most properties winning;
   otherwise move on to advancing to the next player's turn. */
void CheckTurnLimitStep(void);

/* Battle-map state 2: run the view controller's presentation setup, advance the
 * turn to the next active player and queue the player-phase step (state 3).
 * When human players share the console on different armies, show the turn-start
 * panel instead of revealing the map; in a CPU-only battle, end it. */
void AdvanceTurnStep(void);

/* Run the current player's turn-start setup, refresh the map view, and advance to the turn-start wait state. */
void BeginPlayerTurnSetup(void);

/* Intentionally empty hook run at the end of BeginPlayerTurnSetup, just before the turn-start wait; does nothing in this build. */
void TurnStartSetupNoOp(void);

/* Battle-map state MAP_STATE_TURN_INTRO1: create the turn-intro sprite, then
 * move on to the intro's second step. */
void TurnIntro1Step(void);

/* Battle-map state MAP_STATE_TURN_INTRO2: create the turn-intro upkeep sprite
 * (it marks cargo and supply tiles and steps the view to the current player's
 * cursor), then move on to MAP_STATE_TURN_INTRO3. */
void TurnIntro2Step(void);

/* Battle-map state MAP_STATE_TURN_INTRO3: run the turn intro's script event, then
 * wait it out (MAP_STATE_TURN_INTRO_WAIT). */
void TurnIntro3Step(void);

/* Turn-intro wait step (MAP_STATE_TURN_INTRO_WAIT): wait while the intro's dialog
 * is still up; once it is gone, create the turn-intro sprite and move on to the
 * current player's turn. */
void TurnIntroWaitStep(void);

#pragma merge_duplicate_code off
/* Battle-map state 12: start the current player's turn.  A human who may act
 * plays it (state 13); a CPU, or a human the map does not let act on their own,
 * goes to the AI turn path (state 14, restarting the AI command phase); the
 * remaining link players skip to state 19. */
void BeginPlayerTurn(void);
#pragma merge_duplicate_code reset
/* Turn-start wait step (MAP_STATE_TURN_START_WAIT): hold until the music from
 * the turn transition has faded out, then move on to the turn-start setup. */
void TurnStartWaitStep(void);

