/* Split from ov000_02187F7C.c; original range 0x021889AC–0x02188A30. */
#include "common.h"
#include "battle_map.h"
#include "ai_movement_map.h"
#include "ov000_ai.h"
void AiPrioritiseEnemyHqProduction(void);
u8 AiAssignedTargetInMovementRange(void);

u8 AiRangeReachesPlayerHq(void);


#pragma opt_strength_reduction off
void AiScoreProductionTiles(void);
#pragma opt_strength_reduction reset
/* Request more foot units for reachable properties unless the existing move target is in range. */
s32 AiNeedsMoreFootUnitsInRange(void);

/* AI production score for foot units: how far the team's active foot units fall
 * short of the capturable properties plus two (AI_FOOT_UNIT_BUFFER_WITH_TARGETS),
 * capped at AI_SCORE_MAX; AI_SCORE_FLAG is added while the AI has neither an
 * attack target nor an allied foot unit on the map, so foot units come first. */
s32 AiFootUnitBalanceScore(void);

/* AI production priority for foot units: install the "needs more foot units in
 * range" predicate and the foot-unit balance score, score the reachable
 * production tiles, and finalize the best move when a tile's score improved. */
void AiPrioritiseFootUnitProduction(void);

/* Whether the AI may still act with the foot unit at (x, y): flood-fill that
 * unit's search range, then return 1 while the team's active foot units stay
 * under the capturable properties plus two, 0 once they reach it. */
u8 CanDoFootAiAction(s32 x, s32 y);

/* Whether the AI wants more attack units: never while its assigned move target
 * is already in range, nor when there are no enemy attack targets; otherwise it
 * wants more while the team's attack units trail the target count by
 * AI_ATTACK_UNIT_BUFFER. */
u8 AiNeedsMoreAttackUnits(void);

/* AI production priority for attack units, from the counts of enemy attack
 * targets and the team's attack-capable units: AI_SCORE_FLAG is set while the
 * two counts are within min(targets, 5) of each other, and the low bits are
 * |targets - teamAttackers| + 1, capped at AI_SCORE_MAX. */
s32 AiAttackUnitBalanceScore(void);

/* Run the AI's attack-unit production priority, then the enemy-HQ one: install
 * the priority's predicate (attack units still needed) and score (attack-unit
 * balance), score the reachable production tiles, finalize the best move when
 * the pass improved a tile's score, and continue with the enemy-HQ priority. */
void AiPrioritiseAttackUnitProduction(void);

/* AI action check for unit AI states 0 and 1: flood-fill the acting unit's
 * movement range from (x,y), then report whether the enemy offers attack
 * targets and the team's attack units do not already outnumber them by five. */
u8 CanDoAiAction01(s32 x, s32 y);

/* Returns 1 when the HQ cell of an enemy player (active, has an HQ, other team
 * than the current player) lies in the movement range marked in the map grid,
 * i.e. the AI unit whose range was just flood-filled could reach an enemy HQ.
 * This is the objective check of AI state 2. */
s32 AiRangeReachesEnemyHq(void);

/* Constant priority score for the enemy-HQ production option: taking an enemy HQ
 * is always worth the minimum score, so the reachable production tiles nearest
 * it are preferred. */
s32 AiEnemyHqProductionScore(void);

/* AI production priority for reaching an enemy HQ: install the "enemy HQ is
 * reachable" predicate and the constant enemy-HQ score, score the reachable
 * production tiles, and finalize the best move when a tile's score improved. */
void AiPrioritiseEnemyHqProduction(void);

/* AI action check for unit AI state 2: flood-fill the acting unit's movement
 * range from (x, y), then run the objective check that rejects the action when
 * an enemy HQ lies inside it. */
void CanDoAiAction2(s32 x, s32 y);

/* True when the AI's capturable properties outnumber its team's attack units;
 * never true while it has no attack target to begin with. */
u8 AiPropertiesOutnumberAttackUnits(void);

/* Priority score of the AI's property-capture option: the team's capturable
 * properties minus the attack units it already has (it may be negative). */
s32 AiPropertyCaptureScore(void);

/* AI action planner (unit AI states 3/4, and state 5 without an HQ): enter the
 * property-capture option by installing the "capturable properties outnumber
 * attack units" priority predicate and its score, search the production tiles
 * for a usable move and, when one is found, choose that move's destination; then
 * let the attack-unit planner add its own option too. */
void AiPrioritisePropertyCapture(void);

/* AI action kind 34: flood-fill the cursor unit's search range from (x, y), then
 * check whether the team's capturable properties outnumber its attack units. */
void CanDoAiAction34(s32 x, s32 y);

/* Returns 1 when the HQ cell of the current player (the side whose turn it is)
 * lies in the movement range marked in the map grid, i.e. the AI unit whose range
 * was just flood-filled could reach that HQ.
 * This is the objective check of AI state 5. */
u8 AiRangeReachesPlayerHq(void);

/* Constant priority score for the reach-the-current-player's-HQ option: taking
 * the player's HQ is always the top objective, so every reachable production
 * tile scores the same minimum and the nearest one is preferred. */
s32 AiReachPlayerHqScore(void);

/* AI production priority for reaching the current player's HQ: installs the
 * reach-player-HQ predicate and its constant score, scores the reachable
 * production tiles, finalizes the best move when a tile's score improved, and
 * continues with the attack-unit priority. */
void AiPrioritiseReachPlayerHq(void);

/* Whether AI action 5 is possible from (x, y): flood-fill the cursor unit's search
 * range, using its own kind and range, then test that range against the player's HQ. */
void CanDoAiAction5(s32 x, s32 y);

/* The selected unit's own target takes priority. When that target cannot be
 * reached, look up the first carried unit by its record ID and test its target
 * against the current movement grid. The original requires a strictly positive
 * grid value here, unlike AiRangeReachesAssignedMoveTarget. Retail does not
 * independently validate the carried ID or target coordinates. */
u8 AiAssignedTargetInMovementRange(void) {
    extern void **gCurrentMap;
    AiMovementMapView *map = (AiMovementMapView *)*gCurrentMap;
    BattleMapUnitHead *cargo = &map->units[map->selectedUnit->firstCarried];
    if (AiRangeReachesAssignedMoveTarget() == 1) {
        return 0;
    }
    return ((AiMovementMapView *)*gCurrentMap)->rows[cargo->targetY][cargo->targetX] > 0;
}

/* Constant priority score for the assigned-move-target option: every reachable
 * production tile scores the same minimum, so the nearest to the assigned target
 * is preferred. */
s32 AiAssignedMoveTargetScore(void);

/* AI action planner (unit AI states 7..9): install the "assigned move target is
 * in movement range" priority predicate and its constant score, search the
 * production tiles for a usable move and, when one is found, choose that move's
 * destination; then let the attack-unit planner add its own option too. */
void AiPrioritiseAssignedMoveTarget(void);

/* For AI states 7..9: checks that the acting unit has an assigned move target
 * and that the target cell is inside the movement area just flood-filled. */
u8 CanDoAiAction789(s32 x, s32 y);

#pragma push
#pragma opt_condition off
#pragma opt_strength_reduction off
/* Runs the AI action check for the unit's current state; if that action is not
 * possible, tries the fallback actions and records the state that can act. */
s32 TryUnitAiActions(s32 x, s32 y);
#pragma pop
